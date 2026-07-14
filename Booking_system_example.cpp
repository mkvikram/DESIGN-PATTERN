#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;

// Interfaces (same as before)
class IVehicle { public: virtual string getName() = 0; virtual ~IVehicle() {} };
class IPricingStrategy { public: virtual double calculate(double dist) = 0; virtual ~IPricingStrategy() {} };

// Concrete Classes
class Bike : public IVehicle { public: string getName() override { return "Bike"; } };
class NormalPricing : public IPricingStrategy { public: double calculate(double dist) override { return dist * 10.0; } };

// --- 1. RIDE SESSION (Har User ke liye ek object) ---
class RideSession {
private:
    int sessionId;
    IVehicle* vehicle;
    IPricingStrategy* strategy;
    string currentState;

public:
    RideSession(int id, string vType) : sessionId(id) {
        vehicle = new Bike(); // Simplify: Factory se bhi le sakte ho
        strategy = new NormalPricing();
        currentState = "Idle";
    }

    void startRide() {
        currentState = "Running";
        cout << "[Session " << sessionId << "] Ride started with " << vehicle->getName() << endl;
    }

    ~RideSession() { delete vehicle; delete strategy; }
};

// --- 2. BOOKING SYSTEM (Central Hub - Multiple Session Manager) ---
class BookingSystem {
private:
    vector<RideSession*> activeSessions;
    int nextId = 1;

public:
    void createNewBooking(string vType) {
        RideSession* newRide = new RideSession(nextId++, vType);
        activeSessions.push_back(newRide);
        cout << "[System] New ride created. Total active: " << activeSessions.size() << endl;
        
        // Ride start kar do
        newRide->startRide();
    }

    ~BookingSystem() {
        for (auto s : activeSessions) delete s;
    }
};

// --- 3. MAIN (Scalable Execution) ---
int main() {
    BookingSystem uberBackend;

    // Ab multiple log ride book kar sakte hain without conflict!
    uberBackend.createNewBooking("Bike");
    uberBackend.createNewBooking("Bike");
    uberBackend.createNewBooking("Bike");

    return 0;
}
