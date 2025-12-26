#include <iostream>
#include <memory>
#include "ConfigLoader.h"
#include "DatabaseConnection.h"
#include "Repository.h"

class HealthCheckRepository : public BaseRepository {
public:
    explicit HealthCheckRepository(std::shared_ptr<DatabaseConnection> dbConnection)
        : BaseRepository(std::move(dbConnection)) {}

    [[nodiscard]] bool checkConnection() const {
        const auto result = executeQuery("SELECT 1");
        return result->next() && result->getInt(1) == 1;
    }
};

int main() {
    try {
        auto
        [host, user, password, database] = ConfigLoader<DatabaseConfig>::load("../config.toml");

        const auto dbConnection = std::make_shared<DatabaseConnection>(
            host, user, password, database);

        if (const HealthCheckRepository healthRepo(dbConnection); healthRepo.checkConnection()) {
            std::cout << "Query result: 1" << std::endl;
            std::cout << "MySQL connection successful!" << std::endl;
        }

    } catch (const toml::parse_error& e) {
        std::cerr << "Config Error: " << e.what() << std::endl;
        return 1;
    } catch (sql::SQLException &e) {
        std::cerr << "MySQL Error: " << e.what() << std::endl;
        std::cerr << "Error code: " << e.getErrorCode() << std::endl;
        return 1;
    }

    return 0;
}
