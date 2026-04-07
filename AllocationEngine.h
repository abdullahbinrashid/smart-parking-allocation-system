#ifndef ALLOCATIONENGINE_H
#define ALLOCATIONENGINE_H

#include "Zone.h"
#include "ParkingRequest.h"

class AllocationEngine {
public:
    bool allocate(ParkingRequest* r, Zone zones[], int zoneCount);
};

#endif
