#include "EquipmentManager.h"
#include "CardioMachine.h"
#include "StrengthMachine.h"
#include <sstream>
#include <algorithm>
#include <map>

namespace {

bool tryParseInt(const string& text, int& value) {
    stringstream ss(text);
    ss >> value;
    return !ss.fail() && ss.eof();
}

int readIntInRange(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin >> ws, line)) {
            cin.clear();
            continue;
        }

        int value = 0;
        if (tryParseInt(line, value) && value >= minValue && value <= maxValue) {
            return value;
        }

        cout << "Vui long nhap so trong khoang ["
             << minValue << ", " << maxValue << "].\n";
    }
}

} // namespace

EquipmentManager::EquipmentManager(const string& file) : filename_(file) {
    loadFromFile();
}

EquipmentManager::~EquipmentManager() {
    saveToFile();
    // Duyet bang iterator de giai phong bo nho dong (Slide 31 - Ch. 6)
    for (vector<Equipment*>::iterator it = list_.begin(); it != list_.end(); ++it) {
        delete *it;
    }
    list_.clear();
}

int EquipmentManager::findIndexById(const string& id) const {
    for (size_t i = 0; i < list_.size(); ++i) {
        if (*list_[i] == id) { // Toan tu == da qua tai (Ch. 3)
            return static_cast<int>(i);
        }
    }
    return -1;
}

void EquipmentManager::addEquipment() {
    int type = readIntInRange(
        "\nChon loai thiet bi (1. May Cardio | 2. May Tap Ta): ", 1, 2);

    Equipment* eq = nullptr;
    if (type == 1) {
        eq = new CardioMachine();
    } else {
        eq = new StrengthMachine();
    }

    eq->input();
    if (findIndexById(eq->getId()) != -1) {
        cout << "Loi: Ma thiet bi da ton tai!\n";
        delete eq;
        return;
    }

    list_.push_back(eq);
    cout << "-> Them thiet bi thanh cong!\n";
}

void EquipmentManager::displayAll() const {
    if (list_.empty()) {
        cout << "\nDanh sach thiet bi dang trong!\n";
        return;
    }

    cout << "\n=== DANH SACH THIET BI PHONG GYM ===\n";
    double totalCost = 0.0;

    // Duyet bang const_iterator (Ch. 6)
    int stt = 1;
    for (vector<Equipment*>::const_iterator it = list_.begin(); it != list_.end(); ++it) {
        cout << stt++ << ". " << **it; // Goi operator<< da qua tai
        totalCost += (*it)->maintenanceCost();
    }
    cout << "-------------------------------------\n";
    cout << "Tong chi phi bao tri du kien: " << totalCost << " VND\n";
}

void EquipmentManager::updateStatus() {
    string id;
    cout << "\nNhap ma thiet bi can cap nhat tinh trang: ";
    getline(cin >> ws, id);

    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "Khong tim thay thiet bi co ma " << id << "!\n";
        return;
    }

    cout << "Tinh trang hien tai: " << list_[idx]->getStatus() << endl;
    cout << "Nhap tinh trang moi (Hoat dong / Hong / Dang bao tri): ";
    string newStatus;
    getline(cin >> ws, newStatus);

    list_[idx]->setStatus(newStatus);
    cout << "-> Da cap nhat tinh trang!\n";
}

void EquipmentManager::maintainEquipment() {
    string id;
    cout << "\nNhap ma thiet bi can bao tri: ";
    getline(cin >> ws, id);

    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "Khong tim thay thiet bi co ma " << id << "!\n";
        return;
    }

    string date;
    cout << "Nhap ngay thuc hien bao tri (dd/mm/yyyy): ";
    getline(cin >> ws, date);

    double cost = list_[idx]->maintenanceCost();
    list_[idx]->setStatus("Hoat dong");
    list_[idx]->setLastMaintenanceDate(date);

    cout << "-> Da bao tri xong: " << list_[idx]->getName() << endl;
    cout << "-> Chi phi: " << cost << " VND | Tinh trang moi: Hoat dong\n";
}

