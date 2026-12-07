#ifndef TRADING_SYSTEM_H
#define TRADING_SYSTEM_H

#include "Stock.h"
#include "Transaction.h"

#include <map>
#include <string>
#include <vector>

class TradingSystem {
private:
    double balance;
    std::vector<Stock> stocks;
    std::map<std::string, int> portfolio;
    std::vector<Transaction> transactions;

    Stock* findStock(const std::string& symbol);
    void saveTransaction(const Transaction& transaction);

public:
    TradingSystem();

    void showStocks() const;
    void buyStock();
    void sellStock();
    void showPortfolio() const;
    void showTransactionHistory() const;
    void showBalance() const;
};

#endif
