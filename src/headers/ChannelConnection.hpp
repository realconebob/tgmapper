#ifndef TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___
#define TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___

#include "Helpers.hpp"
#include <td/telegram/td_api.h>

#include <string>

namespace tgmapper {

/**
 * @brief Represents a connection between two channels
 *
 */
class ChannelConnection {
    public:
    std::string link() const;
    int53 from() const;
    int53 to() const;
    int53 id() const;

    ChannelConnection(int53 from, int53 to, std::string link): from_(from), to_(to), link_{link} {}

    protected:
    ChannelConnection() = default;

    int53 from_, to_;
    std::string link_;
};

}

#endif