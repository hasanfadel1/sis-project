#include "db.hpp"

#include <cstdlib>
#include <memory>
#include <stdexcept>

namespace sis::db {

std::string get_env_or(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    return (val && *val) ? std::string(val) : fallback;
}

std::string build_conn_string() {
    const std::string host = get_env_or("DB_HOST", get_env_or("POSTGRES_HOST", "localhost"));
    const std::string port = get_env_or("DB_PORT", get_env_or("POSTGRES_PORT", "5432"));
    const std::string dbname = get_env_or("DB_DB", get_env_or("POSTGRES_DB", "sis_db"));
    const std::string user = get_env_or("DB_USER", get_env_or("POSTGRES_USER", "postgres"));
    const std::string password = get_env_or("DB_PASSWORD", get_env_or("POSTGRES_PASSWORD", "postgres"));

    return "host=" + host +
           " port=" + port +
           " dbname=" + dbname +
           " user=" + user +
           " password=" + password;
}

std::unique_ptr<pqxx::connection> connect() {
    auto conn = std::make_unique<pqxx::connection>(build_conn_string());
    if (!conn || !conn->is_open()) {
        throw std::runtime_error("PostgreSQL baglantisi acilamadi.");
    }
    return conn;
}

}  // namespace sis::db
