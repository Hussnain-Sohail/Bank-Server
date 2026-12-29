#include <iostream>
#include <sqlite3.h>
#include <optional>
#include "account.hpp"

class DataBase
{
private:
    sqlite3 *db{nullptr};

public:
    DataBase(const char *name)
    {
        int result = sqlite3_open(name, &db);
        if (result != SQLITE_OK)
            std::cout << "Could not create DB" << std::endl;
    }

    bool createTable(const char *tableSchema)
    {
        if (tableSchema == nullptr)
            return false;

        sqlite3_stmt *zSql{nullptr};
        int result = sqlite3_prepare_v2(db, tableSchema, -1, &zSql, nullptr);
        if (result != SQLITE_OK)
        {
            std::cout << sqlite3_errmsg(db) << std::endl;
            sqlite3_finalize(zSql);
            return false;
        }

        result = sqlite3_step(zSql);
        if (result != SQLITE_DONE)
        {
            std::cout << sqlite3_errmsg(db) << std::endl;
            sqlite3_finalize(zSql);
            return false;
        }

        sqlite3_finalize(zSql);
        return true;
    }

    bool addAccount(const Account &account)
    {
        sqlite3_stmt *zSql{nullptr};
        const char *statement = "INSERT INTO accounts VALUES(?,?,?,?,?);";
        int result = sqlite3_prepare(db, statement, -1, &zSql, nullptr);
        if (result != SQLITE_OK)
            return false;

        sqlite3_bind_text(zSql, 1, account.giveName().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(zSql, 2, account.giveAge());
        sqlite3_bind_text(zSql, 3, account.givePassword().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(zSql, 4, account.giveBalance());
        sqlite3_bind_text(zSql, 5, account.giveAccountID().c_str(), -1, SQLITE_TRANSIENT);

        result = sqlite3_step(zSql);
        if (result != SQLITE_DONE)
            return false;

        sqlite3_finalize(zSql);

        return true;
    }

    std::optional<Account> findAccount(const std::string &id)
    {
        if (id.empty())
            return std::nullopt;

        sqlite3_stmt *zSql{nullptr};
        const char *statement = "SELECT * FROM accounts WHERE accountID = ?";

        int result = sqlite3_prepare(db, statement, -1, &zSql, nullptr);
        if (result != SQLITE_OK)
            return std::nullopt;

        sqlite3_bind_text(zSql, 1, id.c_str(), -1, SQLITE_TRANSIENT);

        result = sqlite3_step(zSql);
        if (result != SQLITE_ROW)
            return std::nullopt;

        const unsigned char *name = sqlite3_column_text(zSql, 0);
        int age = sqlite3_column_int(zSql, 1);
        const unsigned char *password = sqlite3_column_text(zSql, 2);
        int balance = sqlite3_column_int(zSql, 3);
        const unsigned char *_id = sqlite3_column_text(zSql, 4);

        Account account;
        account.specialFuncForSQLITE3(name, age, password, balance, _id);
        return account;
    }

    ~DataBase()
    {
        sqlite3_close(db);
    }
};