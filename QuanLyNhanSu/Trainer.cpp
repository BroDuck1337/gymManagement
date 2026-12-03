#include "Trainer.h"
#include <iomanip>

Trainer::Trainer(const std::string& id, const std::string& fullName,
                 const std::string& phone, const std::string& gender,
                 double baseSalary, const std::string& specialty,
                 int sessionsCount, double commissionPerSession,
                 bool isActive)
    : Employee(id, fullName, phone, gender, baseSalary, isActive),
      specialty(specialty),
      sessionsCount(sessionsCount >= 0 ? sessionsCount : 0),
      commissionPerSession(commissionPerSession >= 0 ? commissionPerSession : 0) {}

std::string Trainer::getSpecialty() const { return specialty; }
int Trainer::getSessionsCount() const { return sessionsCount; }
double Trainer::getCommissionPerSession() const { return commissionPerSession; }

void Trainer::setSpecialty(const std::string& specialty) { this->specialty = specialty; }
void Trainer::setSessionsCount(int count) {
    if (count >= 0) this->sessionsCount = count;
}
void Trainer::setCommissionPerSession(double commission) {
    if (commission >= 0) this->commissionPerSession = commission;
}
void Trainer::addSession(int count) {
    if (count > 0) this->sessionsCount += count;
}

double Trainer::calculateSalary() const {
    return baseSalary + (sessionsCount * commissionPerSession);
}

std::string Trainer::getRole() const {
    return "TRAINER";
}

void Trainer::display(std::ostream& os) const {
    os << std::left
       << std::setw(8)  << id
       << std::setw(12) << "HLV (PT)"
       << std::setw(22) << fullName
       << std::setw(14) << phone
       << std::setw(16) << specialty
       << std::setw(12) << (isActive ? "Dang lam" : "Da nghi")
       << std::right << std::setw(12) << std::fixed << std::setprecision(0)
       << calculateSalary() << " VND";
}

std::string Trainer::toFileString() const {
    return "TRAINER|" + id + "|" + fullName + "|" + phone + "|" + gender + "|"
           + std::to_string((long long)baseSalary) + "|" + (isActive ? "1" : "0") + "|"
           + specialty + "|" + std::to_string(sessionsCount) + "|"
           + std::to_string((long long)commissionPerSession);
}