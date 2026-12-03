#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "GymManagement_HoaDon/QuanLyHoaDonThanhToanDoanhThu.h"
#include "QuanLyHoiVien/MemberManager.h"
#include "QuanLyNhanSu/EmployeeManager.h"
#include "QuanLyNhanSu/Staff.h"
#include "QuanLyNhanSu/Trainer.h"
#include "QuanLyThietBi/EquipmentManager.h"
#include "goiTapvaDangky/DangKyGoi.h"
#include "goiTapvaDangky/GoiTap.h"
#include "goiTapvaDangky/TienIch.h"

namespace {

const std::string kMemberFile = "QuanLyHoiVien\\members.txt";
const std::string kEmployeeFile = "QuanLyNhanSu\\employees.txt";
const std::string kEquipmentFile = "QuanLyThietBi\\equipments.txt";
const std::string kInvoiceFile = "GymManagement_HoaDon\\hoadon.txt";

struct PackageState {
    std::vector<GoiTap> packages;
    std::vector<DangKyGoi> registrations;
    int nextRegistrationNumber = 1;
};

struct FinanceState {
    QuanLyHoaDonThanhToanDoanhThu manager;
    int nextInvoiceNumber;

    FinanceState()
        : manager(kInvoiceFile),
          nextInvoiceNumber(manager.goiYSoHoaDonTiepTheo()) {}
};

void configureConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::string readLine(const std::string& prompt, bool allowEmpty = false) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            std::cout << "\nKet thuc chuong trinh.\n";
            std::exit(0);
        }

        value = TienIch::trim(value);
        if (allowEmpty || !value.empty()) {
            return value;
        }

        std::cout << "Khong duoc de trong. Vui long nhap lai.\n";
    }
}

bool parseInt(const std::string& text, int& value) {
    try {
        size_t pos = 0;
        value = std::stoi(text, &pos);
        return pos == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

bool parseDouble(const std::string& text, double& value) {
    try {
        size_t pos = 0;
        value = std::stod(text, &pos);
        return pos == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        int value = 0;
        if (parseInt(readLine(prompt), value) && value >= minValue && value <= maxValue) {
            return value;
        }
        std::cout << "Vui long nhap so trong khoang [" << minValue << ", " << maxValue << "].\n";
    }
}

int readNonNegativeInt(const std::string& prompt) {
    while (true) {
        int value = 0;
        if (parseInt(readLine(prompt), value) && value >= 0) {
            return value;
        }
        std::cout << "Vui long nhap so nguyen >= 0.\n";
    }
}

double readNonNegativeDouble(const std::string& prompt) {
    while (true) {
        double value = 0.0;
        if (parseDouble(readLine(prompt), value) && value >= 0.0) {
            return value;
        }
        std::cout << "Vui long nhap so >= 0.\n";
    }
}

double readPositiveDouble(const std::string& prompt) {
    while (true) {
        double value = 0.0;
        if (parseDouble(readLine(prompt), value) && value > 0.0) {
            return value;
        }
        std::cout << "Vui long nhap so > 0.\n";
    }
}

void printBanner(const std::string& title) {
    std::cout << "\n+--------------------------------------------------+\n";
    std::cout << "| " << std::left << std::setw(48) << title << "|\n";
    std::cout << "+--------------------------------------------------+\n";
}

std::string todayIsoDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d",
                  local->tm_year + 1900,
                  local->tm_mon + 1,
                  local->tm_mday);
    return buffer;
}

void updateMemberPackage(MemberManager& memberManager,
                         const std::string& memberId,
                         const std::string& packageName,
                         bool active) {
    Member* member = memberManager.findMemberById(memberId);
    if (member == nullptr) {
        return;
    }

    member->setPackageName(packageName);
    member->setActive(active);
    memberManager.saveToFile();
}

