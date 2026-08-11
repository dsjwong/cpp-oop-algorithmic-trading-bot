# Algorithmic Trading Bot (C++ OOP)

An object-oriented algorithmic trading simulator implementing multiple strategy patterns (mean reversion, trend following, weighted trend following) operating on a simulated market with price history.

## Overview

Simulates a live trading environment where a `TradingBot` executes buy/sell/hold decisions based on pluggable `Strategy` implementations. The Market feeds price data to the bot, and each strategy analyses that data to generate trading signals.

## Tech Stack

- **Language:** C++17
- **Concepts:** OOP, strategy pattern, inheritance, polymorphism
- **Build:** g++ (see note below — the checked-in Makefile currently has no rules)

## Architecture

```
Strategy (abstract base)
├── MeanReversionStrategy     — Buy when price dips below rolling mean, sell when above
├── TrendFollowingStrategy    — Buy on upward momentum, sell on downward
└── WeightedTrendFollowingStrategy — Trend following with exponential weighting

Market       — Generates/stores price history, feeds data to strategies
TradingBot   — Owns a Strategy*, calls strategy->decide() each tick
Utils        — Helper functions (moving average, EMA, signal formatting)
```

## Project Structure

```
cpp-oop-algorithmic-trading-bot/
├── main.cpp
├── Market.h / Market.cpp
├── Strategy.h / Strategy.cpp
├── MeanReversionStrategy.h / MeanReversionStrategy.cpp
├── TrendFollowingStrategy.h / TrendFollowingStrategy.cpp
├── WeightedTrendFollowingStrategy.h / WeightedTrendFollowingStrategy.cpp
├── TradingBot.h / TradingBot.cpp
├── Utils.h / Utils.cpp
└── Makefile
```

## How to Build & Run

Requires a C++17-compatible compiler (GCC 9+ or Clang 10+). No external libraries required — standard library only.

```bash
g++ -std=c++17 -O2 -Wall -o trading_bot main.cpp Market.cpp Strategy.cpp MeanReversionStrategy.cpp TrendFollowingStrategy.cpp WeightedTrendFollowingStrategy.cpp TradingBot.cpp Utils.cpp
./trading_bot
```

> **Note:** the `Makefile` in this repository currently has no build rules (0 bytes), so `make` fails with `No targets. Stop.` Use the g++ command above until the Makefile is filled in.

## Key Design Patterns

- **Strategy Pattern:** `TradingBot` holds a `Strategy*` — swap strategies at runtime without changing the bot
- **Polymorphism:** All strategies override a common `decide(priceHistory)` virtual method
- **Separation of concerns:** Market, Strategy, and Bot are fully decoupled

## Strategies

| Strategy | Signal logic |
|----------|-------------|
| Mean Reversion | Price < mean - σ → BUY; Price > mean + σ → SELL |
| Trend Following | Consecutive up-ticks → BUY; consecutive down-ticks → SELL |
| Weighted Trend | As above but recent prices weighted more heavily via EMA |
