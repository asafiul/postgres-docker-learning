#include "../include/database.h"
#include <cstdlib>
#include <fmt/format.h>
#include <iostream>

DatabaseConfig::ConnectionParams DatabaseConfig::fromEnvironment() {
    ConnectionParams params;

    const char* host = std::getenv("DB_HOST");
    const char* port = std::getenv("DB_PORT");
    const char* dbname = std::getenv("DB_NAME");
    const char* user = std::getenv("DB_USER");
    const char* password = std::getenv("DB_PASSWORD");

    params.host = host ? host : "localhost";
    params.port = port ? port : "5432";
    params.dbname = dbname ? dbname : "postgres";
    params.user = user ? user : "postgres";
    params.password = password ? password : "";

    return params;
}

bool DatabaseConfig::validateConfig(const ConnectionParams& params) {
    if (params.password.empty()) {
        std::cerr << "DB_PASSWORD environment variable is required" << std::endl;
        return false;
    }
    return true;
}

DatabaseConnection::DatabaseConnection()
    : conn_(nullptr, &PQfinish) { }

std::string DatabaseConnection::buildConnectionString(
    const DatabaseConfig::ConnectionParams& params) {
    return fmt::format("host={} port={} dbname={} user={} password={}", params.host, params.port,
        params.dbname, params.user, params.password);
}

bool DatabaseConnection::connect(const DatabaseConfig::ConnectionParams& params) {
    if (!DatabaseConfig::validateConfig(params)) {
        return false;
    }

    std::string conn_string = buildConnectionString(params);
    PGconn* raw_conn = PQconnectdb(conn_string.c_str());

    if (PQstatus(raw_conn) != CONNECTION_OK) {
        std::cerr << "PostgreSQL connection failed: " << PQerrorMessage(raw_conn) << std::endl;
        PQfinish(raw_conn);
        return false;
    }

    conn_.reset(raw_conn);
    std::cout << "Connected to PostgreSQL successfully" << std::endl;
    return true;
}

void DatabaseConnection::disconnect() { conn_.reset(nullptr); }

bool DatabaseConnection::isConnected() const {
    return conn_ && PQstatus(conn_.get()) == CONNECTION_OK;
}

bool DatabaseConnection::executeQuery(const std::string& query) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }

    PGresult* res = PQexec(conn_.get(), query.c_str());

    if (PQresultStatus(res) != PGRES_TUPLES_OK && PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Query failed: " << PQerrorMessage(conn_.get()) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool DatabaseConnection::printTable(const std::string& table_name) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }

    if (!tableExists(table_name)) {
        std::cerr << "Table '" << table_name << "' does not exist" << std::endl;
        return false;
    }

    std::string query = "SELECT * FROM " + table_name;
    return printQueryResult(query);
}

bool DatabaseConnection::printQueryResult(const std::string& query) {
    if (!isConnected()) {
        std::cerr << "Not connected to database" << std::endl;
        return false;
    }

    PGresult* res = PQexec(conn_.get(), query.c_str());

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Query failed: " << PQerrorMessage(conn_.get()) << std::endl;
        PQclear(res);
        return false;
    }

    int rows = PQntuples(res);
    int cols = PQnfields(res);

    if (rows == 0) {
        std::cout << "Table is empty" << std::endl;
        PQclear(res);
        return true;
    }

    std::cout << "Query result (" << rows << " rows):" << std::endl;
    for (int i = 0; i < cols; i++) {
        std::cout << PQfname(res, i) << "\t";
    }
    std::cout << std::endl;

    for (int i = 0; i < cols; i++) {
        std::cout << "--------\t";
    }
    std::cout << std::endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (PQgetisnull(res, i, j)) {
                std::cout << "NULL\t";
            } else {
                std::cout << PQgetvalue(res, i, j) << "\t";
            }
        }
        std::cout << std::endl;
    }

    PQclear(res);
    return true;
}

std::vector<std::string> DatabaseConnection::getTableNames() {
    std::vector<std::string> tables;

    if (!isConnected()) {
        return tables;
    }

    const char* query = "SELECT table_name FROM information_schema.tables "
                        "WHERE table_schema = 'public' ORDER BY table_name";

    PGresult* res = PQexec(conn_.get(), query);

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int rows = PQntuples(res);
        for (int i = 0; i < rows; i++) {
            tables.push_back(PQgetvalue(res, i, 0));
        }
    }

    PQclear(res);
    return tables;
}

bool DatabaseConnection::tableExists(const std::string& table_name) {
    if (!isConnected()) {
        return false;
    }

    std::string query = "SELECT EXISTS ("
                        "SELECT 1 FROM information_schema.tables "
                        "WHERE table_schema = 'public' "
                        "AND table_name = '"
        + table_name + "')";

    PGresult* res = PQexec(conn_.get(), query.c_str());

    bool exists = false;
    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) > 0) {
        exists = (strcmp(PQgetvalue(res, 0, 0), "t") == 0);
    }

    PQclear(res);
    return exists;
}