#include "gamescreen.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>

GameScreen::GameScreen(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void GameScreen::setupUI()
{
    // Main layout
    auto *layout = new QVBoxLayout(this);



    // Top bar
    auto *top_bar = new QHBoxLayout();

    back_button = new QPushButton("<");
    score_label = new QLabel("0 - 0");
    reset_button = new QPushButton("Reset");

    top_bar->addWidget(back_button);
    top_bar->addWidget(score_label);
    top_bar->addWidget(reset_button);

    layout->addLayout(top_bar);



    // Button Grid
    button_grid = new QGridLayout();

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            auto *button = new QPushButton();
            button->setFixedSize(80, 80);
            button_grid->addWidget(button, row, col);
        }
    }

    layout->addLayout(button_grid);
}
