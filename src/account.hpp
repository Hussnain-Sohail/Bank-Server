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

    Account(const Account &) = delete;
    Account(Account &&) = default;

    Account &operator=(const Account &) = delete;
    Account &operator=(Account &&) = default;

    void specialFuncForSQLITE3(const unsigned char *name, int age, const unsigned char *password, int balance, const unsigned char *id)
    {
        this->name = reinterpret_cast<const char *>(name);
        this->age = age;
        this->password = reinterpret_cast<const char *>(password);
        this->balance = balance;
        this->accountID = reinterpret_cast<const char *>(id);
    }

    void getAccountInformation()
    {
        name = Utils::stringInput("Enter name");
        age = Utils::integralInput("Enter age");
        password = Utils::stringInput("Enter Password");
    }

    void setName(const std::string &name)
    {
        if (name.empty())
            throw(std::runtime_error("Name cannot be empty"));
        else
            this->name = name;
    }

    void setAge(int age)
    {
        if (age <= 0 || age > INT_MAX)
            throw(std::runtime_error("Invalid age"));
        else
            this->age = age;
    }

    void setPassword(const std::string &password_)
    {
        if (password_.empty())
            throw(std::runtime_error("Password cannot be empty"));
        else
            password = password_;
    }

    void setAccountID(const std::string &id)
    {
        if (id.empty())
            throw(std::runtime_error("ID cannot be empty"));
        else
            this->accountID = id;
    }

    const std::string &giveName() const noexcept
    {
        return name;
    }
    const int giveAge() const noexcept
    {
        return age;
    }
    const std::string &givePassword() const noexcept
    {
        return password;
    }
    const float giveBalance() const noexcept
    {
        return balance;
    }
    const std::string &giveAccountID() const noexcept
    {
        return accountID;
    }

    ~Account() = default;
};