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

    bool move_success = model->make_move(n);

    if (move_success) {
        audio_player->play_sound(AUDIO_CLICK);
    } else {
        audio_player->play_sound(AUDIO_ERROR);
    }


    const int row = 2 - n / 3;
    const int col = 2 - n % 3;
    const std::string grid_borders =
        std::string(" border-top: 1px solid black; border-left: 1px solid black;") +
        (row == 2 ? " border-bottom: 1px solid black;" : "") +
        (col == 2 ? " border-right: 1px solid black;" : "");

    switch (model->get_square(n)) {
        case PLAYER_NONE:
            // this should never happen
            break;
        case PLAYER_X:
            screen->set_button_stylesheet(n,
                "QPushButton { background-color: white; border: 0; border-radius: 0;" + grid_borders + " font-family: Arial; color: #E05252; font-size: 28px; font-weight: bold; }"
                "QPushButton:hover { background-color: #F2F2F2; }"
                "QPushButton:pressed { background-color: #E6E6E6; }");
            screen->set_button_text(n, "X");
            break;
        case PLAYER_O:
            screen->set_button_stylesheet(n,
                "QPushButton { background-color: white; border: 0; border-radius: 0;" + grid_borders + " font-family: Arial; color: #4A90E2; font-size: 28px; font-weight: bold; }"
                "QPushButton:hover { background-color: #F2F2F2; }"
                "QPushButton:pressed { background-color: #E6E6E6; }");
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
        const int row = 2 - i / 3;
        const int col = 2 - i % 3;
        const std::string grid_borders =
            std::string(" border-top: 1px solid black; border-left: 1px solid black;") +
            (row == 2 ? " border-bottom: 1px solid black;" : "") +
            (col == 2 ? " border-right: 1px solid black;" : "");
        screen->set_button_stylesheet(i,
            "QPushButton { background-color: white; border: 0; border-radius: 0;" + grid_borders + " }"
            "QPushButton:hover { background-color: #F2F2F2; }"
            "QPushButton:pressed { background-color: #E6E6E6; }");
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


int GamePresenter::set_audio_player(AudioPlayer* audio_player) {
    if (audio_player == nullptr) return -1;

    this->audio_player = audio_player;

    return 0;
}
