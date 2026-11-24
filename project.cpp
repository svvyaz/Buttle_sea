#include <iostream>
#include <locale>
#include <windows.h>
#include <random>
#include <vector>
#include <string>
#include <cctype>
#include <utility>

const int size=10;

struct Ship {
    int len;
    std::string name;
};

const std::vector<Ship> FLEET={
    {4,"Линкор"},
    {3,"Крейсер"},{3,"Крейсер"},
    {2,"Эсминец"},{2,"Эсминец"},{2,"Эсминец"},
    {1,"Катер"}, {1,"Катер"},{1,"Катер"},{1,"Катер"}
};

bool inBounds(int r, int c) {
    return r>=0 && r<size && c>=0 && c<size;
}


void initBoard(std::vector<std::vector<char>> & board) {
    board.assign(size, std::vector<char>(size, '.'));
}

void printBoard(const std::vector<std::vector<char>> & board, bool showships=true) {
    // заголовки столбцов
    std::cout<<"  ";
    for (int col=0; col<size; col++) {
        std::cout<<static_cast<char>('A'+col)<< " ";
    }
    std::cout<<"\n";

    //строки с номерами содержимого
    for (int row=0; row<size; row++) {
        //номер строки 1-10
        std::cout<<(row+1);
        if (row<9) {
            std::cout<<"  ";
        }
        else {
            std::cout<<" ";
        }
        for (int col=0; col<size; col++) {
            char c=board[row][col];
            // Заменяем корабли проивника
            if (!showships && c=='O') {
                c='.';
            }
            std::cout<<c<<" ";
        }
        std::cout<<"\n";
    }
}

//переводим букву в индекс столбца

int letter_index(char letter) {
    return toupper(static_cast<unsigned char>(letter))- 'A';
}

bool parseCood(const std::string& s, int& row, int& col) {
    if (s.size()<2 || s.size()>3) return false;
    char letter=toupper(static_cast<unsigned char>(s[0]));
    if (letter<'A' || letter>'J') return false;
    for (size_t i=1; i<s.size(); i++)
        if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
    int num=std::stoi(s.substr(1));
    if (num<1 || num>10) return false;
    col=letter_index(letter);
    row=num-1;
    return true;


}

//проверка можно ли поставить корабль в клетку
//freeCells клетки свободны
//noneit нет кораблей вокруг

bool canplace(std::vector<std::vector<char>>& board, int row, int col, int len, char dir) {
    for (int i=0; i<len; i++) {
        int r=(dir=='v')? row+i : row;
        int c=(dir=='h')? col+i : col;

        if (!inBounds(r,c)) return false;
        if (board[r][c]=='O') return false;

        //проверка соседей текущей клетки
        for (int dr=-1; dr<=1; dr++) {
            for (int dc=-1; dc<=1; dc++) {
                int nr=r+dr, nc=c+dc;
                if (inBounds(nr,nc) && board[nr][nc]=='O') {
                    return false;
                }
            }
        }
    }
    return true;
}

void placeship(std::vector<std::vector<char>>& board,int row, int col, int len, char dir) {
    for (int i=0; i<len; i++) {
        int r=(dir=='v')? row+i :row;
        int c=(dir=='h')? col+i :col;
        board[r][c]='O';
    }
}


