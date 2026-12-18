#include "gamemodel.hpp"
#include <QDebug>

GameModel::GameModel() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
    score_x = 0;
    score_o = 0;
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

    short unsigned int new_winner = PLAYER_NONE;

    // Check Rows
    for (int i = 0; i < 3; i++) {
        if (board[0 + (3*i)] == board[1 + (3*i)] &&
            board[1 + (3*i)] == board[2 + (3*i)])

            new_winner = board[0 + (3*i)];
    }

    // Chech Columns
    for (int i = 0; i < 3; i++) {
        if (board[0 + i] == board[3 + i] &&
            board[3 + i] == board[6 + i])

            new_winner = board[0+i];
    }

    // Check Diagonals
    if (board[0] == board[4] && board[4] == board[8]) new_winner = board[0];
    if (board[2] == board[4] && board[4] == board[6]) new_winner = board[2];

    if (new_winner == PLAYER_X) qDebug() << "Winner: X\n";
    if (new_winner == PLAYER_O) qDebug() << "Winner: O\n";

    return new_winner;
};
