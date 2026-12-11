#pragma once

#include "Game.h"

class MultiplayerGame : public Game {
    int maxPlayers = 16;
    std::string serverRegion = "Европа";
    bool hasBattlePass = false;

public:
    MultiplayerGame(std::string title, std::string developer, double basePrice, int maxPlayers, std::string serverRegion, bool hasBattlePass);
    MultiplayerGame(std::string title, std::string developer);
    MultiplayerGame();
    MultiplayerGame(const MultiplayerGame& other) = default;

    int getMaxPlayers() const;
    void setMaxPlayers(int value);

    std::string getServerRegion() const;
    void setServerRegion(const std::string& value);

    bool isBattlePassIncluded() const;
    void setBattlePass(bool value);

    void switchRegion() override;
    void toggleBattlePass() override;

    double calculateBulkPrice(int copiesCount, double discountPercent = 15.0) const; // собственный метод: скидка на пак копий
    int calculateTeamsCount(int teamSize) const;                                     // собственный метод: расчет полных сквадов/команд

    std::string type() const override;        // перекрытый метод
    std::string description() const override; // перекрытый метод
    void changeProperty() override;           // перекрытый метод
    std::string feature() const override;     // перекрытый метод
};
