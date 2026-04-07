#include "ParkingSlot.h"

ParkingSlot::ParkingSlot() {
    slotID = -1;
    zoneID = -1;
    available = true;
}

ParkingSlot::ParkingSlot(int sID, int zID) {
    slotID = sID;
    zoneID = zID;
    available = true;
}

bool ParkingSlot::isAvailable() const {
    return available;
}

void ParkingSlot::occupy() {
    available = false;
}

void ParkingSlot::release() {
    available = true;
}

int ParkingSlot::getZoneID() const {
    return zoneID;
}
