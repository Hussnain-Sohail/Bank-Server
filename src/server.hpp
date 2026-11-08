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
            logger.log("Acceptor failed");
            co_return;
        }

        co_await acceptConnection();
        co_await listener(socket);

        co_return;
    }

    boost::asio::awaitable<void>
    listener(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;
        std::array<char, 1024> buffer;
        while (true)
        {
            co_await socket->async_read_some(boost::asio::buffer(buffer), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
            if (ec == boost::asio::error::eof)
                break;
            else
            {
                logger.log(ec.message());
                throw(std::runtime_error(ec.message()));
            }
        }

        std::string request{buffer.data()};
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
            co_return;
        }

        if (*requestType == "create account")
        { // to do
        }
        else if (*requestType == "login")
        {
            // to do
        }
        else if (*requestType == "check balance")
        {
            // to do
        }
        else if (*requestType == "withdraw")
        {
            // to do
        }
        else if (*requestType == "deposit")
        {
            // to do
        }
    }

public:
    Server(boost::asio::io_context &io) : io(io)
    {
        logger.createFile("logs.txt");
    }
};