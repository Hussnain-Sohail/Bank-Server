#include <iostream>
#include <fstream>
#include <chrono>
#include <format>
#include <ctime>

#pragma once
class Logger
{
private:
    std::ofstream stream;

public:
    Logger() = default;
    void createFile(const char *filename)
    {
        stream = std::ofstream{filename, std::ios::app};
        if (!stream.is_open())
            throw(std::runtime_error("Could not create file"));
    }

    void log(const std::string &msg)
    {
        auto now = std::chrono::high_resolution_clock::now();
        std::time_t time = std::chrono::high_resolution_clock::to_time_t(now);
        stream << msg << " " << std::ctime(&time) << std::endl;
    }

    ~Logger() = default;
};