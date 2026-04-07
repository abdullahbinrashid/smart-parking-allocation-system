#include "Zone.h"

Zone::Zone() {
    zoneID = -1;
    area = nullptr;
}

Zone::Zone(int id) {
    zoneID = id;
    area = nullptr;
}

void Zone::addParkingArea(ParkingArea* a) {
    area = a;
}

ParkingSlot* Zone::findSlot() {
    if (!area) return nullptr;
    return area->getFirstAvailableSlot();
}
