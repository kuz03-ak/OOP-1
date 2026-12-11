#include "SinglePlayerGame.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

SinglePlayerGame::SinglePlayerGame()
    : SinglePlayerGame("Без названия", "Неизвестен", 999.0, 15, false, 0.0) {
}

SinglePlayerGame::SinglePlayerGame(std::string title, std::string developer)
    : SinglePlayerGame(title, developer, 1499.0, 20, false, 0.0) {
}

SinglePlayerGame::SinglePlayerGame(std::string title, std::string developer, double basePrice, int storyHours, bool hasDlc, double dlcPrice)
    : Game(title, developer, basePrice) {
    setStoryHours(storyHours);
    setHasDlc(hasDlc);
    setDlcPrice(dlcPrice);
}

int SinglePlayerGame::getStoryHours() const {
    return storyHours;
}

void SinglePlayerGame::setStoryHours(int value) {
    if (value > 0) {
        storyHours = value;
    } else {
        std::cout << "Время прохождения должно быть положительным числом\n";
    }
}

bool SinglePlayerGame::isDlcIncluded() const {
    return hasDlc;
}

void SinglePlayerGame::setHasDlc(bool value) {
    hasDlc = value;
}

double SinglePlayerGame::getDlcPrice() const {
    return dlcPrice;
}

void SinglePlayerGame::setDlcPrice(double value) {
    if (value >= 0.0) {
        dlcPrice = value;
    } else {
        std::cout << "Цена DLC не может быть отрицательной\n";
    }
}

void SinglePlayerGame::addDlc(double price) {
    if (!hasDlc) {
        setHasDlc(true);
        setDlcPrice(price);
        setStoryHours(getStoryHours() + 10);
    } else {
        std::cout << "DLC уже добавлено к покупке\n";
    }
}

void SinglePlayerGame::removeDlc() {
    if (hasDlc) {
        setHasDlc(false);
        setDlcPrice(0.0);
        if (storyHours > 10) {
            setStoryHours(storyHours - 10);
        }
    } else {
        std::cout << "DLC не было включено в покупку\n";
    }
}

double SinglePlayerGame::calculateBundlePrice(double dlcDiscountPercent) const {
    if (!hasDlc) {
        return getBasePrice();
    }
    if (dlcDiscountPercent < 0.0 || dlcDiscountPercent > 100.0) {
        std::cout << "Некорректный процент скидки на DLC\n";
        dlcDiscountPercent = 0.0;
    }
    double discountedDlc = dlcPrice * (1.0 - dlcDiscountPercent / 100.0);
    return getBasePrice() + discountedDlc;
}

int SinglePlayerGame::calculateCompletionDays(double hoursPerDay, int customHours) const {
    if (hoursPerDay <= 0.0) {
        std::cout << "Количество часов в день должно быть больше 0\n";
        return 0;
    }
    int totalHours = (customHours > 0) ? customHours : storyHours;
    return static_cast<int>(std::ceil(static_cast<double>(totalHours) / hoursPerDay));
}

double SinglePlayerGame::calculateTotalPrice() const {
    return getBasePrice() + (hasDlc ? dlcPrice : 0.0);
}

std::string SinglePlayerGame::type() const {
    return "Одиночная сюжетная игра";
}

std::string SinglePlayerGame::description() const {
    std::ostringstream ss;
    ss << getTitle() << " (" << getDeveloper() << ")"
       << ", сюжет: " << getStoryHours() << " ч."
       << ", DLC к покупке: " << (isDlcIncluded() ? ("да (+" + std::to_string(static_cast<int>(getDlcPrice())) + " руб.)") : "нет")
       << ", итоговая цена: " << std::fixed << std::setprecision(2) << calculateTotalPrice() << " руб.";
    return ss.str();
}

void SinglePlayerGame::changeProperty() {
    if (isDlcIncluded()) {
        removeDlc();
    } else {
        addDlc(599.0);
    }
}

std::string SinglePlayerGame::feature() const {
    if (storyHours > 30) {
        return "Эпическая сюжетная сага";
    }
    return "Компактная сюжетная игра";
}