void setupFleet(std::vector<std::vector<char>>& board) {
    std::cout << "Расставьте корабли. Пример ввода: B4, направление: h (горизонтально) или v (вертикально).\n\n";

    for (const Ship& ship : FLEET) {
        while (true) {
            std::cout << "Корабль \"" << ship.name << "\" (длина " << ship.len << "):\n";

            std::string coord;
            char dir;

            // Ввод координаты
            std::cout << "  Координата (например B4): ";
            std::cin >> coord;
            if (coord.size() != 2 ||
                coord[0] < 'A' || coord[0] > 'J' ||
                coord[1] < '1' || coord[1] > '9') {
                std::cout << "  Неверный формат. Буква A-J и число 1-10. Попробуйте снова.\n";
                continue;
                }
            int col = letter_index(coord[0]);
            int row = coord[1] - '1';

            // Ввод направления
            std::cout << "  Направление (h/v): ";
            std::cin >> dir;
            dir = tolower(static_cast<unsigned char>(dir));
            if (dir != 'h' && dir != 'v') {
                std::cout << "  Введите h (горизонтально) или v (вертикально).\n";
                continue;
            }

            // Проверка и установка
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
    }
}
//случайная расстановка для компьютера

void setupFleetRundom(std::vector<std::vector<char>>& board, std::mt19937& gen) {
    std::uniform_int_distribution<int> dist(0,size-1);
    for (const Ship& ship : FLEET) {
        while (true) {
            int row=dist(gen);
            int col=dist(gen);
            char dir =(dist(gen)%2==0)? 'h' : 'v';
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

// Выстрел: помечает клетку и сообщает, было ли попадание
bool shoot(std::vector<std::vector<char>>& board, int row, int col) {
    if (board[row][col] == 'O') { board[row][col] = 'X'; return true; }
    if (board[row][col] == '.') { board[row][col] = '~'; return false; }
    return false; // сюда уже стреляли
}

// Убит ли корабль, в котором клетка (row, col): обходим все 'X' вокруг и ищем живой 'O'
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
            if (board[nr][nc] == 'O') return false;  // осталась живая часть
            if (board[nr][nc] == 'X') stack.push_back({ nr, nc });
        }
    }
    return true;
}

// Ход игрока: пока попадает — стреляет снова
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
        if (cell == '~' || cell == 'X') {
            std::cout << "  Ты уже стрелял сюда. Выбери другую клетку.\n";
            continue;
        }

        if (shoot(enemyBoard, row, col)) {
            std::cout << "  Попадание";
            if (isSunk(enemyBoard, row, col))
                std::cout << "! Корабль уничтожен!";
            std::cout << "\n";
            if (countAlive(enemyBoard) == 0) break;  // флот врага разбит
        } else {
            std::cout << "  Промах.\n";
        }

        // Показываем поле после каждого выстрела
        std::cout << "\nПоле противника:\n";
        printBoard(enemyBoard, false);
        std::cout << "\n";

        if (cell != 'O') break;  // промах — ход переходит компьютеру
    }
}



// Ход компьютера: случайные выстрелы, а после попадания добивает корабль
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
        if (cell == '~' || cell == 'X') continue;  // сюда уже стреляли

        if (shoot(playerBoard, row, col)) {
            std::cout << "Компьютер попал в " << static_cast<char>('A' + col) << (row + 1) << "!\n";
            if (isSunk(playerBoard, row, col)) {
                std::cout << "Твой корабль уничтожен!\n";
                targets.clear();
            } else {
                // запоминаем соседей, чтобы добить раненый корабль
                for (int k = 0; k < 4; k++) {
                    int nr = row + dr4[k], nc = col + dc4[k];
                    if (inBounds(nr, nc) && playerBoard[nr][nc] == '.')
                        targets.push_back({ nr, nc });
                }
            }
            if (countAlive(playerBoard) == 0) return;  // твой флот разбит
        } else {
            std::cout << "Компьютер промахнулся (" << static_cast<char>('A' + col) << (row + 1) << ").\n";
            break;
        }
    }
    std::cout << "\nТвоё поле:\n";
    printBoard(playerBoard, true);
    std::cout << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    std::random_device rd;
    std::mt19937 gen(rd());

    std::vector<std::vector<char>> playerBoard, enemyBoard;
    initBoard(playerBoard);
    initBoard(enemyBoard);

    std::cout << "=== Морской бой ===\n\n";
    printBoard(playerBoard);
    std::cout << "\n";

    setupFleet(playerBoard);
    setupFleetRundom(enemyBoard, gen);

    std::cout << "Все корабли расставлены. Начинаем бой!\n\n";

    std::vector<std::pair<int, int>> enemyTargets;  // куда компьютер планирует добивать

    while (true) {
        playerTurn(enemyBoard);
        if (countAlive(enemyBoard) == 0) {
            std::cout << "Флот противника уничтожен. ПОБЕДА!\n";
            break;
        }

        enemyTurn(playerBoard, gen, enemyTargets);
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

