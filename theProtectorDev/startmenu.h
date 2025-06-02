#ifndef STARTMENU_H
#define STARTMENU_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>

class startMenu : public QWidget
{
private:
    QPushButton *playButton;
    QPushButton *settButton;
    QPushButton *quitButton;
public:
    startMenu(QWidget *parent = nullptr);
};

#endif // STARTMENU_H
