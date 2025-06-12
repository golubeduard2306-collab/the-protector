#include "chooseworldmenu.h"
#include <QFont>
#include <QDebug>
#include <QPixmap>   // Utilisé par QMovie pour charger le GIF si besoin, ou pour d'autres images
#include <QPalette>  // Pas directement utilisé pour le GIF, mais classe utile
#include <QGridLayout> // Pour la superposition du GIF et du contenu
#include <QMovie>    // Pour les GIFs

ChooseWorldMenu::ChooseWorldMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);
    setAutoFillBackground(true); // Utile pour la transparence des widgets enfants si nécessaire

    // NOUVEAU : Initialise les membres pour le GIF
    backgroundGifLabel = new QLabel(this);
    backgroundMovie = new QMovie(this);

    // Initialisation des autres widgets (avec 'this' comme parent)
    titleLabel = new QLabel("CHOOSE YOUR WORLD", this);
    itsWorldEgypt = new QPushButton("EGYPT\nSTAGE-1\n1/5", this);
    itsWorldAlaska = new QPushButton("ALASKA\nLOCKED", this);
    itsWorldAlaska->setDisabled(true);
    itsWorldParis = new QPushButton("PARIS\nLOCKED", this);
    itsWorldParis->setDisabled(true);
    itsBackButton = new QPushButton("BACK", this);
    itsUpgrade = new QPushButton("UPGRADE", this);



    // --- DÉBUT MODIFICATION MAJEURE POUR LE GIF ET LAYOUT ---

    // 1. Crée le layout pour ton contenu actuel (titre, boutons)
    // mainLayout est un membre QVBoxLayout*
    mainLayout = new QVBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement
    mainLayout->setContentsMargins(50, 50, 50, 50); // Marges autour du contenu

    // 2. Crée un widget "conteneur" pour tes éléments de l'UI
    // C'est ce conteneur qui sera superposé au GIF
    QWidget *contentContainer = new QWidget(this); // Parenté à 'this'
    contentContainer->setLayout(mainLayout); // Définit ton mainLayout comme layout de ce conteneur
    contentContainer->setStyleSheet("background-color: transparent;"); // TRÈS IMPORTANT: Rend ce conteneur transparent pour voir le GIF derrière

    // 3. Crée le QGridLayout qui va superposer le GIF et ton conteneur de contenu
    QGridLayout *rootLayout = new QGridLayout(this); // Parenté à 'this'
    rootLayout->setContentsMargins(0, 0, 0, 0); // Pas de marges pour le layout racine
    rootLayout->setSpacing(0); // Pas d'espacement entre les cellules

    // Ajoute le QLabel du GIF à la première cellule (0,0) du QGridLayout
    rootLayout->addWidget(backgroundGifLabel, 0, 0);

    // Ajoute le widget de contenu à la MÊME cellule (0,0) pour le superposer
    rootLayout->addWidget(contentContainer, 0, 0);

    // Définit ce QGridLayout comme le layout principal de ta fenêtre ChooseWorldMenu
    setLayout(rootLayout);

    // --- FIN MODIFICATION MAJEURE POUR LE GIF ET LAYOUT ---


    // NOUVEAU : Appel de la fonction utilitaire pour le GIF
    // Assure-toi que ce GIF existe dans ton .qrc et est correct
    // Utilise le chemin de ton GIF réel (ex: gifbackstar.gif, animated_bg.gif, etc.)
    setupAnimatedBackground(":/images/images/gifbackstar.gif"); // REMPLACE PAR LE CHEMIN DE TON GIF RÉEL

    setupUi();
    applyStyling(); // Applique les styles aux widgets (important après setupUi)
}

// NOUVELLE FONCTION : pour configurer le fond animé
void ChooseWorldMenu::setupAnimatedBackground(const QString &gifPath)
{
    backgroundMovie->setFileName(gifPath);

    if (!backgroundMovie->isValid()) {
        qWarning() << "ERREUR: Le GIF de fond n'a pas pu être chargé ou est invalide. Vérifiez le chemin et le .qrc :" << gifPath;
    } else {
        backgroundGifLabel->setMovie(backgroundMovie);
        backgroundGifLabel->setScaledContents(true); // Redimensionne le GIF pour remplir le label
        backgroundMovie->start(); // Démarre l'animation du GIF
    }
}

