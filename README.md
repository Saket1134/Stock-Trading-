# Stock Trading Simulator (C++)

A beginner-friendly console application that simulates buying and selling shares using virtual money. It does not connect to a real stock exchange and does not use live market prices.

## Features

- View a small list of sample stocks and fixed sample prices.
- Start with a virtual wallet balance of Rs. 100,000.
- Buy shares after validating the symbol, quantity and available balance.
- Sell shares only when they are present in the portfolio.
- View current holdings and wallet balance.
- View transactions from the current run.
- Append transactions to `data/transactions.txt`.

## Requirements

- A C++17 compiler (Apple Clang on macOS works).
- CMake 3.16 or newer (optional; direct compiler command is also provided).

## Run on macOS / Linux

Open Terminal in the project folder and run:

```bash
clang++ -std=c++17 -I include src/main.cpp src/TradingSystem.cpp -o stock_trading_simulator
./stock_trading_simulator
```

Alternatively, using CMake:

```bash
cmake -S . -B build
cmake --build build
./build/stock_trading_simulator
```

## Notes

- Stock prices are fixed sample values for learning.
- The wallet and portfolio reset when the application restarts.
- Transaction records are appended to `data/transactions.txt`.
- This is an educational simulation, not investment software.

## Concepts demonstrated

C++ classes and structs, constructors, vectors, maps, pointers, functions, input validation, file handling and basic object-oriented design.
