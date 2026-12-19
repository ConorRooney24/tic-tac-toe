#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <string>

class GamePresenter; // To fix circular include

class GameScreen : public QWidget
{
    Q_OBJECT

    public:
        explicit GameScreen(QWidget *parent = nullptr);
        int set_presenter(GamePresenter* presenter);

        void set_x_score_label(std::string text);
        void set_o_score_label(std::string text);
        void set_draw_score_label(std::string text);

        void set_button_text(unsigned short int n, std::string text);
        void set_button_stylesheet(unsigned short int n, std::string stylesheet);

        void set_win_status_label_text(std::string text);
        void set_new_game_button_text(std::string text);

    private:
        QVBoxLayout* main_layout;

        QGridLayout* top_bar;

        QWidget* left_spacer;

        QGridLayout* score_grid;

        QLabel* x_score_title_label;
        QLabel* draw_score_title_label;
        QLabel* o_score_title_label;

        QLabel *x_score_label;
        QLabel *o_score_label;
        QLabel *draw_score_label;

        QPushButton *reset_button; // todo, rename to reset score

        QGridLayout *button_grid;
        QVector<QPushButton*> buttons_list; // list for accessing after creation

        QLabel *win_status_label; // shows winner or draw
        QPushButton *new_game_button; // clears board for new game

        QVBoxLayout* bottom_bar;

        GamePresenter* presenter = nullptr;

        void setupUI();
};
