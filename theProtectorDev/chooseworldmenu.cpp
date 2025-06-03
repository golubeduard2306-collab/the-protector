#include "chooseworldmenu.h"
#include <QFont> // Pour la gestion des polices
#include <QDebug> // Pour le débogage si nécessaire
#include <QPalette>

ChooseWorldMenu::ChooseWorldMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);
    setAutoFillBackground(true);
    setbackground();
    setupUi();
    applyStyling();
}

void ChooseWorldMenu::setbackground()
{
    QString backgroundImagePath = ":/images/images/backMenuImage.jpg"; // Assure-toi que cette image est dans ton .qrc
    QPixmap backgroundPixmap(backgroundImagePath);
    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond 'backEgypt.png' n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette);
    }
}

ChooseWorldMenu::~ChooseWorldMenu()
{
    // La gestion mémoire des enfants est faite par Qt
}

void ChooseWorldMenu::setupUi()
{
    mainLayout = new QVBoxLayout(this);
    worldsLayout = new QVBoxLayout();

    // Titre (inspiré du PDF, page 5)
    titleLabel = new QLabel("CHOOSE YOUR WORLD", this); // Ou "CHOOSE YOUR LVL" comme sur la page 5 du PDF [cite: 5]
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Boutons Monde (noms de variables du diagramme, texte du PDF page 5)
    itsWorldEgypt = new QPushButton("EGYPT\nSTAGE-1\n5/5", this); // [cite: 5]
    itsWorldAlaska = new QPushButton("AMAZONIA\nSTAGE-2\n3/5", this); // Visuel "AMAZONIA"[cite: 5], variable "itsWorldAlaska"
    itsWorldParis = new QPushButton("USA\nLOCKED", this); // Visuel "USA LOCKED"[cite: 5], variable "itsWorldParis"
    itsWorldParis->setEnabled(false); // Basé sur l'image "LOCKED" [cite: 5]

    worldsLayout->addWidget(itsWorldEgypt);
    worldsLayout->addWidget(itsWorldAlaska);
    worldsLayout->addWidget(itsWorldParis);
    worldsLayout->addStretch();

    mainLayout->addLayout(worldsLayout);
    mainLayout->addStretch(1);

    // Boutons de navigation du bas (noms de variables du diagramme, texte du PDF page 5)
    bottomButtonsLayout = new QHBoxLayout();
    itsBackButton = new QPushButton("BACK", this); // [cite: 5]
    itsUpgrade = new QPushButton("UPGRADE", this); // [cite: 5] (le membre est itsUpgrade, c'est un QPushButton)

    bottomButtonsLayout->addWidget(itsBackButton);
    bottomButtonsLayout->addStretch(1);
    bottomButtonsLayout->addWidget(itsUpgrade);

    mainLayout->addLayout(bottomButtonsLayout);
    setLayout(mainLayout);

    // Connexions des signaux et slots en utilisant les noms du diagramme
    connect(itsWorldEgypt, &QPushButton::clicked, this, &ChooseWorldMenu::GoToEgyptMenu);
    connect(itsWorldAlaska, &QPushButton::clicked, this, &ChooseWorldMenu::GoToAlaskaMenu);
    // itsWorldParis est désactivé, mais on pourrait connecter GoToParisMenu s'il devenait actif
    // connect(itsWorldParis, &QPushButton::clicked, this, &ChooseWorldMenu::GoToParisMenu);
    connect(itsBackButton, &QPushButton::clicked, this, &ChooseWorldMenu::GoToGameMenu);
    connect(itsUpgrade, &QPushButton::clicked, this, &ChooseWorldMenu::GoToUpgrade);
}

void ChooseWorldMenu::applyStyling()
{
    // Style de base inspiré du PDF (157.pdf, page 5)
    this->setStyleSheet(
        //"QWidget { background-color: black; color: white; }"
        "QLabel { font-size: 28px; font-weight: bold; color: white; margin-bottom: 20px; }"
        "QPushButton { "
        "   background-color: white; color: black; border: 2px solid #555555;"
        "   border-radius: 20px; padding: 15px; font-size: 18px; font-weight: bold; min-height: 70px; text-align: center;"
        "}"
        "QPushButton:disabled { background-color: #777777; color: #cccccc; }"
        "QPushButton#itsBackButtonCss, QPushButton#itsUpgradeCss { padding: 12px; min-height: 45px; border-radius: 10px; }" // Noms d'objets pour style spécifique
        );

    // Nommer les objets pour un style CSS plus ciblé si nécessaire
    itsBackButton->setObjectName("itsBackButtonCss");
    itsUpgrade->setObjectName("itsUpgradeCss");

    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(30);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    // Mettre à jour le texte des boutons avec plusieurs lignes correctement
    itsWorldEgypt->setStyleSheet("QPushButton { text-align: center; white-space: pre-wrap; }");
    itsWorldAlaska->setStyleSheet("QPushButton { text-align: center; white-space: pre-wrap; }");
    itsWorldParis->setStyleSheet("QPushButton { text-align: center; white-space: pre-wrap; }");
}

// --- Implémentation des Slots ---
void ChooseWorldMenu::GoToEgyptMenu()
{
    qDebug() << "Slot GoToEgyptMenu called";
    if (itsWorldParis->isEnabled()) { // Bonne pratique de vérifier si le bouton est actif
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
