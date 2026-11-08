#include <iostream>
#include <boost/asio.hpp>
#include <coroutine>
#include "account.hpp"
#include "../utility/http.hpp"
#include "../utility/csv.hpp"

#pragma once
using boost::asio::ip::tcp;
class Client
{
private:
    tcp::socket socket;
    tcp::resolver resolver;
    std::string url;
    std::string port;
    Account account;

    boost::asio::awaitable<bool>
    connectToServer()
    {
        boost::system::error_code ec;
        auto address = co_await resolver.async_resolve(url, port, boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not resolve" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return false;
        }
        co_await boost::asio::async_connect(socket, address, boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not connect to server" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return false;
        }

        co_return true;
    }

public:
    boost::asio::awaitable<void>
    makeRequestt(const std::string &requestType)
    {
        bool connectedToServer = co_await connectToServer();
        if (!connectedToServer)
        {
            std::cout << "Could not connect to server" << std::endl;
            co_return;
        }

        boost::system::error_code ec;
        account.getAccountInformation();
        const std::string packet{CSV::format(account)};
        const std::string request{HTTP::formatRequest(requestType, packet)};
        co_await boost::asio::async_write(socket, boost::asio::buffer(request), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not send request" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return;
        }
        else
            std::cout << "request sent" << std::endl;

        std::array<char, 1024> readBuffer;
        unsigned int bytes{0};
        while (true)
        {
            if (ec && ec == boost::asio::error::eof)
            {
                std::cout << "broke" << std::endl;
                break;
            }
            else
                throw(std::runtime_error(ec.message()));
            bytes = co_await socket.async_read_some(boost::asio::buffer(readBuffer), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        }
        std::cout << readBuffer.size() << std::endl;
        std::cout.write(readBuffer.data(), bytes);

        co_return;
    }

    Client(boost::asio::io_context &io, const std::string &url, const std::string &port) : socket(io), resolver(io), url(url), port(port)
    {
    }
};