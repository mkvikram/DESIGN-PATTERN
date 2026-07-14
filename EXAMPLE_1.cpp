
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Forward Declaration
class RideManager;

// ==========================================
// 1. INTERFACES
// ==========================================
class IObserver { public: virtual void update(string msg) = 0; virtual ~IObserver() {} };
class IRideState { public: virtual void handle(RideManager& manager) = 0; virtual ~IRideState() {} };
class IPricingStrategy { public: virtual double calculate(double dist) = 0; virtual ~IPricingStrategy() {} };
class IVehicle { public: virtual string getName() = 0; virtual ~IVehicle() {} };

// ==========================================
// 2. STRATEGIES & VEHICLES (Factories)
// ==========================================
class NormalPricing : public IPricingStrategy { public: double calculate(double dist) override { return dist * 10.0; } };
class SurgePricing : public IPricingStrategy { public: double calculate(double dist) override { return dist * 25.0; } };
class PricingFactory {
public:
    static IPricingStrategy* createStrategy(string type) {
        if (type == "Surge") return new SurgePricing();
        return new NormalPricing();
    }
};

class Bike : public IVehicle { public: string getName() override { return "Bike"; } };
class VehicleFactory {
public:
    static IVehicle* createVehicle(string type) {
        if (type == "Bike") return new Bike();
        return nullptr;
    }
};

// ==========================================
// 3. RIDE MANAGER (Singleton + Observer Support)
// ==========================================
class RideManager {
private:
    static RideManager* instance;
    IVehicle* vehicle;
    IPricingStrategy* strategy;
    IRideState* currentState;
    vector<IObserver*> observers; // Observer list

    RideManager() : vehicle(nullptr), strategy(nullptr), currentState(nullptr) {}

public:
    static RideManager* getInstance() { if (!instance) instance = new RideManager(); return instance; }

    // Observer Methods
    void attach(IObserver* obs) { observers.push_back(obs); }
    void notifyObservers(string msg) { for(auto obs : observers) obs->update(msg); }

    void initializeRide(string vType, string pType) {
        vehicle = VehicleFactory::createVehicle(vType);
        strategy = PricingFactory::createStrategy(pType);
    }

    void setState(IRideState* s) { 
        currentState = s; 
        notifyObservers("State has changed to a new phase."); // Notify on state change
    }
    
    void process() { if (currentState) currentState->handle(*this); }
    
    IVehicle* getVehicle() { return vehicle; }
    IPricingStrategy* getStrategy() { return strategy; }
    
    ~RideManager() { delete vehicle; delete strategy; delete currentState; }
};
RideManager* RideManager::instance = nullptr;

// ==========================================
// 4. STATES & OBSERVER IMPLEMENTATION
// ==========================================
class RunningState : public IRideState {
public:
    void handle(RideManager& manager) override {
        double fare = manager.getStrategy()->calculate(10.0);
        cout << "[State] Running: Trip with " << manager.getVehicle()->getName() 
             << " is ON. Fare: Rs. " << fare << endl;
    }
};

class IdleState : public IRideState {
public:
    void handle(RideManager& manager) override {
        cout << "[State] Idle: System ready." << endl;
        manager.setState(new RunningState());
    }
};

class UserApp : public IObserver {
public:
    void update(string msg) override { cout << "[Observer/UI] Notification Received: " << msg << endl; }
};

// ==========================================
// 5. MAIN
// ==========================================
int main() {
    RideManager* uber = RideManager::getInstance();
    UserApp myApp;
    
    uber->attach(&myApp); // Registering the observer
    uber->initializeRide("Bike", "Surge");
    uber->setState(new IdleState());

    uber->process(); // Trigger Idle -> Auto transition to Running
    uber->process(); // Execute Running State logic

    return 0;
}
