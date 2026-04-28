#include <QApplication>
#include "boundary/StartupWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    StartupWindow window;
    app.setWindowIcon(QIcon(":/hintonmarketlogo.png"));
    window.show();

    return app.exec();
}
