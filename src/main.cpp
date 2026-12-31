#include "TGMClient.hpp"
#include "ChannelGraph.hpp"
#include "ChannelNode.hpp"
#include "Helpers.hpp"
#include <td/telegram/td_api.h>

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>
#include <unordered_set>

using namespace tgmapper;

int main(int argc, char *argv[]) try {
    std::printf("Passed arguments: ");
    for(int i = 0; i < argc; i++) std::printf("\"%s\" ", argv[i]);
    std::printf("\n");

    /// TODO: Process inputs. Preferably in a system-agnostic way (don't use gnulibc's argp)

    const char *api_id = std::getenv("TGMAPPER_API_ID");
    const char *api_hash = std::getenv("TGMAPPER_API_HASH");
    if(!api_id || !api_hash) {
        std::fprintf(stderr, "Set TGMAPPER_API_ID and TGMAPPER_API_HASH (get them from https://my.telegram.org)\n");
        return 1;
    }

    ChannelGraph graph{};
    Client client{std::stoi(api_id), api_hash};
    client.login();
    std::printf("Logged in\n");

    std::unordered_set<ChannelNode, CNHash> to_scan{};
    std::unordered_set<ChannelNode, CNHash> scanned{};

    for(;;) {
        throw NotImplementedError("Main loop not implemented. Need to fill out the telegram facing side first");
        /** TODO:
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
} catch(const std::exception& e) {
    // Catching unwinds main, so Client's destructor gets to close TDLib cleanly
    std::fprintf(stderr, "Error: %s\n", e.what());
    return 1;
}
