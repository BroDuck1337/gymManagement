#ifndef MEMBER_H
#define MEMBER_H

#include <iostream>
#include <string>

class Member {
private:
    std::string id;
    std::string fullName;
    std::string phone;
    std::string packageName;
    bool active;

public:
    Member();
    Member(const std::string& id, const std::string& fullName,
           const std::string& phone, const std::string& packageName, bool active = true);

    std::string getId() const;
    std::string getFullName() const;
    std::string getPhone() const;
    std::string getPackageName() const;
    bool isActive() const;

    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setPackageName(const std::string& packageName);
    void setActive(bool active);

    void display() const;
    std::string toFileString() const;
    static Member fromFileString(const std::string& line);
};

#endif