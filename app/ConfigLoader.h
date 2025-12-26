#pragma once

#include <string>
#include <toml++/toml.hpp>

template<typename T>
class ConfigLoader {
public:
    static T load(const std::string& filePath) {
        auto config = toml::parse_file(filePath);
        return T::fromToml(config);
    }
};

struct DatabaseConfig {
    std::string host;
    std::string user;
    std::string password;
    std::string database;

    static DatabaseConfig fromToml(const toml::table& config) {
        return DatabaseConfig{
            .host = config["database"]["host"].value_or<std::string>("tcp://127.0.0.1:3306"),
            .user = config["database"]["user"].value_or<std::string>("root"),
            .password = config["database"]["password"].value_or<std::string>(""),
            .database = config["database"]["database"].value_or<std::string>("")
        };
    }
};
