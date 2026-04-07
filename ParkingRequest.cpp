#include "ParkingRequest.h"

ParkingRequest::ParkingRequest(Vehicle v)
    : vehicle(v), slot(nullptr), state(REQUESTED) {}

bool ParkingRequest::allocate(ParkingSlot* s) {
    if (state != REQUESTED || !s || !s->isAvailable())
        return false;

    slot = s;
    slot->occupy();
    state = ALLOCATED;
    return true;
}

bool ParkingRequest::cancel() {
    if (state == ALLOCATED && slot) {
        slot->release();
    }

    if (state == REQUESTED || state == ALLOCATED) {
        state = CANCELLED;
        slot = nullptr;
        return true;
    }
    return false;
}

RequestState ParkingRequest::getState() const {
    return state;
}
