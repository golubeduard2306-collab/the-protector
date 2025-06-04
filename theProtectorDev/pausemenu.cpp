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

    connect(resumeButton, SIGNAL(clicked(bool)), this, SLOT(resumeGameSignal()));
    connect(restartButton, SIGNAL(clicked(bool)), this, SLOT(restartGameSignal()));
    connect(quitLevelButton, SIGNAL(clicked(bool)), this, SLOT(quitLevelSignal()));

    layout->addWidget(resumeButton);
    layout->addWidget(restartButton);
    layout->addWidget(quitLevelButton);

    setLayout(layout);

}

void pauseMenu::resumeGameSignal()
{
    emit goToResumeGame();
}

void pauseMenu::restartGameSignal()
{
    emit goToRestartGame();
}

void pauseMenu::quitLevelSignal()
{
    emit goToQuitLevel();
}

void pauseMenu::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        // qDebug() << "Escape pressé !";
        emit goToResumeGame();
    }
}
