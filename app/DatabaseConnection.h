#pragma once

#include <memory>
#include <string>
#include <mysql_driver.h>
#include <mysql_connection.h>

class DatabaseConnection {
public:
    DatabaseConnection(const std::string& host, const std::string& user, const std::string& password,
                       const std::string& database = "")
        : host_(host), user_(user), password_(password), database_(database) {
        driver_ = sql::mysql::get_mysql_driver_instance();
    }

    std::unique_ptr<sql::Connection> getConnection() {
        auto conn = std::unique_ptr<sql::Connection>(
            driver_->connect(host_, user_, password_)
        );
        if (!database_.empty()) {
            conn->setSchema(database_);
        }
        return conn;
    }

private:
    sql::mysql::MySQL_Driver* driver_;
    std::string host_;
    std::string user_;
    std::string password_;
    std::string database_;
};
