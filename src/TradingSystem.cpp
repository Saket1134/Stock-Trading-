#include "TradingSystem.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>

TradingSystem::TradingSystem() : balance(100000.0) {
    // Sample prices are fixed for this educational simulator.
    stocks = {
        {"Reliance Industries", "REL", 1200.0},
        {"Tata Consultancy Services", "TCS", 3500.0},
        {"Infosys", "INFY", 1500.0},
        {"HDFC Bank", "HDFC", 1700.0}
    };
}

Stock* TradingSystem::findStock(const std::string& symbol) {
    for (auto& stock : stocks) {
        if (stock.symbol == symbol) {
            return &stock;
        }
    }
    return nullptr;
}

void TradingSystem::showStocks() const {
    std::cout << "\n--- AVAILABLE STOCKS ---\n";
    std::cout << std::left << std::setw(25) << "Company"
              << std::setw(10) << "Symbol" << "Price (INR)\n";
    for (const auto& stock : stocks) {
        std::cout << std::left << std::setw(25) << stock.name
                  << std::setw(10) << stock.symbol
                  << std::fixed << std::setprecision(2) << stock.price << '\n';
    }
}

void TradingSystem::showBalance() const {
    std::cout << "\nAvailable balance: Rs. "
              << std::fixed << std::setprecision(2) << balance << '\n';
}

void TradingSystem::buyStock() {
    std::string symbol;
    int quantity;

    std::cout << "Enter stock symbol: ";
    std::cin >> symbol;
    Stock* stock = findStock(symbol);

    if (stock == nullptr) {
        std::cout << "Stock not found. Please check the symbol.\n";
        return;
    }

    std::cout << "Enter quantity: ";
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cout << "Quantity must be a positive whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    const double total = stock->price * quantity;
    if (total > balance) {
        std::cout << "Insufficient balance. Required: Rs. " << total << '\n';
        return;
    }

    balance -= total;
    portfolio[symbol] += quantity;

    Transaction transaction{"BUY", symbol, quantity, stock->price};
    transactions.push_back(transaction);
    saveTransaction(transaction);

    std::cout << "Purchase successful. Total: Rs. " << total << '\n';
    showBalance();
}

void TradingSystem::sellStock() {
    std::string symbol;
    int quantity;

    std::cout << "Enter stock symbol: ";
    std::cin >> symbol;

    auto holding = portfolio.find(symbol);
    if (holding == portfolio.end() || holding->second == 0) {
        std::cout << "You do not own this stock.\n";
        return;
    }

    std::cout << "You own " << holding->second << " shares. Enter quantity to sell: ";
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cout << "Quantity must be a positive whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    if (quantity > holding->second) {
        std::cout << "You cannot sell more shares than you own.\n";
        return;
    }

    Stock* stock = findStock(symbol);
    if (stock == nullptr) {
        std::cout << "Stock not found.\n";
        return;
    }

    const double total = stock->price * quantity;
    balance += total;
    holding->second -= quantity;

    Transaction transaction{"SELL", symbol, quantity, stock->price};
    transactions.push_back(transaction);
    saveTransaction(transaction);

    std::cout << "Sale successful. Amount received: Rs. " << total << '\n';
    showBalance();
}

void TradingSystem::showPortfolio() const {
    std::cout << "\n--- YOUR PORTFOLIO ---\n";
    bool hasShares = false;

    for (const auto& holding : portfolio) {
        if (holding.second > 0) {
            hasShares = true;
            const Stock* stock = nullptr;
            for (const auto& item : stocks) {
                if (item.symbol == holding.first) {
                    stock = &item;
                    break;
                }
            }
            if (stock != nullptr) {
                std::cout << stock->name << " (" << holding.first << "): "
                          << holding.second << " shares | Value: Rs. "
                          << stock->price * holding.second << '\n';
            }
        }
    }

    if (!hasShares) {
        std::cout << "Your portfolio is empty.\n";
    }
}

void TradingSystem::showTransactionHistory() const {
    std::cout << "\n--- TRANSACTION HISTORY (THIS SESSION) ---\n";
    if (transactions.empty()) {
        std::cout << "No transactions yet.\n";
        return;
    }

    for (const auto& transaction : transactions) {
        std::cout << transaction.type << " "
                  << transaction.symbol << " | Quantity: "
                  << transaction.quantity << " | Price: Rs. "
                  << transaction.price << '\n';
    }

    std::cout << "\nAll transactions are also appended to data/transactions.txt.\n";
}

void TradingSystem::saveTransaction(const Transaction& transaction) {
    std::ofstream file("data/transactions.txt", std::ios::app);
    if (file) {
        file << transaction.type << ','
             << transaction.symbol << ','
             << transaction.quantity << ','
             << transaction.price << '\n';
    } else {
        std::cerr << "Warning: Could not write transaction file.\n";
    }
}
