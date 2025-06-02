// theProtectorDev/lostmenustorymode.cpp
#include "lostmenustory.h"
#include <QFont>
#include <QDebug> // Pour les messages de débogage

LostMenuStoryMode::LostMenuStoryMode(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);
    setupUi();
    applyStyling();

    // Connecter les signaux clicked() des boutons aux slots de cette classe
    connect(itsChooseLvl, &QPushButton::clicked, this, &LostMenuStoryMode::ChooseLvl);
    connect(itsRetry, &QPushButton::clicked, this, &LostMenuStoryMode::RetryLvl);
    connect(itsUprgade, &QPushButton::clicked, this, &LostMenuStoryMode::GoToUprgade);
}

LostMenuStoryMode::~LostMenuStoryMode()
{
    // La gestion de la mémoire des widgets enfants est gérée par Qt lorsqu'ils sont assignés à un parent ou un layout
}

void LostMenuStoryMode::setupUi()
{
    mainLayout = new QVBoxLayout(this);
    buttonsLayout = new QHBoxLayout();

    // Création des Labels (textes placeholder, seront mis à jour par setGameStats)
    titleLabel = new QLabel("YOU LOSE", this); // [cite: 1]
    titleLabel->setAlignment(Qt::AlignCenter);

    levelNameLabel = new QLabel("LEVEL X-X", this); // [cite: 1]
    levelNameLabel->setAlignment(Qt::AlignCenter);

    scoreLabel = new QLabel("SCORE: 0/0", this); // [cite: 1]
    scoreLabel->setAlignment(Qt::AlignCenter);

    unlockConditionLabel = new QLabel("YOU NEED X POINTS TO UNLOCK...", this); // [cite: 1]
    unlockConditionLabel->setAlignment(Qt::AlignCenter);
    unlockConditionLabel->setWordWrap(true); // Permet le retour à la ligne si le texte est long

    // Création des Boutons (textes de 157 (1).pdf page 8 [cite: 1])
    itsChooseLvl = new QPushButton("LEVEL CHOICE", this);
    itsRetry = new QPushButton("TRY AGAIN", this);
    itsUprgade = new QPushButton("UPGRADE", this);

    // Ajout des boutons au layout horizontal des boutons
    buttonsLayout->addWidget(itsChooseLvl);
    buttonsLayout->addWidget(itsRetry);
    buttonsLayout->addWidget(itsUprgade);

    // Assemblage du layout principal
    mainLayout->addStretch(1); // Espace flexible en haut
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(20); // Espace fixe
    mainLayout->addWidget(levelNameLabel);
    mainLayout->addWidget(scoreLabel);
    mainLayout->addWidget(unlockConditionLabel);
    mainLayout->addStretch(1); // Espace flexible au milieu
    mainLayout->addLayout(buttonsLayout); // Ajout du layout des boutons
    mainLayout->addStretch(1); // Espace flexible en bas

    setLayout(mainLayout); // Appliquer le layout principal au widget
}

void LostMenuStoryMode::applyStyling()
{
    // Styles de base inspirés par l'apparence générale du jeu
    this->setStyleSheet(
        "QWidget { background-color: black; color: white; }"
        "QLabel { font-size: 20px; color: white; margin-bottom: 8px; }" // Taille de police réduite pour meilleure lisibilité
        "QPushButton { "
        "   background-color: #4A4A4A; color: white; border: 1px solid #6A6A6A;"
        "   border-radius: 18px; padding: 12px 20px; font-size: 16px; font-weight: bold; min-height: 45px;"
        "}"
        "QPushButton:hover { background-color: #5A5A5A; }"
        "QPushButton:pressed { background-color: #3A3A3A; }"
        );

    // Style spécifique pour le titre "YOU LOSE"
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(45); // Taille légèrement réduite
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #FF3333; margin-bottom: 15px;"); // Rouge vif, marge augmentée

    // Styles pour les autres labels d'information
    QFont infoFont = levelNameLabel->font();
    infoFont.setPointSize(18); // Taille réduite
    levelNameLabel->setFont(infoFont);
    scoreLabel->setFont(infoFont);

    QFont conditionFont = unlockConditionLabel->font();
    conditionFont.setPointSize(16); // Taille réduite
    unlockConditionLabel->setFont(conditionFont);
    unlockConditionLabel->setStyleSheet("color: #FFCC00;"); // Jaune/Orange pour la condition
}

void LostMenuStoryMode::setGameStats(const QString &levelName, int score, int targetScore, bool canUnlockNext)
{
    levelNameLabel->setText(levelName);
    scoreLabel->setText(QString("SCORE: %1 / %2").arg(score).arg(targetScore));

    if (canUnlockNext) {
        int needed = targetScore - score;
        if (needed > 0) {
            unlockConditionLabel->setText(QString("YOU NEED %1 POINT%2 TO UNLOCK THE NEXT LVL")
                                              .arg(needed)
                                              .arg(needed > 1 ? "S" : "")); // Ajout du 'S' pour le pluriel
            unlockConditionLabel->setVisible(true);
        } else {
            // Si le score est suffisant ou si ce message n'est pas pertinent
            unlockConditionLabel->setText("Score target for next level reached!"); // Ou cacher avec setVisible(false)
            unlockConditionLabel->setVisible(true);
        }
    } else {
        // Si c'est le dernier niveau du monde, ou si le déblocage n'est pas basé sur le score de ce niveau
        unlockConditionLabel->setVisible(false);
    }
}

// --- Implémentation des Slots ---

void LostMenuStoryMode::ChooseLvl()
{
    qDebug() << "LostMenuStoryMode: 'LEVEL CHOICE' button clicked. Emitting chooseLevelRequested().";
    emit chooseLevelRequested();
}

void LostMenuStoryMode::RetryLvl()
{
    qDebug() << "LostMenuStoryMode: 'TRY AGAIN' button clicked. Emitting retryLevelRequested().";
    emit retryLevelRequested();
}

void LostMenuStoryMode::GoToUprgade() // Nom du slot du diagramme [cite: 16]
{
    qDebug() << "LostMenuStoryMode: 'UPGRADE' button clicked. Emitting upgradeMenuRequested().";
    emit upgradeMenuRequested();
}
