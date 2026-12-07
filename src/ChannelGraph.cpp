#include "Helpers.hpp"
#include "ChannelNode.hpp"
#include "ChannelGraph.hpp"
#include "ChannelConnection.hpp"
#include <td/telegram/td_api.h>

namespace tgmapper {

const std::unordered_map<int53, ChannelNode>& ChannelGraph::channels() const {return channels_;}
std::unordered_map<int53, ChannelNode>& ChannelGraph::channels() {return channels_;}

const std::unordered_map<int53, ChannelConnection>& ChannelGraph::connections() const {return connections_;}
std::unordered_map<int53, ChannelConnection>& ChannelGraph::connections() {return connections_;}

}