#include "student_repo.hpp"

#include <string>
#include <vector>

namespace sis {

StudentRepository::StudentRepository(pqxx::connection& conn) : conn_(conn) {}

int StudentRepository::create_student(const std::string& student_no,
                                      const std::string& full_name,
                                      const std::string& department,
                                      double gpa) {
    int created_id = 0;
    {
        pqxx::work txn(conn_);
        pqxx::params params;
        params.append(student_no);
        params.append(full_name);
        params.append(department);
        params.append(std::to_string(gpa));

        pqxx::result res = txn.exec(
            "INSERT INTO students (student_no, full_name, department, gpa) "
            "VALUES ($1, $2, $3, $4::numeric) "
            "ON CONFLICT (student_no) DO UPDATE SET "
            "  full_name = EXCLUDED.full_name, "
            "  department = EXCLUDED.department, "
            "  gpa = EXCLUDED.gpa "
            "RETURNING id;",
            params);
        pqxx::row row = res[0];
        created_id = row[0].as<int>();
        txn.commit();
    }
    return created_id;
}

std::vector<Student> StudentRepository::list_students() {
    std::vector<Student> students;
    {
        pqxx::nontransaction txn(conn_);
        pqxx::result res = txn.exec(
            "SELECT id, student_no, full_name, department, gpa::float8 "
            "FROM students ORDER BY id;");

        students.reserve(res.size());
        for (const auto& row : res) {
            Student s;
            s.id = row["id"].as<int>();
            s.student_no = row["student_no"].c_str();
            s.full_name = row["full_name"].c_str();
            s.department = row["department"].c_str();
            s.gpa = row["gpa"].as<double>();
            students.push_back(s);
        }
    }
    return students;
}

bool StudentRepository::update_gpa(const std::string& student_no, double new_gpa) {
    pqxx::result::size_type affected = 0;
    {
        pqxx::work txn(conn_);
        pqxx::params params;
        params.append(std::to_string(new_gpa));
        params.append(student_no);

        pqxx::result res = txn.exec(
            "UPDATE students SET gpa = $1::numeric WHERE student_no = $2;",
            params);
        affected = res.affected_rows();
        txn.commit();
    }
    return affected > 0;
}

bool StudentRepository::delete_by_student_no(const std::string& student_no) {
    pqxx::result::size_type affected = 0;
    {
        pqxx::work txn(conn_);
        pqxx::params params;
        params.append(student_no);

        pqxx::result res = txn.exec(
            "DELETE FROM students WHERE student_no = $1;",
            params);
        affected = res.affected_rows();
        txn.commit();
    }
    return affected > 0;
}

}  // namespace sis
