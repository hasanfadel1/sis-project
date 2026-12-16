#pragma once

#include <pqxx/pqxx>
#include <string>
#include <vector>

namespace sis {

struct Student {
    int id = 0;
    std::string student_no;
    std::string full_name;
    std::string department;
    double gpa = 0.0;
};

class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn);

    int create_student(const std::string& student_no,
                       const std::string& full_name,
                       const std::string& department,
                       double gpa);

    std::vector<Student> list_students();

    bool update_gpa(const std::string& student_no, double new_gpa);

    bool delete_by_student_no(const std::string& student_no);

private:
    pqxx::connection& conn_;
};

}  // namespace sis
