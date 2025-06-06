#include "startmenu.h"
#include <QDebug>
#include <QGridLayout> // <-- Nécessaire pour la superposition du GIF

startMenu::startMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Fixe la taille de la fenêtre à 960x540 px
    setAutoFillBackground(true); // Utile pour la transparence des widgets enfants si nécessaire

    // Initialise les membres nécessaires pour le GIF
    backgroundGifLabel = new QLabel(this); // Important : parenté à 'this'
    backgroundMovie = new QMovie(this);     // Important : parenté à 'this'

    // Initialise les boutons avec 'this' comme parent
    playButton = new QPushButton("Play", this);
    settButton = new QPushButton("Settings", this);
    quitButton = new QPushButton("Quit", this);

    // 1. Crée un layout pour ton contenu (boutons)
    // mainLayout est un membre QVBoxLayout*
    mainLayout = new QVBoxLayout(); // Ce layout contiendra tes boutons
    mainLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement

    // 2. Crée un widget "conteneur" pour tes éléments de l'UI
    // C'est ce conteneur qui sera superposé au GIF
    QWidget *contentContainer = new QWidget(this); // Important : parenté à 'this'
    contentContainer->setLayout(mainLayout); // Définit ton mainLayout comme layout de ce conteneur
    contentContainer->setStyleSheet("background-color: transparent;"); // TRÈS IMPORTANT: Rend ce conteneur transparent pour voir le GIF derrière

    // 3. Crée le QGridLayout qui va superposer le GIF et ton conteneur de contenu
    QGridLayout *rootLayout = new QGridLayout(this); // Important : parenté à 'this'
    rootLayout->setContentsMargins(0, 0, 0, 0); // Pas de marges pour le layout racine
    rootLayout->setSpacing(0); // Pas d'espacement entre les cellules

    // Ajoute le QLabel du GIF à la première cellule (0,0) du QGridLayout
    rootLayout->addWidget(backgroundGifLabel, 0, 0);

    // Ajoute le widget de contenu à la MÊME cellule (0,0) pour le superposer
    rootLayout->addWidget(contentContainer, 0, 0);

    // Définit ce QGridLayout comme le layout principal de ta fenêtre startMenu
    setLayout(rootLayout);

    // Appel de la fonction utilitaire pour le GIF
    setupAnimatedBackground(":/images/images/gifstartmenu.gif"); // Chemin de ton GIF dans le .qrc

    // Appel de la méthode pour configurer les éléments visuels de la page et leurs connexions
    setupUi();
}

startMenu::~startMenu()
{

}

void startMenu::setupAnimatedBackground(const QString &gifPath)
{
    backgroundMovie->setFileName(gifPath);

    if (!backgroundMovie->isValid()) {
        qWarning() << "ERREUR: Le GIF de fond n'a pas pu être chargé ou est invalide. Vérifiez le chemin et le .qrc :" << gifPath;
    } else {
        backgroundGifLabel->setMovie(backgroundMovie);
        backgroundGifLabel->setScaledContents(true);
        backgroundMovie->start();
    }
}

void startMenu::setupUi()
{
    // --- Configuration des boutons ---
    playButton->setText("PLAY");
    settButton->setText("SETTINGS");
    quitButton->setText("QUIT");

    playButton->setFixedSize(150, 50);
    settButton->setFixedSize(150, 50);
    quitButton->setFixedSize(150, 50);

    QString buttonStyle = "QPushButton {"
                          "background-color: black;" // Fond transparent
                          "color: white;"                 // Texte blanc
                          "border: 2px solid white;"      // Bordure
                          "border-radius: 5px;"
                          "}"
                          "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }";

    playButton->setStyleSheet(buttonStyle);
    settButton->setStyleSheet(buttonStyle);
    quitButton->setStyleSheet(buttonStyle);

    // --- Ajout des widgets au mainLayout (qui est le layout de contentContainer) ---
    // Ces lignes sont déplacées ici après la création du contentContainer

    mainLayout->addStretch();
    mainLayout->addWidget(playButton, 0, Qt::AlignCenter); // Le titre "CHOOSE YOUR GAMEMODE" (ou "THE PROTECTOR")
    mainLayout->addStretch();
    mainLayout->addWidget(settButton, 0, Qt::AlignCenter); // Le bouton "PLAY"
    mainLayout->addStretch();
    mainLayout->addWidget(quitButton, 0, Qt::AlignCenter); // Le bouton "SETTINGS"
    mainLayout->addStretch();


    // --- Connexions des signaux et slots ---
    // Utilisation de la syntaxe moderne pour la sécurité
    connect(playButton, &QPushButton::clicked, this, &startMenu::playClickedSlot);
    connect(settButton, &QPushButton::clicked, this, &startMenu::settClickedSlot);
    connect(quitButton, &QPushButton::clicked, this, &startMenu::quitClickedSlot);
}

// Implémentations des slots intermédiaires
void startMenu::playClickedSlot()
{
    qDebug() << "startMenu: Bouton Play cliqué. Émission du signal goToPlaySignal.";
    emit goToPlaySignal();
}

void startMenu::settClickedSlot()
{
    qDebug() << "startMenu: Bouton Settings cliqué. Émission du signal goToSettSignal.";
    emit goToSettSignal();
}

void startMenu::quitClickedSlot()
{
    qDebug() << "startMenu: Bouton Quit cliqué. Émission du signal quitWindowSignal.";
    emit quitWindowSignal();
}
