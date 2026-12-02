#ifndef EQUIPMENTMANAGER_H
#define EQUIPMENTMANAGER_H

#include <vector>
#include <string>
#include "Equipment.h"

class EquipmentManager {
public:
    EquipmentManager(const string& file = "equipments.txt");
    ~EquipmentManager();

    void addEquipment();
    void displayAll() const;
    void updateStatus();
    void maintainEquipment();
    void removeEquipment();

    // Cac chuc nang van dung truc tiep Lab 6.1 & Lab 6.2b
    void sortByMaintenanceCost();
    void reportStatusStatistics() const;

    void saveToFile() const;
    void loadFromFile();

    // Giao dien duy nhat de Nguoi 7 goi trong Menu chinh
    void runMenu();

private:
    vector<Equipment*> list_; // Composition (has-a) + Polymorphism (Ch. 4, 5, 6)
    string filename_;

    int findIndexById(const string& id) const;
};

#endif