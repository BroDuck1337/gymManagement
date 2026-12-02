#ifndef STRENGTHMACHINE_H
#define STRENGTHMACHINE_H

#include "Equipment.h"

class StrengthMachine : public Equipment {
public:
    StrengthMachine(const string& id = "", const string& name = "",
                    const string& status = "Hoat dong", const string& date = "01/12/2026",
                    double weight = 0.0);

    void setMaxWeight(double weight);
    double getMaxWeight() const;

    virtual double maintenanceCost() const override;
    virtual string getType() const override { return "Strength"; }

    virtual void input() override;
    virtual void print() const override;
    virtual void writeToFile(ofstream& out) const override;

private:
    double maxWeight_;
};

#endif