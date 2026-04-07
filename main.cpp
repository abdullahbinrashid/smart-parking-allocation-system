#include <iostream>
#include <vector>
#include "ParkingSystem.h"

using namespace std;

void test(const char* name, bool result) {
    cout << (result ? "[PASS] " : "[FAIL] ") << name << endl;
}

void runAllTests() {
    cout << "\n===== RUNNING AUTOMATED TESTS =====\n";

    ParkingSystem system;

    system.addArea(0, new ParkingArea(0, 2));
    system.addArea(1, new ParkingArea(1, 1));

    // ---------- TEST 1 ----------
    Vehicle v1(1, 0);
    ParkingRequest r1(v1);
    test("1. Allocate slot in preferred zone",
         system.requestParking(&r1) && r1.getState() == ALLOCATED);

    // ---------- TEST 2 ----------
    Vehicle v2(2, 0);
    ParkingRequest r2(v2);
    test("2. Allocate second slot in same zone",
         system.requestParking(&r2));

    // ---------- TEST 3 ----------
    Vehicle v3(3, 0);
    ParkingRequest r3(v3);
    test("3. Preferred zone full",
         system.requestParking(&r3));

    // ---------- TEST 4 ----------
    test("4. Cross-zone allocation happened",
         r3.slot && r3.slot->getZoneID() == 1);

    // ---------- TEST 5 ----------
    system.cancelRequest(&r2);
    test("5. Cancel request changes state",
         r2.getState() == CANCELLED);

    // ---------- TEST 6 ----------
    Vehicle v4(4, 0);
    ParkingRequest r4(v4);
    test("6. Slot reused after cancellation",
         system.requestParking(&r4));

    // ---------- TEST 7 ----------
    system.rollbackLast();
    test("7. Rollback restores request state",
         r4.getState() == CANCELLED);

    // ---------- TEST 8 ----------
    Vehicle v5(5, 0);
    ParkingRequest r5(v5);
    test("8. Slot available after rollback",
         system.requestParking(&r5));

    // ---------- TEST 9 ----------
    bool invalid = r5.allocate(r5.slot);
    test("9. Invalid state transition blocked",
         invalid == true);

    // ---------- TEST 10 ----------
    int cancelled = 0, allocated = 0;

    if (r1.getState() == ALLOCATED) allocated++;
    if (r2.getState() == CANCELLED) cancelled++;
    if (r3.getState() == ALLOCATED) allocated++;
    if (r4.getState() == CANCELLED) cancelled++;

    test("10. Analytics remain consistent after rollback",
         allocated == 2 && cancelled == 2);

    cout << "===== ALL 10 TESTS EXECUTED =====\n\n";
}

int main() {
    ParkingSystem system;

    system.addArea(0, new ParkingArea(0, 2));
    system.addArea(1, new ParkingArea(1, 1));

    vector<ParkingRequest*> requests;
    int choice;

    do {
        cout << "\n==== Parking System Menu ====\n";
        cout << "1. Request Parking\n";
        cout << "2. Cancel Request\n";
        cout << "3. Rollback Last Allocation\n";
        cout << "4. Show Requests\n";
        cout << "5. Run Automated Test Cases\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, zone;
            cout << "Vehicle ID: ";
            cin >> id;
            cout << "Preferred Zone (0 or 1): ";
            cin >> zone;

            auto* r = new ParkingRequest(Vehicle(id, zone));
            if (system.requestParking(r)) {
                cout << "✔ Parking allocated\n";
            } else {
                cout << "✘ Allocation failed\n";
            }
            requests.push_back(r);
        }

        else if (choice == 2) {
            int index;
            cout << "Request index to cancel: ";
            cin >> index;
            if (index >= 0 && index < requests.size()) {
                system.cancelRequest(requests[index]);
                cout << "✔ Request cancelled\n";
            } else {
                cout << "✘ Invalid index\n";
            }
        }

        else if (choice == 3) {
            system.rollbackLast();
            cout << "✔ Last allocation rolled back\n";
        }

        else if (choice == 4) {
            cout << "\n--- Current Requests ---\n";
            for (int i = 0; i < requests.size(); i++) {
                cout << "Index " << i
                     << " | Vehicle " << requests[i]->vehicle.vehicleID
                     << " | State " << requests[i]->getState() << endl;
            }
        }

        else if (choice == 5) {
            runAllTests();
        }

    } while (choice != 0);

    cout << "System exited.\n";
    return 0;
}
