#include "Employee.h"

Employee::Employee(const std::string& id, const std::string& fullName,
                   const std::string& phone, const std::string& gender,
                   double baseSalary, bool isActive)
    : Person(id, fullName, phone, gender),
      baseSalary(baseSalary >= 0 ? baseSalary : 0),
      isActive(isActive) {}

Employee::~Employee() {}

double Employee::getBaseSalary() const { return baseSalary; }
bool Employee::getIsActive() const { return isActive; }

void Employee::setBaseSalary(double salary) {
    if (salary >= 0) {
        this->baseSalary = salary;
    }
}

void Employee::setIsActive(bool status) {
    this->isActive = status;
}

bool Employee::operator==(const Employee& other) const {
    return this->id == other.id;
}

std::ostream& operator<<(std::ostream& os, const Employee& emp) {
    emp.display(os);
    return os;
}