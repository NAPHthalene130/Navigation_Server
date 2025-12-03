#ifndef MAPDATATHREAD_H
#define MAPDATATHREAD_H

#include <boost/asio.hpp>
#include <memory>
#include <thread>

class MapDataThread : public std::enable_shared_from_this<MapDataThread> {
public:
    explicit MapDataThread(std::shared_ptr<boost::asio::ip::tcp::iostream> stream);
    void start();

private:
    void mapDataIO();
    std::shared_ptr<boost::asio::ip::tcp::iostream> stream_;
};

#endif //MAPDATATHREAD_H
