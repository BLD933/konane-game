#ifndef BOARD_H
#define BOARD_H

#include "KonaneTypes.h"
#include <vector>

class Board {
private:
    std::vector<std::vector<Player>> grid;

public:
    Board();
    void initialize();             
    void print() const;            
    
    // Core Actions
    void removeStone(Point p);     
    void applyMove(Point from, Point to, Player turn); 

    // Queries
    Player getCell(Point p) const;
    bool isValidPos(Point p) const; 
    
    // Logic Rules
    std::vector<Point> getValidMoves(Point from, Player turn) const; 
    bool hasLegalMoves(Player turn) const; 
    
    // Opening Rules
    bool isValidBlackOpening(Point p) const; 
    bool isValidWhiteOpening(Point blackP, Point whiteP) const; 
    
    // AI Helpers
    int countStones(Player p) const;
    int countMobility(Player p) const;
};

#endif 
