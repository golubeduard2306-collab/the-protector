// playMenu.cpp
#include "playmenu.h"
#include <QDebug> // Pour le débogage (utile pour vérifier le chargement des images)
#include <QPixmap> // Pour charger des images
#include <QPalette> // Pour l'arrière plan
#include <QApplication> // Pour QApplication::quit() si besoin
#include <QGridLayout> // <-- NOUVEAU : Pour superposer le GIF et le contenu

playMenu::playMenu(QWidget *parent)
    : QWidget(parent) // Utilise la syntaxe QWidget(parent) plus commune
{
    setFixedSize(960, 540); // Fixe la taille de la fenêtre
    setAutoFillBackground(true); // Utile pour que la QPalette fonctionne si utilisée, ou pour la transparence de certains fonds.

    // Initialise les widgets membres
    backgroundGifLabel = new QLabel(this); // Le label pour le GIF
    backgroundMovie = new QMovie(this);    // Le QMovie

    chooseMode = new QLabel(this); //
    storyMode = new QPushButton(this); //
    duoMode = new QPushButton(this); //
    endlessMode = new QPushButton(this); //


    itsBackButton = new QPushButton("BACK", this); // Correctement parenté à 'this'
    bottomButtonsLayout = new QHBoxLayout(); // Pas besoin de parent ici, il sera ajouté à un layout


    // 1. Crée un layout pour ton contenu actuel (titre, boutons)
    mainLayout = new QVBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement

    // 2. Crée un widget "conteneur" pour tes éléments de l'UI
    QWidget *contentContainer = new QWidget(this);
    contentContainer->setLayout(mainLayout); // Définit ton mainLayout comme layout de ce conteneur
    contentContainer->setStyleSheet("background-color: transparent;"); // TRÈS IMPORTANT: Rend ce conteneur transparent pour voir le GIF derrière

    // 3. Crée le QGridLayout qui va superposer le GIF et ton conteneur de contenu
    QGridLayout *rootLayout = new QGridLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0); // Pas de marges pour le layout racine pour que le GIF prenne toute la place
    rootLayout->setSpacing(0); // Pas d'espacement entre les cellules de la grille

    // Ajoute le QLabel du GIF à la première cellule (0,0) du QGridLayout
    rootLayout->addWidget(backgroundGifLabel, 0, 0);

    // Ajoute le widget de contenu à la MÊME cellule (0,0) pour le superposer
    rootLayout->addWidget(contentContainer, 0, 0);

    // Définit ce QGridLayout comme le layout principal de ta fenêtre playMenu
    setLayout(rootLayout);




    setupUi();
    // Permet d'avoirr le son d'arrière plan
    music = new QMediaPlayer();
    music->setSource(QUrl("qrc:/sounds/background.mp3"));
    audioOutput = new QAudioOutput();
    music->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.5);
    music->setLoops(QMediaPlayer::Infinite);
    music->play();

}

QAudioOutput* playMenu::getAudioOutput()
{
    return audioOutput;
}

QMediaPlayer* playMenu::getMusic()
{
    return music;
}


playMenu::~playMenu()
{
    delete music;
    delete audioOutput;
}


