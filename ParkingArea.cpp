#include "ParkingArea.h"

ParkingArea::ParkingArea(int id, int count) {
    areaID = id;
    slotCount = count;
    slots = new ParkingSlot[count];

    for (int i = 0; i < count; i++)
        slots[i] = ParkingSlot(i, id);
}

ParkingArea::~ParkingArea() {
    delete[] slots;
}

ParkingSlot* ParkingArea::getFirstAvailableSlot() {
    for (int i = 0; i < slotCount; i++)
        if (slots[i].isAvailable())
            return &slots[i];
    return nullptr;
}
