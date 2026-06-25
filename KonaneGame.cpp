#include "KonaneGame.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <thread>
#include <chrono>

KonaneGame::KonaneGame() : turn(Player::Black), gameOver(false), isPvC(false) {}

void KonaneGame::clearScreen() {
    std::cout << "\033[2J\033[H";
}

void KonaneGame::switchTurn() {
    turn = (turn == Player::Black) ? Player::White : Player::Black;
}

Point KonaneGame::getInput(const std::string& prompt) {
    int r, c;
    std::cout << prompt;
    while (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid. Enter Row Col: ";
    }
    return {r - 1, c - 1}; // Adjust to 0-based
}

// --- Menu & Setup ---
void KonaneGame::run() {
    int choice = 0;
    do {
        clearScreen();
        // Menu logic from source:43
        std::cout << "==========KONANE==========\n"
                  << "1. Game Rules\n"
                  << "2. Player VS Player\n"
                  << "3. Player VS Computer\n"
                  << "4. Quit\n"
                  << "Choice: ";
        std::cin >> choice;

        switch(choice) {
            case 1: printRules(); break;
            case 2: 
                isPvC = false;
                std::cout << "Black Name: "; std::cin >> blackName;
                std::cout << "White Name: "; std::cin >> whiteName;
                runOpening();
                runMainLoop();
                break;
            case 3:
                isPvC = true;
                std::cout << "Your Name (Black): "; std::cin >> blackName;
                whiteName = "Computer";
                std::cout << "Difficulty (1.Easy 2.Med 3.Hard): ";
                int d; std::cin >> d;
                difficulty = (d==3) ? Difficulty::Hard : (d==2 ? Difficulty::Medium : Difficulty::Easy);
                runOpening();
                runMainLoop();
                break;
            case 4: std::cout << "Exiting...\n"; break;
        }
    } while (choice != 4);
}

void KonaneGame::printRules() {
    clearScreen();
    // Rules from source:44-48
    std::cout << "KONANE RULES\n- 7x7 Board\n- Black removes center/corner.\n"
              << "- White removes adjacent.\n- Jump opponents to capture.\n"
              << "Press ENTER...";
    std::cin.ignore(1000, '\n'); std::cin.get();
}

// --- Game Logic ---
void KonaneGame::runOpening() {
    board.initialize();
    turn = Player::Black;
    gameOver = false;

    // Black Opening
    while (true) {
        clearScreen();
        board.print();
        Point p = getInput(blackName + ", remove stone (Row Col): ");
        if (board.isValidBlackOpening(p)) {
            board.removeStone(p);
            switchTurn();
            
            // White Opening
            if (isPvC) {
                // Simple AI: Remove first valid adjacent
                int dr[] = {-1, 1, 0, 0};
                int dc[] = {0, 0, -1, 1};
                for(int i=0; i<4; i++) {
                    Point wp = {p.r + dr[i], p.c + dc[i]};
                    if (board.isValidWhiteOpening(p, wp)) {
                        std::cout << "Computer removing stone at " << wp.r+1 << " " << wp.c+1 << "...\n";
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        board.removeStone(wp);
                        switchTurn();
                        return;
                    }
                }
            } else {
                while(true) {
                    clearScreen();
                    board.print();
                    Point wp = getInput(whiteName + ", remove adjacent stone: ");
                    if (board.isValidWhiteOpening(p, wp)) {
                        board.removeStone(wp);
                        switchTurn();
                        return;
                    }
                }
            }
        } else {
            std::cout << "Invalid opening.\n"; std::cin.ignore(); std::cin.get();
        }
    }
}

