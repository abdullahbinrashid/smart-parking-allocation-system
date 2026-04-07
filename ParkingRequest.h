#ifndef PARKINGREQUEST_H
#define PARKINGREQUEST_H

#include "Vehicle.h"
#include "ParkingSlot.h"

enum RequestState {
    REQUESTED,
    ALLOCATED,
    CANCELLED
};

class ParkingRequest {
    RequestState state;

public:
    Vehicle vehicle;
    ParkingSlot* slot;

    ParkingRequest(Vehicle v);

    bool allocate(ParkingSlot* s);
    bool cancel();
    RequestState getState() const;
};

#endif
