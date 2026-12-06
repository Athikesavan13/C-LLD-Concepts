// A Postcondition must be statisfied after a method is executed.
// Sub classes can strengthen the Postcondition but cannot weaken it.
#include <iostream>
using namespace std;

class Parent {
public:
    virtual bool processPayment(int amount) {
        cout << "Payment processed" << endl;
        return true;
    }
};

class Child : public Parent {
public:
    bool processPayment(int amount) override {
        cout << "Payment failed" << endl;
        return false;  // Weaker guarantee!
    }
};

int main() {
    Parent* obj = new Child();

    bool result = obj->processPayment(1000);

    cout << "Payment status: " << result << endl;

    delete obj;
}