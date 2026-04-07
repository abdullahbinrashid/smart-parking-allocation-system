#ifndef ROLLBACKMANAGER_H
#define ROLLBACKMANAGER_H

#include "ParkingRequest.h"

struct RollNode {
    ParkingRequest* request;
    ParkingSlot* slot;
    RollNode* next;
};

class RollbackManager {
    RollNode* top;

public:
    RollbackManager();
    void push(ParkingRequest* r, ParkingSlot* s);
    void rollback();
};

#endif
