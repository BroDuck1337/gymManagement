#pragma once
#include "Employee.h"

class Trainer : public Employee {
private:
    std::string specialty;       // Chuyen mon: Gym, Yoga, Boxing, Cardio...
    int sessionsCount;           // So buoi da day trong thang
    double commissionPerSession; // Hoa hong moi buoi

public:
    Trainer(const std::string& id, const std::string& fullName,
            const std::string& phone, const std::string& gender,
            double baseSalary, const std::string& specialty,
            int sessionsCount, double commissionPerSession,
            bool isActive = true);

    std::string getSpecialty() const;
    int getSessionsCount() const;
    double getCommissionPerSession() const;

    void setSpecialty(const std::string& specialty);
    void setSessionsCount(int count);
    void setCommissionPerSession(double commission);
    void addSession(int count = 1); // Tiện cho Người 5 (Lịch tập) cộng buổi dạy

    double calculateSalary() const override;
    std::string getRole() const override;
    void display(std::ostream& os) const override;
    std::string toFileString() const override;
};