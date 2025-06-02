#include "startmenu.h"
#include <QVBoxLayout>

startMenu::startMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);

    QVBoxLayout *layout = new QVBoxLayout();

    playButton = new QPushButton("Play");
    settButton = new QPushButton("Settings");
    quitButton = new QPushButton("Quit");

    layout->addWidget(playButton);
    layout->addWidget(settButton);
    layout->addWidget(quitButton);

    this->setLayout(layout);
}
