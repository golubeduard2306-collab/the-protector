#include "savemenu.h"
#include <QDebug>    // Pour les messages de débogage
#include <QPixmap>   // Pour les images
#include <QPalette>  // Pour l'arrière-plan

SaveMenu::SaveMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Taille fixe de la fenêtre comme les autres menus
    setAutoFillBackground(true); // Nécessaire pour QPalette

    // Initialisation du layout principal
    mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement
    mainLayout->setContentsMargins(50, 50, 50, 50); // Marges autour du contenu
    setLayout(mainLayout);

    // Initialisation des widgets membres
    titleLabel = new QLabel(this);
    saveSlot1Button = new QPushButton(this);
    saveSlot2Button = new QPushButton(this);
    saveSlot3Button = new QPushButton(this);
    backButton = new QPushButton(this);

    // Appel des méthodes de configuration
    setBackground();
    setupUi();
}

SaveMenu::~SaveMenu()
{
    // Qt gère la mémoire des enfants.
}

void SaveMenu::setBackground()
{
    // Utilise l'image de fond étoilée comme sur l'image
    QString backgroundImagePath = ":/images/backMenuImage.jpg"; // Tu peux réutiliser l'image du playMenu
    QPixmap backgroundPixmap(backgroundImagePath);

    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond du menu de sauvegarde n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette);
    }
}

void SaveMenu::setupUi()
{

    // --- Arrière-Plan ---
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

    // --- 1. Titre ---
    titleLabel->setText("CHOOSE YOUR SAVE");
    titleLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: white; background-color: transparent;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Ajoute un espace avant les boutons de sauvegarde
    mainLayout->addStretch();

    // --- 2. Boutons de sauvegarde ---
    QString saveButtonStyle = "QPushButton {"
                              "background-color: white;"
                              "color: black;"
                              "font-size: 24px;"
                              "font-weight: bold;"
                              "border: none;"
                              "border-radius: 25px;" // Pour les coins arrondis comme sur l'image
                              "padding: 10px 20px;"
                              "}"
                              "QPushButton:hover { background-color: lightgray; }";

    saveSlot1Button->setText("NEW SAVE");
    saveSlot1Button->setFixedSize(400, 70); // Taille des boutons de sauvegarde
    saveSlot1Button->setStyleSheet(saveButtonStyle);
    mainLayout->addWidget(saveSlot1Button, 0, Qt::AlignCenter);

    mainLayout->addSpacing(20); // Espace entre les boutons

    saveSlot2Button->setText("NEW SAVE");
    saveSlot2Button->setFixedSize(400, 70);
    saveSlot2Button->setStyleSheet(saveButtonStyle);
    mainLayout->addWidget(saveSlot2Button, 0, Qt::AlignCenter);

    mainLayout->addSpacing(20);

    saveSlot3Button->setText("NEW SAVE");
    saveSlot3Button->setFixedSize(400, 70);
    saveSlot3Button->setStyleSheet(saveButtonStyle);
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
