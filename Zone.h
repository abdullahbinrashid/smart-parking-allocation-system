#ifndef ZONE_H
#define ZONE_H

#include "ParkingArea.h"

class Zone {
    int zoneID;
    ParkingArea* area;

public:
    Zone();
    Zone(int id);

    void addParkingArea(ParkingArea* a);
    ParkingSlot* findSlot();
};

#endif
