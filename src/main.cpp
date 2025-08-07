#include "../include/database.h"
#include <iostream>

int main() {
    std::cout << "Starting..." << std::endl;

    auto config = DatabaseConfig::fromEnvironment();

    DatabaseConnection db;
    if (!db.connect(config)) {
        return 1;
    }

    // db.executeQuery("INSERT INTO users (name, email) VALUES ('', 'aboba_cool@mail.com');");

    // db.executeQuery("DELETE FROM users WHERE email LIKE '%.com%';");

    db.printTable("users");

    while (true) { }

    return 0;
}