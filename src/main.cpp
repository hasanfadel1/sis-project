#include <cstdlib>
#include <iostream>
#include <string>
#include <pqxx/pqxx>

namespace {

std::string get_env_or(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    return (val && *val) ? std::string(val) : fallback;
}

std::string build_conn_string() {
    const std::string host = get_env_or("DB_HOST", get_env_or("POSTGRES_HOST", "localhost"));
    const std::string port = get_env_or("DB_PORT", get_env_or("POSTGRES_PORT", "5432"));
    const std::string dbname = get_env_or("POSTGRES_DB", "sis_db");
    const std::string user = get_env_or("POSTGRES_USER", "postgres");
    const std::string password = get_env_or("POSTGRES_PASSWORD", "postgres");

    return "host=" + host +
           " port=" + port +
           " dbname=" + dbname +
           " user=" + user +
           " password=" + password;
}

}  // namespace

int main() {
    try {
        const std::string conn_str = build_conn_string();
        pqxx::connection conn(conn_str);

        if (!conn.is_open()) {
            std::cerr << "PostgreSQL baglantisi acilamadi.\n";
            return 1;
        }
        std::cout << "Baglanti basarili -> DB: " << conn.dbname() << "\n";

        // 1. CREATE
        {
            pqxx::work txn(conn);
            txn.exec(
                "INSERT INTO students (student_no, full_name, department, gpa) "
                "VALUES ($1, $2, $3, $4) "
                "ON CONFLICT (student_no) DO UPDATE SET "
                "full_name = EXCLUDED.full_name, "
                "department = EXCLUDED.department, "
                "gpa = EXCLUDED.gpa;",
                pqxx::params{"2026001", "Hasan Yilmaz", "Computer Engineering", 3.40}
            );
            txn.commit();
            std::cout << "[CREATE] Ogrenci eklendi (2026001).\n";
        }

        // 2. READ
        {
            pqxx::nontransaction ntxn(conn);
            pqxx::result rows = ntxn.exec(
                "SELECT id, student_no, full_name, department, gpa "
                "FROM students ORDER BY id;"
            );
            std::cout << "[READ] Toplam kayit: " << rows.size() << "\n";
            for (const auto& row : rows) {
                std::cout << "  #" << row["id"].as<int>()
                          << " | No: " << row["student_no"].c_str()
                          << " | Ad: " << row["full_name"].c_str()
                          << " | Bolum: " << row["department"].c_str()
                          << " | GPA: " << row["gpa"].c_str() << "\n";
            }
        }

        // 3. UPDATE
        {
            pqxx::work txn(conn);
            pqxx::result res = txn.exec(
                "UPDATE students SET gpa = $1 WHERE student_no = $2;",
                pqxx::params{3.80, "2026001"}
            );
            txn.commit();
            std::cout << "[UPDATE] Etkilenen satir: " << res.affected_rows() << "\n";
        }

        // 4. DELETE
        {
            pqxx::work txn(conn);
            pqxx::result res = txn.exec(
                "DELETE FROM students WHERE student_no = $1;",
                pqxx::params{"2026001"}
            );
            txn.commit();
            std::cout << "[DELETE] Silinen satir: " << res.affected_rows() << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
