// #240 Design Parking System
// Approach: Only the number of free slots per type matters -> three counters indexed directly
//           by carType (1 = big, 2 = medium, 3 = small). removeCar is an extension.
// Time    : O(1) per operation
// Space   : O(1)
public class Solution {
    static class ParkingSystem {
        private final int[] freeSlots;   // index 0 unused; 1..3 map straight to carType
        private final int[] capacity;

        ParkingSystem(int big, int medium, int small) {
            freeSlots = new int[]{0, big, medium, small};
            capacity = new int[]{0, big, medium, small};
        }

        public boolean addCar(int carType) {
            if (carType < 1 || carType > 3 || freeSlots[carType] == 0) return false;
            freeSlots[carType]--;
            return true;
        }

        public boolean removeCar(int carType) {   // extension: a car leaves
            if (carType < 1 || carType > 3 || freeSlots[carType] == capacity[carType]) return false;
            freeSlots[carType]++;
            return true;
        }
    }

    public static void main(String[] args) {
        ParkingSystem ps = new ParkingSystem(1, 1, 0);
        System.out.println("addCar(1): expected true  vs got " + ps.addCar(1));
        System.out.println("addCar(2): expected true  vs got " + ps.addCar(2));
        System.out.println("addCar(3): expected false vs got " + ps.addCar(3));
        System.out.println("addCar(1): expected false vs got " + ps.addCar(1));
        ps.removeCar(1);
        System.out.println("after removeCar(1), addCar(1): expected true vs got " + ps.addCar(1));
        System.out.println("removeCar(3) on empty type: expected false vs got " + ps.removeCar(3));
    }
}
