#pragma once
#include <string>

class Person {
protected:
    std::string id;
    std::string fullName;
    std::string phone;
    std::string gender;

public:
    Person(const std::string& id, const std::string& fullName,
           const std::string& phone, const std::string& gender);
    virtual ~Person();

    // Getters
    std::string getId() const;
    std::string getFullName() const;
    std::string getPhone() const;
    std::string getGender() const;

    // Setters
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setGender(const std::string& gender);
};