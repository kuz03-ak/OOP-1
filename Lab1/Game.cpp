#include "Game.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Game::Game(std::string title, std::string developer, double basePrice) {
    setTitle(title);
    setDeveloper(developer);
    setBasePrice(basePrice);
}

Game::Game(std::string title, std::string developer)
    : Game(title, developer, 0.0) {
}

std::string Game::getTitle() const {
    return title;
}

void Game::setTitle(const std::string& value) {
    if (!value.empty()) {
        title = value;
    } else {
        std::cout << "Название игры не должно быть пустым\n";
    }
}

std::string Game::getDeveloper() const {
    return developer;
}

void Game::setDeveloper(const std::string& value) {
    if (!value.empty()) {
        developer = value;
    } else {
        std::cout << "Разработчик не должен быть пустым\n";
    }
}

double Game::getBasePrice() const {
    return basePrice;
}

void Game::setBasePrice(double value) {
    if (value >= 0.0) {
        basePrice = value;
    } else {
        std::cout << "Цена не может быть отрицательной\n";
    }
}

std::string Game::shortInfo() const {
    std::ostringstream ss;
    ss << getTitle() << " (" << getDeveloper() << ") — " << std::fixed << std::setprecision(2) << getBasePrice() << " руб.";
    return ss.str();
}

bool Game::isSameDeveloper(const Game& other) const {
    return getDeveloper() == other.getDeveloper();
}

void Game::applyDiscount(double percent) {
    if (percent > 0.0 && percent <= 100.0) {
        basePrice -= basePrice * (percent / 100.0);
    } else {
        std::cout << "Некорректный процент скидки\n";
    }
}