void EquipmentManager::removeEquipment() {
    string id;
    cout << "\nNhap ma thiet bi can xoa: ";
    getline(cin >> ws, id);

    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "Khong tim thay thiet bi!\n";
        return;
    }

    delete list_[idx];
    list_.erase(list_.begin() + idx);
    cout << "-> Da xoa thiet bi!\n";
}

// Van dung STL sort() (Slide 48 - Ch. 6 & Lab 6.1)
bool compareByCost(const Equipment* a, const Equipment* b) {
    return a->maintenanceCost() < b->maintenanceCost();
}

void EquipmentManager::sortByMaintenanceCost() {
    if (list_.empty()) {
        cout << "\nDanh sach trong!\n";
        return;
    }
    sort(list_.begin(), list_.end(), compareByCost);
    cout << "-> Da sap xep danh sach tang dan theo chi phi bao tri!\n";
    displayAll();
}

// Van dung STL map<string, int> (Slide 22 - Ch. 6 & Lab 6.2b)
void EquipmentManager::reportStatusStatistics() const {
    if (list_.empty()) {
        cout << "\nDanh sach trong!\n";
        return;
    }

    map<string, int> freq;
    for (vector<Equipment*>::const_iterator it = list_.begin(); it != list_.end(); ++it) {
        freq[(*it)->getStatus()]++;
    }

    cout << "\n=== THONG KE TINH TRANG THIET BI ===\n";
    for (map<string, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        cout << "- " << it->first << ": " << it->second << " thiet bi\n";
    }
}

void EquipmentManager::saveToFile() const {
    ofstream out(filename_);
    if (!out.is_open()) return;

    for (vector<Equipment*>::const_iterator it = list_.begin(); it != list_.end(); ++it) {
        (*it)->writeToFile(out);
    }
    out.close();
}

void EquipmentManager::loadFromFile() {
    ifstream in(filename_);
    if (!in.is_open()) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string type, id, name, status, date, extra;

        getline(ss, type, ';');
        getline(ss, id, ';');
        getline(ss, name, ';');
        getline(ss, status, ';');
        getline(ss, date, ';');
        getline(ss, extra, ';');

        if (type == "Cardio") {
            list_.push_back(new CardioMachine(id, name, status, date, stoi(extra)));
        } else if (type == "Strength") {
            list_.push_back(new StrengthMachine(id, name, status, date, stod(extra)));
        }
    }
    in.close();
}

void EquipmentManager::runMenu() {
    int choice = 0;
    do {
        cout << "\n=============================================\n";
        cout << "   QUAN LY THIET BI & BAO TRI PHONG GYM      \n";
        cout << "=============================================\n";
        cout << "1. Them thiet bi moi\n";
        cout << "2. Hien thi danh sach & chi phi bao tri\n";
        cout << "3. Cap nhat tinh trang thiet bi\n";
        cout << "4. Thuc hien bao tri thiet bi\n";
        cout << "5. Xoa thiet bi\n";
        cout << "6. Sap xep tang dan theo chi phi bao tri\n";
        cout << "7. Thong ke so luong theo tinh trang\n";
        cout << "8. Luu du lieu ra file ngay\n";
        cout << "0. Quay lai Menu chinh\n";
        choice = readIntInRange("Chon chuc nang: ", 0, 8);

        switch (choice) {
            case 1: addEquipment(); break;
            case 2: displayAll(); break;
            case 3: updateStatus(); break;
            case 4: maintainEquipment(); break;
            case 5: removeEquipment(); break;
            case 6: sortByMaintenanceCost(); break;
            case 7: reportStatusStatistics(); break;
            case 8:
                saveToFile();
                cout << "-> Da luu du lieu vao " << filename_ << "!\n";
                break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}