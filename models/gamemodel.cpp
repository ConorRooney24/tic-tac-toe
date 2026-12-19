#include "gamemodel.hpp"
#include <QDebug>

GameModel::GameModel() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
    score_x = 0;
    score_o = 0;
    score_draw = 0;
    winner = PLAYER_NONE;
    current_player = PLAYER_O;
}

short unsigned int GameModel::get_square(const int n) {
    if (n < 0 || n >= 9) return 255;

    return board[n];
}

unsigned int GameModel::get_score_x() {
    return score_x;
}

unsigned int GameModel::get_score_o() {
    return score_o;
}

unsigned int GameModel::get_score_draw() {
    return score_draw;
}

short unsigned int GameModel::get_winner() {
    return winner;
}

bool GameModel::make_move(const int n) {
    if (n < 0 || n >= 9) return false;

    if (board[n] != PLAYER_NONE) return false;
    if (winner != PLAYER_NONE) return false;

    board[n] = current_player;

    current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;

    winner = check_winner();
    if (winner == PLAYER_X) score_x++;
    if (winner == PLAYER_O) score_o++;
    if (winner == PLAYER_DRAW) score_draw++;

    return true;
}

void GameModel::new_game() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
    winner = PLAYER_NONE;
}

void GameModel::reset_score() {
    score_o = 0;
    score_x = 0;
}

void GameModel::clear_board() {
    for (int i = 0; i < 9; i++) {
        board[i] = PLAYER_NONE;
    }

    winner = PLAYER_NONE;
}

short unsigned int GameModel::check_winner() {
    // check rows
    for (int i = 0; i < 3; i++) {
        const int first = 3 * i;
        if (board[first] != PLAYER_NONE &&
            board[first] == board[first + 1] &&
            board[first + 1] == board[first + 2])
            return board[first];
    }

    // check columns
    for (int i = 0; i < 3; i++) {
        if (board[i] != PLAYER_NONE &&
            board[i] == board[i + 3] &&
            board[i + 3] == board[i + 6])
            return board[i];
    }

    // check diagonals
    if (board[0] != PLAYER_NONE && board[0] == board[4] && board[4] == board[8]) return board[0];
    if (board[2] != PLAYER_NONE && board[2] == board[4] && board[4] == board[6]) return board[2];

    // If at least one square is empty then it isnt a draw yet
    for (int i = 0; i < 9; i++) if (board[i] == PLAYER_NONE) return PLAYER_NONE;

    return PLAYER_DRAW;
};
