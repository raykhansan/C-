#include <iostream>
using namespace std;

class BankAccount {
private:
    double balance;  // Data is hidden

public:
    // Constructor
    BankAccount(double initialBalance) {
        if (initialBalance > 0)
            balance = initialBalance;
        else
            balance = 0;
    }

    // Getter method
    double getBalance() {
        return balance;
    }

    // Setter method
    void deposit(double amount) {
        if (amount > 0)
            balance += amount;
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance)
            balance -= amount;
    }
};

int main() {
    BankAccount account(1000);
    account.deposit(500);
    account.withdraw(200);
    cout << "Current balance: $" << account.getBalance() << endl;

    return 0;
}
