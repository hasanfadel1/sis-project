#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include "db.hpp"
#include "student_repo.hpp"

int main() {
    try {
        auto conn = sis::db::connect();
        sis::StudentRepository repo(*conn);

        const std::string test_no = "99990001";
        repo.delete_by_student_no(test_no);

        int created_id = repo.create_student(test_no, "Integration Test", "CSE", 3.25);
        assert(created_id > 0);

        auto all = repo.list_students();
        bool found = false;
        for (const auto& item : all) {
            if (item.student_no == test_no && item.full_name == "Integration Test") {
                found = true;
                break;
            }
        }
        assert(found);

        bool updated = repo.update_gpa(test_no, 3.90);
        assert(updated);

        bool deleted = repo.delete_by_student_no(test_no);
        assert(deleted);

        std::cout << "[INTEGRATION] CRUD lifecycle passed (id=" << created_id << ").\n";
        std::_Exit(0);
    } catch (const std::exception& ex) {
        std::cerr << "[INTEGRATION] Error: " << ex.what() << "\n";
        std::_Exit(1);
    }
}
