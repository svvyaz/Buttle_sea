#include <iostream>
#include <locale>
#include <random>
#include <vector>
#include <string>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "base.h"
#include "extras.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
#else
    std::setlocale(LC_ALL, "");
#endif

    std::random_device rd;
    std::mt19937 gen(rd());

    bool useRadar = true;
    bool useSalvo = true;
    bool useMines = true;

    std::cout << "=== НАСТРОЙКИ ИГРЫ ===\n";
    std::cout << "Введите 1, чтобы включить механику, или 0, чтобы выключить:\n\n";

    std::cout << "Использовать Радар? (1 - да, 0 - нет): ";
    useRadar = (readInt() == 1);

    std::cout << "Использовать Залп? (1 - да, 0 - нет): ";
    useSalvo = (readInt() == 1);

    std::cout << "Использовать Мины? (1 - да, 0 - нет): ";
    useMines = (readInt() == 1);

    std::vector<std::vector<char>> playerBoard, enemyBoard;
    initBoard(playerBoard);
    initBoard(enemyBoard);

    std::cout << MAGENTA << "\n       <<==========>>   Морской бой   <<==========>>\n" << RESET;
    std::cout << MAGENTA << "<<================>>                   <<================>>\n\n" << RESET;
    std::cout << "\nРасставить твой флот автоматически? (1 - да, 0 - расставить флот вручную): ";
    if (readInt() == 1) {
        while (true) {
            initBoard(playerBoard);
            setupFleetRandom(playerBoard, gen);
            if (useMines) {
                setupMinesRandom(playerBoard, gen, MINE_COUNT);
            }
            std::cout << "\nТвой сгенерированный флот:\n";
            printBoard(playerBoard);
            std::cout << "\nОставить расстановку? (1 - до, 0 - сгенерировать заново!): ";
            if (readInt() == 1) {
                break;
            }
        }
    } else {
        printBoard(playerBoard);
        std::cout << "\n";
        setupFleet(playerBoard);
        if (useMines) {
            setupMinesManual(playerBoard, MINE_COUNT);
        }
    }
    
    setupFleetRandom(enemyBoard, gen);
    
    if (useMines) {
        setupMinesRandom(enemyBoard, gen, MINE_COUNT);
    }

    std::cout << "Все готово. Начинаем бой!\n\n";

    PlayerExtras p;
    AIExtras ai;
    std::vector<std::pair<int, int>> enemyTargets;
    int turn = 1;

    while (true) {
        std::cout << "    <==> ХОД #" << turn << " <==>\n";

        playerTurnExtra(enemyBoard, p, useRadar, useSalvo, useMines);
        if (countAlive(enemyBoard) == 0) {
            std::cout << "Флот противника уничтожен. ПОБЕДА!\n";
            break;
        }

        enemyTurnExtra(playerBoard, gen, enemyTargets, ai, useMines);
        if (countAlive(playerBoard) == 0) {
            std::cout << "Твой флот уничтожен. Поражение...\n";
            break;
        }
        turn++;
    }

    std::cout << "\nПоле компьютера целиком:\n";
    printBoard(enemyBoard, true);
    std::cout << "\nТвоё поле целиком:\n";
    printBoard(playerBoard, true);

    //Финальная статистика (наконец то)
    int playerHits = 0;
    int playerTotalShots = 0;
    for (const auto& rowLine : enemyBoard) {
        for (char c : rowLine) {
            if (c == 'X') {
                playerHits++;
                playerTotalShots++;
            } else if (c == '~' || c == '@') {
                playerTotalShots++;
            }
        }
    }

    int accuracy = (playerTotalShots > 0) ? (playerHits * 100 / playerTotalShots) : 0;

    std::cout << "\n==================================================================================\n";
    std::cout << GOLD << "....................ИТОГИ СРАЖЕНИЯ:....................\n" << RESET;
    std::cout << "==================================================================================\n";
    std::cout << "Всего ходов: " << turn << "\n";
    std::cout << "Сделано выстрелов: " << playerTotalShots << "\n";
    std::cout << "Попадания по вражеским кораблям: " << playerHits << " из 20\n";
    std::cout << "Точность стрельбы: " << accuracy << "%\n";
    std::cout << "Ваших палуб осталось: " << countAlive(playerBoard) << " из 20\n";
    std::cout << "========================================\n";

    return 0;
}
