#pragma once

#include <string>

class Game {
    std::string title;
    std::string developer;
    double basePrice = 0.0;

public:
    virtual std::string type() const = 0;
    virtual std::string description() const = 0;
    virtual ~Game() = default;
    virtual void changeProperty() = 0;
    virtual std::string feature() const = 0;

    virtual void addDlc(double) {}
    virtual void removeDlc() {}
    virtual void switchRegion() {}
    virtual void toggleBattlePass() {}

    Game(std::string title, std::string developer, double basePrice);
    Game(std::string title, std::string developer);

    std::string getTitle() const;
    void setTitle(const std::string& value);

    std::string getDeveloper() const;
    void setDeveloper(const std::string& value);

    double getBasePrice() const;
    void setBasePrice(double value);

    std::string shortInfo() const;
    bool isSameDeveloper(const Game& other) const;
    void applyDiscount(double percent);
};
