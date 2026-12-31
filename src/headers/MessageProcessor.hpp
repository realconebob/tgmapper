#ifndef TGMAPPER__MESSAGEPROCESSOR_H__17376307723711___
#define TGMAPPER__MESSAGEPROCESSOR_H__17376307723711___

#include "Helpers.hpp"
#include "td/telegram/td_api.h"
#include <functional>
#include <optional>

namespace tgmapper {

class MessageProcessor {
    public:
    using CR_Message = const ObjectPtr<td::td_api::message>&;
    using CR_FormattedText = const ObjectPtr<td::td_api::formattedText>&;
    using MPCallback = std::function<bool(CR_FormattedText)>;
    std::optional<MPCallback> url_handler, mention_handler, texturl_handler;

    private:
    bool process_textEntities(CR_FormattedText text) const {
        bool res{false};
        auto& e = text->entities_;
        for(auto& ent: e) {
            auto entity = ent.get();
            switch(entity->type_->get_id()) {
                default: return false;

                case td::td_api::textEntityTypeUrl::ID:
                if(url_handler) res = (*url_handler)(text);
                else res = true;
                break;

                case td::td_api::textEntityTypeMention::ID:
                if(mention_handler) res = (*mention_handler)(text);
                else res = true;
                break;

                case td::td_api::textEntityTypeTextUrl::ID:
                if(texturl_handler) res = (*texturl_handler)(text);
                else res = true;
                break;
            }
        }

        // Issue here is that to verify that a post which may contain a forward actually does requires contacting Telegram.
        // This is fine, but that also limits what processing can be done in this class without passing the client.
        // I could, but I really don't want to. Separation of responsibilities and all that. Perhaps the dispatch can simply
        // filter out posts that definitely don't contain a forward, and only keep those that might, so that the client
        // can then iterate through that filtered list to check

        // Haha I fucking love callbacks so much

        return res;
    }

    /// Optional text fields (e.g. captions) can be null in TDLib, which counts as having no links
    bool process_formattedText(CR_FormattedText text) const {
        return text && process_textEntities(text);
    }

    bool _process_messageText(CR_Message text) const {
        auto actual = static_cast<const td::td_api::messageText*>(text->content_.get());
        return process_formattedText(actual->text_);
    }
    bool _process_messagePoll(CR_Message poll) const {
        auto actual = static_cast<const td::td_api::messagePoll*>(poll->content_.get());
        if(process_formattedText(actual->poll_->question_)) return true;
        if(process_formattedText(actual->description_)) return true;
        for(auto& option: actual->poll_->options_) {
            if(process_formattedText(option->text_)) return true;
        }

        return false;
    }
    bool _process_messageChecklist(CR_Message checklist) const {
        auto actual = static_cast<const td::td_api::messageChecklist*>(checklist->content_.get());
        if(process_formattedText(actual->list_->title_)) return true;
        for(auto& task: actual->list_->tasks_) {
            if(process_formattedText(task->text_)) return true;
        }

        return false;
    }
    bool _process_messageGame(CR_Message game) const {
        auto actual = static_cast<const td::td_api::messageGame*>(game->content_.get());
        return process_formattedText(actual->game_->text_);
        /// TODO: Supposedly this is the only field I have to check, but I should double check anyway
    }
    bool _process_messageInvoice(CR_Message invoice) const {
        auto actual = static_cast<const td::td_api::messageInvoice*>(invoice->content_.get());
        if(process_formattedText(actual->product_info_->description_)) return true;
        if(process_formattedText(actual->paid_media_caption_)) return true;
        return false;
    }
    bool _process_messageRichMessage(CR_Message /*richmsg*/) const {
        /// TODO: This needs a recursive walker. Until then, links in rich messages are missed
        return false;
    }


    bool _process_messagePhoto(CR_Message photo) const {
        auto actual = static_cast<const td::td_api::messagePhoto*>(photo->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageVideo(CR_Message video) const {
        auto actual = static_cast<const td::td_api::messageVideo*>(video->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageAnimation(CR_Message anim) const {
        auto actual = static_cast<const td::td_api::messageAnimation*>(anim->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageAudio(CR_Message audio) const {
        auto actual = static_cast<const td::td_api::messageAudio*>(audio->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageDocument(CR_Message doc) const {
        auto actual = static_cast<const td::td_api::messageDocument*>(doc->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageVoiceNote(CR_Message vnote) const {
        auto actual = static_cast<const td::td_api::messageVoiceNote*>(vnote->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messagePaidMedia(CR_Message paid) const {
        auto actual = static_cast<const td::td_api::messagePaidMedia*>(paid->content_.get());
        return process_formattedText(actual->caption_);
    }
    bool _process_messageWidget(CR_Message widget) const {
        auto actual = static_cast<const td::td_api::messageWidget*>(widget->content_.get());
        return process_formattedText(actual->caption_);
    }

    public:
    ~MessageProcessor() = default;
    MessageProcessor() = default;
    MessageProcessor(MPCallback urlh, MPCallback mentionh, MPCallback texturlh):
        url_handler{urlh}, mention_handler{mentionh}, texturl_handler{texturlh} {}

    bool dispatch(CR_Message msg) const {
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

            default: return false; // Stickers, service messages, etc. have no text to check
        }
    }

    static std::size_t utf16_to_byte(const std::string_view& s, std::int32_t units) {
        std::size_t i = 0;
        while (i < s.size() && units > 0) {
            const auto c = static_cast<unsigned char>(s[i]);
            const int len = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
            units -= (len == 4) ? 2 : 1;
            i += len;
        }
        return i < s.size() ? i : s.size();
    }

    static std::string_view entity_text(const std::string_view& s, std::int32_t offset, std::int32_t length) {
        const auto begin = utf16_to_byte(s, offset);
        return s.substr(begin, utf16_to_byte(s.substr(begin), length));
    }
};

}

#endif