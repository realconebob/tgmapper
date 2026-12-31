#ifndef TGMAPPER__CLIENT_H__6930210018730___
#define TGMAPPER__CLIENT_H__6930210018730___

#include "Helpers.hpp"
#include "MessageProcessor.hpp"

#include <td/telegram/Client.h>
#include <td/telegram/td_api.h>
#include <td/telegram/td_api.hpp>

#include <cstddef>
#include <optional>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace tgmapper {

class Client {
    public:
    using Object = td::td_api::object_ptr<td::td_api::Object>;
    using Error = td::td_api::object_ptr<td::td_api::error>;
    using ResultHandler = std::function<void(Object)>;
    using ErrorHandler = std::function<void(Error)>;

    /// Asks the user a question (phone number, login code, ...) and returns the answer
    using Prompt = std::function<std::string(const std::string&)>;

    private:
    struct Handler {
        ResultHandler on_result;
        ErrorHandler on_error;
    };

    std::map<td::ClientManager::RequestId, Handler> handlers_{};
    std::unique_ptr<td::ClientManager> cmanager_;
    td::ClientManager::ClientId cid_;

    td::td_api::int32 api_id_;
    std::string api_hash_;
    Prompt prompt_;
    td::td_api::object_ptr<td::td_api::AuthorizationState> auth_state_{};

    double default_timeout_{1.0};

    static std::string prompt_stdin(const std::string& question) {
        std::cout << question << ": " << std::flush;
        std::string answer;
        if(!std::getline(std::cin, answer)) throw std::runtime_error("Input closed while waiting for: " + question);
        return answer;
    }

    static void print_error(const Error& error) {
        std::cerr << "TDLib error " << error->code_ << ": " << error->message_ << "\n";
    }

    /// Sends one login step. TDLib doesn't repeat the state after a failed step (e.g. a mistyped code), so ask again here
    void send_auth(td::td_api::object_ptr<td::td_api::Function> &&f) {
        send_query(std::move(f), {}, [this](Error error) {
            print_error(error);
            authenticate();
        });
    }

    void send_parameters() {
        auto params = td::td_api::make_object<td::td_api::setTdlibParameters>();
        params->database_directory_ = "tdlib-db"; // Holds the login session. Keep it private
        params->use_chat_info_database_ = true;   // Remember known chats between runs
        params->api_id_ = api_id_;
        params->api_hash_ = api_hash_;
        params->system_language_code_ = "en";
        params->device_model_ = "Desktop";
        params->application_version_ = "0.5";

        // Asking again can't fix bad parameters, so unlike the other steps this one is fatal
        send_query(std::move(params), {}, [](Error error) {
            throw std::runtime_error("TDLib rejected its parameters: " + error->message_);
        });
    }

    /// Answers whatever TDLib currently needs to continue logging in
    void authenticate() {
        namespace api = td::td_api;

        switch(auth_state_->get_id()) {
            case api::authorizationStateWaitTdlibParameters::ID:
                return send_parameters();

            case api::authorizationStateWaitPhoneNumber::ID:
                return send_auth(api::make_object<api::setAuthenticationPhoneNumber>(prompt_("Phone number (international format)"), nullptr));

            case api::authorizationStateWaitEmailAddress::ID:
                return send_auth(api::make_object<api::setAuthenticationEmailAddress>(prompt_("Email address")));

            case api::authorizationStateWaitEmailCode::ID:
                return send_auth(api::make_object<api::checkAuthenticationEmailCode>(
                    api::make_object<api::emailAddressAuthenticationCode>(prompt_("Code sent to your email"))));

            case api::authorizationStateWaitCode::ID:
                return send_auth(api::make_object<api::checkAuthenticationCode>(prompt_("Login code")));

            case api::authorizationStateWaitPassword::ID:
                return send_auth(api::make_object<api::checkAuthenticationPassword>(prompt_("Two-step verification password")));

            case api::authorizationStateReady::ID:
            case api::authorizationStateLoggingOut::ID:
            case api::authorizationStateClosing::ID:
                return;

            case api::authorizationStateClosed::ID:
                throw std::runtime_error("Telegram session closed");

            default: // Registration, Premium purchase, QR login
                throw std::runtime_error("Unsupported login step. Finish it in an official Telegram app, then try again");
        }
    }

    td::ClientManager::RequestId get_next_requestid() {
        static td::ClientManager::RequestId rqid{0};
        return ++rqid;
    }

    public:
    Client(td::td_api::int32 api_id, std::string api_hash, Prompt prompt = prompt_stdin):
        api_id_(api_id), api_hash_(std::move(api_hash)), prompt_(std::move(prompt)) {
        td::ClientManager::execute(td::td_api::make_object<td::td_api::setLogVerbosityLevel>(1));
        cmanager_ = std::make_unique<td::ClientManager>();
        cid_ = cmanager_->create_client_id();
    }

    // Pending handlers point back at this object, so it has to stay where it is
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    /// Exactly one of the handlers is called with the response. Errors are printed unless on_error is given
    void send_query(td::td_api::object_ptr<td::td_api::Function> &&f, ResultHandler on_result, ErrorHandler on_error = print_error) {
        auto qid = get_next_requestid();
        handlers_.emplace(qid, Handler{std::move(on_result), std::move(on_error)});
        cmanager_->send(cid_, qid, std::move(f));
    }

    bool authorized() const {return auth_state_ && auth_state_->get_id() == td::td_api::authorizationStateReady::ID;}

    /// Blocks until logged in, prompting the user where needed
    void login() {
        // TDLib stays silent until it gets a first request
        send_query(td::td_api::make_object<td::td_api::getOption>("version"), {});
        while(!authorized()) poll(default_timeout_);
    }

