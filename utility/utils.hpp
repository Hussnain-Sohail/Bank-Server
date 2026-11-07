#include <iostream>
#include <argon2.h>
#include <openssl/rand.h>
#include <array>
#include <optional>
#include <cstring>

#pragma once
class Utils
{
private:
    static std::optional<std::array<unsigned char, 16>> generateSalt()
    {
        std::array<unsigned char, 16> salt;
        if (RAND_bytes(salt.data(), salt.size()) != 1)
            return std::nullopt;
        else
            return salt;
    }

public:
    Utils() = default;

    static std::string stringInput(const char *message)
    {
        std::string str;
        std::cout << message << std::endl;
        while (true)
        {
            std::getline(std::cin, str);
            if (!str.empty())
                break;
            else
                std::cout << "Input is required" << std::endl;
        }

        return str;
    }

    static float integralInput(const char *message)
    {
        float num;
        std::cout << message << std::endl;
        while (true)
        {
            std::cin >> num;
            if (std::cin.fail())
            {
                std::cin.clear();
                // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Please enter valid input (eg a number)" << std::endl;
            }
            else
                break;
        }
        // ignore the newline char for next string input
        std::cin.ignore(1, '\n');
        return num;
    }

    static std::optional<std::string> hash(const std::string &str)
    {
        auto salt = generateSalt();
        std::array<char, 256> hashedPassword;
        if (!salt.has_value())
        {
            std::cout << "Hash failed" << std::endl;
            return std::nullopt;
        }
        int hashed = argon2id_hash_encoded(4, 65536, 1, str.data(), str.length(), salt->data(), salt->size(), 32, hashedPassword.data(), hashedPassword.size());
        if (hashed != ARGON2_OK)
            return std::nullopt;
        return {hashedPassword.data()};
    }

    static bool checkPassword(const std::string &password, const std::string &hashedPassword)
    {
        if (password.empty() || hashedPassword.empty())
            return false;

        int result = argon2id_verify(hashedPassword.c_str(), password.c_str(), password.length());
        if (result == ARGON2_OK)
            return true;
        return false;
    }

    static std::optional<std::string> generateAccountID()
    {
        unsigned char buffer[12];
        if (RAND_bytes(buffer, sizeof(buffer)) != 1)
        {
            std::cout << "Failed to generate account id" << std::endl;
            return std::nullopt;
        }

        char *readbaleStr = OPENSSL_buf2hexstr(buffer, sizeof(buffer));
        return {readbaleStr};
    }

    ~Utils() = default;
};