void playMenu::setupUi()
{
    // --- Configuration du GIF de fond ---
    QString gifPath = ":/images/images/gifbackstar.gif"; // Chemin de ton GIF dans le .qrc
    backgroundMovie->setFileName(gifPath);

    if (!backgroundMovie->isValid()) {
        qWarning() << "ERREUR: Le GIF de fond n'a pas pu être chargé ou est invalide. Vérifiez le chemin et le .qrc :" << gifPath;
    } else {
        backgroundGifLabel->setMovie(backgroundMovie);
        backgroundGifLabel->setScaledContents(true); // Redimensionne le GIF pour remplir le label
        backgroundMovie->start(); // Démarre l'animation du GIF
        // backgroundGifLabel->show(); // Pas besoin de show() ici car il est déjà dans le layout
    }


    // --- Label de titre ---
    chooseMode->setText("CHOOSE YOUR GAMEMODE");
    chooseMode->setStyleSheet("font-size: 48px; font-weight: bold; color: white; background-color: transparent;"); //
    // mainLayout->addWidget(chooseMode); // Ceci est déjà géré par l'initialisation du contentOverlayLayout dans le constructeur


    // --- Boutons ---
    storyMode->setText("STORY MODE");
    duoMode->setText("DUO MODE");
    endlessMode->setText("ENDLESS MODE"); // Assure-toi que c'est bien "ENDLESS MODE" et non "DUO MODE"

    storyMode->setFixedSize(200, 50);
    duoMode->setFixedSize(200, 50);
    endlessMode->setFixedSize(200, 50);

    // Style commun pour les boutons (fonds transparents)
    QString buttonStyle = "QPushButton {"
                          "background-color: transparent;"
                          "color: white;"
                          "border: 2px solid white;"
                          "border-radius: 5px;"
                          "}"
                          "QPushButton:hover { background-color: rgba(225, 255, 255, 50); }"; // Léger éclaircissement au survol

    storyMode->setStyleSheet(buttonStyle);
    duoMode->setStyleSheet(buttonStyle);
    endlessMode->setStyleSheet(buttonStyle);

    // --- Ajout des widgets au mainLayout (qui est maintenant le layout de contentContainer) ---
    // Ces lignes sont déplacées ici pour suivre la structure du nouveau contentContainer
    mainLayout->addWidget(chooseMode, 0, Qt::AlignCenter); // Ajoute le titre
    mainLayout->addStretch(); //
    mainLayout->addWidget(storyMode, 0, Qt::AlignCenter); //
    mainLayout->addStretch(); //
    mainLayout->addWidget(duoMode, 0, Qt::AlignCenter); //
    mainLayout->addStretch(); //
    mainLayout->addWidget(endlessMode, 0, Qt::AlignCenter); //
    mainLayout->addStretch(); //
    mainLayout->addStretch(); //


    // --- AJOUT DU BOUTON BACK ET DE SON LAYOUT EN BAS À GAUCHE ---

    // Style du bouton "BACK"
    itsBackButton->setFixedSize(120, 40);
    QString backButtonStyle = "QPushButton {"
                              "background-color: transparent;"
                              "color: white;"
                              "font-size: 18px;"
                              "border: 2px solid white;"
                              "border-radius: 10px;"
                              "}"
                              "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }";
    itsBackButton->setStyleSheet(backButtonStyle);

    // Ajoute le bouton "BACK" au bottomButtonsLayout
    bottomButtonsLayout->addWidget(itsBackButton, 0, Qt::AlignBottom | Qt::AlignLeft);
    bottomButtonsLayout->addStretch(); // Pousse le bouton vers la gauche

    // Ajoute un stretch AVANT le bottomButtonsLayout pour pousser le contenu principal vers le haut
    mainLayout->addStretch();

    // Ajoute le bottomButtonsLayout au mainLayout (qui est un QVBoxLayout)
    mainLayout->addLayout(bottomButtonsLayout);


    // --- Connexions des signaux (comme avant) ---
    connect(storyMode, &QPushButton::clicked, this, &playMenu::goToSaveMenuSignal); //
    connect(duoMode, &QPushButton::clicked, this, &playMenu::goToDuoMenuSignal); //
    connect(endlessMode, &QPushButton::clicked, this, &playMenu::goToEndlessMenuSignal); //
    connect(itsBackButton, &QPushButton::clicked, this, &playMenu::goToStartMenu);

    // connect(this, SIGNAL(SaveMenu()), this, SLOT(onSignalDetected())); //
}

// ... (Le reste des implémentations de slots est identique)

void playMenu::goToSaveMenuSignal() {
    emit SaveMenu();
}

void playMenu::goToDuoMenuSignal() {
    emit DuoMenu();
}

void playMenu::goToEndlessMenuSignal() {
    emit EndlessMenu();
}


void playMenu::goToStartMenu() {
    emit StartMenu();
}
