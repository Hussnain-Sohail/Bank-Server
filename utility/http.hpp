#include <iostream>
#include <optional>
#include <sstream>
#include <ostream>
#include "../src/account.hpp"

#pragma once
class HTTP
{
public:
    static std::string formatRequest(const std::string &requestType, const std::string &statusCode, const std::string body)
    {
        std::ostringstream os;
        os << "POST / HTTP/1.1\r\n"
           << "Request: " << requestType
           << "\r\n"
           << "Status: " << statusCode
           << "\r\n"
           << "Host: myserver" << "\r\n"
           << "\r\n"
           << body
           << "\r\n";

        std::string result{os.str()};
        return result;
    }

    static std::optional<std::string>
    giveStatus(const std::string &request)
    {
        if (request.empty())
            return std::nullopt;

        size_t pos = request.find("Status: ");
        if (pos = std::string::npos)
            return std::nullopt;

        size_t end = request.find("\r\n", pos);
        if (end = std::string::npos)
            return std::nullopt;

        return {request.substr(pos, end - pos)};
    }

    static std::optional<std::string>
    giveBody(const std::string &request)
    {
        if (request.empty())
            return std::nullopt;

        std::string body;
        size_t pos = request.find("\r\n\r\n");
        if (pos == std::string::npos)
            return std::nullopt;

        body = request.substr(pos + 4);
        return body;
    }

    static std::optional<std::string> giveRequestType(const std::string &request)
    {
        if (request.empty())
            return std::nullopt;

        const std::string strToFind{"Request: "};
        size_t pos = request.find(strToFind);
        if (pos == std::string::npos)
            return std::nullopt;
        else
            pos += strToFind.length();

        size_t end = request.find("\r\n", pos);
        if (end == std::string::npos)
            return std::nullopt;

        return {request.substr(pos, end - pos)};
    }
};