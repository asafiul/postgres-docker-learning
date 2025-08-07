#pragma once

#include <libpq-fe.h>
#include <memory>
#include <string>
#include <vector>

class DatabaseConfig {
public:
    struct ConnectionParams {
        std::string host;
        std::string port;
        std::string dbname;
        std::string user;
        std::string password;
    };

    static ConnectionParams fromEnvironment();
    static bool validateConfig(const ConnectionParams& params);
};

class DatabaseConnection {
private:
    std::unique_ptr<PGconn, decltype(&PQfinish)> conn_;

public:
    DatabaseConnection();

    bool connect(const DatabaseConfig::ConnectionParams& params);
    void disconnect();
    bool isConnected() const;

    bool executeQuery(const std::string& query);
    bool printTable(const std::string& table_name);
    bool printQueryResult(const std::string& query);
    std::vector<std::string> getTableNames();
    bool tableExists(const std::string& table_name);

private:
    std::string buildConnectionString(const DatabaseConfig::ConnectionParams& params);
};