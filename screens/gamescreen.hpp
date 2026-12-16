#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>

class GameScreen : public QWidget
{
    Q_OBJECT

    public:
        explicit GameScreen(QWidget *parent = nullptr);

    private:
        QLabel *score_label;
        QPushButton *back_button;
        QPushButton *reset_button;

        QGridLayout *button_grid;

        void setupUI();
};
