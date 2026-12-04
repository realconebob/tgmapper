#ifndef TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___
#define TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___

#include "Helpers.hpp"
#include "../td/tdlib/include/td/telegram/td_api.h"

#include <string>

namespace tgmapper {

class ChannelConnection {
    public:
    int53 from() const;
    int53 to() const;
    std::string link() const;

    protected:
    int53 from_, to_;
    std::string link_;
};

}

#endif