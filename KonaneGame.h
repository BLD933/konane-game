#ifndef KONANEGAME_H
#define KONANEGAME_H

#include "Board.h"
#include <string>

class KonaneGame {
private:
    Board board;
    std::string blackName;
    std::string whiteName;
    Player turn;
    bool gameOver;
    bool isPvC;
    Difficulty difficulty;

    // Helpers
    void clearScreen();
    Point getInput(const std::string& prompt);
    void switchTurn();
    
    // AI Methods
    Move getComputerMove();
    int minimax(Board b, int depth, bool isMax, Player aiColor, int alpha, int beta);
    int evaluate(const Board& b, Player aiColor);

    // Game Phases
    void runOpening(); 
    void runMainLoop(); 
public:
    KonaneGame();
    void run(); 
    void printRules(); 
};

#endif
