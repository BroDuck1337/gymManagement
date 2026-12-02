#ifndef CARDIOMACHINE_H
#define CARDIOMACHINE_H

#include "Equipment.h"

class CardioMachine : public Equipment {
public:
    CardioMachine(const string& id = "", const string& name = "",
                  const string& status = "Hoat dong", const string& date = "01/12/2026",
                  int hours = 0);

    void setUsageHours(int hours);
    int getUsageHours() const;

    virtual double maintenanceCost() const override;
    virtual string getType() const override { return "Cardio"; }

    virtual void input() override;
    virtual void print() const override;
    virtual void writeToFile(ofstream& out) const override;

private:
    int usageHours_;
};

#endif