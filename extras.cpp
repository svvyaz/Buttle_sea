#include "extras.h"
#include <iostream>
#include <random>
#include <cctype>

bool canPlaceMine(const std::vector<std::vector<char>>& board, int row, int col) {
    if (board[row][col] != '.') return false;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int nr = row + dr, nc = col + dc;
            if (inBounds(nr, nc) && board[nr][nc] == 'O') {
                return false;
            }
        }
    }
    return true;
}

void setupMinesRandom(std::vector<std::vector<char>>& board, std::mt19937& gen, int count) {
    std::uniform_int_distribution<int> dist(0, size - 1);
    int placed = 0;
    while (placed < count) {
        int r = dist(gen), c = dist(gen);
        if (canPlaceMine(board, r, c)) {
            board[r][c] = '*';
            ++placed;
        }
    }
}

void setupMinesManual(std::vector<std::vector<char>>& board, int count) {
    std::cout << "Расставьте мины (" << count << " шт).\n";
    std::cout << "Мину нельзя ставить на корабль или вплотную к нему (включая диагонали).\n\n";

    for (int i = 0; i < count; i++) {
        while (true) {
            printBoard(board);
            std::cout << "\nМина " << (i + 1) << " из " << count << ".\n";
            std::cout << "  Координата (например B4): ";
            std::string coord;
            std::cin >> coord;

            int row, col;
            if (!parseCood(coord, row, col)) {
                std::cout << "  Неверный формат. Буква A-J и число 1-10.\n\n";
                continue;
            }

            if (!canPlaceMine(board, row, col)) {
                std::cout << "  Нельзя ставить мину сюда: клетка занята или рядом корабль.\n\n";
                continue;
            }

            board[row][col] = '*';
            std::cout << "  Мина установлена.\n\n";
            break;
        }
    }
    printBoard(board);
    std::cout << "\n";
}

ExtraShotResult shootExtra(std::vector<std::vector<char>>& board, int row, int col) {
    char& cell = board[row][col];
    if (cell == 'O') { cell = 'X'; return ExtraShotResult::Hit; }
    if (cell == '.') { cell = '~'; return ExtraShotResult::Miss; }
    if (cell == '*') { cell = '@'; return ExtraShotResult::Mine; }
    return ExtraShotResult::Already;
}

bool radarScan(const std::vector<std::vector<char>>& board, int r, int c) {
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++) {
            int nr = r + dr, nc = c + dc;
            if (inBounds(nr, nc) && board[nr][nc] == 'O') return true;
        }
    return false;
}

SalvoReport salvo(std::vector<std::vector<char>>& board, char axis, int index) {
    SalvoReport rep;
    for (int i = 0; i < size; i++) {
        int r = (axis == 'r') ? index : i;
        int c = (axis == 'r') ? i : index;
        ExtraShotResult res = shootExtra(board, r, c);
        switch (res) {
            case ExtraShotResult::Hit:
                rep.hits++;
                if (isSunk(board, r, c)) rep.kills++;
                break;
            case ExtraShotResult::Miss:  rep.misses++; break;
            case ExtraShotResult::Mine:  rep.hitMine = true; break;
            case ExtraShotResult::Already: break;
        }
    }
    return rep;
}

