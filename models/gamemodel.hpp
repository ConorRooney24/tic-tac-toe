#pragma once

#define PLAYER_NONE 0
#define PLAYER_X    1
#define PLAYER_O    2
#define PLAYER_DRAW 3

class GameModel {
    public:
        GameModel();
        short unsigned int get_square(const int n);

        unsigned int get_score_x();
        unsigned int get_score_o();
        unsigned int get_score_draw();

        short unsigned int get_winner();

        bool make_move(const int n);

        void new_game();
        void reset_score();

        void clear_board(); // clears the board and winner.
                            // shouldnt be any need to alternate betwen players at a new game
                            // the last move will be made by the winner, so it automatically
                            // flips to the loser for the first turn of the next game.

        short unsigned int check_winner();

    private:
        unsigned int score_x;
        unsigned int score_o;
        unsigned int score_draw;

        short unsigned int winner;
        short unsigned int current_player;

        short unsigned int board[9];
};
