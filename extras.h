#pragma once
#include "base.h"

const int MINE_COUNT = 3;

struct PlayerExtras {
    int radarCharges = 2;
    int salvoCharges = 1;
    bool skipNextTurn = false;
};

struct AIExtras {
    bool skipNextTurn = false;
};

enum class ExtraShotResult { Miss, Hit, Already, Mine };

struct SalvoReport {
    int hits = 0, kills = 0, misses = 0;
    bool hitMine = false;
};

bool canPlaceMine(const std::vector<std::vector<char>>& board, int row, int col);
void setupMinesRandom(std::vector<std::vector<char>>& board, std::mt19937& gen, int count);
void setupMinesManual(std::vector<std::vector<char>>& board, int count);
ExtraShotResult shootExtra(std::vector<std::vector<char>>& board, int row, int col);
bool radarScan(const std::vector<std::vector<char>>& board, int r, int c);
SalvoReport salvo(std::vector<std::vector<char>>& board, char axis, int index);

void playerTurnExtra(std::vector<std::vector<char>>& enemyBoard, PlayerExtras& p, 
                     bool useRadar, bool useSalvo, bool useMines);

void enemyTurnExtra(std::vector<std::vector<char>>& playerBoard, std::mt19937& gen,
                    std::vector<std::pair<int, int>>& targets, AIExtras& ai, bool useMines);