#include "chooselevelegyptmenu.h"
#include <QDebug>
#include <QPixmap>
#include <QPalette>
#include <QApplication> // Pour QApplication::quit() si besoin

ChooseLevelEgyptMenu::ChooseLevelEgyptMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Taille fixe de la fenêtre
    setAutoFillBackground(true); // Nécessaire pour QPalette

    // Initialisation du layout principal
    mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setContentsMargins(50, 50, 50, 50); // Marges autour du contenu
    setLayout(mainLayout);

    // Initialisation des widgets membres
    titleLabel = new QLabel(this);
    level1Button = new QPushButton(this);
    level2Button = new QPushButton(this);
    level3Button = new QPushButton(this);
    level4Button = new QPushButton(this);
    bossButton = new QPushButton(this);
    backButton = new QPushButton(this);
    upgradeButton = new QPushButton(this);
    level2Button->setDisabled(true);
    level3Button->setDisabled(true);
    level4Button->setDisabled(true);
    bossButton->setDisabled(true);

    switch (itsLevel) {
    case 2:
        level2Button->setDisabled(false);
        break;
    case 3:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        break;
    case 4:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        level4Button->setDisabled(false);
        break;
    case 5:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        level4Button->setDisabled(false);
        bossButton->setDisabled(false);
        break;
    default:
        break;
    }

    // Appel des méthodes de configuration
    setBackground(); // Appel de la méthode pour définir l'arrière-plan
    setupUi();
}

ChooseLevelEgyptMenu::~ChooseLevelEgyptMenu()
{
    // Qt gère la mémoire des enfants.
}

