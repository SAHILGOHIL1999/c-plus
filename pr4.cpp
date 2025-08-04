#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Base Account Class
class BankAccount {
protected:
    string accountID;
    string holderName;
    double currentBalance;

public:
    // Constructor
    BankAccount(string id = "", string name = "", double balance = 0.0) {
        accountID = id;
        holderName = name;
        currentBalance = balance;
    }

    // Virtual destructor
    virtual ~BankAccount() {}

    // Getters
    string getAccountID() const { return accountID; }
    string getHolderName() const { return holderName; }
    double getCurrentBalance() const { return currentBalance; }

    // Setters
    void setAccountID(string id) { accountID = id; }
    void setHolderName(string name) { holderName = name; }

    // Virtual methods for polymorphism
    virtual void depositMoney(double amount) {
        if (amount > 0) {
            currentBalance += amount;
            cout << "Deposited: $" << fixed << setprecision(2) << amount << endl;
            cout << "New Balance: $" << fixed << setprecision(2) << currentBalance << endl;
        } else {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    virtual void withdrawMoney(double amount) {
        if (amount > 0 && amount <= currentBalance) {
            currentBalance -= amount;
            cout << "Withdrawn: $" << fixed << setprecision(2) << amount << endl;
            cout << "Remaining Balance: $" << fixed << setprecision(2) << currentBalance << endl;
        } else {
            cout << "Insufficient balance or invalid amount!" << endl;
        }
    }

    virtual void displayAccountDetails() {
        cout << "Account ID: " << accountID << endl;
        cout << "Account Holder: " << holderName << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << currentBalance << endl;
    }

    virtual double calculateInterest() { return 0.0; }
};

// Derived Class: SavingsAccount
class SavingsAccount : public BankAccount {
private:
    double interestPercentage;

public:
    SavingsAccount(string id = "", string name = "", double balance = 0.0, double rate = 0.0)
        : BankAccount(id, name, balance) {
        interestPercentage = rate;
    }

    double getInterestPercentage() const { return interestPercentage; }
    void setInterestPercentage(double rate) { interestPercentage = rate; }

    double calculateInterest() override {
        double interest = currentBalance * (interestPercentage / 100);
        return interest;
    }

    void displayAccountDetails() override {
        cout << "\n=== SAVINGS ACCOUNT DETAILS ===" << endl;
        BankAccount::displayAccountDetails();
        cout << "Interest Rate: " << interestPercentage << "%" << endl;
        cout << "Calculated Interest: $" << fixed << setprecision(2) << calculateInterest() << endl;
    }
};

// Derived Class: CheckingAccount
class CheckingAccount : public BankAccount {
private:
    double overdraftThreshold;

public:
    CheckingAccount(string id = "", string name = "", double balance = 0.0, double limit = 0.0)
        : BankAccount(id, name, balance) {
        overdraftThreshold = limit;
    }

    double getOverdraftThreshold() const { return overdraftThreshold; }
    void setOverdraftThreshold(double limit) { overdraftThreshold = limit; }

    bool checkOverdraftStatus(double amount) {
        return (amount > (currentBalance + overdraftThreshold));
    }

    void withdrawMoney(double amount) override {
        if (amount > 0) {
            if (checkOverdraftStatus(amount)) {
                cout << "Withdrawal exceeds overdraft limit!" << endl;
                cout << "Available: $" << fixed << setprecision(2) 
                     << (currentBalance + overdraftThreshold) << endl;
            } else {
                currentBalance -= amount;
                cout << "Withdrawn: $" << fixed << setprecision(2) << amount << endl;
                cout << "New Balance: $" << fixed << setprecision(2) << currentBalance << endl;
            }
        } else {
            cout << "Invalid withdrawal amount!" << endl;
        }
    }

    void displayAccountDetails() override {
        cout << "\n=== CHECKING ACCOUNT DETAILS ===" << endl;
        BankAccount::displayAccountDetails();
        cout << "Overdraft Limit: $" << fixed << setprecision(2) << overdraftThreshold << endl;
    }
};

// Derived Class: FixedDepositAccount
class FixedDepositAccount : public BankAccount {
private:
    int depositTermMonths;
    double fdInterestRate;

public:
    FixedDepositAccount(string id = "", string name = "", double balance = 0.0, 
                       int term = 0, double rate = 0.0)
        : BankAccount(id, name, balance) {
        depositTermMonths = term;
        fdInterestRate = rate;
    }

    int getDepositTermMonths() const { return depositTermMonths; }
    double getFdInterestRate() const { return fdInterestRate; }
    void setDepositTermMonths(int term) { depositTermMonths = term; }
    void setFdInterestRate(double rate) { fdInterestRate = rate; }

    double calculateInterest() override {
        double yearlyInterest = currentBalance * (fdInterestRate / 100);
        double monthlyInterest = yearlyInterest / 12;
        return monthlyInterest * depositTermMonths;
    }

    void withdrawMoney(double amount) override {
        cout << "Withdrawal not allowed from Fixed Deposit before maturity!" << endl;
    }

    void displayAccountDetails() override {
        cout << "\n=== FIXED DEPOSIT ACCOUNT DETAILS ===" << endl;
        BankAccount::displayAccountDetails();
        cout << "Deposit Term: " << depositTermMonths << " months" << endl;
        cout << "FD Interest Rate: " << fdInterestRate << "%" << endl;
        cout << "Maturity Amount: $" << fixed << setprecision(2) 
             << (currentBalance + calculateInterest()) << endl;
    }
};

// Banking System Manager
class BankingSystem {
private:
    BankAccount* accountsList[50];
    int totalAccounts;

public:
    BankingSystem() {
        totalAccounts = 0;
        for(int i = 0; i < 50; i++) {
            accountsList[i] = nullptr;
        }
    }

    ~BankingSystem() {
        for(int i = 0; i < totalAccounts; i++) {
            delete accountsList[i];
        }
    }

    void createNewAccount() {
        if(totalAccounts >= 50) {
            cout << "Maximum account limit reached!" << endl;
            return;
        }

        int accountType;
        string id, name;
        double initialBalance;

        cout << "\n=== Account Creation ===" << endl;
        cout << "1. Savings Account" << endl;
        cout << "2. Checking Account" << endl;
        cout << "3. Fixed Deposit Account" << endl;
        cout << "Select account type: ";
        cin >> accountType;

        cout << "Enter Account ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Initial Balance: $";
        cin >> initialBalance;

        switch(accountType) {
            case 1: {
                double rate;
                cout << "Enter Interest Rate (%): ";
                cin >> rate;
                accountsList[totalAccounts] = new SavingsAccount(id, name, initialBalance, rate);
                break;
            }
            case 2: {
                double limit;
                cout << "Enter Overdraft Limit: $";
                cin >> limit;
                accountsList[totalAccounts] = new CheckingAccount(id, name, initialBalance, limit);
                break;
            }
            case 3: {
                int term;
                double rate;
                cout << "Enter Deposit Term (months): ";
                cin >> term;
                cout << "Enter FD Interest Rate (%): ";
                cin >> rate;
                accountsList[totalAccounts] = new FixedDepositAccount(id, name, initialBalance, term, rate);
                break;
            }
            default:
                cout << "Invalid account type!" << endl;
                return;
        }

        totalAccounts++;
        cout << "Account created successfully!" << endl;
    }

    void performTransaction() {
        if(totalAccounts == 0) {
            cout << "No accounts available!" << endl;
            return;
        }

        string accountID;
        cout << "Enter Account ID: ";
        cin >> accountID;

        BankAccount* account = findAccount(accountID);
        if(account == nullptr) {
            cout << "Account not found!" << endl;
            return;
        }

        int transactionType;
        double amount;

        cout << "\n=== Transaction Menu ===" << endl;
        cout << "1. Deposit Money" << endl;
        cout << "2. Withdraw Money" << endl;
        cout << "3. Check Balance" << endl;
        cout << "4. Calculate Interest" << endl;
        cout << "Select transaction: ";
        cin >> transactionType;

        switch(transactionType) {
            case 1:
                cout << "Enter deposit amount: $";
                cin >> amount;
                account->depositMoney(amount);
                break;
            case 2:
                cout << "Enter withdrawal amount: $";
                cin >> amount;
                account->withdrawMoney(amount);
                break;
            case 3:
                cout << "Current Balance: $" << fixed << setprecision(2) 
                     << account->getCurrentBalance() << endl;
                break;
            case 4:
                cout << "Calculated Interest: $" << fixed << setprecision(2) 
                     << account->calculateInterest() << endl;
                break;
            default:
                cout << "Invalid transaction type!" << endl;
        }
    }

    void displayAllAccounts() {
        if(totalAccounts == 0) {
            cout << "No accounts in the system!" << endl;
            return;
        }

        cout << "\n=== ALL BANK ACCOUNTS ===" << endl;
        for(int i = 0; i < totalAccounts; i++) {
            cout << "\nAccount " << (i + 1) << ":" << endl;
            accountsList[i]->displayAccountDetails();
            cout << "--------------------------------" << endl;
        }
    }

    BankAccount* findAccount(string accountID) {
        for(int i = 0; i < totalAccounts; i++) {
            if(accountsList[i]->getAccountID() == accountID) {
                return accountsList[i];
            }
        }
        return nullptr;
    }

    void demonstratePolymorphism() {
        cout << "\n=== POLYMORPHISM DEMONSTRATION ===" << endl;
        cout << "Calculating interest for all accounts..." << endl;
        
        for(int i = 0; i < totalAccounts; i++) {
            cout << "Account " << accountsList[i]->getAccountID() 
                 << " - Interest: $" << fixed << setprecision(2) 
                 << accountsList[i]->calculateInterest() << endl;
        }
    }
};

int main() {
    BankingSystem bank;
    int menuChoice;

    cout << "*** WELCOME TO DIGITAL BANKING SYSTEM ***" << endl;

    do {
        cout << "\n=== MAIN BANKING MENU ===" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Perform Transaction" << endl;
        cout << "3. Display All Accounts" << endl;
        cout << "4. Demonstrate Polymorphism" << endl;
        cout << "5. Exit Banking System" << endl;
        cout << "Enter your choice: ";
        cin >> menuChoice;

        switch(menuChoice) {
            case 1:
                bank.createNewAccount();
                break;
            case 2:
                bank.performTransaction();
                break;
            case 3:
                bank.displayAllAccounts();
                break;
            case 4:
                bank.demonstratePolymorphism();
                break;
            case 5:
                cout << "Thank you for banking with us!" << endl;
                break;
            default:
                cout << "Invalid choice! Please select 1-5." << endl;
        }
    } while(menuChoice != 5);

    return 0;
}