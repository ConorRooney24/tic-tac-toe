#pragma once

#include <QObject>

#include "../models/gamemodel.hpp"
#include "../helpers/audioplayer.hpp"

class GameScreen; // To fix circular include

class GamePresenter : public QObject {
    Q_OBJECT

    public:
        GamePresenter();
        GamePresenter(GameModel* model, GameScreen* screen);

        void reset_score_button();
        void grid_button(unsigned short int n);
        void new_game_button();

        void handle_win(unsigned short int player);

        int set_model(GameModel* model);
        int set_screen(GameScreen* screen);
        int set_audio_player(AudioPlayer* audio_player);

    private:
        // TODO Maybe make these references. Might make more sense.
        GameModel* model;
        GameScreen* screen;
        AudioPlayer* audio_player;
};
