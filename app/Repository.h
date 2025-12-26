#pragma once

#include <memory>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include "DatabaseConnection.h"

template<typename T>
class Repository {
public:
    virtual ~Repository() = default;
    virtual T findById(int id) = 0;
    virtual std::vector<T> findAll() = 0;
    virtual void save(const T& entity) = 0;
    virtual void deleteById(int id) = 0;
};

class BaseRepository {
public:
    explicit BaseRepository(std::shared_ptr<DatabaseConnection> dbConnection)
        : dbConnection_(std::move(dbConnection)) {}

    virtual ~BaseRepository() = default;

protected:
    [[nodiscard]] std::unique_ptr<sql::ResultSet> executeQuery(const std::string& query) const {
        auto conn = dbConnection_->getConnection();
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        return std::unique_ptr<sql::ResultSet>(stmt->executeQuery(query));
    }

    [[nodiscard]] int executeUpdate(const std::string& query) const {
        auto conn = dbConnection_->getConnection();
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        return stmt->executeUpdate(query);
    }

    std::shared_ptr<DatabaseConnection> dbConnection_;
};
