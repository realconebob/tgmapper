#ifndef TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___
#define TGMAPPER__CHANNEL_CONNECTION_H__12452245378366___

#include "Helpers.hpp"
#include <td/telegram/td_api.h>

#include <algorithm>
#include <vector>

namespace tgmapper {

using ForwardEvent = int; /// TODO: Replace with actual forward event

/**
 * @brief Represents a connection between two channels
 *
 */
class ChannelConnection {
    protected:
    ChannelConnection() = default;

    ChatID from_{0}, to_{0};
    std::vector<ForwardEvent> forwards_{};


    public:
    ChannelConnection(ChatID from, ChatID to, const std::vector<ForwardEvent>& forwards): from_(from), to_(to), forwards_(forwards) {}
    ChannelConnection(ChatID from, ChatID to): ChannelConnection(from, to, {}) {}
    ~ChannelConnection() = default;

    const std::vector<ForwardEvent>& forwards() const {return forwards_;};
    ChatID from() const {return from_;};
    ChatID to() const {return to_;};
    ConnectionID key() const {return ConnectionID{ChatID{from_}, ChatID{to_}};}

    void add_forward(const ForwardEvent& fe) {forwards_.push_back(fe);}
    void add_forward(ForwardEvent&& fe) {forwards_.push_back(fe);}
    void del_forward(const ForwardEvent& fe) {forwards_.erase(std::find(forwards_.begin(), forwards_.end(), fe));}
};

}

#endif