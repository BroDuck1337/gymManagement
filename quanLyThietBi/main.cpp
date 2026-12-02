#include <iostream>
#include "EquipmentManager.h"

using namespace std;

int main() {
    EquipmentManager eqMgr("equipments.txt");
    eqMgr.runMenu();
    return 0;
}