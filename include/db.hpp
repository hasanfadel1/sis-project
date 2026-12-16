#pragma once

#include <memory>
#include <pqxx/pqxx>
#include <string>

namespace sis::db {

std::string get_env_or(const char* name, const std::string& fallback);
std::string build_conn_string();
std::unique_ptr<pqxx::connection> connect();

}  // namespace sis::db
