#include <iostream>
#include <boost/asio.hpp>
#include <memory>
#include <vector>
#include "database.hpp"
#include "../utility/logger.hpp"
#include "../utility/http.hpp"

#pragma once
using boost::asio::ip::tcp;
class Server
{
private:
    boost::asio::io_context &io;
    tcp::acceptor acceptor{io, tcp::endpoint(tcp::v4(), 3500)};
    Logger logger;
    DataBase db{"db"};

    std::vector<std::string> validRequestTypes{"/create/account", "/account/login"};

    boost::asio::awaitable<void>
    acceptConnection()
    {
        boost::system::error_code ec;
        auto socket = std::make_shared<tcp::socket>(io);
        co_await acceptor.async_accept(*socket, boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec && ec != boost::asio::error::eof)
        {
            std::cout << "Acceptor failed" << std::endl;
            logger.log("Acceptor failed" + ec.message());
            co_return;
        }
        else if (ec && ec == boost::asio::error::eof)
            std::cout << "socket disconnected" << std::endl;
        else
            std::cout << "accepted" << std::endl;

        co_await listener(socket);

        co_return;
    }

    boost::asio::awaitable<void>
    writeResponse(const std::string &requestType, const std::string &statusCode, const std::string &body, std::shared_ptr<tcp::socket> socket)
    {
        const std::string message = HTTP::formatRequest(requestType, statusCode, body);
        boost::system::error_code ec;
        co_await boost::asio::async_write(*socket, boost::asio::buffer(message), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec && ec != boost::asio::error::eof)
            std::cout << ec.message() << std::endl;
    }

    boost::asio::awaitable<std::string>
    readRequest(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;
        std::array<char, 1024> buffer;
        unsigned int bytes{0};
        bytes = co_await boost::asio::async_read(*socket, boost::asio::buffer(buffer), boost::asio::transfer_at_least(1), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        co_return std::string{buffer.data()};
    }

    bool validRequest(std::string &request)
    {
        auto requestType = HTTP::giveRequestType(request);
        if (!requestType.has_value())
            return false;
        std::cout << *requestType << std::endl;
        for (const std::string &x : validRequestTypes)
        {
            if (x == *requestType)
                return true;
        }

        return false;
    }

    boost::asio::awaitable<void>
    listener(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;

        std::string request = co_await readRequest(socket);
        bool isValidRequest = validRequest(request);

        if (!isValidRequest)
            co_await writeResponse("", "401", "Invalid request type requested", socket);
        else
        {
            const auto requestType = HTTP::giveRequestType(request);
            co_await writeResponse("", "200", "Valid request", socket);
        }
    }

public:
    Server(boost::asio::io_context &io) : io(io)
    {
        boost::asio::co_spawn(io, acceptConnection(), boost::asio::detached);
    }
};