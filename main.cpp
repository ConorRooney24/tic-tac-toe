#include "qboxlayout.h"
#include "qlabel.h"
#include "qpushbutton.h"
#include "qwidget.h"
#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QStackedWidget>
#include <QHBoxLayout>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("tic-tac-toe");
    window.resize(400, 300);

    // Stack of various screens: menu, game...
    auto *screen_stack = new QStackedWidget(&window);




    // For now, just the game screen
    auto *game_screen = new QWidget();

    // Create layout
    auto *game_layout = new QVBoxLayout(game_screen);






    // Construct game screen top bar
    auto *top_bar = new QHBoxLayout();
    auto *back_button = new QPushButton("<");
    auto *score = new QLabel("0 - 0");
    auto *reset_button = new QPushButton("Reset");

    top_bar->addWidget(back_button);
    top_bar->addWidget(score);
    top_bar->addWidget(reset_button);


    // Attathc bar
    game_layout->addLayout(top_bar);

    screen_stack->addWidget(game_screen);
    screen_stack->setCurrentWidget(game_screen);


    // Game Grid

    QGridLayout *game_grid = new QGridLayout();


    // Add buttons
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            QPushButton *button = new QPushButton( ((row+col) % 2 == 0) ? "X" : "O");

            button->setFixedSize(80, 80);

            game_grid->addWidget(button, row, col);
        }
    }

    game_layout->addLayout(game_grid);

    window.show();

    return app.exec();
}
