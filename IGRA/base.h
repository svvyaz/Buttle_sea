#pragma once
#include <vector>
#include <string>
#include <random>

const int size = 10;

//ANSI - цвета для терминала 
const std::string RESET = "\033[0m"; // ресет
const std::string RED = "\033[91m"; // красный 
const std::string GREEN = "\033[92m"; // зеленый 
const std::string YELLOW = "\033[93m"; // жёлтый
const std::string BLUE = "\033[94m"; // синий 
const std::string MAGENTA = "\033[95m"; //фиолетовый
const std::string CYAN = "\033[96m"; //
const std::string WHITE = "\033[97m"; //белый
const std::string GOLD = "\033[38;5;121m"; // светло-зеленый 

struct Ship {
    int len;
    std::string name;
};

extern const std::vector<Ship> FLEET;

bool inBounds(int r, int c);
void initBoard(std::vector<std::vector<char>>& board);
void printBoard(const std::vector<std::vector<char>>& board, bool showships = true);

int letter_index(char letter);
bool parseCood(const std::string& s, int& row, int& col);
int readInt();

bool canplace(std::vector<std::vector<char>>& board, int row, int col, int len, char dir);
void placeship(std::vector<std::vector<char>>& board, int row, int col, int len, char dir);

int countAlive(const std::vector<std::vector<char>>& board);
bool shoot(std::vector<std::vector<char>>& board, int row, int col);
bool isSunk(const std::vector<std::vector<char>>& board, int row, int col);

void setupFleet(std::vector<std::vector<char>>& board);
void setupFleetRundom(std::vector<std::vector<char>>& board, std::mt19937& gen);

void playerTurn(std::vector<std::vector<char>>& enemyBoard);
void enemyTurn(std::vector<std::vector<char>>& playerBoard, std::mt19937& gen,
               std::vector<std::pair<int, int>>& targets);

int readInt();