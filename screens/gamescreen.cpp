#include "gamescreen.hpp"
#include "../presenters/gamepresenter.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>


int GameScreen::set_presenter(GamePresenter* presenter) {
    if (presenter == nullptr) return -1;

    this->presenter = presenter;

    connect(reset_button, &QPushButton::clicked, this->presenter, &GamePresenter::reset_score_button);

    // Connect grid buttons
    for (int i = 0; i < 9; i++) {
        connect(buttons_list[i], &QPushButton::clicked, this->presenter,
            [this, i]() {
                this->presenter->grid_button(i);
            });
    }

    connect(new_game_button, &QPushButton::clicked, this->presenter, &GamePresenter::new_game_button);

    return 0;
}

void GameScreen::set_score_label(std::string text) {
    score_label->setText(QString::fromStdString(text));
}


void GameScreen::set_button_text(unsigned short int n, std::string text) {
    if (n < 0 || n >= 9) return;

    buttons_list[n]->setText(QString::fromStdString(text));
}

void GameScreen::set_win_status_label_text(std::string text) {
    win_status_label->setText(QString::fromStdString(text));
}

void GameScreen::set_new_game_button_text(std::string text) {
    new_game_button->setText(QString::fromStdString(text));
}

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
            buttons_list.push_front(button);
        }
    }

    layout->addLayout(button_grid);

    auto *bottom_bar = new QVBoxLayout();

    win_status_label = new QLabel ("");
    new_game_button = new QPushButton("Restart Game");

    bottom_bar->addWidget(win_status_label);
    bottom_bar->addWidget(new_game_button);

    layout->addLayout(bottom_bar);
}
