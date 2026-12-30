
#include "Helpers.hpp"
#include "td/telegram/td_api.h"

#include <stdexcept>
#include <vector>

namespace tgmapper {

class MessageProcessor {
    private:
    bool process_textEntities(const std::vector<ObjectPtr<td::td_api::textEntity>>& e) const {
        for(auto& entity: e) {
            auto actual = entity.get();
            switch(actual->type_->get_id()) {
                case td::td_api::textEntityTypeUrl::ID:     [[fallthrough]];
                case td::td_api::textEntityTypeMention::ID: [[fallthrough]];
                case td::td_api::textEntityTypeTextUrl::ID: return true;
            }
        }

        return false;
    }

    bool _process_messageText       (const ObjectPtr<td::td_api::message>& text) const {
        auto actual = static_cast<const td::td_api::messageText*>(text->content_.get());
        return process_textEntities(actual->text_->entities_);
    }
    bool _process_messagePoll       (const ObjectPtr<td::td_api::message>& poll) const {
        auto actual = static_cast<const td::td_api::messagePoll*>(poll->content_.get());
        if(process_textEntities(actual->poll_->question_->entities_)) return true;
        if(process_textEntities(actual->description_->entities_)) return true;
        for(auto& option: actual->poll_->options_) {
            if(process_textEntities(option->text_->entities_)) return true;
        }

        return false;
    }
    bool _process_messageChecklist  (const ObjectPtr<td::td_api::message>& checklist) const {
        auto actual = static_cast<const td::td_api::messageChecklist*>(checklist->content_.get());
        if(process_textEntities(actual->list_->title_->entities_)) return true;
        for(auto& task: actual->list_->tasks_) {
            if(process_textEntities(task->text_->entities_)) return true;
        }

        return false;
    }
    bool _process_messageGame       (const ObjectPtr<td::td_api::message>& game) const {
        auto actual = static_cast<const td::td_api::messageGame*>(game->content_.get());
        return process_textEntities(actual->game_->text_->entities_);
        /// TODO: Supposedly this is the only field I have to check, but I should double check anyway
    }
    bool _process_messageInvoice    (const ObjectPtr<td::td_api::message>& invoice) const {
        auto actual = static_cast<const td::td_api::messageInvoice*>(invoice->content_.get());
        if(process_textEntities(actual->product_info_->description_->entities_)) return true;
        if(process_textEntities(actual->paid_media_caption_->entities_)) return true;
        return false;
    }
    bool _process_messageRichMessage(const ObjectPtr<td::td_api::message>& richmsg) const {
        throw NotImplementedError("This needs a recursive walker and I don't care to deal with that yet");
        auto actual = static_cast<const td::td_api::messageRichMessage*>(richmsg->content_.get());
    }


    bool _process_messagePhoto      (const ObjectPtr<td::td_api::message>& photo) const {
        auto actual = static_cast<const td::td_api::messagePhoto*>(photo->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageVideo      (const ObjectPtr<td::td_api::message>& video) const {
        auto actual = static_cast<const td::td_api::messageVideo*>(video->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageAnimation  (const ObjectPtr<td::td_api::message>& anim) const {
        auto actual = static_cast<const td::td_api::messageAnimation*>(anim->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageAudio      (const ObjectPtr<td::td_api::message>& audio) const {
        auto actual = static_cast<const td::td_api::messageAudio*>(audio->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageDocument   (const ObjectPtr<td::td_api::message>& doc) const {
        auto actual = static_cast<const td::td_api::messageDocument*>(doc->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageVoiceNote  (const ObjectPtr<td::td_api::message>& vnote) const {
        auto actual = static_cast<const td::td_api::messageVoiceNote*>(vnote->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messagePaidMedia  (const ObjectPtr<td::td_api::message>& paid) const {
        auto actual = static_cast<const td::td_api::messagePaidMedia*>(paid->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }
    bool _process_messageWidget     (const ObjectPtr<td::td_api::message>& widget) const {
        auto actual = static_cast<const td::td_api::messageWidget*>(widget->content_.get());
        return process_textEntities(actual->caption_->entities_);
    }

    public:
    MessageProcessor() = default;
    ~MessageProcessor() = default;

    bool dispatch(const ObjectPtr<td::td_api::message>& msg) const {
        const auto content = msg->content_.get();
        switch(content->get_id()) {
            case td::td_api::messageText::ID:       return _process_messageText(msg);
            case td::td_api::messagePoll::ID:       return _process_messagePoll(msg);
            case td::td_api::messageChecklist::ID:  return _process_messageChecklist(msg);
            case td::td_api::messageGame::ID:       return _process_messageGame(msg);
            case td::td_api::messageInvoice::ID:    return _process_messageInvoice(msg);
            case td::td_api::messageRichMessage::ID:return _process_messageRichMessage(msg);
            case td::td_api::messagePhoto::ID:      return _process_messagePhoto(msg);
            case td::td_api::messageVideo::ID:      return _process_messageVideo(msg);
            case td::td_api::messageAnimation::ID:  return _process_messageAnimation(msg);
            case td::td_api::messageAudio::ID:      return _process_messageAudio(msg);
            case td::td_api::messageDocument::ID:   return _process_messageDocument(msg);
            case td::td_api::messageVoiceNote::ID:  return _process_messageVoiceNote(msg);
            case td::td_api::messagePaidMedia::ID:  return _process_messagePaidMedia(msg);
            case td::td_api::messageWidget::ID:     return _process_messageWidget(msg);

            default:
            throw std::invalid_argument("Message type \" + std::to_string(msg->ID) + \" is not permitted");
        }
    }
};

}