#include "WeightedTrendFollowingStrategy.h"
#include "Utils.h"
#include <cmath>

WeightedTrendFollowingStrategy::WeightedTrendFollowingStrategy()
{
}

WeightedTrendFollowingStrategy::WeightedTrendFollowingStrategy(const string &name, int shortWindow, int longWindow) : TrendFollowingStrategy(name, shortWindow, longWindow)
{
}

double WeightedTrendFollowingStrategy::calculateExponentialWeight(int index) const
{
    const double growthFactor = 1.1; 
    double weight = 1.0;
    
    for (int i = 0; i < index; i++) {
        weight *= growthFactor;
    }
    
    return weight;  
}

double WeightedTrendFollowingStrategy::calculateMovingAverage(Market *market, int index, int window) const
{
    int startIndex = max(0, index - window + 1);
    int actualWindow = index - startIndex + 1;
    
    double weightedSum = 0.0;
    double totalWeight = 0.0;
    
    for (int i = 0; i < actualWindow; i++) {
        int currentIndex = startIndex + i;  
        double price = market->getPrice(currentIndex);
        double weight = calculateExponentialWeight(i);  
        
        weightedSum += price * weight;
        totalWeight += weight;
    }
    
    return weightedSum / totalWeight;
}

WeightedTrendFollowingStrategy **WeightedTrendFollowingStrategy::generateStrategySet(const string &baseName, int minShortWindow, int maxShortWindow, int stepShortWindow, int minLongWindow, int maxLongWindow, int stepLongWindow)
{
    int numShortWindows = (maxShortWindow - minShortWindow) / stepShortWindow + 1;
    int numLongWindows = (maxLongWindow - minLongWindow) / stepLongWindow + 1;
    int totalStrategies = numShortWindows * numLongWindows;
    
    WeightedTrendFollowingStrategy **strategies = new WeightedTrendFollowingStrategy*[totalStrategies];
    
    int strategyIndex = 0;
    
    for (int shortWindow = minShortWindow; shortWindow <= maxShortWindow; shortWindow += stepShortWindow) {
        for (int longWindow = minLongWindow; longWindow <= maxLongWindow; longWindow += stepLongWindow) {
            string strategyName = baseName + "_" + to_string(shortWindow) + "_" + to_string(longWindow);
            
            strategies[strategyIndex++] = new WeightedTrendFollowingStrategy(strategyName, shortWindow, longWindow);
        }
    }
    
    return strategies;
}
