#include <iostream>
#include <boost/asio.hpp>
#include <coroutine>
#include "account.hpp"

#pragma once
using boost::asio::ip::tcp;
class Client
{
private:
    tcp::socket socket;
    tcp::resolver resolver;
    const std::string url{"google.com"};
    const std::string port{"80"};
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
    createAccount()
    {
        bool connectedToServer = co_await connectToServer();
        if (!connectedToServer)
        {
            std::cout << "Could not connect to server" << std::endl;
            co_return;
        }

        boost::system::error_code ec;

        account.getAccountInformation();
        const std::string packet{"name " + account.giveName() + ',' + "age " + std::to_string(account.giveAge()) + "password " + account.givePassword()};

        co_await boost::asio::async_write(socket, boost::asio::buffer(packet), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not send request" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return;
        }

        std::array<char, 1024> readBuffer;
        while (ec != boost::asio::error::eof)
        {
            unsigned int bytes = co_await socket.async_read_some(boost::asio::buffer(readBuffer), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        }

        if (ec)
        {
            std::cout << ec.message() << std::endl;
            co_return;
        }

        co_return;
    }

    Client(boost::asio::io_context &io) : socket(io), resolver(io)
    {
        boost::asio::co_spawn(io, createAccount(), boost::asio::detached);
    }
};