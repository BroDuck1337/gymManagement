#include "CardioMachine.h"

CardioMachine::CardioMachine(const string& id, const string& name,
                             const string& status, const string& date, int hours)
    : Equipment(id, name, status, date) {
    setUsageHours(hours); // Dam bao tinh hop le du lieu (Invariant - Ch. 2)
}

void CardioMachine::setUsageHours(int hours) {
    usageHours_ = (hours >= 0) ? hours : 0;
}

int CardioMachine::getUsageHours() const {
    return usageHours_;
}

double CardioMachine::maintenanceCost() const {
    return 200000.0 + getUsageHours() * 2000.0;
}

void CardioMachine::input() {
    Equipment::input(); // Goi lai ham lop cha (Slide 20 - Ch. 4)
    int h;
    cout << "Nhap so gio da hoat dong: ";
    cin >> h;
    setUsageHours(h);
}

void CardioMachine::print() const {
    Equipment::print();
    cout << " | So gio chay: " << getUsageHours() << "h"
         << " | Phi bao tri: " << maintenanceCost() << " VND\n";
}

void CardioMachine::writeToFile(ofstream& out) const {
    Equipment::writeToFile(out);
    out << ";" << getUsageHours() << "\n";
}