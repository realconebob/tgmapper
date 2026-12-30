#ifndef TGMAPPER__HELPERS_H__23463574731977___
#define TGMAPPER__HELPERS_H__23463574731977___

#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

#include <td/telegram/td_api.h>
#include <td/telegram/td_api.hpp>

namespace tgmapper {

using int53 = td::td_api::int53;

enum class ChatID: int53 {};
enum class SupergroupID: int53 {};
using ConnectionID = std::pair<ChatID, ChatID>;
template<typename T> using ObjectPtr = td::td_api::object_ptr<T>;

class NotImplementedError: public std::logic_error {
    public:
    explicit NotImplementedError(const std::string& msg): std::logic_error(msg) {}
    explicit NotImplementedError(const char* msg): std::logic_error(msg) {}
    explicit NotImplementedError(): std::logic_error("Not Implemented") {}
};

template<typename T>
using Result = std::variant<T, td::td_api::object_ptr<td::td_api::error>>;

inline td::td_api::object_ptr<td::td_api::error> make_td_error(td::td_api::int32 code, std::string const &message) {
    return td::td_api::make_object<td::td_api::error>(code, message);
}

}
#endif