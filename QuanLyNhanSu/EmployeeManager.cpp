#include "EmployeeManager.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

EmployeeManager::EmployeeManager() {}

EmployeeManager::~EmployeeManager() {
    clearAll();
}

void EmployeeManager::clearAll() {
    for (Employee* emp : employees) {
        delete emp;
    }
    employees.clear();
}

std::string EmployeeManager::toLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return str;
}

void EmployeeManager::printTableHeader() const {
    std::cout << std::left
              << std::setw(8)  << "Ma NV"
              << std::setw(12) << "Vai tro"
              << std::setw(22) << "Ho ten"
              << std::setw(14) << "SDT"
              << std::setw(16) << "Bo phan/CM"
              << std::setw(12) << "Trang thai"
              << std::right << std::setw(16) << "Tong luong" << "\n";
    std::cout << std::string(100, '-') << "\n";
}

bool EmployeeManager::isIdExists(const std::string& id) const {
    for (const Employee* emp : employees) {
        if (emp->getId() == id) return true;
    }
    return false;
}

bool EmployeeManager::addEmployee(Employee* emp) {
    if (emp == nullptr) return false;
    if (isIdExists(emp->getId())) {
        delete emp;
        return false;
    }
    employees.push_back(emp);
    return true;
}

Employee* EmployeeManager::findById(const std::string& id) const {
    for (Employee* emp : employees) {
        if (emp->getId() == id) return emp;
    }
    return nullptr;
}

bool EmployeeManager::updateBasicInfo(const std::string& id, const std::string& newName,
                                      const std::string& newPhone, double newBaseSalary, bool newStatus) {
    Employee* emp = findById(id);
    if (emp == nullptr) return false;

    emp->setFullName(newName);
    emp->setPhone(newPhone);
    emp->setBaseSalary(newBaseSalary);
    emp->setIsActive(newStatus);
    return true;
}

bool EmployeeManager::removeEmployee(const std::string& id) {
    for (auto it = employees.begin(); it != employees.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            employees.erase(it);
            return true;
        }
    }
    return false;
}

double EmployeeManager::getTotalPayroll() const {
    double total = 0;
    for (const Employee* emp : employees) {
        if (emp->getIsActive()) { // Chi tinh luong cho nhan su dang lam viec
            total += emp->calculateSalary();
        }
    }
    return total;
}

void EmployeeManager::showAll() const {
    if (employees.empty()) {
        std::cout << "[Thong bao] Danh sach nhan su dang trong!\n";
        return;
    }
    printTableHeader();
    for (const Employee* emp : employees) {
        std::cout << *emp << "\n";
    }
    std::cout << std::string(100, '-') << "\n";
    std::cout << "Tong so nhan su: " << employees.size()
              << " | Tong quy luong (Dang lam): "
              << std::fixed << std::setprecision(0) << getTotalPayroll() << " VND\n";
}

void EmployeeManager::showByRole(const std::string& role) const {
    bool found = false;
    for (const Employee* emp : employees) {
        if (emp->getRole() == role) {
            if (!found) printTableHeader();
            std::cout << *emp << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "[Thong bao] Khong co nhan su thuoc nhom " << role << ".\n";
    } else {
        std::cout << std::string(100, '-') << "\n";
    }
}

void EmployeeManager::searchByName(const std::string& keyword) const {
    std::string lowerKey = toLower(keyword);
    bool found = false;
    for (const Employee* emp : employees) {
        if (toLower(emp->getFullName()).find(lowerKey) != std::string::npos) {
            if (!found) printTableHeader();
            std::cout << *emp << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "[Thong bao] Khong tim thay nhan su co ten chua \"" << keyword << "\".\n";
    } else {
        std::cout << std::string(100, '-') << "\n";
    }
}

std::vector<Trainer*> EmployeeManager::getActiveTrainers() const {
    std::vector<Trainer*> activeTrainers;
    for (Employee* emp : employees) {
        Trainer* pt = dynamic_cast<Trainer*>(emp);
        if (pt != nullptr && pt->getIsActive()) {
            activeTrainers.push_back(pt);
        }
    }
    return activeTrainers;
}

bool EmployeeManager::saveToFile(const std::string& filename) const {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }
    for (const Employee* emp : employees) {
        outFile << emp->toFileString() << "\n";
    }
    outFile.close();
    return true;
}

bool EmployeeManager::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }

    clearAll();
    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> data;
        while (std::getline(ss, item, '|')) {
            data.push_back(item);
        }

        try {
            if (data.size() >= 9 && data[0] == "STAFF") {
                addEmployee(new Staff(
                    data[1], data[2], data[3], data[4],
                    std::stod(data[5]), data[7], std::stod(data[8]),
                    data[6] == "1"
                ));
            } else if (data.size() >= 10 && data[0] == "TRAINER") {
                addEmployee(new Trainer(
                    data[1], data[2], data[3], data[4],
                    std::stod(data[5]), data[7], std::stoi(data[8]), std::stod(data[9]),
                    data[6] == "1"
                ));
            }
        } catch (...) {
            // Bo qua dong du lieu bi loi dinh dang thay vi lam crash chuong trinh
            continue;
        }
    }

    inFile.close();
    return true;
}