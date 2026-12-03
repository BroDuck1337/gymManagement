#include <iostream>
#include <string>
#include <limits>
#include "EmployeeManager.h"

// Chống trôi lệnh khi dùng chung cin >> và getline
void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Nhập số an toàn (>= 0)
double inputNumber(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0) {
            clearInputBuffer();
            return value;
        }
        std::cout << "[Loi] Vui long nhap mot so hop le (>= 0)!\n";
        std::cin.clear();
        clearInputBuffer();
    }
}

void printEmployeeMenu() {
    std::cout << "\n============= QUAN LY NHAN VIEN & HLV (PT) =============\n";
    std::cout << "1. Xem toan bo danh sach & Tong quy luong\n";
    std::cout << "2. Xem rieng Nhan vien van hanh (Staff)\n";
    std::cout << "3. Xem rieng Huan luyen vien (Trainer / PT)\n";
    std::cout << "4. Them moi Nhan vien (Staff)\n";
    std::cout << "5. Them moi Huan luyen vien (Trainer / PT)\n";
    std::cout << "6. Tim kiem nhan su theo ten\n";
    std::cout << "7. Cap nhat thong tin co ban (theo Ma NV)\n";
    std::cout << "8. Xoa nhan su (theo Ma NV)\n";
    std::cout << "9. Luu du lieu ra file\n";
    std::cout << "0. Luu va Thoat\n";
    std::cout << "========================================================\n";
}

// Tách thành hàm riêng để Người 7 dễ tích hợp vào Menu tổng của hệ thống
void runEmployeeMenu(EmployeeManager& manager, const std::string& filename) {
    int choice;
    do {
        printEmployeeMenu();
        std::cout << "Chon chuc nang (0-9): ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            clearInputBuffer();
            std::cout << "[Loi] Vui long nhap so tu 0 den 9!\n";
            choice = -1;
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                manager.showAll();
                break;
            case 2:
                manager.showByRole("STAFF");
                break;
            case 3:
                manager.showByRole("TRAINER");
                break;
            case 4: {
                std::string id, name, phone, gender, dept;
                std::cout << "Nhap Ma NV (vd: NV03): "; std::getline(std::cin, id);
                if (manager.isIdExists(id)) {
                    std::cout << "[Loi] Ma NV nay da ton tai!\n";
                    break;
                }
                std::cout << "Ho ten: "; std::getline(std::cin, name);
                std::cout << "So dien thoai: "; std::getline(std::cin, phone);
                std::cout << "Gioi tinh (Nam/Nu): "; std::getline(std::cin, gender);
                double baseSalary = inputNumber("Luong co ban: ");
                std::cout << "Bo phan (Le tan/Bao ve/...): "; std::getline(std::cin, dept);
                double allowance = inputNumber("Phu cap: ");

                manager.addEmployee(new Staff(id, name, phone, gender, baseSalary, dept, allowance, true));
                std::cout << "[Thanh cong] Da them nhan vien moi!\n";
                break;
            }
            case 5: {
                std::string id, name, phone, gender, spec;
                std::cout << "Nhap Ma HLV (vd: PT03): "; std::getline(std::cin, id);
                if (manager.isIdExists(id)) {
                    std::cout << "[Loi] Ma HLV nay da ton tai!\n";
                    break;
                }
                std::cout << "Ho ten: "; std::getline(std::cin, name);
                std::cout << "So dien thoai: "; std::getline(std::cin, phone);
                std::cout << "Gioi tinh (Nam/Nu): "; std::getline(std::cin, gender);
                double baseSalary = inputNumber("Luong co ban: ");
                std::cout << "Chuyen mon (Gym/Yoga/Boxing...): "; std::getline(std::cin, spec);
                int sessions = (int)inputNumber("So buoi da day trong thang: ");
                double commission = inputNumber("Hoa hong moi buoi: ");

                manager.addEmployee(new Trainer(id, name, phone, gender, baseSalary, spec, sessions, commission, true));
                std::cout << "[Thanh cong] Da them huan luyen vien moi!\n";
                break;
            }
            case 6: {
                std::string keyword;
                std::cout << "Nhap ten can tim: ";
                std::getline(std::cin, keyword);
                manager.searchByName(keyword);
                break;
            }
            case 7: {
                std::string id, newName, newPhone;
                std::cout << "Nhap Ma NV can cap nhat: ";
                std::getline(std::cin, id);
                if (!manager.isIdExists(id)) {
                    std::cout << "[Loi] Khong tim thay Ma NV nay!\n";
                    break;
                }
                std::cout << "Ho ten moi: "; std::getline(std::cin, newName);
                std::cout << "SDT moi: "; std::getline(std::cin, newPhone);
                double newSalary = inputNumber("Luong co ban moi: ");
                int statusInput = (int)inputNumber("Trang thai (1 = Dang lam, 0 = Da nghi): ");

                manager.updateBasicInfo(id, newName, newPhone, newSalary, statusInput == 1);
                std::cout << "[Thanh cong] Da cap nhat thong tin!\n";
                break;
            }
            case 8: {
                std::string id;
                std::cout << "Nhap Ma NV can xoa: ";
                std::getline(std::cin, id);
                if (manager.removeEmployee(id)) {
                    std::cout << "[Thanh cong] Da xoa nhan su " << id << "!\n";
                } else {
                    std::cout << "[Loi] Khong tim thay Ma NV nay!\n";
                }
                break;
            }
            case 9:
                if (manager.saveToFile(filename)) {
                    std::cout << "[Thanh cong] Da luu du lieu ra " << filename << "!\n";
                } else {
                    std::cout << "[Loi] Khong the ghi file!\n";
                }
                break;
            case 0:
                manager.saveToFile(filename);
                std::cout << "[Thong bao] Da luu du lieu. Thoat module Nhan su!\n";
                break;
            default:
                std::cout << "[Loi] Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}

int main() {
    EmployeeManager manager;
    const std::string DATA_FILE = "employees.txt";

    if (manager.loadFromFile(DATA_FILE)) {
        std::cout << "[He thong] Da tai du lieu tu " << DATA_FILE << "!\n";
    }

    runEmployeeMenu(manager, DATA_FILE);
    return 0;
}