#include "MapDataServer.h"
#include <iostream>

int main() {
    try {
        MapDataServer server(10086);
        server.run();
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return 0;
}
