#ifndef TGMAPPER__HELPERS_H__23463574731977___
#define TGMAPPER__HELPERS_H__23463574731977___

#include <td/telegram/td_api.h>
#include <utility>

using int53 = td::td_api::int53;

enum class ChatID: int53 {};
enum class SupergroupID: int53 {};
using ConnectionID = std::pair<ChatID, ChatID>;

#endif