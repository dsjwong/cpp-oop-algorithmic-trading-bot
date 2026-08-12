#include "Strategy.h"
#include <iostream>

Strategy::Strategy()
{
    name = "";
}

Strategy::Strategy(const string &name)
{
    this->name = name;
}

double Strategy::calculateMovingAverage(Market *market, int index, int window) const
{
    int startIndex = max(0, index - window + 1);
    int actualWindow = index - startIndex + 1;
    
    double sum = 0.0;
    for (int i = startIndex; i <= index; i++) {
        sum += market->getPrice(i);
    }
    
    return sum / actualWindow;
}

string Strategy::getName() const
{
    return name;
}

Strategy::~Strategy()
{
}