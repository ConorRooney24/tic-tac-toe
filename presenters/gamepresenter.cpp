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

    screen->set_x_score_label("0");
    screen->set_draw_score_label("0");
    screen->set_o_score_label("0");
}

void GamePresenter::grid_button(unsigned short int n) {
    if (n < 0 || n >= 9) return;

    if (model->get_winner() != PLAYER_NONE) {
        // If somebody has already won, we are in the
        // state where the win status label is showing.

        GamePresenter::new_game_button();
    }

    model->make_move(n);

    switch (model->get_square(n)) {
        case PLAYER_NONE:
            // this should never happen
            break;
        case PLAYER_X:
            screen->set_button_stylesheet(n,
                "font-family: Arial;"
                "color: #E05252;"
                "font-size: 28px;"
                "font-weight: bold;"
            );
            screen->set_button_text(n, "X");
            break;
        case PLAYER_O:
            screen->set_button_stylesheet(n,
                "font-family: Arial;"
                "color: #4A90E2;"
                "font-size: 28px;"
                "font-weight: bold;"
            );
            screen->set_button_text(n, "O");
            break;
        default:
            break;
    }

    handle_win(model->get_winner());
}


void GamePresenter::new_game_button() {
    model->clear_board();

    for (int i = 0; i < 9; i++) {
        screen->set_button_text(i, "");
    }

    screen->set_win_status_label_text("");
    screen->set_new_game_button_text("New Game");
}


void GamePresenter::handle_win(unsigned short int player) {
    if (player == PLAYER_NONE) return;

    screen->set_new_game_button_text("Play Again");
    screen->set_win_status_label_text((player == PLAYER_X) ? "X's Win!" : "O's Win!");
    if (player == PLAYER_DRAW) screen->set_win_status_label_text("It's a Draw!");

    screen->set_x_score_label(std::to_string(model->get_score_x()));
    screen->set_draw_score_label(std::to_string(model->get_score_draw()));
    screen->set_o_score_label(std::to_string(model->get_score_o()));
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
