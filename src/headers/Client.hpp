#ifndef TGMAPPER__CLIENT_H__6930210018730___
#define TGMAPPER__CLIENT_H__6930210018730___

#include "Helpers.hpp"

#include <td/telegram/Client.h>
#include <td/telegram/td_api.h>
#include <td/telegram/td_api.hpp>

#include <map>
#include <memory>
#include <functional>

namespace tgmapper {

class Client {
    private:
    using Object = td::td_api::object_ptr<td::td_api::Object>;

    std::map<td::ClientManager::RequestId, std::function<void(Object)>> handlers_{};
    std::unique_ptr<td::ClientManager> cmanager_;
    td::ClientManager::ClientId cid_;

    protected:
    td::ClientManager::RequestId get_next_requestid() {
        static td::ClientManager::RequestId rqid{0};
        return ++rqid;
    }

    public:
    Client() {
        td::ClientManager::execute(td::td_api::make_object<td::td_api::setLogVerbosityLevel>(1));
        cmanager_ = std::make_unique<td::ClientManager>();
        cid_ = cmanager_->create_client_id();
        // set log verbosity
    }

    void send_query(td::td_api::object_ptr<td::td_api::Function> &&f, std::function<void(Object)> handler) {
        auto qid = get_next_requestid();
        if(handler) handlers_.emplace(qid, std::move(handler));
        cmanager_->send(cid_, qid, std::move(f));
    }

    void process_response(td::ClientManager::Response response) {
        if(!response.object) return; /// TODO: Consider printing a warning on certain verbosity level when this occurs
        if(response.request_id == 0) return process_update(std::move(response.object));

        // Process with a handler if one was given
        auto handle = handlers_.find(response.request_id);
        if(handle != handlers_.end()) {
            handle->second(std::move(response.object));
            handlers_.erase(handle);
        }
    }

    void process_update(td::td_api::object_ptr<td::td_api::Object> update) {}

    /// TODO: Write helper functions to get messages / forwards given a chat name

    /// TODO: Write the auth handler

};

}

#endif