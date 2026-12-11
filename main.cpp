#include "Game.h"
#include "SinglePlayerGame.h"
#include "MultiplayerGame.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<std::unique_ptr<Game>> games;

    
    // 0 — Ведьмак 3 (сингл, полный)
    games.push_back(std::make_unique<SinglePlayerGame>("Ведьмак 3", "CD Projekt Red", 1999.0, 50, true, 799.0));

    // 1 — Dota 2 сетевая, конструктор с 2 параметрами
    games.push_back(std::make_unique<MultiplayerGame>("Dota 2", "Valve"));

    // 2 — Без названия (одиночная, конструктор по умолчанию)
    games.push_back(std::make_unique<SinglePlayerGame>(SinglePlayerGame()));

    // 3 — Battlefield 2042 (сетевая, полный конструктор)
    games.push_back(std::make_unique<MultiplayerGame>("Battlefield 2042", "EA DICE", 2999.0, 64, "Европа", false));

    // 4 — Cyberpunk 2077 (одиночная, конструктор с 2 параметрами)
    games.push_back(std::make_unique<SinglePlayerGame>("Cyberpunk 2077", "CD Projekt Red"));

    // 5 — копия мп (сетевая, конструктор копирования через dynamic_cast)
    games.push_back(std::make_unique<MultiplayerGame>(dynamic_cast<const MultiplayerGame&>(*games[3])));

    // 6 - копия сингл игры(одиночная, копирование через dynamic_cast)
    games.push_back(std::make_unique<SinglePlayerGame>(dynamic_cast<const SinglePlayerGame&>(*games[0])));

    std::size_t i = 1; 

    std::cout << games[i]->shortInfo() << '\n';
    std::cout << (games[i]->isSameDeveloper(*games[4]) ? true : false) << '\n';
   
    std::cout << games[i]->type() << '\n';
    std::cout << games[i]->description() << '\n';

    std::cout <<  std::fixed << std::setprecision(2) << static_cast<const SinglePlayerGame&>(*games[i]).calculateBundlePrice(10.0) << "\n";
    std::cout << static_cast<const SinglePlayerGame&>(*games[i]).calculateCompletionDays(2.5) << "\n";

    // std::cout << std::fixed << std::setprecision(2) << dynamic_cast<const MultiplayerGame&>(*games[3]).calculateBulkPrice(4, 15.0) << "\n";
    // std::cout << dynamic_cast<const MultiplayerGame&>(*games[3]).calculateTeamsCount(4) << '\n';  







    // краткая информация о выбранной игре:
    // std::cout << games[i]->shortInfo() << '\n';

    // сравнение разработчика выбранной игры с 5-й игрой (Cyberpunk 2077, CD Projekt Red):
    // std::cout << "Один разработчик с пятой игрой: " << (games[i]->isSameDeveloper(*games[4]) ? "да" : "нет") << '\n';

    // 3. тип выбранной игры:
    // std::cout << games[i]->type() << '\n';
    // std::cout << "Особенность: " << games[i]->feature() << '\n';

    // 4. подробное описание выбранной игры:
    // std::cout << games[i]->description() << '\n';

    // 5. вызов собственных методов с математическими расчётами через dynamic_cast:
    //if (const auto* sp = dynamic_cast<const SinglePlayerGame*>(games[i].get())) {
    //    std::cout << "Цена комплекта со скидкой 10% на DLC: " 
    //              << std::fixed << std::setprecision(2) << sp->calculateBundlePrice(10.0) << " руб.\n";
    //    std::cout << "Дней на прохождение (по 2.5 ч/день): " 
    //              << sp->calculateCompletionDays(2.5) << " дн.\n";
    // } else if (const auto* mp = dynamic_cast<const MultiplayerGame*>(games[i].get())) {
        // std::cout << "Покупка на компанию из 4 копий (скидка 15%): " 
                //   << std::fixed << std::setprecision(2) << mp->calculateBulkPrice(4, 15.0) << " руб.\n";
        // int teamSize = (mp->getMaxPlayers() == 10) ? 5 : 4;
        // std::cout << "Количество полных команд/сквадов (по " << teamSize << " чел.): " 
                //   << mp->calculateTeamsCount(teamSize) << '\n';
    // }

    // 6. Изменение свойства выбранной игры:
    games[i]->changeProperty();

#ifdef _WIN32
    std::cout << std::flush;
    system("pause");
#endif

    return 0;
}
