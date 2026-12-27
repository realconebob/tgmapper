#ifndef TGMAPPER__HELPERS_H__23463574731977___
#define TGMAPPER__HELPERS_H__23463574731977___

#include <exception>
#include <stdexcept>
#include <string>
#include <td/telegram/td_api.h>
#include <utility>

namespace tgmapper {

using int53 = td::td_api::int53;

enum class ChatID: int53 {};
enum class SupergroupID: int53 {};
using ConnectionID = std::pair<ChatID, ChatID>;

class NotImplementedError: public std::logic_error {
    public:
    explicit NotImplementedError(const std::string& msg): std::logic_error(msg) {}
    explicit NotImplementedError(const char* msg): std::logic_error(msg) {}
    explicit NotImplementedError(): std::logic_error("Not Implemented") {}
};

}
#endif