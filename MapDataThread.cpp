#include "MapDataThread.h"
#include <boost/algorithm/string/split.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <boost/algorithm/string.hpp>
#include <filesystem>
#include <fstream>

MapDataThread::MapDataThread(std::shared_ptr<boost::asio::ip::tcp::iostream> stream)
    : stream_(std::move(stream)) {}

void MapDataThread::start() {
    auto self = shared_from_this();
    std::thread t([self]() {
        self->mapDataIO();
    });
    t.detach();
}

void MapDataThread::mapDataIO() {
    try {
        std::vector<std::string> commands;
        std::string line;
        std::getline(*stream_, line);
        if (line != "#NAVIGATION#CHECK") {
            std::cerr << "Invalid check command: " << line << std::endl;
            return;
        }
        std::getline(*stream_, line);
        std::vector<std::string> commandTokens;
        boost::split(commandTokens, line, boost::is_any_of("@"));
        std::filesystem::path mapDir = "./maps/";
        if (!std::filesystem::exists(mapDir)) {
            std::filesystem::create_directory(mapDir);
        }
        if (commandTokens[0] == "#NAVIGATION#") {
            if (commandTokens[1] == "LOAD") {
                std::cout << "Load map file: " << commandTokens[2] << std::endl;
                std::string token = commandTokens[2];
                std::filesystem::path mapFilePath = mapDir / (token + ".map");
                if (!std::filesystem::exists(mapFilePath)) {
                    *stream_ << "#NAVIGATION#@TOKEN_ERROR\n";
                    stream_->flush();
                    return;
                }
                *stream_ << "#NAVIGATION#@TOKEN_OK\n";
                stream_->flush();
                std::ifstream mapFileStream(mapFilePath.string());
                std::ifstream mapDataStream(mapFilePath.string());
                while (std::getline(mapDataStream, line)) {
                    *stream_ << line << "\n";
                }
                *stream_ << "#NAVIGATION#@END\n";
                stream_->flush();
                mapDataStream.close();
                mapFileStream.close();

            } else if (commandTokens[1] == "SAVE") {
                std::cout << "Save map file: " << commandTokens[2] << std::endl;
                std::string token = commandTokens[2];
                std::filesystem::path mapFilePath = mapDir / (token + ".map");
                if (std::filesystem::exists(mapFilePath)) {
                    std::cout << "Map file already exists: " << mapFilePath.string() << std::endl;
                    *stream_ << "#NAVIGATION#@TOKEN_ERROR\n";
                    stream_->flush();
                    return;
                }
                std::cout << "TEST3" << std::endl;
                *stream_ << "#NAVIGATION#@TOKEN_OK\n";
                stream_->flush();
                std::getline(*stream_, line);
                if (line == "#NAVIGATION#@CHECK2") {
                    std::cout << "Check2 command received" << std::endl;
                    commands.clear();
                    while (true) {
                        std::getline(*stream_, line);
                        std::cout << "TEST2: " << line << std::endl;
                        if (line == "#NAVIGATION#@END") {
                            break;
                        }
                        commands.push_back(line);
                    }
                    std:: cout << "TEST1" << std::endl;
                    std::ofstream mapFileStream(mapFilePath.string());
                    if (mapFileStream.is_open()) {
                        std:: cout << "Write commands to map file: " << mapFilePath.string() << std::endl;
                        for (const auto& cmd : commands) {
                            if (cmd.starts_with("#NAVIGATION#")) {
                                mapFileStream << cmd << "\n";
                            }
                        }
                        mapFileStream.close();
                    } else {
                        std::cerr << "Failed to open map file for writing: " << mapFilePath.string() << std::endl;
                    }
                }
                std::cout << "SAVE END" << std::endl;
            }
        }
    } catch (std::exception& e) {
        std::cerr << "MapDataThread error: " << e.what() << std::endl;
    }
}
