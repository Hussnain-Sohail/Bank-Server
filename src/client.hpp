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
    boost::system::error_code ec;
    std::string url;
    std::string port;
    Account account;

    boost::asio::awaitable<bool>
    connectToServer()
    {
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

    boost::asio::awaitable<bool>
    makeRequest(const std::string &requestType)
    {

        const std::string packet{CSV::format(account)};
        const std::string request{HTTP::formatRequest(requestType, "200", packet)};

        size_t bytessent = co_await boost::asio::async_write(socket, boost::asio::buffer(request), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not send request" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return false;
        }

        std::array<char, 1024> readBuffer;
        unsigned int bytes{0};
        bytes = co_await boost::asio::async_read(socket, boost::asio::buffer(readBuffer), boost::asio::transfer_at_least(1), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec && ec != boost::asio::error::eof)
            co_return false;
        std::cout.write(readBuffer.data(), bytes);

        co_return true;
    }

    void displayOpt()
    {
        std::cout << "Enter 1 to Create Account" << std::endl;
        std::cout << "Enter 2 to Log In" << std::endl;
        std::cout << "Enter 3 to exit" << std::endl;
    }

    boost::asio::awaitable<void>
    clientInterface()
    {
        bool connected = co_await connectToServer();
        if (!connected)
        {
            std::cout << "could not connect to server" << std::endl;
            co_return;
        }

        std::cout << "Welcome Please Select" << std::endl;
        while (true)
        {
            displayOpt();

            int input = Utils::integralInput("Enter");
            if (input == 3)
                break;
            else if (input == 1)
            {
                account.getAccountInformation();
                bool requestSuccess = co_await makeRequest("/create/account");
                if (!requestSuccess)
                    std::cout << "Request unsuccessful could not create account" << std::endl;
                else
                    std::cout << "Account created" << std::endl;
            }
            else if (input == 2)
            {
                account.getAccountInformation();
                bool requestSuccess = co_await makeRequest("/account/login");
                if (!requestSuccess)
                    std::cout << "Request unsuccessful could not Log In" << std::endl;
                else
                    std::cout << "Logged In" << std::endl;
            }
        }
    }

public:
    Client(boost::asio::io_context &io, const std::string &url, const std::string &port) : socket(io), resolver(io), url(url), port(port)
    {
        boost::asio::co_spawn(io, clientInterface(), boost::asio::detached);
    }
};