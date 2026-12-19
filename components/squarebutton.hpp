#pragma once

#include <QPushButton>

class SquareButton : public QPushButton
{
    Q_OBJECT

    public:
        explicit SquareButton(QWidget *parent = nullptr);

        bool hasHeightForWidth() const override;
        int heightForWidth(int width) const override;

    private:
};
