#include "StrengthMachine.h"
#include <sstream>

namespace {

double readNonNegativeDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin >> ws, line)) {
            cin.clear();
            continue;
        }

        stringstream ss(line);
        double value = 0.0;
        ss >> value;
        if (!ss.fail() && ss.eof() && value >= 0.0) {
            return value;
        }

        cout << "Vui long nhap so >= 0.\n";
    }
}

} // namespace

StrengthMachine::StrengthMachine(const string& id, const string& name,
                                 const string& status, const string& date, double weight)
    : Equipment(id, name, status, date) {
    setMaxWeight(weight);
}

void StrengthMachine::setMaxWeight(double weight) {
    maxWeight_ = (weight >= 0.0) ? weight : 0.0;
}

double StrengthMachine::getMaxWeight() const {
    return maxWeight_;
}

double StrengthMachine::maintenanceCost() const {
    return 150000.0 + getMaxWeight() * 1000.0;
}

void StrengthMachine::input() {
    Equipment::input();
    setMaxWeight(readNonNegativeDouble("Nhap tai trong toi da (kg): "));
}

void StrengthMachine::print() const {
    Equipment::print();
    cout << " | Tai trong: " << getMaxWeight() << "kg"
         << " | Phi bao tri: " << maintenanceCost() << " VND\n";
}

void StrengthMachine::writeToFile(ofstream& out) const {
    Equipment::writeToFile(out);
    out << ";" << getMaxWeight() << "\n";
}