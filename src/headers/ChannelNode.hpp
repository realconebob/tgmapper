#ifndef TGMAPPER__CHANNEL_NODE_H__29665435532541___
#define TGMAPPER__CHANNEL_NODE_H__29665435532541___

#include "Helpers.hpp"
#include <td/telegram/td_api.h>

#include <stdexcept>
#include <cstdint>

namespace tgmapper {

class ChannelNode {
    public:

    enum TYPE: uint8_t {
        UNDEF,      // Default enum value, unset

        BASIC,      // Basic group chat, 0-200 users
        PRIVATE,    // Direct message
        SECRET,     // Encrypted direct message, I believe
        SUPER,      // Group chat with unlimited users
        CHANNEL,    // Special type of supergroup, being the one this project is interested in

        TOOBIG      // Guard for end of enum, OOB
    };

    ChannelNode(int53 id, TYPE type): id_(id), type_(type) {
        if(type_ <= UNDEF || type_ >= TOOBIG) throw std::invalid_argument("Passed type is invalid:" + type_to_string(type_));
    }

    int53 id() const {return id_;}
    TYPE type() const {return type_;}

    protected:
    // Other metadata can go here
    int53 id_;
    TYPE type_;

    ChannelNode() = default;

    std::string type_to_string(TYPE type) const;
};

}

#endif