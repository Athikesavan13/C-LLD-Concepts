

//class invariance of parent should not be broken by child class
// Hence child class can either maintain or strengrhen the inveariant 
// but child should not nver weaken it

// Inavriance Balamce cannot be neagitve
#include <iostream>
#include <stdexcept>

using namespace std;

class BankAccount {
protected:
    double balance;

public:
    BankAccount(double b) {
        if (b < 0) {
            throw invalid_argument("Balance can't be negative");
        }
        balance = b;
    }

    virtual ~BankAccount() = default;

    virtual void withdraw(double amount) {
        if (balance - amount < 0) {
            throw runtime_error("Insufficient Funds");
        }
        balance -= amount;
        cout << "Amount Withdrawn. Remaining Balance is " << balance << endl;
    }
};

// Example of breaking invariant (violates Liskov Substitution Principle)
class CheatAccount : public BankAccount {
public:
    CheatAccount(double b) : BankAccount(b) {}

    void withdraw(double amount) override {
        balance -= amount;
        cout << "Brakes removed. Balance can be negative: " << balance << endl;
    }
};

// Minimum Balance reinforced
class CurrentAccount : public BankAccount {
private:
    double minBalance;

public:
    CurrentAccount(double b, double minBal) : BankAccount(b), minBalance(minBal) {
        if (b < minBal) {
            throw invalid_argument("Initial balance cannot be less than MAB");
        }
    }

    void withdraw(double amount) override {
        if (balance - amount < minBalance) {
            throw runtime_error("MAB should be maintained");
        }
        balance -= amount;
        cout << "Brakes reinforced as MAB. Balance: " << balance << endl;
    }
};

int main() {
    try {
        BankAccount* bankAcc = new BankAccount(1000);
        bankAcc->withdraw(10000);
        delete bankAcc;
    } catch (const exception& e) {
        cout << "BankAccount Error: " << e.what() << endl;
    }

    BankAccount* cheat = new CheatAccount(1000);
    cheat->withdraw(10000); // Succeeds, breaking the parent's invariant
    delete cheat;

    try {
        BankAccount* mabacc = new CurrentAccount(1000, 500);
        mabacc->withdraw(600); // Throws because 1000 - 600 < 500
        delete mabacc;
    } catch (const exception& e) {
        cout << "CurrentAccount Error: " << e.what() << endl;
    }

    return 0;
}
