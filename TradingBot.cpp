#include "TradingBot.h"
#include <limits>

TradingBot::TradingBot(Market *market, int initialCapacity)
{
    this->market = market;
    this->strategyCapacity = initialCapacity;
    this->strategyCount = 0;
    
    this->availableStrategies = new Strategy*[initialCapacity];
    for (int i = 0; i < initialCapacity; i++) {
        availableStrategies[i] = nullptr;
    }
}

TradingBot::~TradingBot()
{
    for (int i = 0; i < strategyCount; i++) {
        delete availableStrategies[i];
    }
    
    delete[] availableStrategies;
}

void TradingBot::addStrategy(Strategy *strategy)
{
    if (strategyCount >= strategyCapacity) {
        int newCapacity = strategyCapacity * 2;
        
        Strategy **newStrategies = new Strategy*[newCapacity];
        
        for (int i = 0; i < strategyCount; i++) {
            newStrategies[i] = availableStrategies[i];
        }
        
        for (int i = strategyCount; i < newCapacity; i++) {
            newStrategies[i] = nullptr;
        }
        
        delete[] availableStrategies;
        
        availableStrategies = newStrategies;
        strategyCapacity = newCapacity;
    }
    
    availableStrategies[strategyCount++] = strategy;
}

SimulationResult TradingBot::runSimulation()
{
    SimulationResult bestResult;
    int numTradingDays = market->getNumTradingDays();
    int startDay = numTradingDays - EVALUATION_WINDOW - 1;  
    
    for (int i = 0; i < strategyCount; i++) {
        Strategy* currentStrategy = availableStrategies[i];
        double cumulativeProfit = 0.0;
        double purchasePrice = 0.0;
        bool holdingStock = false;
        
        for (int day = startDay; day < numTradingDays - 1; day++) {
            double currentPrice = market->getPrice(day);
            
            Action action = currentStrategy->decideAction(market, day, holdingStock ? 1.0 : 0.0);
            
            switch (action) {
                case BUY:
                    if (!holdingStock) {
                        purchasePrice = currentPrice;
                        holdingStock = true;
                    }
                    break;
                    
                case SELL:
                    if (holdingStock) {
                        cumulativeProfit += currentPrice - purchasePrice;
                        holdingStock = false;
                    }
                    break;
                    
                case HOLD:
                    break;
            }
        }
        
        if (holdingStock) {
            double lastPrice = market->getPrice(numTradingDays - 1);
            cumulativeProfit += lastPrice - purchasePrice;
        }
        
        if (cumulativeProfit > bestResult.totalReturn) {
            bestResult.totalReturn = cumulativeProfit;
            bestResult.bestStrategy = currentStrategy;
        }
    }
    
    return bestResult;
}
