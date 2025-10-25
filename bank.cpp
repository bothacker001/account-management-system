#include <iostream>
#include <string>
using namespace std;

class Account
{
protected:
    string name;
    int accNumber;
    double balance;

public:
    Account(string n, int a, double b)
    {
        name = n;
        accNumber = a;
        balance = b;
    }

    virtual void deposit(double amount)
    {
        balance += amount;
        cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
    }

    virtual void withdraw(double amount)
    {
        if (amount > balance)
            cout << "Insufficient balance!" << endl;
        else
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    void checkBalance() const
    {
        cout << "Account Holder: " << name << endl;
        cout << "Account Number: " << accNumber << endl;
        cout << "Current Balance: " << balance << endl;
    }

    virtual void accountType()
    {
        cout << "General Account" << endl;
    }
};

class SavingAccount : public Account
{
    double interestRate;

public:
    SavingAccount(string n, int a, double b, double rate)
        : Account(n, a, b), interestRate(rate) {}

    void addInterest()
    {
        double interest = balance * interestRate / 100;
        balance += interest;
        cout << "Interest added: " << interest << " | New Balance: " << balance << endl;
    }

    void accountType() override
    {
        cout << "Saving Account" << endl;
    }
};

class CurrentAccount : public Account
{
    double overdraftLimit;

public:
    CurrentAccount(string n, int a, double b, double limit)
        : Account(n, a, b), overdraftLimit(limit) {}

    void withdraw(double amount) override
    {
        if (amount > balance + overdraftLimit)
            cout << "Overdraft limit exceeded!" << endl;
        else
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | New Balance: " << balance << endl;
        }
    }

    void accountType() override
    {
        cout << "Current Account" << endl;
    }
};

int main()
{
    int choice;
    SavingAccount s1("Rahul", 101, 5000, 5.0);
    CurrentAccount c1("Priya", 102, 3000, 2000);

    Account *acc = nullptr;

    cout << "===== Bank Management System =====" << endl;
    cout << "1. Saving Account\n2. Current Account\nEnter your choice: ";
    cin >> choice;

    if (choice == 1)
        acc = &s1;
    else if (choice == 2)
        acc = &c1;
    else
    {
        cout << "Invalid choice!" << endl;
        return 0;
    }

    int op;
    double amount;
    do
    {
        cout << "\n1. Deposit\n2. Withdraw\n3. Check Balance\n4. Account Type\n5. Add Interest (Saving only)\n0. Exit\nEnter your option: ";
        cin >> op;

        switch (op)
        {
        case 1:
            cout << "Enter amount to deposit: ";
            cin >> amount;
            acc->deposit(amount);
            break;
        case 2:
            cout << "Enter amount to withdraw: ";
            cin >> amount;
            acc->withdraw(amount);
            break;
        case 3:
            acc->checkBalance();
            break;
        case 4:
            acc->accountType();
            break;
        case 5:
            if (choice == 1)
                s1.addInterest();
            else
                cout << "Option only for Saving Account!" << endl;
            break;
        case 0:
            cout << "Thank you for banking with us!" << endl;
            break;
        default:
            cout << "Invalid option!" << endl;
        }

    } while (op != 0);

    return 0;
}