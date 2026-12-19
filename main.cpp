#include <QApplication>
#include <QWidget>
#include <QStackedWidget>

#include "presenters/gamepresenter.hpp"
#include "screens/gamescreen.hpp"
#include "models/gamemodel.hpp"
#include "helpers/audioplayer.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("tic-tac-toe");
    window.resize(400, 300);


    auto *screen_stack = new QStackedWidget(&window);
    auto *layout = new QVBoxLayout(&window);
    layout->addWidget(screen_stack);


    // Creategame screen and attatch
    auto *game_screen = new GameScreen();
    screen_stack->addWidget(game_screen);

    // Show game screen
    screen_stack->setCurrentWidget(game_screen);

    GameModel model;
    GamePresenter presenter;
    AudioPlayer audio_player;

    presenter.set_model(&model);
    presenter.set_screen(game_screen);
    presenter.set_audio_player(&audio_player);

    game_screen->set_presenter(&presenter);

    window.show();

    return app.exec();
}
