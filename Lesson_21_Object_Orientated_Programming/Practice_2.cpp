
#include <iostream>
#include <string>

using namespace std;

class bankAccount
{
private:
    long double balance;
    int accountNumber;
    string accountHolder;

public:
    // Constructor
    bankAccount(int number, string name, long double initialBalance = 0)
        : balance(initialBalance),
          accountNumber(number),
          accountHolder(name) {}

    // Deposit money
    bool deposit(long double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid deposit amount!" << endl;
            return false;
        }

        balance += amount;
        return true;
    }

    // Withdraw money
    bool withdraw(long double amount)
    {
        if (amount <= 0 || amount > balance)
        {
            cout << "Invalid withdrawal amount!" << endl;
            return false;
        }

        balance -= amount;
        return true;
    }

    // Deposit money with method chaining
    bankAccount& depositChained(long double amount)
    {
        deposit(amount);
        return *this;
    }

    // Check current balance
    long double checkBalance() const
    {
        return balance;
    }

    // Print account information
    void printInfo() const
    {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Balance: " << balance << endl;
    }
};

int main()
{
    bankAccount account(123456, "John", 1000000);

    // Deposit money
    if (account.deposit(500000))
        cout << "Deposit successful!" << endl;

    // Method chaining
    account.depositChained(200000)
           .depositChained(300000);

    // Withdraw money
    if (account.withdraw(500000))
        cout << "Withdrawal successful!" << endl;

    cout << "\nAccount Information:\n";
    account.printInfo();

    cout << "\nCurrent Balance: "
         << account.checkBalance() << endl;

    return 0;
}