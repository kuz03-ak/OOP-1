#pragma once

#include "Game.h"

class SinglePlayerGame : public Game {
    int storyHours = 10;
    bool hasDlc = false;
    double dlcPrice = 0.0;

public:
    SinglePlayerGame(std::string title, std::string developer, double basePrice, int storyHours, bool hasDlc, double dlcPrice);
    SinglePlayerGame(std::string title, std::string developer);
    SinglePlayerGame();
    SinglePlayerGame(const SinglePlayerGame& other) = default;

    int getStoryHours() const;
    void setStoryHours(int value);

    bool isDlcIncluded() const;
    void setHasDlc(bool value);

    double getDlcPrice() const;
    void setDlcPrice(double value);

    void addDlc(double price) override;
    void removeDlc() override;

    double calculateBundlePrice(double dlcDiscountPercent = 10.0) const;          // собственный метод: цена игры со скидкой на DLC
    int calculateCompletionDays(double hoursPerDay, int customHours = 0) const;   // собственный метод: расчет дней на прохождение
    double calculateTotalPrice() const;                                           // расчет общей цены с DLC без скидки

    std::string type() const override;        // перекрытый метод
    std::string description() const override; // перекрытый метод
    void changeProperty() override;           // перекрытый метод
    std::string feature() const override;     // перекрытый метод
};
