#include "MemberManager.h"
#include <iostream>
#include <string>

int main() {
    MemberManager manager("members.txt");
    int choice;

    do {
        std::cout << "\n=== QUAN LY HOI VIEN ===\n";
        std::cout << "1. Xem danh sach hoi vien\n";
        std::cout << "2. Them hoi vien\n";
        std::cout << "3. Tim hoi vien theo ma\n";
        std::cout << "4. Xoa hoi vien theo ma\n";
        std::cout << "0. Thoat\n";
        std::cout << "Chon: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            manager.listMembers();
        } else if (choice == 2) {
            std::string id, name, phone, pkg;
            std::cout << "Nhap ma HV: ";
            std::getline(std::cin, id);
            std::cout << "Nhap ho ten: ";
            std::getline(std::cin, name);
            std::cout << "Nhap SDT: ";
            std::getline(std::cin, phone);
            std::cout << "Nhap ten goi tap: ";
            std::getline(std::cin, pkg);

            if (manager.addMember(Member(id, name, phone, pkg, true))) {
                std::cout << "Them thanh cong.\n";
            } else {
                std::cout << "Them that bai (co the trung ma HV).\n";
            }
        } else if (choice == 3) {
            std::string id;
            std::cout << "Nhap ma HV can tim: ";
            std::getline(std::cin, id);
            Member* found = manager.findMemberById(id);
            if (found) {
                found->display();
            } else {
                std::cout << "Khong tim thay hoi vien.\n";
            }
        } else if (choice == 4) {
            std::string id;
            std::cout << "Nhap ma HV can xoa: ";
            std::getline(std::cin, id);
            if (manager.removeMemberById(id)) {
                std::cout << "Da xoa hoi vien.\n";
            } else {
                std::cout << "Khong tim thay ma HV de xoa.\n";
            }
        }
    } while (choice != 0);

    return 0;
}