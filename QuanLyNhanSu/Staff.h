#pragma once
#include "Employee.h"

class Staff : public Employee {
private:
    std::string department; // Bo phan: Le tan, Bao ve, Ve sinh, Quan ly...
    double allowance;       // Phu cap

public:
    Staff(const std::string& id, const std::string& fullName,
          const std::string& phone, const std::string& gender,
          double baseSalary, const std::string& department,
          double allowance, bool isActive = true);

    std::string getDepartment() const;
    double getAllowance() const;
    void setDepartment(const std::string& department);
    void setAllowance(double allowance);

    double calculateSalary() const override;
    std::string getRole() const override;
    void display(std::ostream& os) const override;
    std::string toFileString() const override;
};