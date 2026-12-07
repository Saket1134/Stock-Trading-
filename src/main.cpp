#include "TradingSystem.h"

#include <iostream>
#include <limits>

int main() {
    TradingSystem tradingSystem;
    int choice = 0;

    std::cout << "====================================\n";
    std::cout << "       STOCK TRADING SIMULATOR      \n";
    std::cout << "        C++ Virtual Trading         \n";
    std::cout << "====================================\n";

    do {
        std::cout << "\n1. View available stocks\n"
                  << "2. Buy stocks\n"
                  << "3. Sell stocks\n"
                  << "4. View portfolio\n"
                  << "5. View transaction history\n"
                  << "6. View wallet balance\n"
                  << "0. Exit\n"
                  << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Please enter a valid number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: tradingSystem.showStocks(); break;
            case 2: tradingSystem.buyStock(); break;
            case 3: tradingSystem.sellStock(); break;
            case 4: tradingSystem.showPortfolio(); break;
            case 5: tradingSystem.showTransactionHistory(); break;
            case 6: tradingSystem.showBalance(); break;
            case 0: std::cout << "Thank you for using the simulator!\n"; break;
            default: std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
