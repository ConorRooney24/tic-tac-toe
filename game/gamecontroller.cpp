#include "gamecontroller.hpp"

GameController::GameController() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
}

short unsigned int GameController::get_square(const int n) {
    if (n < 0 || n >= 9) return 255;

    return board[n];
}




short unsigned int GameController::check_winner() {
    // Check Rows
    for (int i = 0; i < 3; i++) {
        if (board[0 + (3*i)] == board[1 + (3*i)] &&
            board[1 + (3*i)] == board[2 + (3*i)])

            return board[0 + (3*i)];
    }

    // Chech Columns
    for (int i = 0; i < 3; i++) {
        if (board[0 + i] == board[3 + i] &&
            board[3 + i] == board[6 + i])

            return board[0+i];
    }

    // Check Diagonals
    if (board[0] == board[4] && board[4] == board[8]) return board[0];
    if (board[2] == board[4] && board[4] == board[6]) return board[2];

    return PLAYER_NONE;
};