    /// Waits up to timeout seconds for one response or update, and processes it
    void poll(double timeout) {process_response(cmanager_->receive(timeout));}

    void process_response(td::ClientManager::Response response) {
        if(!response.object) return; // Nothing arrived before the timeout
        if(response.request_id == 0) return process_update(std::move(response.object));

        // Taken out of the map first, so it's gone even if a handler throws
        auto node = handlers_.extract(response.request_id);
        if(!node) return;
        auto& [on_result, on_error] = node.mapped();

        if(response.object->get_id() == td::td_api::error::ID) {
            if(on_error) on_error(td::td_api::move_object_as<td::td_api::error>(response.object));
        } else if(on_result) {
            on_result(std::move(response.object));
        }
    }

    void process_update(Object update) {
        switch(update->get_id()) {
            case td::td_api::updateAuthorizationState::ID:
                auth_state_ = std::move(td::td_api::move_object_as<td::td_api::updateAuthorizationState>(update)->authorization_state_);
                return authenticate();

            default: return; // Other updates aren't needed yet
        }
    }

    /**
     * @brief Send a synchronous request to Telegram. Blocks until receiving a reponse or error
     *
     * @tparam F The Telegram Function type being passed via the object pointer
     * @param f The function object to send
     * @retval (Result<typename F::ReturnType>)[Object,Error] A Result object which is either the response from Telegram, or an error
     */
    template<typename F>
    Result<typename F::ReturnType> request(td::td_api::object_ptr<F> f) {
        using Value = typename F::ReturnType;
        std::optional<Result<Value>> result;

        send_query(
            std::move(f),
            [&](Object o){result = td::td_api::move_object_as<typename Value::element_type>(o);},
            [&](Error e){result = std::move(e);}
        );

        while(!result) poll(default_timeout_);
        return std::move(*result);
    }

    /// TODO: Write helper functions to get messages / forwards given a chat name

    Result<ObjectPtr<td::td_api::chat>> search_public_chat(const std::string& username) {
        return request(td::td_api::make_object<td::td_api::searchPublicChat>(username));
    }

    bool is_channel(ObjectPtr<td::td_api::chat> chat) const {
        if(chat->type_->get_id() != td::td_api::chatTypeSupergroup::ID) return false;
        auto &t = static_cast<const td::td_api::chatTypeSupergroup &>(*chat->type_);
        return t.is_channel_;
    }

    Result<ObjectPtr<td::td_api::supergroupFullInfo>> get_super_group_full_info(int53 supergroup_id) {
        return request(td::td_api::make_object<td::td_api::getSupergroupFullInfo>(supergroup_id));
    }
    Result<ObjectPtr<td::td_api::supergroupFullInfo>> get_super_group_full_info(ObjectPtr<td::td_api::chat> chat) {
        if(chat->type_->get_id() != td::td_api::chatTypeSupergroup::ID) return make_td_error(-7, "Given chat is not a supergroup");
        auto &t = static_cast<const td::td_api::chatTypeSupergroup &>(*chat->type_);
        return get_super_group_full_info(t.supergroup_id_);
    }

    /// TODO: Create a wrapper for fetching the highest resolution icon image from a channel

    /**
     * @brief Get a list of similar chats to the one provided
     *
     * @param chat_id The chat to query
     * @retval (Result<ObjectPtr<td::td_api::chats>>)[td::td_api::chats,Error] Returns either a tg chats object, or an error
     */
    Result<ObjectPtr<td::td_api::chats>> get_similar_chats(int53 chat_id) {
        return request(td::td_api::make_object<td::td_api::getChatSimilarChats>(chat_id));
    }

    Result<ObjectPtr<td::td_api::messages>> get_messages_with_forawrds(ObjectPtr<td::td_api::messages> messages) {
        MessageProcessor mp{};
        std::vector<ObjectPtr<td::td_api::message>> holding{static_cast<std::size_t>(messages->total_count_)};
        for(auto& message: messages->messages_) {
            auto actual = message.get();
            if(!actual->is_channel_post_) {goto NO_FORWARD;} // Not parsing non-channel posts

             // There definitely is forward info, check that it's from and to another channel
            if(actual->forward_info_) {
                auto origin = actual->forward_info_->origin_.get();
                if(origin->get_id() != td::td_api::messageOriginChannel::ID) {goto NO_FORWARD;} // Don't want to deal with a forward that isn't another channel
                goto HAS_FORWARD;
            }

            // Set mp's callbacks (placeholders for now)
            mp.url_handler = [&](MessageProcessor::CR_FormattedText t){
                std::cout << t->text_ << std::endl;
                return true;
            };
            mp.mention_handler = [&](MessageProcessor::CR_FormattedText t){
                std::cout << t->text_ << std::endl;
                return true;
            };
            mp.texturl_handler = [&](MessageProcessor::CR_FormattedText t){
                std::cout << t->text_ << std::endl;
                return true;
            };

            if(mp.dispatch(message)) goto HAS_FORWARD;

            NO_FORWARD:
            continue;

            HAS_FORWARD:
            holding.push_back(std::move(message));
        }

        holding.shrink_to_fit();
        return td::td_api::make_object<td::td_api::messages>(static_cast<td::td_api::int32>(holding.size()), std::move(holding));
    }

    /** TODO: Message crawler. Might not jive well with the rest of the tg architecture. use getChatHistory to fetch upto 100
    //  messages, analyze those for forwards, then search another 100 from the highest message id. Do this until reaching the end
    // of the chat history, then return an array of messages that contain forwards */
};

}

#endif