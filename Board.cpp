#include "Board.h"
#include <iostream>
#include <cmath>

Board::Board() {
    grid.resize(SIZE, std::vector<Player>(SIZE));
    initialize();
}

void Board::initialize() {
    // Logic from source:1 (i+j)%2
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            grid[i][j] = ((i + j) % 2 == 0) ? Player::Black : Player::White;
        }
    }
}

void Board::print() const {
    // Logic from source:2-7
    std::cout << "\n   ";
    for (int j = 1; j <= SIZE; ++j) std::cout << j << " ";
    std::cout << "\n";

    for (int i = 0; i < SIZE; ++i) {
        std::cout << (i + 1) << "  "; 
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] == Player::Black) std::cout << "B ";
            else if (grid[i][j] == Player::White) std::cout << "W ";
            else std::cout << ". ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void Board::removeStone(Point p) {
    if (isValidPos(p)) grid[p.r][p.c] = Player::None; 
}

void Board::applyMove(Point from, Point to, Player turn) {
    int midR = (from.r + to.r) / 2;
    int midC = (from.c + to.c) / 2;
    grid[from.r][from.c] = Player::None;
    grid[midR][midC] = Player::None; // Remove captured stone
    grid[to.r][to.c] = turn;
}

bool Board::isValidPos(Point p) const {
    return p.r >= 0 && p.r < SIZE && p.c >= 0 && p.c < SIZE; 
}

Player Board::getCell(Point p) const {
    if (!isValidPos(p)) return Player::None;
    return grid[p.r][p.c];
}

std::vector<Point> Board::getValidMoves(Point from, Player turn) const {
    std::vector<Point> moves;
    if (getCell(from) != turn) return moves;

    // Jump vectors from source:51-52
    int dr[] = {-2, 2, 0, 0};
    int dc[] = {0, 0, -2, 2};

    for (int i = 0; i < 4; ++i) {
        Point to = {from.r + dr[i], from.c + dc[i]};
        Point mid = {from.r + dr[i]/2, from.c + dc[i]/2}; 

        if (isValidPos(to)) {
            // Logic from source:55-56 (Empty Dest, Occupied Mid, Mid is Opponent)
            if (getCell(to) == Player::None && 
                getCell(mid) != Player::None && 
                getCell(mid) != turn) {
                moves.push_back(to);
            }
        }
    }
    return moves;
}    int score; // Used for AI evaluation


bool Board::hasLegalMoves(Player turn) const {
    // Logic from source:69-74
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] == turn && !getValidMoves({i, j}, turn).empty()) 
                return true;
        }
    }
    return false;
}

bool Board::isValidBlackOpening(Point p) const {
    // Logic from source:78-81
    if (!isValidPos(p) || getCell(p) != Player::Black) return false;
    
    int center = SIZE / 2;
    bool isCorner = (p.r == 0 || p.r == SIZE-1) && (p.c == 0 || p.c == SIZE-1);
    bool isCenter = (p.r == center && p.c == center);
    
    return isCorner || isCenter;
}

bool Board::isValidWhiteOpening(Point bp, Point wp) const {
    // Logic from source:81-85
    if (!isValidPos(wp) || getCell(wp) != Player::White) return false;
    // Orthogonal check
    int dist = std::abs(bp.r - wp.r) + std::abs(bp.c - wp.c);
    return dist == 1;
}

int Board::countStones(Player p) const {
    int count = 0;
    for(const auto& row : grid)
        for(const auto& cell : row)
            if(cell == p) count++;
    return count;
}

int Board::countMobility(Player p) const {
    int moves = 0;
    for (int r = 0; r < SIZE; ++r) 
        for (int c = 0; c < SIZE; ++c)
            if(grid[r][c] == p) moves += getValidMoves({r,c}, p).size();
    return moves;
}
