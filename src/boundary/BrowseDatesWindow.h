#ifndef BROWSEDATESWINDOW_H
#define BROWSEDATESWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QFrame>
#include <QShowEvent>

#include "../control/SystemController.h"

class BrowseDatesWindow : public QMainWindow
{
    Q_OBJECT

private:
    QWidget *centralWidget;
    QHBoxLayout *mainLayout;

    QTableWidget *datesTable;

    QLabel *detailsTitleLabel;
    QLabel *detailsBodyLabel;

    QPushButton *bookButton;
    QPushButton *joinWaitlistButton;
    QPushButton *cancelWaitlistButton;
    QPushButton *closeButton;

    SystemController *systemController;
    QString vendorUsername;
    QString vendorCategory;

    void loadMarketDates();
    void updateSelectedDetails();
    void handleBooking();
    void handleJoinWaitlist();
    void handleCancelWaitlist();
    void applyStyles();

protected:
    void showEvent(QShowEvent *event) override;

public:
    BrowseDatesWindow(SystemController *systemController,
                      const QString &username,
                      const QString &category,
                      QWidget *parent = nullptr);

signals:
    void dataChanged();
};

#endif