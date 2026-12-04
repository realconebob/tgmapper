#include "Helpers.hpp"
#include "headers/ChannelGraph.hpp"
#include "headers/ChannelNode.hpp"
#include "headers/ChannelConnection.hpp"
#include "td/tdlib/include/td/telegram/td_api.h"

#include <cstdio>

using namespace tgmapper;

int main(int argc, char *argv[]) {
    std::printf("Passed arguments: ");
    for(int i = 0; i < argc; i++) std::printf("\"%s\" ", argv[i]);
    std::printf("\n");

    return 0;
}