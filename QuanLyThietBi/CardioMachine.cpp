#include "CardioMachine.h"
#include <sstream>

namespace {

int readNonNegativeInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin >> ws, line)) {
            cin.clear();
            continue;
        }

        stringstream ss(line);
        int value = 0;
        ss >> value;
        if (!ss.fail() && ss.eof() && value >= 0) {
            return value;
        }

        cout << "Vui long nhap so nguyen >= 0.\n";
    }
}

} // namespace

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
    setUsageHours(readNonNegativeInt("Nhap so gio da hoat dong: "));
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