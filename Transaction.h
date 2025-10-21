// Daniel Castillo  MCSCI-272
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

struct Transaction {
    string type;      // "deposit" or "withdraw"
    double amount;    // positive numbers
    string timestamp; // simple date/time string

    Transaction(const string& t, double a, const string& ts)
        : type(t), amount(a), timestamp(ts) {}
};

#endif