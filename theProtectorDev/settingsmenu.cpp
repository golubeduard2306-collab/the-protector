#include "settingsmenu.h"

settingsMenu::settingsMenu(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(960, 540); // Fixe la taille de la fenetre à 960x540 px

    // Génère le layout qui contient les éléments de la fenêtre
    QVBoxLayout *layout = new QVBoxLayout();

    // Création des boutons et Sliders
    backButton = new QPushButton("BACK");
    musicSlider = new QSlider();
    sfxSlider = new QSlider();

    // Connection Des boutons et Slider
    connect(backButton, SIGNAL(clicked(bool)), this, SLOT(goToBackSignal()));

    // Ajouts des éléments dans le layout
    layout->addWidget(musicSlider);
    layout->addWidget(sfxSlider);
    layout->addWidget(backButton);

    setLayout(layout);
}

void settingsMenu::goToBackSignal()
{
    emit settingsMenuBack(); // Emmet le signal settingsMenuBack
}
