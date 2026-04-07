#include "AllocationEngine.h"

bool AllocationEngine::allocate(ParkingRequest* r, Zone zones[], int zoneCount) {
    int pref = r->vehicle.preferredZone;

    if (pref >= 0 && pref < zoneCount) {
        if (ParkingSlot* s = zones[pref].findSlot())
            return r->allocate(s);
    }

    for (int i = 0; i < zoneCount; i++) {
        if (i == pref) continue;
        if (ParkingSlot* s = zones[i].findSlot())
            return r->allocate(s);
    }

    return false;
}
