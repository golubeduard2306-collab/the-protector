#include "startmenu.h"
#include <QVBoxLayout>

startMenu::startMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Fixe la taille de la fenetre à 960x540 px

    // Génère le layout qui contient les éléments de la fenêtre
    QVBoxLayout *layout = new QVBoxLayout();

    //Création des Boutons
    playButton = new QPushButton("Play");
    settButton = new QPushButton("Settings");
    quitButton = new QPushButton("Quit");

    // Connections des boutons aux différents slots
    connect(playButton, SIGNAL(clicked(bool)), this, SLOT(playSignal()));
    connect(settButton, SIGNAL(clicked(bool)), this, SLOT(settSignal()));
    connect(quitButton, SIGNAL(clicked(bool)), this, SLOT(quitSignal()));

    // Ajout des boutons dans le layout
    layout->addWidget(playButton);
    layout->addWidget(settButton);
    layout->addWidget(quitButton);

    setLayout(layout);
}

void startMenu::playSignal()
{
    qDebug("emit signal");
    emit goToPlaySignal(); // Emmet le signal goToPlaySignal
}

void startMenu::settSignal()
{
    emit goToSettSignal(); // Emmet le signal goToSettSignal
}

void startMenu::quitSignal()
{
    emit quitWindowSignal(); // Emmet le signal quitWindowSignal
}

