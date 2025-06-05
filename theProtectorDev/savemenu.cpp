#include "savemenu.h"
#include <QDebug>    // Pour les messages de débogage
#include <QPixmap>   // Pour les images
#include <QPalette>  // Pour l'arrière-plan
#include <QGridLayout> // <-- NOUVEAU : Pour superposer le GIF et le contenu
#include <QMovie>



SaveMenu::SaveMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Taille fixe de la fenêtre comme les autres menus
    setAutoFillBackground(true); // Nécessaire pour QPalette

    // Initialise les widgets membres
    backgroundGifLabel = new QLabel(this); // Le label pour le GIF
    backgroundMovie = new QMovie(this);    // Le QMovie


    // 1. Crée un layout pour ton contenu actuel (titre, boutons)
    mainLayout = new QVBoxLayout();
    mainLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement

    // Initialisation des widgets membres
    titleLabel = new QLabel(this);
    saveSlot1Button = new QPushButton(this);
    saveSlot2Button = new QPushButton(this);
    saveSlot3Button = new QPushButton(this);
    backButton = new QPushButton(this);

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
}

SaveMenu::~SaveMenu()
{
    // Qt gère la mémoire des enfants.
}



void SaveMenu::setupUi()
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


    // --- 1. Titre ---
    titleLabel->setText("CHOOSE YOUR SAVE");
    titleLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: white; background-color: transparent;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Ajoute un espace avant les boutons de sauvegarde
    mainLayout->addStretch();

    // --- 2. Boutons de sauvegarde ---
    QString buttonStyle = "QPushButton {"
                          "background-color: transparent;"
                          "color: white;"
                          "border: 2px solid white;"
                          "border-radius: 5px;"
                          "}"
                          "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }"; // Léger éclaircissement au survol


    saveSlot1Button->setText("NEW SAVE");
    saveSlot1Button->setFixedSize(400, 70); // Taille des boutons de sauvegarde
    saveSlot1Button->setStyleSheet(buttonStyle);
    mainLayout->addWidget(saveSlot1Button, 0, Qt::AlignCenter);

    mainLayout->addSpacing(20); // Espace entre les boutons

    saveSlot2Button->setText("NEW SAVE");
    saveSlot2Button->setFixedSize(400, 70);
    saveSlot2Button->setStyleSheet(buttonStyle);
    mainLayout->addWidget(saveSlot2Button, 0, Qt::AlignCenter);

    mainLayout->addSpacing(20);

    saveSlot3Button->setText("NEW SAVE");
    saveSlot3Button->setFixedSize(400, 70);
    saveSlot3Button->setStyleSheet(buttonStyle);
    mainLayout->addWidget(saveSlot3Button, 0, Qt::AlignCenter);

    // Ajoute un espace après les boutons de sauvegarde
    mainLayout->addStretch();

    // --- 3. Bouton "Back" ---
    // Utilise un QHBoxLayout pour le positionner en bas à gauche
    bottomLayout = new QHBoxLayout();
    backButton->setText("BACK");
    backButton->setFixedSize(120, 40); // Taille du bouton "Back"
    backButton->setStyleSheet("QPushButton {"
                              "background-color: white;"
                              "color: black;"
                              "font-size: 18px;"
                              "border: none;"
                              "border-radius: 10px;" // Coins arrondis
                              "padding: 5px 10px;"
                              "}"
                              "QPushButton:hover { background-color: lightgray; }");
    bottomLayout->addWidget(backButton, 0, Qt::AlignBottom | Qt::AlignLeft); // Alignement en bas à gauche
    bottomLayout->addStretch(); // Pousse le bouton vers la gauche

    mainLayout->addLayout(bottomLayout); // Ajoute ce layout en bas du mainLayout

    // --- Connexions des signaux et slots ---
    connect(saveSlot1Button, &QPushButton::clicked, this, [this](){ emit saveSlotSelected(1); });
    connect(saveSlot2Button, &QPushButton::clicked, this, [this](){ emit saveSlotSelected(2); });
    connect(saveSlot3Button, &QPushButton::clicked, this, [this](){ emit saveSlotSelected(3); });
    connect(backButton, &QPushButton::clicked, this, &SaveMenu::onBackButtonClicked);
}

// Implémentations des slots
void SaveMenu::onSaveSlot1Clicked()
{
    // Logique pour gérer la sauvegarde sur le slot 1
}

void SaveMenu::onSaveSlot2Clicked()
{
    // Logique pour gérer la sauvegarde sur le slot 2
}

void SaveMenu::onSaveSlot3Clicked()
{
    // Logique pour gérer la sauvegarde sur le slot 3
}

void SaveMenu::onBackButtonClicked()
{
    emit backToPreviousPage(); // Émet le signal pour revenir en arrière
}
