// #240 Design Parking System
// Approach: Only the number of free slots per type matters -> three counters indexed directly
//           by carType (1 = big, 2 = medium, 3 = small). removeCar is an extension.
// Time    : O(1) per operation
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class ParkingSystem {
    int freeSlots[4];     // index 0 unused; 1..3 map straight to carType
    int capacity[4];

public:
    ParkingSystem(int big, int medium, int small)
        : freeSlots{0, big, medium, small}, capacity{0, big, medium, small} {}

    bool addCar(int carType) {
        if (carType < 1 || carType > 3 || freeSlots[carType] == 0) return false;
        freeSlots[carType]--;
        return true;
    }

    bool removeCar(int carType) {                 // extension: a car leaves
        if (carType < 1 || carType > 3 || freeSlots[carType] == capacity[carType]) return false;
        freeSlots[carType]++;
        return true;
    }
};

int main() {
    auto b = [](bool v) { return v ? "true" : "false"; };
    ParkingSystem ps(1, 1, 0);
    cout << "addCar(1): expected true  vs got " << b(ps.addCar(1)) << "\n";
    cout << "addCar(2): expected true  vs got " << b(ps.addCar(2)) << "\n";
    cout << "addCar(3): expected false vs got " << b(ps.addCar(3)) << "\n";
    cout << "addCar(1): expected false vs got " << b(ps.addCar(1)) << "\n";
    ps.removeCar(1);
    cout << "after removeCar(1), addCar(1): expected true vs got " << b(ps.addCar(1)) << "\n";
    cout << "removeCar(3) on empty type: expected false vs got " << b(ps.removeCar(3)) << "\n";
    return 0;
}
