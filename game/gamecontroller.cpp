#include "gamecontroller.hpp"

GameController::GameController() {
    for (int i = 0; i < 9; i++) board[i] = PLAYER_NONE;
}
