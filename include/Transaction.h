#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

struct Transaction {
    std::string type;
    std::string symbol;
    int quantity;
    double price;
};

#endif
