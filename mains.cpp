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

    int choice;
    std::cout << "Использовать Радар? (1 - да, 0 - нет): ";
    std::cin >> choice;
    useRadar = (choice == 1);

    std::cout << "Использовать Залп? (1 - да, 0 - нет): ";
    std::cin >> choice;
    useSalvo = (choice == 1);

    std::cout << "Использовать Мины? (1 - да, 0 - нет): ";
    std::cin >> choice;
    useMines = (choice == 1);

    std::vector<std::vector<char>> playerBoard, enemyBoard;
    initBoard(playerBoard);
    initBoard(enemyBoard);

    std::cout << "\n=== Морской бой ===\n\n";
    printBoard(playerBoard);
    std::cout << "\n";

    setupFleet(playerBoard);
    
    if (useMines) {
        setupMinesManual(playerBoard, MINE_COUNT);
    }
    
    setupFleetRundom(enemyBoard, gen);
    
    if (useMines) {
        setupMinesRandom(enemyBoard, gen, MINE_COUNT);
    }

    std::cout << "Все готово. Начинаем бой!\n\n";

    PlayerExtras p;
    AIExtras ai;
    std::vector<std::pair<int, int>> enemyTargets;

    while (true) {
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
    }

    std::cout << "\nПоле компьютера целиком:\n";
    printBoard(enemyBoard, true);
    std::cout << "\nТвоё поле целиком:\n";
    printBoard(playerBoard, true);

    return 0;
}