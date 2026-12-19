#include "gamescreen.hpp"
#include "../presenters/gamepresenter.hpp"
#include "../components/squarebutton.hpp"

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

void GameScreen::set_x_score_label(std::string text) {
    x_score_label->setText(QString::fromStdString(text));
}

void GameScreen::set_o_score_label(std::string text) {
    o_score_label->setText(QString::fromStdString(text));
}

void GameScreen::set_draw_score_label(std::string text) {
    draw_score_label->setText(QString::fromStdString(text));
}

void GameScreen::set_button_text(unsigned short int n, std::string text) {
    if (n < 0 || n >= 9) return;

    buttons_list[n]->setText(QString::fromStdString(text));
}


void GameScreen::set_button_stylesheet(unsigned short int n, std::string stylesheet) {
    buttons_list[n]->setStyleSheet(QString::fromStdString(stylesheet));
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
    main_layout = new QVBoxLayout(this);

    // Top bar
    top_bar = new QGridLayout();

        left_spacer = new QWidget();

        top_bar->addWidget(left_spacer, 0, 0);

        // Score Grid
        score_grid = new QGridLayout();
            QString* score_title_label_stylesheet = new QString(
                "font-family: Arial;"
                "font-size: 10px;"
            );

            x_score_title_label = new QLabel("X");
            x_score_title_label->setAlignment(Qt::AlignCenter);
            x_score_title_label->setStyleSheet(*score_title_label_stylesheet);

            o_score_title_label = new QLabel("O");
            o_score_title_label->setAlignment(Qt::AlignCenter);
            o_score_title_label->setStyleSheet(*score_title_label_stylesheet);

            draw_score_title_label = new QLabel("-");
            draw_score_title_label->setAlignment(Qt::AlignCenter);
            draw_score_title_label->setStyleSheet(*score_title_label_stylesheet);


            x_score_label = new QLabel("0");
            x_score_label->setAlignment(Qt::AlignCenter);
            x_score_label->setStyleSheet(
                "font-family: Arial;"
                "color: #E05252;"
                "font-size: 28px;"
                "font-weight: bold;"
            );

            o_score_label = new QLabel("0");
            o_score_label->setAlignment(Qt::AlignCenter);
            o_score_label->setStyleSheet(
                "font-family: Arial;"
                "color: #4A90E2;"
                "font-size: 28px;"
                "font-weight: bold;"
            );

            draw_score_label = new QLabel("0");
            draw_score_label->setAlignment(Qt::AlignCenter);
            draw_score_label->setStyleSheet(
                "font-family: Arial;"
                "color: #8A9099;"
                "font-size: 28px;"
                "font-weight: bold;"
            );

            score_grid->addWidget(x_score_title_label, 0, 0);
            score_grid->addWidget(draw_score_title_label, 0, 1);
            score_grid->addWidget(o_score_title_label, 0, 2);

            score_grid->addWidget(x_score_label, 1, 0);
            score_grid->addWidget(draw_score_label, 1, 1);
            score_grid->addWidget(o_score_label, 1, 2);

        top_bar->addLayout(score_grid, 0, 1);

        reset_button = new QPushButton("Reset Score");

        top_bar->addWidget(reset_button, 0, 2);

        top_bar->setColumnStretch(0, 1);
        top_bar->setColumnStretch(1, 3);
        top_bar->setColumnStretch(2, 1);


    main_layout->addLayout(top_bar);
    main_layout->addStretch(1);
    // Button Grid
    button_grid = new QGridLayout();
    button_grid->setSpacing(0);

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            auto *button = new SquareButton();
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            QString button_stylesheet = "QPushButton { background-color: white; border: 0; border-top: 1px solid black; border-left: 1px solid black; border-radius: 0;";
            if (row == 2) button_stylesheet += " border-bottom: 1px solid black;";
            if (col == 2) button_stylesheet += " border-right: 1px solid black;";
            button_stylesheet += " } QPushButton:hover { background-color: #F2F2F2; } QPushButton:pressed { background-color: #E6E6E6; }";
            button->setStyleSheet(button_stylesheet);
            button_grid->addWidget(button, row, col);
            button_grid->setColumnStretch(col, 1);
            buttons_list.push_front(button);
        }
    }

    main_layout->addLayout(button_grid);
    main_layout->addStretch(1);

    bottom_bar = new QVBoxLayout();

        win_status_label = new QLabel ("");
        new_game_button = new QPushButton("Restart Game");
        new_game_button->setStyleSheet(R"(
            QPushButton {
                background-color: #63C96B;
                color: black;
                border: none;
                border-radius: 18px;
                padding: 8px 18px;
                font-family: Arial;
                font-size: 16px;
                font-weight: bold;
            }

            QPushButton:hover {
                background-color: #78D77F;
            }

            QPushButton:pressed {
                background-color: #4EB956;
            }

            QPushButton:disabled {
                background-color: #E1EEE0;
                color: #9EAF9C;
            }
        )");

        bottom_bar->addWidget(win_status_label, 0, Qt::AlignHCenter);
        bottom_bar->addWidget(new_game_button);

    main_layout->addLayout(bottom_bar);
}
