#ifndef KONANETYPES_H
#define KONANETYPES_H

// Board size defined as 7
constexpr int SIZE = 7;

enum class Player {
    Black, // 0 in original
    White, // 1 in original
    None   // Empty -1
};

enum class Difficulty {
    Easy,
    Medium,
    Hard
};

struct Point {
    int r, c;
    
    bool operator==(const Point& other) const {
        return r == other.r && c == other.c;
    }
};

struct Move {
    Point from;
    Point to;
    int score; // Used for AI evaluation
};

#endif
