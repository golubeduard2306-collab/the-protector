// playmenu.cpp
#include "playmenu.h"
#include <QDebug> // Pour le débogage (utile pour vérifier le chargement des images)
#include <QPixmap> // Pour charger des images
#include <QPalette> //pour l'arrière plan


playMenu::playMenu(QWidget *parent)
    : QWidget(parent) // Utilise la syntaxe QWidget(parent) plus commune
{
    // C'est ici que tu initialises les layouts et widgets.
    // L'ordre est important : d'abord le layout principal, puis les widgets.
    setFixedSize(960, 540);
    mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    setLayout(mainLayout); // Définit ce layout comme le layout de playMenu

    // Initialise les widgets déclarés dans le .h
    chooseMode = new QLabel(this);
    storyMode = new QPushButton(this);
    duoMode = new QPushButton(this);
    endlessMode = new QPushButton(this);

    // Prend tout l'arriere plan de l'image
    setAutoFillBackground(true);

    // Appelle la méthode pour configurer les éléments visuels de la page
    setupUi();
}

playMenu::~playMenu()
{

}


void playMenu::setupUi()
{

    QString backgroundImagePath = ":/images/images/backMenuImage.jpg"; // Ton chemin de ressource
    QPixmap backgroundPixmap(backgroundImagePath);

    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        // Redimensionne l'image pour qu'elle corresponde exactement à la taille fixe de ta fenêtre.
        // Qt::KeepAspectRatioByExpanding garantit que l'image couvre toute la zone,
        // et Qt::SmoothTransformation pour une meilleure qualité de redimensionnement.
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap); // Applique le pixmap à la couleur de fond de la fenêtre
        setPalette(palette); // Applique la palette à ton widget playMenu
    }


    // Label de titre
    chooseMode->setText("CHOOSE YOUR GAMEMODE");
    chooseMode->setStyleSheet("font-size: 48px; font-weight: bold; color: white; background-color: transparent;");
    mainLayout->addWidget(chooseMode);



    storyMode->setText("STORY MODE");
    duoMode->setText("DUO MODE");
    endlessMode->setText("ENDLESS MODE");

    storyMode->setFixedSize(200, 50);
    duoMode->setFixedSize(200, 50);
    endlessMode->setFixedSize(200, 50);

    mainLayout->addStretch();
    mainLayout->addWidget(storyMode, 0, Qt::AlignCenter);
    mainLayout->addStretch();
    mainLayout->addWidget(duoMode, 0, Qt::AlignCenter);
    mainLayout->addStretch(); //on ajoute des l'espace entre les boutons
    mainLayout->addWidget(endlessMode, 0, Qt::AlignCenter);
    mainLayout->addStretch();


    // Quand storyMode est cliqué, il appelle le slot goToSaveMenuSignal()
    connect(storyMode, &QPushButton::clicked, this, &playMenu::goToSaveMenuSignal); //

    // Quand duoMode est cliqué, il appelle le slot goToDuoMenuSignal()
    connect(duoMode, &QPushButton::clicked, this, &playMenu::goToDuoMenuSignal); //

    // Quand endlessMode est cliqué, il appelle le slot goToEndlessMenuSignal()
    connect(endlessMode, &QPushButton::clicked, this, &playMenu::goToEndlessMenuSignal); //

    connect(this, SIGNAL(SaveMenu()), this, SLOT(onSignalDetected()));




}

void playMenu::goToSaveMenuSignal() {
    emit SaveMenu();
}

void playMenu::goToDuoMenuSignal() {
    emit DuoMenu();
}

void playMenu::goToEndlessMenuSignal() {
    emit EndlessMenu();
}


