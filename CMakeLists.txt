cmake_minimum_required(VERSION 3.16)
project(StockTradingSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(stock_trading_simulator
    src/main.cpp
    src/TradingSystem.cpp
)

target_include_directories(stock_trading_simulator PRIVATE include)
