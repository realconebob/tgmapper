#ifndef TGMAPPER__CHANNEL_GRAPH_H__127202065323764___
#define TGMAPPER__CHANNEL_GRAPH_H__127202065323764___

#include "Helpers.hpp"
#include "ChannelNode.hpp"
#include "ChannelConnection.hpp"
#include <td/telegram/td_api.h>

#include <unordered_map>

namespace tgmapper {

class ChannelGraph {
    public:
    const std::unordered_map<int53, ChannelNode>& channels() const;
    std::unordered_map<int53, ChannelNode>& channels();

    const std::unordered_map<int53, ChannelConnection>& connections() const;
    std::unordered_map<int53, ChannelConnection>& connections();

    protected:
    std::unordered_map<int53, ChannelNode> channels_;
    std::unordered_map<int53, ChannelConnection> connections_;
};

}

#endif