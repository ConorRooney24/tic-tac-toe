#include <QApplication>
#include <QWidget>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("tic-tac-toe");
    window.resize(400, 300);

    QLabel label("Test", &window);
    label.setGeometry(0, 0, 400, 300);
    label.setAlignment(Qt::AlignCenter);

    window.show();

    return app.exec();
}
