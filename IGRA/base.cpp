#include "base.h"
#include <iostream>
#include <locale>
#include <limits>
#include <cctype>
#include <utility>
#include <algorithm>

#ifdef _WIN32
    #include <windows.h>
#endif

const std::vector<Ship> FLEET = {
    {4,"Линкор"},
    {3,"Крейсер"},{3,"Крейсер"},
    {2,"Эсминец"},{2,"Эсминец"},{2,"Эсминец"},
    {1,"Катер"}, {1,"Катер"},{1,"Катер"},{1,"Катер"}
};

bool inBounds(int r, int c) { return r >= 0 && r < size && c >= 0 && c < size; }

void initBoard(std::vector<std::vector<char>>& board) {
    board.assign(size, std::vector<char>(size, '.'));
}

void printBoard(const std::vector<std::vector<char>>& board, bool showships) {
    std::cout << "   " << WHITE; //3 пробела перед A
    for (int col = 0; col < size; ++col) {
        std::cout << static_cast<char>('A' + col) << " ";
    }
    std::cout << RESET << "\n";
    
    //сначала пробел для однозначиных чисел (1-9), потом число, потом ОДИН пробел 
    for (int row = 0; row < size; ++row) {
        std::cout << WHITE << (row + 1 < 10 ? " " : "") << (row + 1) << RESET << ' ';
        std::cout << (row < 9 ? "  " : " ");
        for (int col = 0; col < size; ++col) {
            char c = board[row][col];
            if (!showships && (c == 'O' || c == '*')) c = '.';

            if (c == '0') std::cout << GREEN << c << RESET << ' ';
            else if (c == 'X') std::cout << RED << c << RESET << ' ';
            else if (c == '~') std::cout << WHITE << c << RESET << ' ';
            else if (c == '*' || c == '@') std::cout << YELLOW << c << RESET << ' ';
            else std::cout << CYAN << c << RESET << ' ';
        }
        std::cout << "\n";
    }
}

int letter_index(char letter) {
    return toupper(static_cast<unsigned char>(letter)) - 'A';
}

bool parseCood(const std::string& s, int& row, int& col) {
    if (s.size() < 2 || s.size() > 3) return false;
    char letter = toupper(static_cast<unsigned char>(s[0]));
    if (letter < 'A' || letter > 'J') return false;
    for (size_t i = 1; i < s.size(); i++)
        if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
    int num = std::stoi(s.substr(1));
    if (num < 1 || num > 10) return false;
    col = letter_index(letter);
    row = num - 1;
    return true;
}

