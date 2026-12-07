#include "Helpers.hpp"
#include "ChannelConnection.hpp"
#include <td/telegram/td_api.h>

namespace tgmapper {

int53 ChannelConnection::from() const {return from_;}
int53 ChannelConnection::to() const {return to_;}
std::string ChannelConnection::link() const {return link_;}

int53 ChannelConnection::id() const {
    std::hash<std::string> hasher;
    return static_cast<int53>(hasher(link_));
}

}