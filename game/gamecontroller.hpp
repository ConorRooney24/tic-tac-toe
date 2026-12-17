#pragma once

#define PLAYER_NONE 0
#define PLAYER_X    1
#define PLAYER_O    2

class GameController {
    public:
        GameController();
        short unsigned int get_square(const int n);
        bool make_move(const int n);

    private:
        short unsigned int board[9];
        short unsigned int check_winner();
};
