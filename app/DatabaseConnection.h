#pragma once

#include <memory>
#include <string>
#include <utility>
#include <mysql_driver.h>
#include <mysql_connection.h>

class DatabaseConnection {
public:
    DatabaseConnection(std::string  host, std::string  user, std::string  password,
                       std::string  database = "")
        : host_(std::move(host)), user_(std::move(user)), password_(std::move(password)), database_(std::move(database)) {
        driver_ = sql::mysql::get_mysql_driver_instance();
    }

    [[nodiscard]] std::unique_ptr<sql::Connection> getConnection() const {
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
