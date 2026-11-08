#include <iostream>
#include <optional>
#include <sstream>
#include <ostream>
#include "../src/account.hpp"

#pragma once
class HTTP
{
public:
    static std::string formatRequest(const std::string &requestType, const std::string &body)
    {
        std::ostringstream os;
        os << "POST / HTTP/1.1\r\n"
           << "Request: " << requestType
           << "Host: myserver" << "\r\n"
           << "\r\n"
           << body
           << "\r\n";

        return {os.str()};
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
        return request.substr(pos + strToFind.length());
    }
};