ChooseWorldMenu::~ChooseWorldMenu()
{
    // La gestion mémoire des enfants est faite par Qt
}

void ChooseWorldMenu::setupUi()
{
    worldsLayout = new QVBoxLayout(); // Le layout qui contient tes boutons de monde

    // Titre
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    mainLayout->addSpacing(30); // Espace sous le titre

    // --- Ajout des boutons de monde avec espacement ---
    worldsLayout->addStretch(); // Ajoute un stretch en haut pour pousser le bloc de boutons vers le bas

    // Pour "EGYPT"
    itsWorldEgypt->setFixedSize(600, 80);
    worldsLayout->addWidget(itsWorldEgypt, 0, Qt::AlignCenter);
    worldsLayout->addSpacing(60); // ESPACE VERTICAL : 40 pixels d'espace après le bouton "EGYPT"

    // Pour "AMAZONIA"
    itsWorldAlaska->setFixedSize(600, 80);
    worldsLayout->addWidget(itsWorldAlaska, 0, Qt::AlignCenter);
    worldsLayout->addSpacing(60); // ESPACE VERTICAL : 40 pixels d'espace après le bouton "AMAZONIA"

    // Pour "USA"
    itsWorldParis->setFixedSize(600, 80);
    worldsLayout->addWidget(itsWorldParis, 0, Qt::AlignCenter);

    worldsLayout->addStretch(); // Ajoute un stretch en bas pour centrer le bloc de boutons verticalement

    mainLayout->addLayout(worldsLayout);

    // Boutons de navigation du bas
    bottomButtonsLayout = new QHBoxLayout();
    bottomButtonsLayout->addWidget(itsBackButton);
    bottomButtonsLayout->addStretch(1);
    bottomButtonsLayout->addWidget(itsUpgrade);

    mainLayout->addLayout(bottomButtonsLayout);

    // Connexions des signaux et slots
    connect(itsWorldEgypt, &QPushButton::clicked, this, &ChooseWorldMenu::GoToEgyptMenu);
    connect(itsWorldAlaska, &QPushButton::clicked, this, &ChooseWorldMenu::GoToAlaskaMenu);
    connect(itsWorldParis, &QPushButton::clicked, this, &ChooseWorldMenu::GoToParisMenu);
    connect(itsBackButton, &QPushButton::clicked, this, &ChooseWorldMenu::GoToGameMenu);
    connect(itsUpgrade, &QPushButton::clicked, this, &ChooseWorldMenu::GoToUpgrade);
}

void ChooseWorldMenu::applyStyling()
{
    // On vide la feuille de style du widget principal, car le GIF gère le fond.
    this->setStyleSheet("");

    // Style pour le titre (QLabel)
    titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: white; background-color: transparent; margin-bottom: 20px;");

    // Style pour les QPushButton (les boutons de monde et les boutons du bas)
    // TRÈS IMPORTANT : Mettre background-color: transparent; pour voir le GIF derrière.
    QString buttonBaseStyle = "QPushButton { "
                              "   background-color: transparent; color: white; border: 2px solid #555555;" // Fond transparent
                              "   border-radius: 20px; padding: 15px; font-size: 18px; font-weight: bold; min-height: 70px; text-align: center;"
                              "}"
                              "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }" // Animation au survol
                              "QPushButton:disabled { background-color: rgba(119, 119, 119, 100); color: #cccccc; border-color: #444444; }";


    itsWorldEgypt->setStyleSheet(buttonBaseStyle);
    itsWorldAlaska->setStyleSheet(buttonBaseStyle);
    itsWorldParis->setStyleSheet(buttonBaseStyle); // Le bouton désactivé aura aussi un fond transparent

    // Styles spécifiques pour les boutons du bas si différents
    QString bottomButtonStyle = "QPushButton { "
                                "   background-color: transparent; color: white; border: 2px solid #555555;" // Fond transparent
                                "   border-radius: 10px; padding: 12px; font-size: 18px; font-weight: bold; min-height: 45px; text-align: center;"
                                "}"
                                "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }"
                                "QPushButton:disabled { background-color: rgba(119, 119, 119, 100); color: #cccccc; border-color: #444444; }";


    itsBackButton->setStyleSheet(bottomButtonStyle);
    itsUpgrade->setStyleSheet(bottomButtonStyle);

    // Mettre à jour le texte des boutons avec plusieurs lignes correctement
    // Attention : ces styles vont écraser les styles précédents si appliqués après
    itsWorldEgypt->setStyleSheet(itsWorldEgypt->styleSheet() + "white-space: pre-wrap;");
    itsWorldAlaska->setStyleSheet(itsWorldAlaska->styleSheet() + "white-space: pre-wrap;");
    itsWorldParis->setStyleSheet(itsWorldParis->styleSheet() + "white-space: pre-wrap;");

    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(30);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
}

