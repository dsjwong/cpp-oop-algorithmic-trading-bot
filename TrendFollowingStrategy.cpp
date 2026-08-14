#include "TrendFollowingStrategy.h"
#include "Utils.h"
#include <iostream>

TrendFollowingStrategy::TrendFollowingStrategy()
{
    shortMovingAverageWindow = 0;
    longMovingAverageWindow = 0;
}

TrendFollowingStrategy::TrendFollowingStrategy(const std::string &name, int shortWindow, int longWindow) : Strategy(name)
{
    shortMovingAverageWindow = shortWindow;
    longMovingAverageWindow = longWindow;
}

Action TrendFollowingStrategy::decideAction(Market *market, int index, double currentHolding) const
{   
    double shortMA = calculateMovingAverage(market, index, shortMovingAverageWindow);
    double longMA = calculateMovingAverage(market, index, longMovingAverageWindow);
    
    if (shortMA > longMA) {
        return currentHolding == 0 ? BUY : HOLD;
    }
    else if (shortMA < longMA) {
        return currentHolding > 0 ? SELL : HOLD;
    }
    
    return HOLD;
}

TrendFollowingStrategy **TrendFollowingStrategy::generateStrategySet(const string &baseName, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow)
{
    int numShortWindows = (maxShortWindow - minShortWindow) / stepShortWindow + 1;
    int numLongWindows = (maxLongWindow - minLongWindow) / stepLongWindow + 1;
    int totalStrategies = numShortWindows * numLongWindows;
    
    TrendFollowingStrategy **strategies = new TrendFollowingStrategy*[totalStrategies];
    
    int strategyIndex = 0;
    
    for (int shortWindow = minShortWindow; shortWindow <= maxShortWindow; shortWindow += stepShortWindow) {
        for (int longWindow = minLongWindow; longWindow <= maxLongWindow; longWindow += stepLongWindow) {
            string strategyName = baseName + "_" + to_string(shortWindow) + "_" + to_string(longWindow);
            
            strategies[strategyIndex++] = new TrendFollowingStrategy(strategyName, shortWindow, longWindow);
        }
    }
    
    return strategies;
}
