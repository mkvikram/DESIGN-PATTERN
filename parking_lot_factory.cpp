
// Base Class: Ek generic Parking Slot ka naxsha
class ParkingSlot {
public:
    virtual void assign() = 0;
    virtual ~ParkingSlot() {}
};

// Product 1: Bike ke liye slot
class BikeSlot : public ParkingSlot {
public:
    void assign() override { cout << "🏍️ Bike Slot Allotted! Row C mein khadi karo." << endl; }
};

// Product 2: Car ke liye slot
class CarSlot : public ParkingSlot {
public:
    void assign() override { cout << "🚗 Car Slot Allotted! Row B mein park karo." << endl; }
};
/*🏭 The Factory: The Parking Manager
Ye hamari central class hai jo decide karegi ki entry gate par kaunsi gaadi aayi hai aur use kaunsa object (Slot) dena hai.
*/


class ParkingManagerFactory {
public:
    static ParkingSlot* createSlot(string vehicleType) {
        if (vehicleType == "BIKE") {
            return new BikeSlot(); // RAM mein naya fresh Bike slot object bana
        } 
        else if (vehicleType == "CAR") {
            return new CarSlot(); // RAM mein naya fresh Car slot object bana
        }
        return nullptr;
    }
};
/*
🕵️‍♂️ Dono Gates Se Same Factory Ka Live Trace
Ab dekho kaise alag-alag entry gates se bina baar-baar code likhe hum ek hi factory ko use karte hain.
1. NormalGateScreen.cpp (Normal entry par jab Car aayi)
Yahan jab normal gate ka operator entry karega, toh wo bina new ki headache liye seedha Factory wale Manager ko bolega:
C++*/


void handleNormalEntry(string vehicle) {
    cout << "[🚪 Normal Gate] Gaadi entry point par aayi..." << endl;

    // Single line code: Factory se ready-made slot ka pointer manga
    ParkingSlot* slot = ParkingManagerFactory::createSlot(vehicle);

    if (slot != nullptr) {
        slot->assign(); // Output: Car Slot Allotted!
    }
    delete slot;
}
//2. VIPGateScreen.cpp (VIP entry par jab Bike aayi)
Ab doosre gate par VIP log aa rahe hain. Suresh ne iska code likha hai, par wo bhi bina koi ganda if-else likhe chupchap usi central ParkingManagerFactory ko call karega:
C++


void handleVIPEntry(string vehicle) {
    cout << "[👑 VIP Gate] Pre-booked gaadi entry point par aayi..." << endl;

    // Suresh ne bhi bina tension liye same factory ko order diya
    ParkingSlot* slot = ParkingManagerFactory::createSlot(vehicle);

    if (slot != nullptr) {
        slot->assign(); // Output: Bike Slot Allotted!
    }
    delete slot;
