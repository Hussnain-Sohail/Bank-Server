#include <iostream>
#include <boost/asio.hpp>
#include <memory>
#include <vector>
#include "database.hpp"
#include "../utility/logger.hpp"
#include "../utility/http.hpp"
#include "../utility/csv.hpp"

#pragma once
using boost::asio::ip::tcp;
class Server
{
private:
    boost::asio::io_context &io;
    tcp::acceptor acceptor{io, tcp::endpoint(tcp::v4(), 3500)};
    Logger logger;
    DataBase db{"db"};
    const char *table = R"(
                         CREATE TABLE IF NOT EXISTS accounts (
                         name TEXT NOT NULL,
                         age INTEGER NOT NULL,
                         password TEXT NOT NULL,
                         balance INTEGER NOT NULL,
                         accountID TEXT NOT NULL PRIMARY KEY
                        );
    )";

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

        co_await listener(socket);

        co_return;
    }

    boost::asio::awaitable<void>
    writeResponse(const std::string &requestType, const std::string &statusCode, const std::string &body, std::shared_ptr<tcp::socket> socket)
    {
        const std::string message = HTTP::formatRequest(requestType, statusCode, body);
        boost::system::error_code ec;
        unsigned int bytes = co_await boost::asio::async_write(*socket, boost::asio::buffer(message), boost::asio::redirect_error(boost::asio::use_awaitable, ec));
        if (ec)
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

        auto body = HTTP::giveBody(request);
        if (!body.has_value())
            return false;

        for (const std::string &x : validRequestTypes)
        {
            if (x == *requestType)
                return true;
        }

        return false;
    }

    boost::asio::awaitable<void>
    createAccount(const std::string &request, std::shared_ptr<tcp::socket> socket)
    {
        // at this moment request is valid no need to check listener confirms it

        const auto body = HTTP::giveBody(request);
        auto account = CSV::parseCVS(*body);

        // there is a chance the body is there since thats confirmed in listener so why this check ?
        // we have not confirmed if the body itself is correct or not thats why

        if (!account.has_value())
        {
            co_await writeResponse("", "401", "Invalid request", socket);
            co_return;
        }

        // at this moment we are sure both the name age and password exist in the account

        if (account->giveAge() < 18)
        {
            co_await writeResponse("", "403", "Invalid Age. You must be atleast 18 to open an Account", socket);
            co_return;
        }

        const auto hashedPassword = Utils::hash(account->givePassword());
        if (!hashedPassword.has_value())
        {
            co_await writeResponse("", "500", "Server error", socket);
            co_return;
        }

        const auto accountID = Utils::generateAccountID();
        if (!accountID.has_value())
        {
            co_await writeResponse("", "500", "Server error", socket);
            co_return;
        }

        account->setPassword(*hashedPassword);
        account->setAccountID(*accountID);

        bool accountCreated = db.addAccount(*account);
        if (!accountCreated)
            co_await writeResponse("", "500", "Server error", socket);
        else
        {
            co_await writeResponse("", "200", "Account Created Successfully.\nThis is Youre Account Id.\nDo not share with anyone\n" + account->giveAccountID(), socket);
        }
        co_return;
    }

    boost::asio::awaitable<void>
    LogIn(const std::string &request, std::shared_ptr<tcp::socket> socket)
    {
        // at this moment request is valid no need to check listener confirms it

        const auto body = HTTP::giveBody(request);
        auto account = CSV::parseCVS(*body);

        // there is a chance the body is there since thats confirmed in listener so why this check ?
        // we have not confirmed if the body itself is correct or not thats why

        if (!account.has_value())
        {
            co_await writeResponse("", "401", "Invalid request", socket);
            co_return;
        }
    }

    boost::asio::awaitable<void> listener(std::shared_ptr<tcp::socket> socket)
    {
        boost::system::error_code ec;

        std::string request = co_await readRequest(socket);
        bool isValidRequest = validRequest(request);

        if (!isValidRequest)
            co_await writeResponse("", "401", "Invalid request type requested", socket);
        else
        {
            const auto requestType = HTTP::giveRequestType(request);
            if (*requestType == "/create/account")
                co_await createAccount(request, socket);
        }
    }

public:
    Server(boost::asio::io_context &io) : io(io)
    {
        bool tableCreated = db.createTable(table);
        if (!tableCreated)
            std::cout << "table not created" << std::endl;
        else
            boost::asio::co_spawn(io, acceptConnection(), boost::asio::detached);
    }
};