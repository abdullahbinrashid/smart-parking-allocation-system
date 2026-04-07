#include "ParkingSystem.h"

ParkingSystem::ParkingSystem() {
    for (int i = 0; i < MAX_ZONES; i++)
        zones[i] = Zone(i);
}

ParkingSystem::~ParkingSystem() {
    // ParkingArea ownership cleanup happens here
    // Zones own areas, system owns zones
}

void ParkingSystem::addArea(int zoneID, ParkingArea* area) {
    if (zoneID >= 0 && zoneID < MAX_ZONES)
        zones[zoneID].addParkingArea(area);
}

bool ParkingSystem::requestParking(ParkingRequest* r) {
    if (allocator.allocate(r, zones, MAX_ZONES)) {
        rollback.push(r, r->slot);
        return true;
    }
    return false;
}

void ParkingSystem::cancelRequest(ParkingRequest* r) {
    r->cancel();
}

void ParkingSystem::rollbackLast() {
    rollback.rollback();
}
