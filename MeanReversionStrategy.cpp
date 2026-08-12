#include "MeanReversionStrategy.h"
#include "Utils.h"
#include <cmath>
#include <iostream>

MeanReversionStrategy::MeanReversionStrategy()
{
    window = 0;
    threshold = 0;
}

MeanReversionStrategy::MeanReversionStrategy(const string &name, int window, int threshold) : Strategy(name)
{
    this->window = window;
    this->threshold = threshold;
}

Action MeanReversionStrategy::decideAction(Market *market, int index, double currentHolding) const
{
    double movingAverage = calculateMovingAverage(market, index, window);
    
    double currentPrice = market->getPrice(index);
    
    double upperThreshold = movingAverage * (1 + threshold/100.0);
    double lowerThreshold = movingAverage * (1 - threshold/100.0);
    
    if (currentPrice >= upperThreshold) {
        return currentHolding > 0 ? SELL : HOLD;
    }
    else if (currentPrice <= lowerThreshold) {
        return currentHolding == 0 ? BUY : HOLD;
    }
    
    return HOLD;
}

MeanReversionStrategy **MeanReversionStrategy::generateStrategySet(const string &baseName, int minWindow, int maxWindow, int windowStep, int minThreshold, int maxThreshold, int thresholdStep)
{
    int numWindows = (maxWindow - minWindow) / windowStep + 1;
    int numThresholds = (maxThreshold - minThreshold) / thresholdStep + 1;
    int totalStrategies = numWindows * numThresholds;
    
    MeanReversionStrategy **strategies = new MeanReversionStrategy*[totalStrategies];
    
    int strategyIndex = 0;
    
    for (int window = minWindow; window <= maxWindow; window += windowStep) {
        for (int threshold = minThreshold; threshold <= maxThreshold; threshold += thresholdStep) {
            string strategyName = baseName + "_" + to_string(window) + "_" + to_string(threshold);
            
            strategies[strategyIndex++] = new MeanReversionStrategy(strategyName, window, threshold);
        }
    }
    
    return strategies;
}