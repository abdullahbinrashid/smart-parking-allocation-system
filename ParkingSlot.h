#ifndef PARKINGSLOT_H
#define PARKINGSLOT_H

class ParkingSlot {
    int slotID;
    int zoneID;
    bool available;

public:
    ParkingSlot();
    ParkingSlot(int sID, int zID);

    bool isAvailable() const;
    void occupy();
    void release();

    int getZoneID() const;
};

#endif
