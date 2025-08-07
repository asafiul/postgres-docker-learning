#pragma once
#include <string>

class Environment {
public:
    enum class Type { DEVELOPMENT, STAGING, PRODUCTION };

    static Type getCurrentEnvironment() {
        const char* env = std::getenv("APP_ENV");
        if (env) {
            std::string env_str(env);
            if (env_str == "production")
                return Type::PRODUCTION;
            if (env_str == "staging")
                return Type::STAGING;
        }
        return Type::DEVELOPMENT;
    }

    static bool isProduction() { return getCurrentEnvironment() == Type::PRODUCTION; }
};
