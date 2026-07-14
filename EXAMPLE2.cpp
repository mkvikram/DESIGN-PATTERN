#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// Forward Declarations
class RideManager;

// ==========================================
// 1. CUSTOM EXCEPTION
// ==========================================
class RideException : public runtime_error {
public:
    RideException(const string& msg) : runtime_error(msg) {}
};

// ==========================================
// 2. INTERFACES
// ==========================================
class IObserver { public: virtual void update(string msg) = 0; virtual ~IObserver() {} };
class IRideState { public: virtual void handle(RideManager& manager) = 0; virtual ~IRideState() {} };
class IPricingStrategy { public: virtual double calculate(double dist) = 0; virtual ~IPricingStrategy() {} };
class IVehicle { public: virtual string getName() = 0; virtual ~IVehicle() {} };

// ==========================================
// 3. FACTORIES & STRATEGIES
// ==========================================
class NormalPricing : public IPricingStrategy { public: double calculate(double dist) override { return dist * 10.0; } };
class SurgePricing : public IPricingStrategy { public: double calculate(double dist) override { return dist * 25.0; } };

class PricingFactory {
public:
    static IPricingStrategy* createStrategy(string type) {
        return (type == "Surge") ? (IPricingStrategy*)new SurgePricing() : (IPricingStrategy*)new NormalPricing();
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
// 4. STATES
// ==========================================
class RunningState; // Forward

class CancelledState : public IRideState {
public:
    void handle(RideManager& manager) override { cout << "[State] Ride Cancelled." << endl; }
};

class RunningState : public IRideState {
public:
    void handle(RideManager& manager) override { cout << "[State] Ride is RUNNING." << endl; }
};

class IdleState : public IRideState {
public:
    void handle(RideManager& manager) override { cout << "[State] System is IDLE." << endl; }
};

// ==========================================
// 5. RIDE MANAGER (Singleton + Orchestrator)
// ==========================================
class RideManager {
private:
    static RideManager* instance;
    IVehicle* vehicle;
    IPricingStrategy* strategy;
    IRideState* currentState;
    vector<IObserver*> observers;

    RideManager() : vehicle(nullptr), strategy(nullptr), currentState(new IdleState()) {}

public:
    static RideManager* getInstance() { if (!instance) instance = new RideManager(); return instance; }

    void attach(IObserver* obs) { observers.push_back(obs); }
    void notify(string msg) { for(auto o : observers) o->update(msg); }

    void initializeRide(string vType, string pType) {
        vehicle = VehicleFactory::createVehicle(vType);
        strategy = PricingFactory::createStrategy(pType);
        notify("Ride Initialized.");
    }

    void setState(IRideState* s) { 
        currentState = s; 
        notify("State changed."); 
    }

    void cancelRide() {
        // Guard condition using dynamic_cast
        if (dynamic_cast<RunningState*>(currentState)) {
            setState(new CancelledState());
        } else {
            throw RideException("Error: Cannot cancel an Idle ride!");
        }
    }

    void process() { if (currentState) currentState->handle(*this); }
    
    IVehicle* getVehicle() { return vehicle; }
    IPricingStrategy* getStrategy() { return strategy; }
    
    ~RideManager() { delete vehicle; delete strategy; delete currentState; }
};
RideManager* RideManager::instance = nullptr;

// ==========================================
// 6. OBSERVER IMPLEMENTATION
// ==========================================
class UserApp : public IObserver {
public:
    void update(string msg) override { cout << "[UI] Alert: " << msg << endl; }
};

// ==========================================
// 7. MAIN
// ==========================================
int main() {
    RideManager* uber = RideManager::getInstance();
    UserApp app;
    uber->attach(&app);

    uber->initializeRide("Bike", "Surge");
    
    // Test: Successful Cancellation
    uber->setState(new RunningState());
    uber->cancelRide();
    uber->process();

    // Test: Invalid Cancellation (Exception Handling)
    try {
        uber->setState(new IdleState());
        uber->cancelRide();
    } catch (const RideException& e) {
        cout << "[System Error] " << e.what() << endl;
    }

    return 0;
}
