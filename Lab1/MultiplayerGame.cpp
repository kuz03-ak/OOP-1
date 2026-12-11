#include "MultiplayerGame.h"
#include <iostream>
#include <iomanip>
#include <sstream>

MultiplayerGame::MultiplayerGame()
    : MultiplayerGame("Без названия", "Неизвестен", 1499.0, 32, "Европа", false) {
}

MultiplayerGame::MultiplayerGame(std::string title, std::string developer)
    : MultiplayerGame(title, developer, 0.0, 10, "Европа", false) {
}

MultiplayerGame::MultiplayerGame(std::string title, std::string developer, double basePrice, int maxPlayers, std::string serverRegion, bool hasBattlePass)
    : Game(title, developer, basePrice) {
    setMaxPlayers(maxPlayers);
    setServerRegion(serverRegion);
    setBattlePass(hasBattlePass);
}

int MultiplayerGame::getMaxPlayers() const {
    return maxPlayers;
}

void MultiplayerGame::setMaxPlayers(int value) {
    if (value > 1) {
        maxPlayers = value;
    } else {
        std::cout << "Количество игроков должно быть больше 1\n";
    }
}

std::string MultiplayerGame::getServerRegion() const {
    return serverRegion;
}

void MultiplayerGame::setServerRegion(const std::string& value) {
    if (!value.empty()) {
        serverRegion = value;
    } else {
        std::cout << "Регион сервера не должен быть пустым\n";
    }
}

bool MultiplayerGame::isBattlePassIncluded() const {
    return hasBattlePass;
}

void MultiplayerGame::setBattlePass(bool value) {
    hasBattlePass = value;
}

void MultiplayerGame::switchRegion() {
    if (serverRegion == "Европа") {
        setServerRegion("Сев. Америка");
    } else {
        setServerRegion("Европа");
    }
}

void MultiplayerGame::toggleBattlePass() {
    setBattlePass(!isBattlePassIncluded());
}

double MultiplayerGame::calculateBulkPrice(int copiesCount, double discountPercent) const {
    if (copiesCount <= 0) {
        std::cout << "Количество копий должно быть больше 0\n";
        return 0.0;
    }
    if (discountPercent < 0.0 || discountPercent > 100.0) {
        std::cout << "Некорректный процент скидки\n";
        discountPercent = 0.0;
    }
    return copiesCount * getBasePrice() * (1.0 - discountPercent / 100.0);
}

int MultiplayerGame::calculateTeamsCount(int teamSize) const {
    if (teamSize <= 0) {
        std::cout << "Размер команды должен быть больше 0\n";
        return 0;
    }
    return maxPlayers / teamSize;
}

std::string MultiplayerGame::type() const {
    return "Сетевая онлайн-игра";
}

std::string MultiplayerGame::description() const {
    std::ostringstream ss;
    ss << getTitle() << " (" << getDeveloper() << ")"
       << ", цена: " << std::fixed << std::setprecision(2) << getBasePrice() << " руб."
       << ", игроков: " << getMaxPlayers()
       << ", регион: " << getServerRegion()
       << ", Battle Pass: " << (isBattlePassIncluded() ? "включен" : "нет");
    return ss.str();
}

void MultiplayerGame::changeProperty() {
    switchRegion();
}

std::string MultiplayerGame::feature() const {
    if (maxPlayers >= 32) {
        return "Масштабные онлайн-баталии";
    }
    return "Сессионный кооператив";
}
