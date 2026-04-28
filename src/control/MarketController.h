#ifndef MARKETCONTROLLER_H
#define MARKETCONTROLLER_H

#include <QVector>
#include "../model/MarketDate.h"

class MarketController
{
private:
    QVector<MarketDate> marketDates;

public:
    MarketController()
    {
        marketDates.append(MarketDate("Week 1 - March 14, 2026"));
        marketDates.append(MarketDate("Week 2 - March 21, 2026"));
        marketDates.append(MarketDate("Week 3 - March 28, 2026"));
        marketDates.append(MarketDate("Week 4 - April 4, 2026"));
    }

    QVector<MarketDate> getAllMarketDates() const
    {
        return marketDates;
    }
};

#endif