void runMemberMenu(MemberManager& memberManager) {
    while (true) {
        printBanner("QUAN LY HOI VIEN");
        std::cout << "1. Xem danh sach hoi vien\n";
        std::cout << "2. Them hoi vien\n";
        std::cout << "3. Tim hoi vien theo ma\n";
        std::cout << "4. Cap nhat hoi vien\n";
        std::cout << "5. Xoa hoi vien\n";
        std::cout << "0. Quay lai\n";

        int choice = readInt("Chon chuc nang: ", 0, 5);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            memberManager.listMembers();
            continue;
        }

        if (choice == 2) {
            std::string id = readLine("Ma hoi vien: ");
            std::string name = readLine("Ho ten: ");
            std::string phone = readLine("So dien thoai: ");
            std::string packageName = readLine("Ten goi tap: ", true);
            if (packageName.empty()) {
                packageName = "Chua dang ky";
            }

            if (memberManager.addMember(Member(id, name, phone, packageName, true))) {
                std::cout << "Them hoi vien thanh cong.\n";
            } else {
                std::cout << "Khong the them hoi vien. Ma hoi vien co the da ton tai.\n";
            }
            continue;
        }

        std::string id = readLine("Nhap ma hoi vien: ");
        Member* member = memberManager.findMemberById(id);
        if (member == nullptr) {
            std::cout << "Khong tim thay hoi vien co ma " << id << ".\n";
            continue;
        }

        if (choice == 3) {
            member->display();
            continue;
        }

        if (choice == 4) {
            std::string name = readLine("Ho ten moi (Enter de giu nguyen): ", true);
            std::string phone = readLine("SDT moi (Enter de giu nguyen): ", true);
            std::string activeText = readLine("Trang thai moi 1=hoat dong, 0=tam khoa (Enter de giu): ", true);

            if (!name.empty()) {
                member->setFullName(name);
            }
            if (!phone.empty()) {
                member->setPhone(phone);
            }
            if (!activeText.empty()) {
                if (activeText != "0" && activeText != "1") {
                    std::cout << "Trang thai khong hop le. Chi nhap 0 hoac 1.\n";
                    continue;
                }
                member->setActive(activeText == "1");
            }

            if (memberManager.saveToFile()) {
                std::cout << "Cap nhat hoi vien thanh cong.\n";
            } else {
                std::cout << "Cap nhat trong bo nho thanh cong nhung khong luu duoc file.\n";
            }
            continue;
        }

        if (memberManager.removeMemberById(id)) {
            std::cout << "Da xoa hoi vien.\n";
        } else {
            std::cout << "Khong the xoa hoi vien.\n";
        }
    }
}

void runEmployeeMenu(EmployeeManager& employeeManager) {
    while (true) {
        printBanner("QUAN LY NHAN SU");
        std::cout << "1. Xem toan bo nhan su\n";
        std::cout << "2. Xem danh sach staff\n";
        std::cout << "3. Xem danh sach trainer\n";
        std::cout << "4. Them staff\n";
        std::cout << "5. Them trainer\n";
        std::cout << "6. Tim kiem theo ten\n";
        std::cout << "7. Cap nhat thong tin co ban\n";
        std::cout << "8. Xoa nhan su\n";
        std::cout << "9. Luu file nhan su\n";
        std::cout << "0. Quay lai\n";

        int choice = readInt("Chon chuc nang: ", 0, 9);
        if (choice == 0) {
            employeeManager.saveToFile(kEmployeeFile);
            return;
        }

        switch (choice) {
            case 1:
                employeeManager.showAll();
                break;
            case 2:
                employeeManager.showByRole("STAFF");
                break;
            case 3:
                employeeManager.showByRole("TRAINER");
                break;
            case 4: {
                std::string id = readLine("Ma staff: ");
                if (employeeManager.isIdExists(id)) {
                    std::cout << "Ma nhan su da ton tai.\n";
                    break;
                }

                std::string name = readLine("Ho ten: ");
                std::string phone = readLine("So dien thoai: ");
                std::string gender = readLine("Gioi tinh: ");
                double salary = readNonNegativeDouble("Luong co ban: ");
                std::string department = readLine("Bo phan: ");
                double allowance = readNonNegativeDouble("Phu cap: ");

                employeeManager.addEmployee(
                    new Staff(id, name, phone, gender, salary, department, allowance, true));
                employeeManager.saveToFile(kEmployeeFile);
                std::cout << "Da them staff moi.\n";
                break;
            }
            case 5: {
                std::string id = readLine("Ma trainer: ");
                if (employeeManager.isIdExists(id)) {
                    std::cout << "Ma nhan su da ton tai.\n";
                    break;
                }

                std::string name = readLine("Ho ten: ");
                std::string phone = readLine("So dien thoai: ");
                std::string gender = readLine("Gioi tinh: ");
                double salary = readNonNegativeDouble("Luong co ban: ");
                std::string specialty = readLine("Chuyen mon: ");
                int sessions = readNonNegativeInt("So buoi da day trong thang: ");
                double commission = readNonNegativeDouble("Hoa hong moi buoi: ");

                employeeManager.addEmployee(new Trainer(
                    id, name, phone, gender, salary, specialty, sessions, commission, true));
                employeeManager.saveToFile(kEmployeeFile);
                std::cout << "Da them trainer moi.\n";
                break;
            }
            case 6: {
                std::string keyword = readLine("Nhap ten can tim: ");
                employeeManager.searchByName(keyword);
                break;
            }
            case 7: {
                std::string id = readLine("Ma nhan su can cap nhat: ");
                if (!employeeManager.isIdExists(id)) {
                    std::cout << "Khong tim thay ma nhan su.\n";
                    break;
                }

                std::string name = readLine("Ho ten moi: ");
                std::string phone = readLine("SDT moi: ");
                double salary = readNonNegativeDouble("Luong co ban moi: ");
                int active = readInt("Trang thai 1=dang lam, 0=da nghi: ", 0, 1);

                employeeManager.updateBasicInfo(id, name, phone, salary, active == 1);
                employeeManager.saveToFile(kEmployeeFile);
                std::cout << "Cap nhat nhan su thanh cong.\n";
                break;
            }
            case 8: {
                std::string id = readLine("Ma nhan su can xoa: ");
                if (employeeManager.removeEmployee(id)) {
                    employeeManager.saveToFile(kEmployeeFile);
                    std::cout << "Da xoa nhan su.\n";
                } else {
                    std::cout << "Khong tim thay ma nhan su.\n";
                }
                break;
            }
            case 9:
                if (employeeManager.saveToFile(kEmployeeFile)) {
                    std::cout << "Da luu du lieu nhan su.\n";
                } else {
                    std::cout << "Khong the luu file nhan su.\n";
                }
                break;
            default:
                break;
        }
    }
}

