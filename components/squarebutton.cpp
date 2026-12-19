#include "squarebutton.hpp"

#include <QSizePolicy>

SquareButton::SquareButton(QWidget *parent)
    : QPushButton(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

bool SquareButton::hasHeightForWidth() const
{
    return true;
}

int SquareButton::heightForWidth(int width) const
{
    return width;
}
