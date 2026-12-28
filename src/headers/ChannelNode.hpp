#ifndef TGMAPPER__CHANNEL_NODE_H__29665435532541___
#define TGMAPPER__CHANNEL_NODE_H__29665435532541___

#include "Helpers.hpp"

#include <cstddef>
#include <functional>
#include <td/telegram/td_api.h>

#include <stdexcept>
#include <utility>

namespace tgmapper {

class ChannelNode {
    public:

    enum class TYPE: uint8_t {
        UNDEF,      /// Default enum value, unset

        BASIC,      /// Basic group chat, 0-200 users
        PRIVATE,    /// Direct message
        SECRET,     /// Encrypted direct message, I believe
        SUPER,      /// Group chat with unlimited users
        CHANNEL,    /// Special type of supergroup, being the one this project is interested in

        TOOBIG      /// Guard for end of enum, OOB
    };

    ChannelNode() = default;
    ChannelNode(ChatID id, TYPE type): id_(id), type_(type) {
        if(type_ <= TYPE::UNDEF || type_ >= TYPE::TOOBIG) throw std::invalid_argument("Passed type is invalid:" + type_to_string(type_));
    }
    ~ChannelNode() = default;

    ChatID id() const {return id_;}
    TYPE type() const {return type_;}
    const td::td_api::supergroupFullInfo* full_info() const {
        if(sginfo_) return sginfo_.get();
        return nullptr;
    }

    protected:
    friend class ChannelGraph; // ChannelGraph should now be able to update nodes

    // Other metadata can go here
    ChatID id_{0};
    TYPE type_{TYPE::UNDEF};
    td::td_api::object_ptr<td::td_api::supergroupFullInfo> sginfo_{nullptr};

    void update_vals(ChatID id) {id_ = id;}
    void update_vals(TYPE type) {type_ = type;}
    void update_vals(td::td_api::object_ptr<td::td_api::supergroupFullInfo>&& sginfo) {sginfo_ = std::move(sginfo);}
    void update_vals(ChatID id, TYPE type, td::td_api::object_ptr<td::td_api::supergroupFullInfo>&& sginfo) {
        update_vals(id);
        update_vals(type);
        update_vals(std::move(sginfo));
    }

    std::string type_to_string(TYPE type) const {
        switch(type) {
            case TYPE::UNDEF:     return std::string("Undefined type");

            case TYPE::BASIC:     return std::string("Basic chat");
            case TYPE::PRIVATE:   return std::string("Direct message");
            case TYPE::SECRET:    return std::string("Encrypted direct message");
            case TYPE::SUPER:     return std::string("Group chat with unlimited users");
            case TYPE::CHANNEL:   return std::string("Broadcast superchat / channel");

            case TYPE::TOOBIG:    return std::string("Type OOB");
        }

        if(type <= TYPE::UNDEF)   return std::string("Unknown type (<= UNDEF)");
        if(type >= TYPE::TOOBIG)  return std::string("Unknown type (>= TOOBIG)");
        return std::string("Unknown type");
    }
};

struct CNHash {
    std::size_t operator()(const ChannelNode& k) const noexcept {
        std::size_t h = std::hash<int53>{}(static_cast<int53>(k.id()));
        return h ^ (std::hash<int53>{}(static_cast<int53>(k.type())) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2));
    }
};

}

#endif