int findPackageIndex(const PackageState& packageState, const std::string& code) {
    std::string normalized = TienIch::inHoa(TienIch::trim(code));
    for (size_t i = 0; i < packageState.packages.size(); ++i) {
        if (packageState.packages[i].getMaGoi() == normalized) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int findRegistrationIndex(const PackageState& packageState, const std::string& code) {
    std::string normalized = TienIch::inHoa(TienIch::trim(code));
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        if (TienIch::inHoa(packageState.registrations[i].getMaDangKy()) == normalized) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int findActiveRegistrationIndexByMember(const PackageState& packageState, const std::string& memberId) {
    std::string normalized = TienIch::inHoa(TienIch::trim(memberId));
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        if (TienIch::inHoa(packageState.registrations[i].getMaHoiVien()) == normalized &&
            packageState.registrations[i].conHan()) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int countActiveRegistrationsByPackage(const PackageState& packageState, const std::string& packageCode) {
    std::string normalized = TienIch::inHoa(TienIch::trim(packageCode));
    int count = 0;
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        if (packageState.registrations[i].getGoiTap().getMaGoi() == normalized &&
            packageState.registrations[i].conHan()) {
            ++count;
        }
    }
    return count;
}

double calculatePackageRevenue(const PackageState& packageState) {
    double total = 0.0;
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        if (packageState.registrations[i].getTrangThai() != DangKyGoi::TrangThai::DA_HUY) {
            total += packageState.registrations[i].getTongDaThanhToan();
        }
    }
    return total;
}

void showPackages(const PackageState& packageState) {
    if (packageState.packages.empty()) {
        std::cout << "Chua co goi tap nao.\n";
        return;
    }

    std::cout << TienIch::canTrai("Ma", 6) << " | "
              << TienIch::canTrai("Loai", 11) << " | "
              << TienIch::canTrai("Ten goi", 20) << " | "
              << TienIch::canPhai("Thoi han", 9) << " | "
              << TienIch::canPhai("Gia", 14) << "\n";
    std::cout << std::string(72, '-') << "\n";
    for (size_t i = 0; i < packageState.packages.size(); ++i) {
        packageState.packages[i].hienThiThongTin();
    }
}

void showRegistrations(const PackageState& packageState) {
    if (packageState.registrations.empty()) {
        std::cout << "Chua co dang ky nao.\n";
        return;
    }

    std::cout << TienIch::canTrai("Ma DK", 6) << " | "
              << TienIch::canTrai("Hoi vien", 25) << " | "
              << TienIch::canTrai("Goi", 18) << " | "
              << TienIch::canTrai("Thoi gian", 24) << " | "
              << TienIch::canTrai("Trang thai", 8) << " | "
              << TienIch::canPhai("Da tra", 14) << "\n";
    std::cout << std::string(110, '-') << "\n";
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        std::cout << packageState.registrations[i].toString() << "\n";
    }
}

void seedDefaultPackages(PackageState& packageState) {
    if (!packageState.packages.empty()) {
        return;
    }

    packageState.packages.push_back(
        GoiTap::goiThang("GT01", "Goi 1 thang", 300000, 1, "Tap khong gioi han 1 thang"));
    packageState.packages.push_back(
        GoiTap::goiThang("GT03", "Goi 3 thang", 300000, 3, "Giam 5 phan tram"));
    packageState.packages.push_back(
        GoiTap::goiBuoi("GB10", "Goi 10 buoi", 50000, 10, 60, "Su dung trong 60 ngay"));
    packageState.packages.push_back(
        GoiTap::goiVIP("VIP06", "Goi VIP 6 thang", 400000, 6, 200000, "Kem PT rieng"));
}

void addPackage(PackageState& packageState) {
    std::cout << "1. Goi theo thang\n";
    std::cout << "2. Goi theo buoi\n";
    std::cout << "3. Goi VIP\n";

    int type = readInt("Chon loai goi: ", 1, 3);
    std::string code = readLine("Ma goi: ");
    if (findPackageIndex(packageState, code) >= 0) {
        std::cout << "Ma goi da ton tai.\n";
        return;
    }

    std::string name = readLine("Ten goi: ");
    std::string description = readLine("Mo ta (co the bo trong): ", true);

    try {
        if (type == 1) {
            double price = readPositiveDouble("Gia 1 thang: ");
            int months = readInt("So thang: ", 1, 120);
            packageState.packages.push_back(GoiTap::goiThang(code, name, price, months, description));
        } else if (type == 2) {
            double price = readPositiveDouble("Gia 1 buoi: ");
            int sessions = readInt("So buoi: ", 1, 500);
            int expiryDays = readInt("Han su dung (ngay): ", 1, 3650);
            packageState.packages.push_back(
                GoiTap::goiBuoi(code, name, price, sessions, expiryDays, description));
        } else {
            double price = readPositiveDouble("Gia 1 thang: ");
            int months = readInt("So thang: ", 1, 120);
            double ptFee = readNonNegativeDouble("Phi PT moi thang: ");
            packageState.packages.push_back(GoiTap::goiVIP(code, name, price, months, ptFee, description));
        }

        std::cout << "Da them goi tap.\n";
    } catch (const std::exception& ex) {
        std::cout << "Khong the tao goi tap: " << ex.what() << "\n";
    }
}

void editPackage(PackageState& packageState) {
    int index = findPackageIndex(packageState, readLine("Ma goi can sua: "));
    if (index < 0) {
        std::cout << "Khong tim thay goi tap.\n";
        return;
    }

    GoiTap& package = packageState.packages[index];
    std::string name = readLine("Ten moi (Enter de giu): ", true);
    std::string priceText = readLine("Gia moi (Enter de giu): ", true);
    std::string description = readLine("Mo ta moi (Enter de giu): ", true);

    try {
        if (!name.empty()) {
            package.setTenGoi(name);
        }

        if (!priceText.empty()) {
            double price = 0.0;
            if (!parseDouble(priceText, price) || price <= 0.0) {
                std::cout << "Gia moi khong hop le.\n";
                return;
            }
            package.setGiaGoc(price);
        }

        if (!description.empty()) {
            package.setMoTa(description);
        }

        std::cout << "Da cap nhat goi tap.\n";
    } catch (const std::exception& ex) {
        std::cout << "Cap nhat that bai: " << ex.what() << "\n";
    }
}

void deletePackage(PackageState& packageState) {
    std::string code = readLine("Ma goi can xoa: ");
    int index = findPackageIndex(packageState, code);
    if (index < 0) {
        std::cout << "Khong tim thay goi tap.\n";
        return;
    }

    if (countActiveRegistrationsByPackage(packageState, code) > 0) {
        std::cout << "Khong the xoa goi vi van con hoi vien dang su dung.\n";
        return;
    }

    packageState.packages.erase(packageState.packages.begin() + index);
    std::cout << "Da xoa goi tap.\n";
}

void searchPackageByName(const PackageState& packageState) {
    std::string keyword = TienIch::inThuong(readLine("Nhap tu khoa ten goi: "));
    bool found = false;
    for (size_t i = 0; i < packageState.packages.size(); ++i) {
        if (TienIch::inThuong(packageState.packages[i].getTenGoi()).find(keyword) != std::string::npos) {
            if (!found) {
                std::cout << TienIch::canTrai("Ma", 6) << " | "
                          << TienIch::canTrai("Loai", 11) << " | "
                          << TienIch::canTrai("Ten goi", 20) << " | "
                          << TienIch::canPhai("Thoi han", 9) << " | "
                          << TienIch::canPhai("Gia", 14) << "\n";
                std::cout << std::string(72, '-') << "\n";
            }
            packageState.packages[i].hienThiThongTin();
            found = true;
        }
    }

    if (!found) {
        std::cout << "Khong tim thay goi phu hop.\n";
    }
}

void registerPackage(MemberManager& memberManager, PackageState& packageState) {
    if (packageState.packages.empty()) {
        std::cout << "Chua co goi tap nao de dang ky.\n";
        return;
    }

    memberManager.listMembers();
    std::string memberId = readLine("Ma hoi vien dang ky: ");
    Member* member = memberManager.findMemberById(memberId);
    if (member == nullptr) {
        std::cout << "Khong tim thay hoi vien.\n";
        return;
    }

    if (findActiveRegistrationIndexByMember(packageState, memberId) >= 0) {
        std::cout << "Hoi vien dang co goi con han. Hay gia han hoac huy goi cu truoc.\n";
        return;
    }

    showPackages(packageState);
    int packageIndex = findPackageIndex(packageState, readLine("Ma goi muon dang ky: "));
    if (packageIndex < 0) {
        std::cout << "Khong tim thay goi tap.\n";
        return;
    }

    char code[16];
    std::snprintf(code, sizeof(code), "DK%03d", packageState.nextRegistrationNumber++);
    packageState.registrations.push_back(DangKyGoi(
        code,
        member->getId(),
        member->getFullName(),
        packageState.packages[packageIndex],
        TienIch::homNay()));

    updateMemberPackage(memberManager, member->getId(), packageState.packages[packageIndex].getTenGoi(), true);

    std::cout << "Dang ky thanh cong.\n";
    std::cout << packageState.registrations.back().toString() << "\n";
}

void renewRegistration(MemberManager& memberManager, PackageState& packageState) {
    int index = findRegistrationIndex(packageState, readLine("Ma dang ky can gia han: "));
    if (index < 0) {
        std::cout << "Khong tim thay ma dang ky.\n";
        return;
    }

    try {
        packageState.registrations[index].giaHan();
        updateMemberPackage(memberManager,
                            packageState.registrations[index].getMaHoiVien(),
                            packageState.registrations[index].getGoiTap().getTenGoi(),
                            true);
        std::cout << "Gia han thanh cong.\n";
        std::cout << packageState.registrations[index].toString() << "\n";
    } catch (const std::exception& ex) {
        std::cout << "Gia han that bai: " << ex.what() << "\n";
    }
}

void cancelRegistration(MemberManager& memberManager, PackageState& packageState) {
    int index = findRegistrationIndex(packageState, readLine("Ma dang ky can huy: "));
    if (index < 0) {
        std::cout << "Khong tim thay ma dang ky.\n";
        return;
    }

    try {
        packageState.registrations[index].huy();
        updateMemberPackage(memberManager,
                            packageState.registrations[index].getMaHoiVien(),
                            "Chua dang ky",
                            false);
        std::cout << "Da huy dang ky.\n";
    } catch (const std::exception& ex) {
        std::cout << "Huy dang ky that bai: " << ex.what() << "\n";
    }
}

void showExpiringRegistrations(const PackageState& packageState) {
    int days = readInt("Hien thi dang ky het han trong bao nhieu ngay toi: ", 0, 3650);
    bool found = false;
    for (size_t i = 0; i < packageState.registrations.size(); ++i) {
        if (packageState.registrations[i].conHan() && packageState.registrations[i].soNgayConLai() <= days) {
            if (!found) {
                std::cout << TienIch::canTrai("Ma DK", 6) << " | "
                          << TienIch::canTrai("Hoi vien", 25) << " | "
                          << TienIch::canTrai("Goi", 18) << " | "
                          << TienIch::canTrai("Thoi gian", 24) << " | "
                          << TienIch::canTrai("Trang thai", 8) << " | "
                          << TienIch::canPhai("Da tra", 14) << "\n";
                std::cout << std::string(110, '-') << "\n";
            }
            std::cout << packageState.registrations[i].toString() << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << "Khong co dang ky nao sap het han theo moc da chon.\n";
    }
}

void runPackageMenu(MemberManager& memberManager, PackageState& packageState) {
    while (true) {
        printBanner("QUAN LY GOI TAP VA DANG KY");
        std::cout << "1. Xem danh sach goi\n";
        std::cout << "2. Them goi tap\n";
        std::cout << "3. Sua goi tap\n";
        std::cout << "4. Xoa goi tap\n";
        std::cout << "5. Tim goi theo ten\n";
        std::cout << "6. Dang ky goi cho hoi vien\n";
        std::cout << "7. Gia han dang ky\n";
        std::cout << "8. Huy dang ky\n";
        std::cout << "9. Xem toan bo dang ky\n";
        std::cout << "10. Xem dang ky sap het han\n";
        std::cout << "11. Xem doanh thu goi tap\n";
        std::cout << "0. Quay lai\n";

        int choice = readInt("Chon chuc nang: ", 0, 11);
        switch (choice) {
            case 0:
                return;
            case 1:
                showPackages(packageState);
                break;
            case 2:
                addPackage(packageState);
                break;
            case 3:
                editPackage(packageState);
                break;
            case 4:
                deletePackage(packageState);
                break;
            case 5:
                searchPackageByName(packageState);
                break;
            case 6:
                registerPackage(memberManager, packageState);
                break;
            case 7:
                renewRegistration(memberManager, packageState);
                break;
            case 8:
                cancelRegistration(memberManager, packageState);
                break;
            case 9:
                showRegistrations(packageState);
                break;
            case 10:
                showExpiringRegistrations(packageState);
                break;
            case 11:
                std::cout << "Tong doanh thu goi tap: "
                          << TienIch::dinhDangTien(calculatePackageRevenue(packageState)) << "\n";
                break;
            default:
                break;
        }
    }
}

std::string nextInvoiceCode(FinanceState& financeState) {
    char code[16];
    std::snprintf(code, sizeof(code), "HD%03d", financeState.nextInvoiceNumber++);
    return code;
}

double resolveBasePrice(const PackageState& packageState, const std::string& packageCode) {
    int index = findPackageIndex(packageState, packageCode);
    if (index >= 0) {
        return packageState.packages[index].tinhGia();
    }
    return readPositiveDouble("So tien goc: ");
}

PhuongThucThanhToan choosePaymentMethod() {
    std::cout << "1. Tien mat\n";
    std::cout << "2. Chuyen khoan\n";
    std::cout << "3. The\n";

    int choice = readInt("Chon phuong thuc thanh toan: ", 1, 3);
    if (choice == 1) {
        return PhuongThucThanhToan::TIEN_MAT;
    }
    if (choice == 2) {
        return PhuongThucThanhToan::CHUYEN_KHOAN;
    }
    return PhuongThucThanhToan::THE;
}

void createInvoice(MemberManager& memberManager,
                   const PackageState& packageState,
                   FinanceState& financeState) {
    std::string memberId = readLine("Ma hoi vien: ");
    if (memberManager.findMemberById(memberId) == nullptr) {
        std::cout << "Khong tim thay hoi vien.\n";
        return;
    }

    std::string packageCode = readLine("Ma goi/dich vu: ");
    double basePrice = resolveBasePrice(packageState, packageCode);
    double discount = readNonNegativeDouble("Giam gia: ");

    HoaDon invoice(nextInvoiceCode(financeState), memberId, packageCode, todayIsoDate(), basePrice, discount);
    if (financeState.manager.themHoaDon(invoice)) {
        std::cout << "Da tao hoa don thanh cong.\n";
        invoice.hienThiThongTin();
    } else {
        std::cout << "Khong the tao hoa don.\n";
    }
}

void payInvoice(FinanceState& financeState) {
    std::string invoiceCode = readLine("Ma hoa don can thanh toan: ");
    PhuongThucThanhToan method = choosePaymentMethod();
    double cashReceived = -1.0;
    if (method == PhuongThucThanhToan::TIEN_MAT) {
        cashReceived = readNonNegativeDouble("Tien khach dua: ");
    }

    financeState.manager.thanhToanHoaDon(invoiceCode, method, todayIsoDate(), cashReceived);
}

void cancelInvoice(FinanceState& financeState) {
    std::string invoiceCode = readLine("Ma hoa don can huy: ");
    if (financeState.manager.huyHoaDon(invoiceCode)) {
        std::cout << "Da huy hoa don.\n";
    } else {
        std::cout << "Khong the huy hoa don. Hoa don co the da thanh toan hoac khong ton tai.\n";
    }
}

void showMonthlyRevenue(const FinanceState& financeState) {
    std::string month = readLine("Nhap thang can xem doanh thu (YYYY-MM): ");
    std::cout << "Doanh thu thang " << month << ": "
              << std::fixed << std::setprecision(0)
              << financeState.manager.tinhDoanhThuTheoThang(month) << " VND\n";
}

void runFinanceMenu(MemberManager& memberManager,
                    const PackageState& packageState,
                    FinanceState& financeState) {
    while (true) {
        printBanner("QUAN LY HOA DON VA DOANH THU");
        std::cout << "1. Xem tat ca hoa don\n";
        std::cout << "2. Tao hoa don moi\n";
        std::cout << "3. Tim hoa don theo hoi vien\n";
        std::cout << "4. Thanh toan hoa don\n";
        std::cout << "5. Huy hoa don\n";
        std::cout << "6. Xem bao cao doanh thu\n";
        std::cout << "7. Xem doanh thu theo thang\n";
        std::cout << "0. Quay lai\n";

        int choice = readInt("Chon chuc nang: ", 0, 7);
        switch (choice) {
            case 0:
                return;
            case 1:
                financeState.manager.hienThiTatCaHoaDon();
                break;
            case 2:
                createInvoice(memberManager, packageState, financeState);
                break;
            case 3:
                financeState.manager.hienThiHoaDonTheoHoiVien(readLine("Ma hoi vien: "));
                break;
            case 4:
                payInvoice(financeState);
                break;
            case 5:
                cancelInvoice(financeState);
                break;
            case 6:
                financeState.manager.inBaoCaoDoanhThu();
                break;
            case 7:
                showMonthlyRevenue(financeState);
                break;
            default:
                break;
        }
    }
}

} // namespace

int main() {
    configureConsole();

    MemberManager memberManager(kMemberFile);
    EmployeeManager employeeManager;
    employeeManager.loadFromFile(kEmployeeFile);
    EquipmentManager equipmentManager(kEquipmentFile);
    PackageState packageState;
    FinanceState financeState;

    seedDefaultPackages(packageState);

    while (true) {
        printBanner("GYM MANAGEMENT - HE THONG TONG HOP");
        std::cout << "1. Quan ly hoi vien\n";
        std::cout << "2. Quan ly nhan su\n";
        std::cout << "3. Quan ly thiet bi\n";
        std::cout << "4. Quan ly goi tap va dang ky\n";
        std::cout << "5. Quan ly hoa don va doanh thu\n";
        std::cout << "0. Thoat chuong trinh\n";

        int choice = readInt("Chon phan he: ", 0, 5);
        switch (choice) {
            case 0:
                memberManager.saveToFile();
                employeeManager.saveToFile(kEmployeeFile);
                equipmentManager.saveToFile();
                financeState.manager.luuRaFile();
                std::cout << "Da luu du lieu va thoat chuong trinh.\n";
                return 0;
            case 1:
                runMemberMenu(memberManager);
                break;
            case 2:
                runEmployeeMenu(employeeManager);
                break;
            case 3:
                equipmentManager.runMenu();
                break;
            case 4:
                runPackageMenu(memberManager, packageState);
                break;
            case 5:
                runFinanceMenu(memberManager, packageState, financeState);
                break;
            default:
                break;
        }
    }
}
