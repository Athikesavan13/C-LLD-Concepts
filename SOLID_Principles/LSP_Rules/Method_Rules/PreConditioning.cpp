
// A Precondition must be statisfied before a method can be executed.
// Sub classes can weaken the precondition but cannot strengthen it.
#include <iostream>
#include <stdexcept>
using namespace std;

class Parent {
public:
    virtual void withdraw(int amount) {
        if (amount <= 0)
            throw invalid_argument("Invalid amount");

        cout << "Withdrawn: " << amount << endl;
    }
};

class Child : public Parent {
public:
    void withdraw(int amount) override {
        // Additional restriction!
        if (amount < 100)
            throw invalid_argument("Minimum withdrawal is 100");

        cout << "Child withdrawn: " << amount << endl;
    }
};

int main() {
    Parent* obj = new Child();

    obj->withdraw(50);  // Parent accepts, Child rejects!

    delete obj;
}