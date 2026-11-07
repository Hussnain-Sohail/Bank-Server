#include <iostream>
#include <optional>
#include <sstream>
#include <ostream>

#pragma once
class HTTP
{
public:
    static std::string formatRequest(const std::string &host, const std::string &body)
    {
        std::ostringstream os;
        os << "POST / HTTP/1.1\r\n"
           << "Host: " << host << "\r\n"
           << "\r\n"
           << body << "\r\n";

        return {os.str()};
    }

    static std::optional<std::string>
    parseRequest(const std::string &request)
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
};