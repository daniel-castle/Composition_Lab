// Daniel Castillo  MCSCI-272
#include "BankAccount.h"
#include <iostream>
#include <limits>
#include <ctime>      // for timestamp
#include <iomanip>    // for formatting
#include <sstream>    // for string stream
using namespace std;

// Rule of Three
BankAccount::BankAccount()
    : accountNumber(""), accountHolderName(""), balance(new double(0.0)) {}

BankAccount::BankAccount(const string& acctNum, const string& holder, double initialBalance)
    : accountNumber(acctNum), accountHolderName(holder), balance(new double(0.0)) {

    if (initialBalance < 0.0) {
        cout << "[Error] Initial balance cannot be negative.\n";
        *balance = 0.0;
    } else {
        *balance = initialBalance;
    }
}

// Copy constructor
BankAccount::BankAccount(const BankAccount& other)
    : accountNumber(other.accountNumber),
      accountHolderName(other.accountHolderName),
      balance(new double(*other.balance)),
      transactionHistory(other.transactionHistory) {}

// Copy assignment
BankAccount& BankAccount::operator=(const BankAccount& other) {
    if (this != &other) {
        accountNumber = other.accountNumber;
        accountHolderName = other.accountHolderName;
        *balance = *other.balance;
        transactionHistory = other.transactionHistory;
    }
    return *this;
}

// Destructor
BankAccount::~BankAccount() {
    delete balance;
    balance = nullptr;
}

// Accessors / Mutator
string BankAccount::getAccountNumber() const { return accountNumber; }
string BankAccount::getAccountHolderName() const { return accountHolderName; }
double BankAccount::getBalance() const { return *balance; }

void BankAccount::setAccountHolderName(const string& newName) {
    if (newName.empty()) {
        cout << "[Error] Name cannot be empty.\n";
        return;
    }
    accountHolderName = newName;
}

// Protected helpers
void BankAccount::addToBalance(double amount) { *balance += amount; }

bool BankAccount::subtractFromBalance(double amount) {
    if (amount > *balance) return false;
    *balance -= amount;
    return true;
}

// Build a simple timestamp "YYYY-MM-DD HH:MM:SS"
string BankAccount::makeTimestamp() {
    time_t now = time(nullptr);
    tm* lt = localtime(&now);
    ostringstream os;
    os << (1900 + lt->tm_year) << "-"
       << setw(2) << setfill('0') << (1 + lt->tm_mon) << "-"
       << setw(2) << setfill('0') << lt->tm_mday << " "
       << setw(2) << setfill('0') << lt->tm_hour << ":"
       << setw(2) << setfill('0') << lt->tm_min  << ":"
       << setw(2) << setfill('0') << lt->tm_sec;
    return os.str();
}

// Core actions

void BankAccount::deposit(double amount) {
    if (amount <= 0.0) {
        cout << "[Error] Deposit must be positive.\n";
        return;
    }
    addToBalance(amount);
    transactionHistory.emplace_back("deposit", amount, makeTimestamp());
}

bool BankAccount::withdraw(double amount) {
    if (amount <= 0.0) {
        cout << "[Error] Withdrawal must be positive.\n";
        return false;
    }
    if (!subtractFromBalance(amount)) {
        cout << "[Error] Insufficient funds.\n";
        return false;
    }
    transactionHistory.emplace_back("withdraw", amount, makeTimestamp());
    return true;
}

// Operator Overloads

BankAccount& BankAccount::operator+=(double amount) { deposit(amount); return *this; }
BankAccount& BankAccount::operator-=(double amount) { withdraw(amount); return *this; }

// Comparisons
bool BankAccount::operator==(const BankAccount& other) const {
    return accountNumber == other.accountNumber;
}
bool BankAccount::operator<(const BankAccount& other) const {
    return *balance < *other.balance;
}
bool BankAccount::operator>(const BankAccount& other) const {
    return *balance > *other.balance;
}

// Static utilities
void BankAccount::printAccount(const BankAccount& a) {
    cout << "====================\n";
    cout << "Account #: " << a.accountNumber << '\n';
    cout << "Holder  : " << a.accountHolderName << '\n';
    cout << "Balance : $" << a.getBalance() << '\n';
    cout << "====================\n";
}

BankAccount BankAccount::createAccountFromInput() {
    string acct, name;
    double initial = 0.0;

    cout << "Enter new account number: ";
    getline(cin, acct);

    cout << "Enter account holder name: ";
    getline(cin, name);

    cout << "Enter initial balance (>= 0): ";
    if (!(cin >> initial)) {
        cout << "[Error] Invalid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        initial = 0.0;
    } else if (initial < 0.0) {
        cout << "[Error] Initial balance cannot be negative.\n";
        initial = 0.0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return BankAccount(acct, name, initial);
}

// Show transaction history
void BankAccount::printHistory() const {
    if (transactionHistory.empty()) {
        cout << "(No transactions)\n";
        return;
    }
    cout << "---- Transaction History for #" << accountNumber << " ----\n";
    for (const auto& t : transactionHistory) {
        cout << t.timestamp << " | " << t.type << " | $" << t.amount << '\n';
    }
    cout << "---------------------------------------------\n";
}