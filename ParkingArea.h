#ifndef PARKINGAREA_H
#define PARKINGAREA_H

#include "ParkingSlot.h"

class ParkingArea {
    int areaID;
    ParkingSlot* slots;
    int slotCount;

public:
    ParkingArea(int id, int count);
    ~ParkingArea();

    ParkingSlot* getFirstAvailableSlot();
};

#endif
