// Daniel Castillo  MCSCI-272
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>
#include <vector>           // added for transaction history
#include "Transaction.h"    // added for Transaction type

class BankAccount {
private:
    std::string accountNumber;     // unique account id
    std::string accountHolderName; // name of account owner
    double* balance;               // pointer to balance

    // log of deposits/withdrawals
    std::vector<Transaction> transactionHistory;

public:
    // Rule of Three
    BankAccount();
    BankAccount(const std::string& acctNum, const std::string& holder, double initialBalance = 0.0);
    BankAccount(const BankAccount& other);
    BankAccount& operator=(const BankAccount& other);
    virtual ~BankAccount();

    // Accessors & Mutator
    std::string getAccountNumber() const;
    std::string getAccountHolderName() const;
    double getBalance() const;
    void setAccountHolderName(const std::string& newName);

    // Core actions
    void deposit(double amount);
    virtual bool withdraw(double amount);

    // Operators
    BankAccount& operator+=(double amount);
    BankAccount& operator-=(double amount);
    bool operator==(const BankAccount& other) const;
    bool operator<(const BankAccount& other) const;
    bool operator>(const BankAccount& other) const;

    // Static utilities
    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput();

    // print the simple transaction history
    void printHistory() const;

protected:
    // small helpers for derived classes
    void addToBalance(double amount);
    bool subtractFromBalance(double amount);

private:
    // helper to create a timestamp string for logging
    static std::string makeTimestamp();
};

#endif