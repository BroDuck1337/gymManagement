#include "Staff.h"
#include <iomanip>

Staff::Staff(const std::string& id, const std::string& fullName,
             const std::string& phone, const std::string& gender,
             double baseSalary, const std::string& department,
             double allowance, bool isActive)
    : Employee(id, fullName, phone, gender, baseSalary, isActive),
      department(department),
      allowance(allowance >= 0 ? allowance : 0) {}

std::string Staff::getDepartment() const { return department; }
double Staff::getAllowance() const { return allowance; }

void Staff::setDepartment(const std::string& department) { this->department = department; }
void Staff::setAllowance(double allowance) {
    if (allowance >= 0) this->allowance = allowance;
}

double Staff::calculateSalary() const {
    return baseSalary + allowance;
}

std::string Staff::getRole() const {
    return "STAFF";
}

void Staff::display(std::ostream& os) const {
    os << std::left
       << std::setw(8)  << id
       << std::setw(12) << "Nhan vien"
       << std::setw(22) << fullName
       << std::setw(14) << phone
       << std::setw(16) << department
       << std::setw(12) << (isActive ? "Dang lam" : "Da nghi")
       << std::right << std::setw(12) << std::fixed << std::setprecision(0)
       << calculateSalary() << " VND";
}

std::string Staff::toFileString() const {
    return "STAFF|" + id + "|" + fullName + "|" + phone + "|" + gender + "|"
           + std::to_string((long long)baseSalary) + "|" + (isActive ? "1" : "0") + "|"
           + department + "|" + std::to_string((long long)allowance);
}