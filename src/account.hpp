#include <iostream>
#include "../utility/utils.hpp"
#pragma once
class Account
{
private:
    std::string name;
    int age{18};
    std::string password;
    float balance{0};
    std::string accountID;

public:
    Account() = default;

    void getAccountInformation()
    {
        name = Utils::stringInput("Enter name");
        age = Utils::integralInput("Enter age");
        password = Utils::stringInput("Enter Password");
    }

    const std::string giveName() const noexcept
    {
        return name;
    }
    const int giveAge() const noexcept
    {
        return age;
    }
    const std::string givePassword() const noexcept
    {
        return password;
    }
    const float giveBalance() const noexcept
    {
        return balance;
    }
    const std::string giveAccountID() const noexcept
    {
        return accountID;
    }

    ~Account() = default;
};