int readInt() {
    int val;
    while (!(std::cin >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка! Введите число:";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return val;
}

bool canplace(std::vector<std::vector<char>>& board, int row, int col, int len, char dir) {
    for (int i = 0; i < len; i++) {
        int r = (dir == 'v') ? row + i : row;
        int c = (dir == 'h') ? col + i : col;
        if (!inBounds(r, c)) return false;
        if (board[r][c] == 'O') return false;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                int nr = r + dr, nc = c + dc;
                if (inBounds(nr, nc) && board[nr][nc] == 'O') return false;
            }
    }
    return true;
}

void placeship(std::vector<std::vector<char>>& board, int row, int col, int len, char dir) {
    for (int i = 0; i < len; i++) {
        int r = (dir == 'v') ? row + i : row;
        int c = (dir == 'h') ? col + i : col;
        board[r][c] = 'O';
    }
}

void setupFleet(std::vector<std::vector<char>>& board) {
    std::cout << "Расставьте корабли. Пример ввода: B4, направление: h (горизонтально) или v (вертикально).\n\n";
    
    int currentLen = -1;
    int currentOfThisType = 1;
    
    for (const Ship& ship : FLEET) {
        int totalOfThisType = std::count_if(FLEET.begin(), FLEET.end(), 
            [&ship](const Ship& s) { return s.len == ship.len; });
            
        if (ship.len != currentLen) {
            currentLen = ship.len;
            currentOfThisType = 1;
        }
        
        while (true) {
            std::cout << "Корабль \"" << ship.name << "\" (длина " << ship.len << "): " 
                      << currentOfThisType << " из " << totalOfThisType << "\n";
                      
            std::string coord;
            char dir = 'h';
            
            std::cout << "  Координата (например B4): ";
            std::cin >> coord;
            int col, row;
            if (!parseCood(coord, row, col)) {
                std::cout << "  Неверный формат. Буква A-J и число 1-10. Попробуйте снова.\n";
                continue;
            }

            if (ship.len > 1) {
                std::cout << "  Направление (h/v): ";
                std::cin >> dir;
                dir = tolower(static_cast<unsigned char>(dir));
                if (dir != 'h' && dir != 'v') {
                    std::cout << "  Введите h (горизонтально) или v (вертикально).\n";
                    continue;
                }
            }

            if (canplace(board, row, col, ship.len, dir)) {
                placeship(board, row, col, ship.len, dir);
                std::cout << "  Корабль размещён!\n\n";
                printBoard(board);
                std::cout << "\n";
                break;
            } else {
                std::cout << "  Так нельзя: корабль выйдет за поле или коснётся другого.\n\n";
            }
        }
        currentOfThisType++;
    }
}

void setupFleetRundom(std::vector<std::vector<char>>& board, std::mt19937& gen) {
    std::uniform_int_distribution<int> dist(0, size - 1);
    for (const Ship& ship : FLEET) {
        while (true) {
            int row = dist(gen);
            int col = dist(gen);
            char dir = (dist(gen) % 2 == 0) ? 'h' : 'v';
            if (canplace(board, row, col, ship.len, dir)) {
                placeship(board, row, col, ship.len, dir);
                break;
            }
        }
    }
}

int countAlive(const std::vector<std::vector<char>>& board) {
    int n = 0;
    for (const auto& rowLine : board)
        for (char c : rowLine)
            if (c == 'O') n++;
    return n;
}

bool shoot(std::vector<std::vector<char>>& board, int row, int col) {
    if (board[row][col] == 'O') { board[row][col] = 'X'; return true; }
    if (board[row][col] == '.') { board[row][col] = '~'; return false; }
    return false;
}

bool isSunk(const std::vector<std::vector<char>>& board, int row, int col) {
    std::vector<std::pair<int, int>> stack = { {row, col} };
    bool visited[size][size] = {};
    const int dr4[] = { -1, 1, 0, 0 };
    const int dc4[] = { 0, 0, -1, 1 };
    while (!stack.empty()) {
        auto [r, c] = stack.back();
        stack.pop_back();
        visited[r][c] = true;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr4[k], nc = c + dc4[k];
            if (!inBounds(nr, nc) || visited[nr][nc]) continue;
            if (board[nr][nc] == 'O') return false;
            if (board[nr][nc] == 'X') stack.push_back({ nr, nc });
        }
    }
    return true;
}

void playerTurn(std::vector<std::vector<char>>& enemyBoard) {
    while (true) {
        std::string coord;
        std::cout << "  Твой выстрел (например B4): ";
        std::cin >> coord;
        int row, col;
        if (!parseCood(coord, row, col)) {
            std::cout << "  Неверный формат. Буква A-J и число 1-10.\n";
            continue;
        }
        char cell = enemyBoard[row][col];
        if (cell == '~' || cell == 'X' || cell == '@') {
            std::cout << "  Ты уже стрелял сюда. Выбери другую клетку.\n";
            continue;
        }
        if (shoot(enemyBoard, row, col)) {
            std::cout << GREEN << "  Попадание" << RESET;
            if (isSunk(enemyBoard, row, col))
                std::cout << GREEN << "! Корабль уничтожен!" << RESET;
            std::cout << "\n";
            if (countAlive(enemyBoard) == 0) return;
        } else {
            std::cout << RED << "  Промах.\n" << RESET;
            break;
        }
    }
    std::cout << "\nПоле противника:\n";
    printBoard(enemyBoard, false);
    std::cout << "\n";
}

void enemyTurn(std::vector<std::vector<char>>& playerBoard, std::mt19937& gen,
               std::vector<std::pair<int, int>>& targets) {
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
        if (shoot(playerBoard, row, col)) {
            std::cout << RED << "Компьютер попал в " << static_cast<char>('A' + col) << (row + 1) << RESET << "!\n";
            if (isSunk(playerBoard, row, col)) {
                std::cout << RED << "Твой корабль уничтожен!\n" << RESET;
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
            std::cout << CYAN << "Компьютер промахнулся (" << static_cast<char>('A' + col) << (row + 1) << ").\n" << RESET;
            break;
        }
    }
    std::cout << "\nТвоё поле:\n";
    printBoard(playerBoard, true);
    std::cout << "\n";
}