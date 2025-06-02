#include "pausemenu.h"

pauseMenu::pauseMenu(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(960, 540); // Fixe la taille de la fenetre à 960x540 px

    // Génère le layout qui contient les éléments de la fenêtre
    QVBoxLayout *layout = new QVBoxLayout();

    //Création des boutons
    resumeButton = new QPushButton("Resume");
    restartButton = new QPushButton("Restart");
    quitLevelButton = new QPushButton("Quit Level");


}
