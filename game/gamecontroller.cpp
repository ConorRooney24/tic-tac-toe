#include "gamecontroller.hpp"

GameController::GameController() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
    score_x = 0;
    score_o = 1;
    winner = PLAYER_NONE;
}

short unsigned int GameController::get_square(const int n) {
    if (n < 0 || n >= 9) return 255;

    return board[n];
}

unsigned int GameController::get_score_x() {
    return score_x;
}

unsigned int GameController::get_score_o() {
    return score_o;
}

short unsigned int GameController::get_winner() {
    return winner;
}

bool GameController::make_move(const int n) {
    if (n != PLAYER_X || n != PLAYER_O) return false;

    if (board[n] != PLAYER_NONE) return false;

    board[n] = n;

    winner = check_winner();
}

void GameController::new_game() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
    winner = PLAYER_NONE;
}

void GameController::reset_score() {
    score_o = 0;
    score_x = 0;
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
