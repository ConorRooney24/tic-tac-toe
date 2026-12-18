#include "gamepresenter.hpp"
#include "../screens/gamescreen.hpp"
#include <string>

GamePresenter::GamePresenter() {

}

GamePresenter::GamePresenter(GameModel* model, GameScreen* screen) {
    this->model = model;
    this->screen = screen;
}

void GamePresenter::reset_button() {
    model->reset_score();

    screen->set_score_label("0 - 0");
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
