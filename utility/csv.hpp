#include <iostream>
#include <sstream>
#include <optional>
#include <tuple>
#include "../src/account.hpp"
#include <vector>
#pragma once
class CSV
{
public:
    // the reason format now takes a vector is so that it can work with both login and signup
    // sign up takes a name age and password now we can pass al fields as vector
    // login takes account id and password we can resue the dame function

    static std::string format(const std::vector<std::string> &vec)
    {
        std::ostringstream os;
        for (const std::string &x : vec)
            os << x << ',';
        os << '\n';

        std::string csvString{os.str()};
        return csvString;
    }

    static std::optional<Account>
    parseCVS(const std::string &str)
    {
        if (str.empty())
            return std::nullopt;

        std::string name, age_, password, accountid;

        std::istringstream is{str};
        std::getline(is, name, ',');
        std::getline(is, age_, ',');
        std::getline(is, password, ',');

        if (name.empty() || age_.empty() || password.empty())
            return std::nullopt;

        Account account;
        account.setName(name);
        account.setAge(std::stoi(age_));
        account.setPassword(password);

        return account;
    }
};