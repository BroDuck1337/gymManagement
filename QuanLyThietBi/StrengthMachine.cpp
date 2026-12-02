#include "StrengthMachine.h"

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
    double w;
    cout << "Nhap tai trong toi da (kg): ";
    cin >> w;
    setMaxWeight(w);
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