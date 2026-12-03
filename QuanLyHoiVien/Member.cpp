#include "Member.h"
#include <sstream>

Member::Member() : id(""), fullName(""), phone(""), packageName(""), active(true) {}

Member::Member(const std::string& id, const std::string& fullName,
               const std::string& phone, const std::string& packageName, bool active)
    : id(id), fullName(fullName), phone(phone), packageName(packageName), active(active) {}

std::string Member::getId() const { return id; }
std::string Member::getFullName() const { return fullName; }
std::string Member::getPhone() const { return phone; }
std::string Member::getPackageName() const { return packageName; }
bool Member::isActive() const { return active; }

void Member::setFullName(const std::string& fullName) { this->fullName = fullName; }
void Member::setPhone(const std::string& phone) { this->phone = phone; }
void Member::setPackageName(const std::string& packageName) { this->packageName = packageName; }
void Member::setActive(bool active) { this->active = active; }

void Member::display() const {
    std::cout << "[" << id << "] " << fullName
              << " | SDT: " << phone
              << " | Goi: " << packageName
              << " | Trang thai: " << (active ? "Dang hoat dong" : "Tam khoa") << "\n";
}

std::string Member::toFileString() const {
    return id + "|" + fullName + "|" + phone + "|" + packageName + "|" + (active ? "1" : "0");
}

Member Member::fromFileString(const std::string& line) {
    std::stringstream ss(line);
    std::string id, name, phone, pkg, statusStr;
    std::getline(ss, id, '|');
    std::getline(ss, name, '|');
    std::getline(ss, phone, '|');
    std::getline(ss, pkg, '|');
    std::getline(ss, statusStr, '|');
    bool active = (statusStr == "1");
    return Member(id, name, phone, pkg, active);
}