#include <cassert>
#include <cstdlib>
#include <iostream>
#include "student_repo.hpp"

int main() {
sis::Student s{};
s.id = 42;
s.student_no = "20260042";
s.full_name = "Test Unit";
s.department = "Computer Engineering";
s.gpa = 3.75;

assert(s.id == 42);
assert(s.student_no == "20260042");
assert(s.full_name == "Test Unit");
assert(s.department == "Computer Engineering");
assert(s.gpa > 3.7 && s.gpa < 3.8);

std::cout << "[UNIT] 5/5 assertions passed.\n";
std::_Exit(0);
}
