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
    std::array<char, 1024> response;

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
    makeRequest(const std::string &requestType, const std::string &request)
    {
        size_t bytessent = co_await boost::asio::async_write(socket, boost::asio::buffer(request), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << "Could not send request" << std::endl;
            std::cout << ec.message() << std::endl;
            co_return false;
        }

        unsigned int bytes{0};
        bytes = co_await boost::asio::async_read(socket, boost::asio::buffer(response), boost::asio::transfer_at_least(1), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
        {
            std::cout << ec.message() << std::endl;
            co_return false;
        }

        co_return true;
    }

    boost::asio::awaitable<std::optional<std::string>>
    createAccount(const std::string &name, const int age, const std::string &password)
    {
        const std::string packet{CSV::format({name, std::to_string(age), password})};
        const std::string requestType{"/create/account"};
        const std::string request{HTTP::formatRequest(requestType, "200", packet)};

        bool requestSuccess = co_await makeRequest(requestType, request);
        if (!requestSuccess)
            co_return std::nullopt;
        else
        {
            const auto status = HTTP::giveStatus(response.data());
            if (!status.has_value())
                co_return std::nullopt;
            else
                co_return *status;
        }
    }

    boost::asio::awaitable<std::optional<std::string>>
    LogIn(const std::string &accountID, const std::string &password)
    {
        const std::string packet{CSV::format({accountID, password})};
        const std::string requestType{"/login"};
        const std::string request{HTTP::formatRequest(requestType, "200", packet)};

        bool requestSuccess = co_await makeRequest(requestType, request);
        if (!requestSuccess)
            co_return std::nullopt;
        else
        {
            const auto status = HTTP::giveStatus(response.data());
            if (!status.has_value())
                co_return std::nullopt;
            else
                co_return *status;
        }
    }

public:
    Client(boost::asio::io_context &io, const std::string &url, const std::string &port) : socket(io), resolver(io), url(url), port(port)
    {
    }
};