void playerTurnExtra(std::vector<std::vector<char>>& enemyBoard, PlayerExtras& p, 
                     bool useRadar, bool useSalvo, bool useMines) {
    if (p.skipNextTurn) {
        std::cout << "Вы пропускаете ход (подорвались на мине).\n\n";
        p.skipNextTurn = false;
        return;
    }

    while (true) {
        std::cout << "Что делаете?\n";
        std::cout << "  1) Выстрел\n";
        
        if (useRadar) {
            std::cout << "  2) Радар (осталось: " << p.radarCharges << ")\n";
        }
        if (useSalvo) {
            std::cout << "  3) Залп (осталось: " << p.salvoCharges << ")\n";
        }
        
        std::cout << "Выбор: ";
        int act;
        std::cin >> act;

        if (act == 2 && useRadar) {
            if (p.radarCharges <= 0) { std::cout << "  Радар недоступен.\n\n"; continue; }
            std::string coord;
            std::cout << "  Центр сканирования (например B4): ";
            std::cin >> coord;
            int row, col;
            if (!parseCood(coord, row, col)) { std::cout << "  Неверный формат.\n\n"; continue; }
            p.radarCharges--;
            std::cout << (radarScan(enemyBoard, row, col)
                ? "  РАДАР: в зоне 3x3 есть корабль!\n\n"
                : "  РАДАР: в зоне 3x3 пусто.\n\n");
            continue;
        }

        if (act == 3 && useSalvo) {
            if (p.salvoCharges <= 0) { std::cout << "  Залп недоступен.\n\n"; continue; }
            
            std::cout << "  Куда стрелять? Введите букву столбца (A-J) или номер строки (1-10): ";
            std::string target;
            std::cin >> target;

            char axis = 0;
            int idx = -1;

            if (target.size() == 1 && isalpha(target[0])) {
                axis = 'c';
                idx = letter_index(target[0]);
            } 
            else if (target.size() == 1 && isdigit(target[0])) {
                axis = 'r';
                idx = target[0] - '1';
            }
            else if (target.size() == 2 && isdigit(target[0]) && isdigit(target[1])) {
                axis = 'r';
                idx = std::stoi(target) - 1;
            }

            if (axis == 0 || idx < 0 || idx >= size) {
                std::cout << "  Неверно. Введите A-J для столбца или 1-10 для строки.\n\n";
                continue;
            }

            p.salvoCharges--;
            SalvoReport rep = salvo(enemyBoard, axis, idx);
            std::cout << "  Залп: попаданий " << rep.hits
                      << ", потоплено " << rep.kills
                      << ", промахов " << rep.misses << "\n";
            if (rep.hitMine) {
                std::cout << "  *** МИНА! Вы теряете следующий ход! ***\n";
                p.skipNextTurn = true;
            }
            std::cout << "\nПоле противника:\n";
            printBoard(enemyBoard, false);
            std::cout << "\n";
            return;
        }

        std::string coord;
        std::cout << "  Твой выстрел (например B4): ";
        std::cin >> coord;
        int row, col;
        if (!parseCood(coord, row, col)) {
            std::cout << "  Неверный формат. Буква A-J и число 1-10.\n\n";
            continue;
        }
        char cell = enemyBoard[row][col];
        if (cell == '~' || cell == 'X' || cell == '@') {
            std::cout << "  Ты уже стрелял сюда. Выбери другую клетку.\n\n";
            continue;
        }

        ExtraShotResult res = shootExtra(enemyBoard, row, col);
        if (res == ExtraShotResult::Mine) {
            std::cout << "  *** МИНА! Вы теряете следующий ход! ***\n\n";
            p.skipNextTurn = true;
            return;
        }
        if (res == ExtraShotResult::Hit) {
            std::cout << "  Попадание";
            if (isSunk(enemyBoard, row, col))
                std::cout << "! Корабль уничтожен!";
            std::cout << "\n";
            if (countAlive(enemyBoard) == 0) return;
            std::cout << "\nПоле противника:\n";
            printBoard(enemyBoard, false);
            std::cout << "\n";
            continue;
        } else {
            std::cout << "  Промах.\n\n";
            std::cout << "Поле противника:\n";
            printBoard(enemyBoard, false);
            std::cout << "\n";
            return;
        }
    }
}

void enemyTurnExtra(std::vector<std::vector<char>>& playerBoard, std::mt19937& gen,
                    std::vector<std::pair<int, int>>& targets, AIExtras& ai, bool useMines) {
    if (ai.skipNextTurn) {
        std::cout << "Компьютер пропускает ход (подорвался на мине).\n\n";
        ai.skipNextTurn = false;
        return;
    }

    std::uniform_int_distribution<int> dist(0, size - 1);
    const int dr4[] = { -1, 1, 0, 0 };
    const int dc4[] = { 0, 0, -1, 1 };

    while (true) {
        int row, col;
        if (!targets.empty()) {
            row = targets.back().first;
            col = targets.back().second;
            targets.pop_back();
        } else {
            row = dist(gen);
            col = dist(gen);
        }

        char cell = playerBoard[row][col];
        if (cell == '~' || cell == 'X' || cell == '@') continue;

        ExtraShotResult res = shootExtra(playerBoard, row, col);

        if (res == ExtraShotResult::Mine) {
            std::cout << "Компьютер подорвался на мине в "
                      << static_cast<char>('A' + col) << (row + 1)
                      << " и теряет ход!\n\n";
            ai.skipNextTurn = true;
            return;
        }

        if (res == ExtraShotResult::Hit) {
            std::cout << "Компьютер попал в " << static_cast<char>('A' + col) << (row + 1) << "!\n";
            if (isSunk(playerBoard, row, col)) {
                std::cout << "Твой корабль уничтожен!\n";
                targets.clear();
            } else {
                for (int k = 0; k < 4; k++) {
                    int nr = row + dr4[k], nc = col + dc4[k];
                    if (inBounds(nr, nc) && playerBoard[nr][nc] == '.')
                        targets.push_back({ nr, nc });
                }
            }
            if (countAlive(playerBoard) == 0) return;
        } else {
            std::cout << "Компьютер промахнулся (" << static_cast<char>('A' + col) << (row + 1) << ").\n\n";
            break;
        }
    }
    std::cout << "\nТвоё поле:\n";
    printBoard(playerBoard, true);
    std::cout << "\n";
}