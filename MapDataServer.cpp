#include "MapDataServer.h"
#include "MapDataThread.h"
#include <iostream>

using boost::asio::ip::tcp;

MapDataServer::MapDataServer(short port)
    : acceptor_(io_context_, tcp::endpoint(tcp::v4(), port)) {
}

void MapDataServer::run() {
    std::cout << "MapDataServer started on port " << acceptor_.local_endpoint().port() << std::endl;
    while (true) {
        try {
            tcp::socket socket(io_context_);
            acceptor_.accept(socket);
            auto stream = std::make_shared<tcp::iostream>(std::move(socket));
            
            std::cout << "New connection accepted." << std::endl;
            
            auto connection = std::make_shared<MapDataThread>(stream);
            connection->start(); 
            
            
        } catch (std::exception& e) {
            std::cerr << "Error accepting connection: " << e.what() << std::endl;
        }
    }
}