// --- Implémentation des Slots ---
void ChooseWorldMenu::GoToEgyptMenu()
{
    qDebug() << "Slot GoToEgyptMenu called";
    if (itsWorldEgypt->isEnabled()) { // Bonne pratique de vérifier si le bouton est actif
        emit egyptMenuRequested();
    }
}

void ChooseWorldMenu::GoToAlaskaMenu()
{
    qDebug() << "Slot GoToAlaskaMenu called";
    if (itsWorldAlaska->isEnabled()) { // Bonne pratique de vérifier si le bouton est actif
        emit alaskaMenuRequested();
    }
}

void ChooseWorldMenu::GoToParisMenu()
{
    // Ce slot pourrait être appelé si le monde "Paris" (visuellement USA) est débloqué
    qDebug() << "Slot GoToParisMenu called";
    if (itsWorldParis->isEnabled()) { // Bonne pratique de vérifier si le bouton est actif
        emit parisMenuRequested();
    }
}

void ChooseWorldMenu::GoToGameMenu() // Correspond au bouton "BACK"
{
    qDebug() << "Slot GoToGameMenu (BACK) called";
    emit gameMenuRequested();
}

void ChooseWorldMenu::GoToUpgrade()
{
    qDebug() << "Slot GoToUpgrade called";
    emit upgradeRequested();
}

void ChooseWorldMenu::updateUnlockedLevelEgypt(int level)
{
    if (level > unlockedLevel)
    {
        unlockedLevel = level;
        itsWorldEgypt->setText(QString("EGYPT\nSTAGE-1\n%1/5").arg(unlockedLevel));
    }
}

void ChooseWorldMenu::unlockedWorld(int world)
{
    itsWorld = world;
    switch (itsWorld) {
    case 2:
        itsWorldEgypt->setText(QString("EGYPT\nSTAGE-1\n5/5"));
        itsWorldAlaska->setDisabled(false);
        itsWorldAlaska->setText(QString("ALASKA\nSTAGE-2\n%1/5").arg(unlockedLevel));
        itsWorldParis->setDisabled(true);
        break;
    case 3:
        itsWorldEgypt->setText(QString("EGYPT\nSTAGE-1\n5/5"));
        itsWorldAlaska->setDisabled(false);
        itsWorldEgypt->setText(QString("ALASKA\nSTAGE-2\n5/5"));
        itsWorldParis->setDisabled(false);
        itsWorldAlaska->setText(QString("PARIS\nSTAGE-3\n%1/5").arg(unlockedLevel));
        break;
    default:
        break;
    }
}

void ChooseWorldMenu::setItsLevel(int level)
{
    unlockedLevel = level;
    switch (itsWorld) {
    case 1:
        itsWorldEgypt->setText(QString("EGYPT\nSTAGE-1\n%1/5").arg(unlockedLevel));
        break;
    default:
        break;
    }
}

int ChooseWorldMenu::getItsWorld()
{
    return itsWorld;
}
