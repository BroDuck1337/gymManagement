#include "Equipment.h"

Equipment::Equipment(const string& id, const string& name,
                     const string& status, const string& date)
    : id_(id), name_(name), status_(status), lastMaintenanceDate_(date) {}

void Equipment::setId(const string& id) { this->id_ = id; }
string Equipment::getId() const { return id_; }

void Equipment::setName(const string& name) { this->name_ = name; }
string Equipment::getName() const { return name_; }

void Equipment::setStatus(const string& status) { this->status_ = status; }
string Equipment::getStatus() const { return status_; }

void Equipment::setLastMaintenanceDate(const string& date) { this->lastMaintenanceDate_ = date; }
string Equipment::getLastMaintenanceDate() const { return lastMaintenanceDate_; }

void Equipment::input() {
    cout << "Nhap ma thiet bi: ";
    getline(cin >> ws, id_);
    cout << "Nhap ten thiet bi: ";
    getline(cin >> ws, name_);
    cout << "Nhap tinh trang (Hoat dong / Hong / Dang bao tri): ";
    getline(cin >> ws, status_);
    cout << "Nhap ngay bao tri gan nhat (dd/mm/yyyy): ";
    getline(cin >> ws, lastMaintenanceDate_);
}

void Equipment::print() const {
    cout << "[" << getType() << "] Ma: " << getId()
         << " | Ten: " << getName()
         << " | Tinh trang: " << getStatus()
         << " | Bao tri gan nhat: " << getLastMaintenanceDate();
}

void Equipment::writeToFile(ofstream& out) const {
    out << getType() << ";" << getId() << ";" << getName() << ";"
        << getStatus() << ";" << getLastMaintenanceDate();
}

bool operator==(const Equipment& eq, const string& id) {
    return eq.getId() == id;
}

ostream& operator<<(ostream& out, const Equipment& eq) {
    eq.print(); // Dynamic binding goi dung ham print() cua lop con
    return out;
}