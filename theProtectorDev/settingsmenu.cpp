#include "settingsmenu.h"

settingsMenu::settingsMenu(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(960, 540);

    QVBoxLayout *layout = new QVBoxLayout();

    backButton = new QPushButton("BACK");
    musicSlider = new QSlider();
    sfxSlider = new QSlider();

    // connect(backButton, SIGNAL(clicked(bool)), this, SLOT(goToBackSignal()));

    layout->addWidget(musicSlider);
    layout->addWidget(sfxSlider);
    layout->addWidget(backButton);

    this->setLayout(layout);
}
