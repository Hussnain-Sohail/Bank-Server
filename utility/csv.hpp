#include <iostream>
#include <sstream>
#include <optional>
#include <tuple>
#include "../src/account.hpp"

#pragma once
class CSV
{
public:
    static std::string format(const Account &account)
    {
        std::ostringstream os;
        os << account.giveName() << ","
           << account.giveAge() << ","
           << account.givePassword() << ","
           << account.giveAccountID() << "\end";

        std::string csvString{os.str()};
        return csvString;
    }

    static std::optional<std::tuple<std::string, int, std::string, std::string>>
    parseCVS(const std::string &str)
    {
        if (str.empty())
            return std::nullopt;

        std::string name, age_, password, accountid;

        std::istringstream is{str};
        std::getline(is, name, ',');
        std::getline(is, age_, ',');
        std::getline(is, password, ',');
        std::getline(is, accountid);
    }
};