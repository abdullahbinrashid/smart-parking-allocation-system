#include "RollbackManager.h"

RollbackManager::RollbackManager() : top(nullptr) {}

void RollbackManager::push(ParkingRequest* r, ParkingSlot* s) {
    top = new RollNode{r, s, top};
}

void RollbackManager::rollback() {
    if (!top) return;

    // cancel() already releases the slot safely
    top->request->cancel();

    RollNode* old = top;
    top = top->next;
    delete old;
}
