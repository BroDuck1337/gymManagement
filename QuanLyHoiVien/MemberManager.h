#ifndef MEMBER_MANAGER_H
#define MEMBER_MANAGER_H

#include "Member.h"
#include <string>
#include <vector>

class MemberManager {
private:
    std::vector<Member> members;
    std::string dataFile;

public:
    explicit MemberManager(const std::string& filePath = "members.txt");

    bool loadFromFile();
    bool saveToFile() const;

    bool addMember(const Member& m);
    bool removeMemberById(const std::string& id);
    Member* findMemberById(const std::string& id);
    void listMembers() const;
    std::vector<Member>& getMembers();
    const std::vector<Member>& getMembers() const;
};

#endif