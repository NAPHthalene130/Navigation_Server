#ifndef MAPDATASERVER_H
#define MAPDATASERVER_H

#include <boost/asio.hpp>
#include <memory>

class MapDataServer {
public:
    explicit MapDataServer(short port);
    void run();

private:
    boost::asio::io_context io_context_;
    boost::asio::ip::tcp::acceptor acceptor_;
};

#endif //MAPDATASERVER_H
