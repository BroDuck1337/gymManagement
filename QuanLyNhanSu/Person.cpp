#include "Person.h"

Person::Person(const std::string& id, const std::string& fullName,
               const std::string& phone, const std::string& gender)
    : id(id), fullName(fullName), phone(phone), gender(gender) {}

Person::~Person() {}

std::string Person::getId() const { return id; }
std::string Person::getFullName() const { return fullName; }
std::string Person::getPhone() const { return phone; }
std::string Person::getGender() const { return gender; }

void Person::setFullName(const std::string& fullName) { this->fullName = fullName; }
void Person::setPhone(const std::string& phone) { this->phone = phone; }
void Person::setGender(const std::string& gender) { this->gender = gender; }