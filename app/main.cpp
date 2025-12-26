#include <iostream>
#include <memory>
#include "DatabaseConnection.h"
#include "Repository.h"

class HealthCheckRepository : public BaseRepository {
public:
    explicit HealthCheckRepository(std::shared_ptr<DatabaseConnection> dbConnection)
        : BaseRepository(std::move(dbConnection)) {}

    bool checkConnection() {
        auto result = executeQuery("SELECT 1");
        return result->next() && result->getInt(1) == 1;
    }
};

int main() {
    try {
        auto dbConnection = std::make_shared<DatabaseConnection>(
            "tcp://127.0.0.1:3306", "root", "root", "kh_love"
        );

        HealthCheckRepository healthRepo(dbConnection);

        if (healthRepo.checkConnection()) {
            std::cout << "Query result: 1" << std::endl;
            std::cout << "MySQL connection successful!" << std::endl;
        }

    } catch (sql::SQLException &e) {
        std::cerr << "MySQL Error: " << e.what() << std::endl;
        std::cerr << "Error code: " << e.getErrorCode() << std::endl;
        return 1;
    }

    return 0;
}
