#include "Helpers.hpp"
#include "ChannelNode.hpp"
#include <td/telegram/td_api.h>

namespace tgmapper {

std::string ChannelNode::type_to_string(ChannelNode::TYPE type) const {
        switch(type) {
            case UNDEF:     return std::string("Undefined type");

            case BASIC:     return std::string("Basic chat");
            case PRIVATE:   return std::string("Direct message");
            case SECRET:    return std::string("Encrypted direct message");
            case SUPER:     return std::string("Group chat with unlimited users");
            case CHANNEL:   return std::string("Broadcast superchat / channel");

            case TOOBIG:    return std::string("Type OOB");
        }

        if(type <= UNDEF)   return std::string("Unknown type (<= UNDEF)");
        if(type >= TOOBIG)  return std::string("Unknown type (>= TOOBIG)");
        return std::string("Unknown type");
    }

}