void KonaneGame::runMainLoop() {
    while (!gameOver) {
        clearScreen();
        std::cout << "--- " << ((turn==Player::Black)?blackName:whiteName) << "'s Turn ---\n";
        board.print();

        if (!board.hasLegalMoves(turn)) { // [cite: 24]
            std::cout << "No moves! " << ((turn==Player::Black)?whiteName:blackName) << " Wins!\n";
            std::cin.ignore(); std::cin.get();
            return;
        }

        if (isPvC && turn == Player::White) {
            // AI Turn
            Move m = getComputerMove();
            board.applyMove(m.from, m.to, Player::White);
            std::cout << "Computer jumped to " << m.to.r+1 << " " << m.to.c+1 << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            
            // Greedy Double Jump
            while(true) {
                auto moves = board.getValidMoves(m.to, Player::White);
                if(moves.empty()) break;
                std::cout << "Computer jumping again...\n";
                std::this_thread::sleep_for(std::chrono::seconds(1));
                board.applyMove(m.to, moves[0], Player::White);
                m.to = moves[0];
            }
        } else {
            // Human Turn
            Point from, to;
            std::vector<Point> validMoves;
            while(true) {
                from = getInput("Select stone: ");
                validMoves = board.getValidMoves(from, turn);
                if(!validMoves.empty()) break;
                std::cout << "Invalid stone.\n";
            }
            bool validDest = false;
            while(!validDest) {
                to = getInput("Destination: ");
                for(auto m : validMoves) if(m == to) validDest = true;
            }
            board.applyMove(from, to, turn);
            
            // Logic for double jump (simplified) [cite: 32]
             if (!board.getValidMoves(to, turn).empty()) {
                clearScreen(); board.print();
                std::cout << "Double jump available (optional in this version). Press Enter.\n";
                std::cin.ignore(); std::cin.get();
            }
        }
        switchTurn();
    }
}

// --- AI Implementation (Minimax) ---
Move KonaneGame::getComputerMove() {
    if (difficulty == Difficulty::Easy) {
        // Random Move
        std::vector<Move> moves;
        for(int r=0; r<SIZE; r++)
            for(int c=0; c<SIZE; c++)
                if(board.getCell({r,c}) == Player::White)
                    for(auto d : board.getValidMoves({r,c}, Player::White))
                        moves.push_back({{r,c}, d, 0});
        return moves[rand() % moves.size()];
    }

    int depth = (difficulty == Difficulty::Medium) ? 2 : 5;
    Move bestMove = {{-1,-1}, {-1,-1}, -999999};
    
    // Generate Root Moves
    for(int r=0; r<SIZE; r++) {
        for(int c=0; c<SIZE; c++) {
            if(board.getCell({r,c}) == Player::White) {
                for(auto dest : board.getValidMoves({r,c}, Player::White)) {
                    Board clone = board;
                    clone.applyMove({r,c}, dest, Player::White);
                    int val = minimax(clone, depth-1, false, Player::White, -999999, 999999);
                    if(val > bestMove.score) bestMove = {{r,c}, dest, val};
                }
            }
        }
    }
    return bestMove;
}

int KonaneGame::minimax(Board b, int depth, bool isMax, Player aiColor, int alpha, int beta) {
    Player curr = isMax ? aiColor : (aiColor==Player::Black?Player::White:Player::Black);
    
    if (depth == 0 || !b.hasLegalMoves(curr)) 
        return evaluate(b, aiColor);

    if (isMax) {
        int maxEval = -999999;
        for(int r=0; r<SIZE; r++) {
            for(int c=0; c<SIZE; c++) {
                if(b.getCell({r,c}) == curr) {
                    for(auto dest : b.getValidMoves({r,c}, curr)) {
                        Board clone = b;
                        clone.applyMove({r,c}, dest, curr);
                        int eval = minimax(clone, depth-1, false, aiColor, alpha, beta);
                        maxEval = std::max(maxEval, eval);
                        alpha = std::max(alpha, eval);
                        if(beta <= alpha) break;
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 999999;
        for(int r=0; r<SIZE; r++) {
            for(int c=0; c<SIZE; c++) {
                if(b.getCell({r,c}) == curr) {
                    for(auto dest : b.getValidMoves({r,c}, curr)) {
                        Board clone = b;
                        clone.applyMove({r,c}, dest, curr);
                        int eval = minimax(clone, depth-1, true, aiColor, alpha, beta);
                        minEval = std::min(minEval, eval);
                        beta = std::min(beta, eval);
                        if(beta <= alpha) break;
                    }
                }
            }
        }
        return minEval;
    }
}

int KonaneGame::evaluate(const Board& b, Player aiColor) {
    Player opp = (aiColor == Player::Black) ? Player::White : Player::Black;
    // Heuristic: Mobility is key in Konane
    int myMob = b.countMobility(aiColor);
    int oppMob = b.countMobility(opp);
    int myStones = b.countStones(aiColor);
    int oppStones = b.countStones(opp);
    
    return (myMob * 10 - oppMob * 10) + (myStones - oppStones);
}
