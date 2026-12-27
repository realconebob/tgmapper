#include "Client.hpp"
#include "ChannelGraph.hpp"
#include "ChannelNode.hpp"
#include "Helpers.hpp"
#include <td/telegram/td_api.h>

#include <cstdio>
#include <unordered_set>

using namespace tgmapper;

int main(int argc, char *argv[]) {
    std::printf("Passed arguments: ");
    for(int i = 0; i < argc; i++) std::printf("\"%s\" ", argv[i]);
    std::printf("\n");

    /// TODO: Process inputs. Preferably in a system-agnostic way (don't use gnulibc's argp)

    ChannelGraph graph{};
    Client client{};
    std::unordered_set<ChannelNode, CNHash> to_scan{};
    std::unordered_set<ChannelNode, CNHash> scanned{};

    for(;;) {
        throw NotImplementedError("Main loop not implemented. Need to fill out the telegram facing side first");
        /** TODO:
        // Connect to telegram via Client obj
        // Fetch posts with the client
        // Process the posts for forwards
        // If a forward is found, create nodes in the graph for each endpoint
            // Then, create a connection, populate it, and put it in the graph */

        // Every new channel found goes in the to_scan set
        // Every channel fully scanned goes into the scanned set
        // Once to_scan has been fully processed, wait for user input
            // Consider recursion depth
    }

    return 0;
}