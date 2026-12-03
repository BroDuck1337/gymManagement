#pragma once
#include "Person.h"
#include <iostream>

class Employee : public Person {
protected:
    double baseSalary;
    bool isActive; // true: Dang lam viec, false: Da nghi viec

public:
    Employee(const std::string& id, const std::string& fullName,
             const std::string& phone, const std::string& gender,
             double baseSalary, bool isActive = true);
    virtual ~Employee();

    // Getters & Setters
    double getBaseSalary() const;
    bool getIsActive() const;
    void setBaseSalary(double salary);
    void setIsActive(bool status);

    // Phương thức thuần ảo (Đa hình)
    virtual double calculateSalary() const = 0;
    virtual std::string getRole() const = 0;
    virtual void display(std::ostream& os) const = 0;
    virtual std::string toFileString() const = 0;

    // Quá tải toán tử
    bool operator==(const Employee& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Employee& emp);
};