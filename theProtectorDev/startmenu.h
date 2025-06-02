#ifndef STARTMENU_H
#define STARTMENU_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QDebug>

class startMenu : public QWidget{
    Q_OBJECT

private:
    QPushButton *playButton;
    QPushButton *settButton;
    QPushButton *quitButton;
public:
    startMenu(QWidget *parent = nullptr);
signals:
    void goToPlaySignal();
    void goToSettSignal();
    void quitWindowSignal();
private slots:
    void playSignal();
    void settSignal();
    void quitSignal();
};

#endif // STARTMENU_H
