#include "upgrademenu.h"
#include <QDebug>
#include <QPixmap>
#include <QPalette>
#include <QApplication> // Pour QApplication::quit() si nécessaire
#include <QGridLayout> // Utile pour les arbres de compétences

UpgradeMenu::UpgradeMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Taille de la fenêtre
    setAutoFillBackground(true); // Permet à QPalette de fonctionner

    // Initialisation des layouts principaux
    mainLayout = new QVBoxLayout(this);


    // Initialisation des widgets (seulement ceux de base ici, les autres dans setupUi)
    titleLabel = new QLabel("UPGRADE STATION", this);
    backButton = new QPushButton("Back", this);
    resetButton = new QPushButton("Reset", this);

    // Appel des méthodes de configuration
    setBackground();
    setupUi();
}

UpgradeMenu::~UpgradeMenu()
{

}

void UpgradeMenu::setBackground()
{
    QString backgroundImagePath = ":/images/images/backUpgradeMenu"; // Chemin de l'image de fond pour ce menu (à ajouter au .qrc)
    QPixmap backgroundPixmap(backgroundImagePath);

    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond de l'amélioration n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette);
    }
}

void UpgradeMenu::setupUi()
{
    headerLayout = new QHBoxLayout();
    headerLayout->addWidget(backButton, 0, Qt::AlignLeft);
    headerLayout->addStretch();
    titleLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: white; background-color: transparent;");
    headerLayout->addWidget(titleLabel, 0, Qt::AlignCenter);
    headerLayout->addStretch();
    headerLayout->addWidget(resetButton, 0, Qt::AlignRight);
    mainLayout->addLayout(headerLayout);

    // Connexions de l'en-tête
    connect(backButton, &QPushButton::clicked, this, &UpgradeMenu::onBackButtonClicked);
    connect(resetButton, &QPushButton::clicked, this, &UpgradeMenu::onResetButtonClicked);


}

// Implémentations des slots
void UpgradeMenu::onBackButtonClicked()
{
    emit backToPreviousPage(); // Émet le signal pour que le ViewManager change de page
}

void UpgradeMenu::onResetButtonClicked()
{
    emit upgradeReset();
}

void UpgradeMenu::onBuyButtonClicked()
{
    emit upgradeBought();
}



