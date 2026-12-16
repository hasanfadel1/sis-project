#include "db.hpp"
#include "student_repo.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

void print_students(const std::vector<sis::Student>& students) {
    for (const auto& s : students) {
        std::cout << "  #" << s.id
                  << " | no=" << s.student_no
                  << " | ad=" << s.full_name
                  << " | bolum=" << s.department
                  << " | gpa=" << s.gpa << "\n";
    }
}

}  // namespace

int main() {
    try {
        std::unique_ptr<pqxx::connection> conn = sis::db::connect();
        std::cout << "Baglanti basarili -> DB: " << conn->dbname() << "\n";

        sis::StudentRepository repo(*conn);
        const std::string sample_no = "20260001";

        std::cout << "[CREATE]\n";
        const int id = repo.create_student(sample_no, "Test Ogrenci", "Computer Engineering", 3.45);
        std::cout << "  Kayit id: " << id << "\n";

        std::cout << "[READ]\n";
        print_students(repo.list_students());

        std::cout << "[UPDATE]\n";
        const bool updated = repo.update_gpa(sample_no, 3.80);
        std::cout << "  Guncellendi mi: " << (updated ? "evet" : "hayir") << "\n";
        print_students(repo.list_students());

        std::cout << "[DELETE]\n";
        const bool deleted = repo.delete_by_student_no(sample_no);
        std::cout << "  Silindi mi: " << (deleted ? "evet" : "hayir") << "\n";
        print_students(repo.list_students());

        std::cout.flush();
        std::_Exit(0);
    } catch (const std::exception& ex) {
        std::cerr << "Hata: " << ex.what() << "\n";
        return 1;
    }
}
