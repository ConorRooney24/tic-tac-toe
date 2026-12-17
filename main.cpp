#include <QApplication>
#include <QWidget>
#include <QStackedWidget>

#include "screens/gamescreen.hpp"
#include "game/gamecontroller.hpp"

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

    window.show();

    GameController g;

    return app.exec();
}
