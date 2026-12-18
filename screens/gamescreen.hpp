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

        void set_score_label(std::string text);
        void set_button_text(unsigned short int n, std::string text);

    private:
        QLabel *score_label;
        QPushButton *back_button;
        QPushButton *reset_button;

        QGridLayout *button_grid;
        QVector<QPushButton*> buttons_list; // list for accessing after creation

        GamePresenter* presenter = nullptr;

        void setupUI();
};
