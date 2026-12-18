#include "gamepresenter.hpp"
#include "../screens/gamescreen.hpp"
#include <string>

GamePresenter::GamePresenter() {

}

GamePresenter::GamePresenter(GameModel* model, GameScreen* screen) {
    this->model = model;
    this->screen = screen;
}

void GamePresenter::reset_score_button() {
    model->reset_score();

    screen->set_score_label("0 - 0");
}

void GamePresenter::grid_button(unsigned short int n) {
    if (n < 0 || n >= 9) return;

    model->make_move(n);

    switch (model->get_square(n)) {
        case PLAYER_NONE:
            // this should never happen
            break;
        case PLAYER_X:
            screen->set_button_text(n, "X");
            break;
        case PLAYER_O:
            screen->set_button_text(n, "O");
            break;
        default:
            break;
    }
}


void GamePresenter::new_game_button() {
    model->clear_board();

    for (int i = 0; i < 9; i++) {
        screen->set_button_text(i, "");
    }
}

int GamePresenter::set_model(GameModel* model) {
    if (model == nullptr) return -1;

    this->model = model;

    return 0;
}

int GamePresenter::set_screen(GameScreen* screen) {
    if (screen == nullptr) return -1;

    this->screen = screen;

    return 0;
}
