#ifndef TGMAPPER__CHANNEL_NODE_H__29665435532541___
#define TGMAPPER__CHANNEL_NODE_H__29665435532541___

#include "Helpers.hpp"
#include "../td/tdlib/include/td/telegram/td_api.h"

namespace tgmapper {

class ChannelNode {
    public:

    enum TYPE {
        UNDEF,

        BASIC,      // Basic group chat, 0-200 users
        PRIVATE,    // Direct message
        SECRET,     // Encrypted direct message, I believe
        SUPER,      // Group chat with unlimited users
        CHANNEL,    // Special type of supergroup, being the one this project is interested in

        TOOBIG
    };

    int53 id() const {return id_;}
    TYPE type() const {return type_;}

    protected:
    int53 id_;
    TYPE type_;

    // Other metadata can go here
};

}

#endif