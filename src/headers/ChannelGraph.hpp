#ifndef TGMAPPER__CHANNEL_GRAPH_H__127202065323764___
#define TGMAPPER__CHANNEL_GRAPH_H__127202065323764___

#include "Helpers.hpp"
#include "ChannelNode.hpp"
#include "ChannelConnection.hpp"

#include <map>
#include <td/telegram/td_api.h>

namespace tgmapper {

class ChannelGraph {
    public:
    const std::map<ChatID, ChannelNode>& channels() const {return channels_;}
    std::map<ChatID, ChannelNode>& channels() {return channels_;}

    const std::map<ConnectionID, ChannelConnection>& connections() const {return connections_;}
    std::map<ConnectionID, ChannelConnection>& connections() {return connections_;}

    protected:
    std::map<ChatID, ChannelNode> channels_;
    std::map<ConnectionID, ChannelConnection> connections_;
};

}

#endif