#include <iostream>
#include <boost/asio.hpp>
#include <memory>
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

    boost::asio::awaitable<void>
    acceptConnection()
    {
        boost::system::error_code ec;
        auto socket = std::make_shared<tcp::socket>(io);
        co_await acceptor.async_accept(*socket, boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Acceptor failed" << std::endl;
            logger.log("Acceptor failed" + ec.message());
            co_return;
        }
        else
            std::cout << "accepted" << std::endl;

        co_await listener(socket);

        co_return;
    }

    boost::asio::awaitable<std::string>
    readRequest(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;
        std::array<char, 1024> buffer;
        unsigned int bytes{0};
        while (true)
        {
            bytes = co_await socket->async_read_some(boost::asio::buffer(buffer), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
            if (ec == boost::asio::error::eof)
                break;
            else
            {
                logger.log(ec.message());
                throw(std::runtime_error(ec.message()));
            }
        }
        std::cout.write(buffer.data(), bytes);
        co_return std::string{buffer.data()};
    }

    boost::asio::awaitable<bool>
    validRequest(std::string &request, std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;
        auto requestType = HTTP::giveRequestType(request);
        if (!requestType.has_value())
        {
            std::string message{"Malformed request"};
            message = HTTP::formatRequest("text/plain", message);
            co_await boost::asio::async_write(*socket, boost::asio::buffer(message), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
            if (ec && ec != boost::asio::error::eof)
            {
                logger.log(ec.message());
                throw(std::runtime_error(ec.message()));
            }
            co_return false;
        }

        co_return true;
    }

    boost::asio::awaitable<void>
    listener(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;
        std::string request = co_await readRequest(socket);
        bool isValidRequest = co_await validRequest(request, socket);
        if (!isValidRequest)
            std::cout << "invalid request" << std::endl;
        else
            std::cout << "valid request" << std::endl;
    }

public:
    Server(boost::asio::io_context &io) : io(io)
    {
        boost::asio::co_spawn(io, acceptConnection(), boost::asio::detached);
    }
};