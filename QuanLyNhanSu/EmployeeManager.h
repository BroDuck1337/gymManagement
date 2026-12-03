#pragma once
#include <vector>
#include <string>
#include "Staff.h"
#include "Trainer.h"

class EmployeeManager {
private:
    std::vector<Employee*> employees;

    // Hàm hỗ trợ nội bộ
    void printTableHeader() const;
    static std::string toLower(std::string str);

public:
    EmployeeManager();
    ~EmployeeManager();

    void clearAll();

    // Quản lý nhân sự (CRUD)
    bool isIdExists(const std::string& id) const;
    bool addEmployee(Employee* emp);
    Employee* findById(const std::string& id) const;
    bool updateBasicInfo(const std::string& id, const std::string& newName,
                         const std::string& newPhone, double newBaseSalary, bool newStatus);
    bool removeEmployee(const std::string& id);

    // Hiển thị & Tìm kiếm / Lọc
    void showAll() const;
    void showByRole(const std::string& role) const; // "STAFF" hoac "TRAINER"
    void searchByName(const std::string& keyword) const;
    double getTotalPayroll() const;

    // Cổng kết nối mở sẵn cho Người 5 (Lịch tập)
    std::vector<Trainer*> getActiveTrainers() const;

    // Đọc / Ghi file
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};