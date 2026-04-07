#ifndef PARKINGSYSTEM_H
#define PARKINGSYSTEM_H

#include "Zone.h"
#include "AllocationEngine.h"
#include "RollbackManager.h"

const int MAX_ZONES = 2;

class ParkingSystem {
    Zone zones[MAX_ZONES];
    AllocationEngine allocator;
    RollbackManager rollback;

public:
    ParkingSystem();
    ~ParkingSystem();

    void addArea(int zoneID, ParkingArea* area);
    bool requestParking(ParkingRequest* r);
    void cancelRequest(ParkingRequest* r);
    void rollbackLast();
};

#endif
