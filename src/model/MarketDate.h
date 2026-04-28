#ifndef MARKETDATE_H
#define MARKETDATE_H

#include <QString>

class MarketDate
{
private:
    QString date;
    int foodBooked;
    int artisanBooked;
    int maxFood;
    int maxArtisan;

public:
    MarketDate(const QString &date = "",
               int foodBooked = 0,
               int artisanBooked = 0,
               int maxFood = 2,
               int maxArtisan = 2)
        : date(date),
          foodBooked(foodBooked),
          artisanBooked(artisanBooked),
          maxFood(maxFood),
          maxArtisan(maxArtisan) {}

    QString getDate() const
    {
        return date;
    }

    int getFoodBooked() const
    {
        return foodBooked;
    }

    int getArtisanBooked() const
    {
        return artisanBooked;
    }

    int getMaxFood() const
    {
        return maxFood;
    }

    int getMaxArtisan() const
    {
        return maxArtisan;
    }

    int getFoodAvailable() const
    {
        return maxFood - foodBooked;
    }

    int getArtisanAvailable() const
    {
        return maxArtisan - artisanBooked;
    }

    void incrementFoodBooked()
    {
        if (foodBooked < maxFood) {
            ++foodBooked;
        }
    }

    void incrementArtisanBooked()
    {
        if (artisanBooked < maxArtisan) {
            ++artisanBooked;
        }
    }

    void decrementFoodBooked()
    {
        if (foodBooked > 0) {
            --foodBooked;
        }
    }

    void decrementArtisanBooked()
    {
        if (artisanBooked > 0) {
            --artisanBooked;
        }
    }
};

#endif