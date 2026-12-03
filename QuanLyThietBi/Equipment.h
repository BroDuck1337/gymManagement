#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Equipment {
public:
    Equipment(const string& id = "", const string& name = "",
              const string& status = "Hoat dong", const string& date = "01/12/2026");
    virtual ~Equipment() {} // Virtual destructor (Slide 28 - Ch. 5)

    // Accessors (const) & Mutators (Ch. 2)
    void setId(const string& id);
    string getId() const;

    void setName(const string& name);
    string getName() const;

    void setStatus(const string& status);
    string getStatus() const;

    void setLastMaintenanceDate(const string& date);
    string getLastMaintenanceDate() const;

    // Pure virtual functions -> Abstract Class (Ch. 5)
    virtual double maintenanceCost() const = 0;
    virtual string getType() const = 0;

    // Virtual functions cho Dynamic Binding (Ch. 5)
    virtual void input();
    virtual void print() const;
    virtual void writeToFile(ofstream& out) const;

private:
    string id_;
    string name_;
    string status_;              // "Hoat dong", "Hong", "Dang bao tri"
    string lastMaintenanceDate_; // dd/mm/yyyy
};

// Non-member overloaded operators (Slide 21-22 - Ch. 3)
bool operator==(const Equipment& eq, const string& id);
ostream& operator<<(ostream& out, const Equipment& eq);

#endif