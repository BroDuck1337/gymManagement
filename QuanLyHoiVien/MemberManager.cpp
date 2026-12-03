#include "MemberManager.h"
#include <algorithm>
#include <fstream>
#include <iostream>

MemberManager::MemberManager(const std::string& filePath) : dataFile(filePath) {
    loadFromFile();
}

bool MemberManager::loadFromFile() {
    members.clear();
    std::ifstream fin(dataFile);
    if (!fin.is_open()) {
        return false;
    }
    std::string line;
    while (std::getline(fin, line)) {
        if (!line.empty()) {
            members.push_back(Member::fromFileString(line));
        }
    }
    fin.close();
    return true;
}

bool MemberManager::saveToFile() const {
    std::ofstream fout(dataFile);
    if (!fout.is_open()) {
        return false;
    }
    for (const auto& m : members) {
        fout << m.toFileString() << "\n";
    }
    fout.close();
    return true;
}

bool MemberManager::addMember(const Member& m) {
    if (findMemberById(m.getId()) != nullptr) {
        return false;
    }
    members.push_back(m);
    return saveToFile();
}

bool MemberManager::removeMemberById(const std::string& id) {
    auto it = std::remove_if(members.begin(), members.end(),
                             [&id](const Member& m) { return m.getId() == id; });
    if (it == members.end()) {
        return false;
    }
    members.erase(it, members.end());
    return saveToFile();
}

Member* MemberManager::findMemberById(const std::string& id) {
    for (auto& m : members) {
        if (m.getId() == id) {
            return &m;
        }
    }
    return nullptr;
}

void MemberManager::listMembers() const {
    if (members.empty()) {
        std::cout << "Danh sach hoi vien trong.\n";
        return;
    }
    for (const auto& m : members) {
        m.display();
    }
}

std::vector<Member>& MemberManager::getMembers() {
    return members;
}

const std::vector<Member>& MemberManager::getMembers() const {
    return members;
}