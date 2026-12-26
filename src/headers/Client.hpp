#ifndef TGMAPPER__CLIENT_H__6930210018730___
#define TGMAPPER__CLIENT_H__6930210018730___

#include "Helpers.hpp"
#include <memory>
#include <td/telegram/Client.h>
#include <td/telegram/td_api.h>
#include <td/telegram/td_api.hpp>

namespace tgmapper {

class Client {
    private:
    std::unique_ptr<td::ClientManager> cmanager_;
    td::ClientManager::ClientId cid_;

    public:
    Client() {
        td::ClientManager::execute(td::td_api::make_object<td::td_api::setLogVerbosityLevel>(1));
        cmanager_ = std::make_unique<td::ClientManager>();
        cid_ = cmanager_->create_client_id();
        // set log verbosity
    }

    void send_query() {}
    void process_response(td::ClientManager::Response response) {}
    void process_update(td::td_api::object_ptr<td::td_api::Object> update) {}
};

}

#endif