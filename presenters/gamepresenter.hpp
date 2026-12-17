#pragma once

#include "../models/gamemodel.hpp"

class GameScreen; // To fix circular include

class GamePresenter {

    public:
        GamePresenter();
        GamePresenter(GameModel* model, GameScreen* screen);

        int set_model(GameModel* model);
        int set_screen(GameScreen* screen);

    private:
        // TODO Maybe make these references. Might make more sense.
        GameModel* model;
        GameScreen* screen;
};