void ChooseLevelEgyptMenu::setBackground()
{
    // C'est ici que tu définis l'image de fond "backEgypt"
    QString backgroundImagePath = ":/images/images/backEgypt.jpg"; // Assure-toi que cette image est dans ton .qrc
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

void ChooseLevelEgyptMenu::setupUi()
{
    // --- Styles communs pour les boutons de niveau ---
    QString levelButtonStyle = "QPushButton {"
                               "background-color: #FFD700;" // Couleur jaune/or comme sur l'image
                               "color: black;"
                               "font-size: 24px;"
                               "font-weight: bold;"
                               "border: none;"
                               "border-radius: 15px;" // Coins arrondis
                               "padding: 15px 25px;"
                               "}"
                               "QPushButton:hover { background-color: #FFC000; }"
                               "QPushButton:disabled { background-color: rgba(119, 119, 119, 100); color: #cccccc; border-color: #444444; }";

    // --- 1. Titre ---
    // mainLayout->addSpacing(90);
    // titleLabel->setText("EGYPT");
    // titleLabel->setStyleSheet("font-size: 60px; font-weight: bold; color: #FF8C00; background-color: transparent;"); // Orange pour "EGYPT"
    // titleLabel->setAlignment(Qt::AlignCenter);
    // mainLayout->addWidget(titleLabel);

    mainLayout->addSpacing(140); // Espace sous le titre

    // --- 2. Boutons de niveau (rangée du haut) ---
    topButtonsLayout = new QHBoxLayout();
    topButtonsLayout->addStretch(); // Pousse les boutons au centre
    level1Button->setText("LEVEL 1");
    level1Button->setFixedSize(180, 80);
    level1Button->setStyleSheet(levelButtonStyle);
    topButtonsLayout->addWidget(level1Button);

    topButtonsLayout->addSpacing(20);

    level2Button->setText("LEVEL 2");
    level2Button->setFixedSize(180, 80);
    level2Button->setStyleSheet(levelButtonStyle);
    topButtonsLayout->addWidget(level2Button);

    topButtonsLayout->addSpacing(20);

    level3Button->setText("LEVEL 3");
    level3Button->setFixedSize(180, 80);
    level3Button->setStyleSheet(levelButtonStyle);
    topButtonsLayout->addWidget(level3Button);
    topButtonsLayout->addStretch();
    mainLayout->addLayout(topButtonsLayout);

    mainLayout->addSpacing(20); // Espace entre les rangées de boutons

    // --- 3. Boutons de niveau (rangée du milieu) ---
    middleButtonsLayout = new QHBoxLayout();
    middleButtonsLayout->addStretch();
    level4Button->setText("LEVEL 4");
    level4Button->setFixedSize(180, 80);
    level4Button->setStyleSheet(levelButtonStyle);
    middleButtonsLayout->addWidget(level4Button);

    middleButtonsLayout->addSpacing(20);

    bossButton->setText("BOSS");
    bossButton->setFixedSize(180, 80);
    bossButton->setStyleSheet(levelButtonStyle); // Style du boss est comme les niveaux sur l'image
    middleButtonsLayout->addWidget(bossButton);
    middleButtonsLayout->addStretch();
    mainLayout->addLayout(middleButtonsLayout);

    mainLayout->addStretch(); // Pousse les boutons de niveau vers le haut

    // --- 4. Boutons de navigation du bas ---
    bottomNavigationLayout = new QHBoxLayout();
    bottomNavigationLayout->addSpacing(20); // Marge à gauche
    backButton->setText("BACK");
    backButton->setFixedSize(120, 50); // Taille similaire au bouton "Back" du SaveMenu
    backButton->setStyleSheet("QPushButton {"
                              "background-color: #FFD700;" // Couleur similaire aux boutons de niveau
                              "color: black;"
                              "font-size: 18px;"
                              "border: none;"
                              "border-radius: 10px;"
                              "padding: 5px 10px;"
                              "}"
                              "QPushButton:hover { background-color: #FFC000; }");
    bottomNavigationLayout->addWidget(backButton, 0, Qt::AlignBottom | Qt::AlignLeft);

    bottomNavigationLayout->addStretch(); // Espace entre Back et Upgrade

    upgradeButton->setText("UPGRADE");
    upgradeButton->setFixedSize(120, 50);
    upgradeButton->setStyleSheet("QPushButton {"
                                 "background-color: #FFD700;" // Couleur similaire
                                 "color: black;"
                                 "font-size: 18px;"
                                 "border: none;"
                                 "border-radius: 10px;"
                                 "padding: 5px 10px;"
                                 "}"
                                 "QPushButton:hover { background-color: #FFC000; }");
    bottomNavigationLayout->addWidget(upgradeButton, 0, Qt::AlignBottom | Qt::AlignRight);
    bottomNavigationLayout->addSpacing(20); // Marge à droite

    mainLayout->addLayout(bottomNavigationLayout);

    // --- Connexions des signaux et slots ---
    connect(level1Button, &QPushButton::clicked, this, [this](){ emit levelSelected(1); });
    connect(level2Button, &QPushButton::clicked, this, [this](){ emit levelSelected(2); });
    connect(level3Button, &QPushButton::clicked, this, [this](){ emit levelSelected(3); });
    connect(level4Button, &QPushButton::clicked, this, [this](){ emit levelSelected(4); });
    connect(bossButton, &QPushButton::clicked, this, [this](){ emit levelSelected(5); }); // Boss est souvent le "niveau 5"

    connect(backButton, &QPushButton::clicked, this, &ChooseLevelEgyptMenu::onBackClicked);
    connect(upgradeButton, &QPushButton::clicked, this, &ChooseLevelEgyptMenu::onUpgradeClicked);
}

// void ChooseLevelEgyptMenu::setIsAccess(){
//     isAccess = true;
// }

// bool ChooseLevelEgyptMenu::getIsAccess(){
//     return isAccess;
// }

// Implémentations des slots
void ChooseLevelEgyptMenu::onLevel1Clicked()
{
    qDebug() << "Level 1 selected!";
}

void ChooseLevelEgyptMenu::onLevel2Clicked()
{
    qDebug() << "Level 2 selected!";
}

void ChooseLevelEgyptMenu::onLevel3Clicked()
{
    qDebug() << "Level 3 selected!";
}

void ChooseLevelEgyptMenu::onLevel4Clicked()
{
    qDebug() << "Level 4 selected!";
}

void ChooseLevelEgyptMenu::onBossClicked()
{
    qDebug() << "Boss level selected!";
}

void ChooseLevelEgyptMenu::onBackClicked() {
    qDebug() << "Back button clicked in ChooseLevelEgyptMenu.";
    emit backToWorldSelection(); // Émet le signal pour revenir à la sélection du monde
}

void ChooseLevelEgyptMenu::onUpgradeClicked() {
    qDebug() << "Upgrade button clicked in ChooseLevelEgyptMenu.";
    emit goToUpgradeMenu(); // Émet le signal pour aller au menu d'amélioration
}

void ChooseLevelEgyptMenu::unlockLevel(int level)
{
    if (level > itsLevel)
    {
        itsLevel = level;
        switch (itsLevel) {
        case 2:
            level2Button->setDisabled(false);
            break;
        case 3:
            level2Button->setDisabled(false);
            level3Button->setDisabled(false);
            break;
        case 4:
            level2Button->setDisabled(false);
            level3Button->setDisabled(false);
            level4Button->setDisabled(false);
            break;
        case 5:
            level2Button->setDisabled(false);
            level3Button->setDisabled(false);
            level4Button->setDisabled(false);
            bossButton->setDisabled(false);
            break;
        default:
            break;
        }
    }
}

void ChooseLevelEgyptMenu::setItsLevel(int level)
{
    itsLevel = level;
    switch (itsLevel) {
    case 2:
        level2Button->setDisabled(false);
        level3Button->setDisabled(true);
        level4Button->setDisabled(true);
        bossButton->setDisabled(true);
        break;
    case 3:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        level4Button->setDisabled(true);
        bossButton->setDisabled(true);
        break;
    case 4:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        level4Button->setDisabled(false);
        bossButton->setDisabled(true);
        break;
    case 5:
        level2Button->setDisabled(false);
        level3Button->setDisabled(false);
        level4Button->setDisabled(false);
        bossButton->setDisabled(false);
        break;
    default:
        break;
    }
}

int ChooseLevelEgyptMenu::getItsLevel()
{
    return itsLevel;
}
