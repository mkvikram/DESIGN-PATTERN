#include <iostream>
#include <string>
using namespace std;

// Base Class: Ek generic Payment Method ka naxsha
class PaymentMethod {
public:
    virtual void pay(int amount) = 0; // Har method ka apna tarika hoga pay karne ka
    virtual ~PaymentMethod() {}
};

// Product 1: UPI Payment ka real logic
class UPIPayment : public PaymentMethod {
public:
    void pay(int amount) override {
        cout << "📱 UPI Pin Maanga... Amount Rs." << amount << " GPay/PhonePe se kat gaya!" << endl;
    }
};

// Product 2: Card Payment ka real logic
class CardPayment : public PaymentMethod {
public:
    void pay(int amount) override {
        cout << "💳 OTP Bheja... Card se Rs." << amount << " deduct ho gaya!" << endl;
    }
};
class PaymentFactory {
public:
    // static function taaki direct call ho sake bina object banaye
    static PaymentMethod* createPaymentObject(string methodType) {
        if (methodType == "UPI") {
            return new UPIPayment(); // Naya fresh UPI object bana RAM mein
        } 
        else if (methodType == "CARD") {
            return new CardPayment(); // Naya fresh Card object bana RAM mein
        }
        return nullptr;
    }
};
// 📁 CartScreen.cpp ke andar ka logic
void handleCartPayment(string userChoice, int cartAmount) {
    cout << "[🛒 Cart Screen] Processing Shopping Bill..." << endl;

    // STEP 1 & 3: Ramesh ne bina 'new' ki headache liye Factory se pointer maanga
    PaymentMethod* cartPayment = PaymentFactory::createPaymentObject(userChoice);

    if (cartPayment != nullptr) {
        cartPayment->pay(cartAmount); // Seedha payment chal gayi!
    }

    delete cartPayment; // Kaam khatam, memory saaf
}
// 📁 RechargeScreen.cpp ke andar ka logic
void handleRechargePayment(string userChoice, int rechargeAmount) {
    cout << "[📱 Recharge Screen] Processing Mobile Recharge..." << endl;

    // STEP 1 & 3: Suresh ne bhi bina 'new' ki tension liye usi Factory ko order diya
    PaymentMethod* rechargePayment = PaymentFactory::createPaymentObject(userChoice);

    if (rechargePayment != nullptr) {
        rechargePayment->pay(rechargeAmount); // Seedha payment chal gayi!
    }

    delete rechargePayment; // Kaam khatam, memory saaf
}

int main() {
    // User ne screen par select kiya "UPI"
    string userChoice = "UPI"; 
    int billAmount = 500;

    // STEP 1 & 3: Single line call. Factory se ready-made pointer mil gaya!
    PaymentMethod* myPayment = PaymentFactory::createPaymentObject(userChoice);

    // Client ne seedha process chalaya
    if (myPayment != nullptr) {
        myPayment->pay(billAmount); // Output: UPI Pin Maanga... Rs.500 kat gaya!
    }

    delete myPayment; // Memory saaf
    return 0;
}

