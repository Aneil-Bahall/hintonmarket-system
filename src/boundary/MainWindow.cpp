#include "MainWindow.h"

#include <QLabel>
#include <Qt>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("HintonMarket");
    resize(800, 600);

    QLabel *label = new QLabel("HintonMarket Deliverable 1", this);
    label->setAlignment(Qt::AlignCenter);
    setCentralWidget(label);
}