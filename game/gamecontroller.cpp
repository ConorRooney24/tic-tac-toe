#include "gamecontroller.hpp"

GameController::GameController() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
}

short unsigned int GameController::get_square(const int n) {
    if (n < 0 || n >= 9) return 255;

    return board[n];
}
