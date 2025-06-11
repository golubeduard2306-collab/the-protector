#include "settingsmenu.h"
#include <QDebug>
#include <QPixmap>     // Pour QMovie qui peut charger PNG/JPG aussi
#include <QPalette>    // Pour QPalette, même si non utilisé pour GIF directement
#include <QGridLayout> // Pour la superposition
#include <QApplication> // Pour QApplication::quit() si utilisé par un bouton


settingsMenu::settingsMenu(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540); // Fixe la taille de la fenetre à 960x540 px
    setAutoFillBackground(true); // Utile pour la transparence des widgets enfants si nécessaire

    // Initialise les membres nécessaires pour le GIF
    backgroundGifLabel = new QLabel(this);
    backgroundMovie = new QMovie(this);

    // Initialise les boutons et Sliders
    backButton = new QPushButton("BACK", this); // Parenté à 'this'
    musicSlider = new QSlider(Qt::Horizontal, this); // Parenté à 'this', orientation horizontale
    sfxSlider = new QSlider(Qt::Horizontal, this);    // Parenté à 'this', orientation horizontale

    musicSlider->setRange(0, 100);
    musicSlider->setValue(50);
    sfxSlider->setRange(0, 100);
    sfxSlider->setValue(50);

    connect(musicSlider, &QSlider::valueChanged, this, [this](double value) {
        emit signalMusicVolume(value);
    });
    connect(sfxSlider, &QSlider::valueChanged, this, [this](double value) {
        emit signalMachinegunVolume(value);
    });



    // Initialise les labels
    titleLabel = new QLabel("SETTINGS", this);
    musicLabel = new QLabel("Music Volume", this);
    sfxLabel = new QLabel("SFX Volume", this);


    // --- DÉBUT : Structure de Layout pour le GIF ---

    // 1. Crée le layout pour ton contenu (labels, sliders, bouton)
    contentLayout = new QVBoxLayout(); // Maintenant un membre de classe
    contentLayout->setAlignment(Qt::AlignCenter); // Centre les éléments verticalement
    contentLayout->setContentsMargins(50, 50, 50, 50); // Marges autour du contenu

    // 2. Crée un widget "conteneur" pour tes éléments de l'UI
    QWidget *contentContainer = new QWidget(this);
    contentContainer->setLayout(contentLayout); // Définit contentLayout comme layout de ce conteneur
    contentContainer->setStyleSheet("background-color: transparent;"); // TRÈS IMPORTANT: Rend ce conteneur transparent

    // 3. Crée le QGridLayout qui va superposer le GIF et ton conteneur de contenu
    QGridLayout *rootLayout = new QGridLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0); // Pas de marges pour le layout racine
    rootLayout->setSpacing(0); // Pas d'espacement entre les cellules

    // Ajoute le QLabel du GIF à la première cellule (0,0) du QGridLayout
    rootLayout->addWidget(backgroundGifLabel, 0, 0);

    // Ajoute le widget de contenu à la MÊME cellule (0,0) pour le superposer
    rootLayout->addWidget(contentContainer, 0, 0);

    // Définit ce QGridLayout comme le layout principal de ta fenêtre settingsMenu
    setLayout(rootLayout);

    // --- FIN : Structure de Layout pour le GIF ---


    // Appel de la fonction utilitaire pour le GIF
    setupAnimatedBackground(":/images/images/gifbackstar.gif"); // REMPLACE PAR LE CHEMIN DE TON GIF RÉEL

    setupUi(); // Configure les éléments de l'UI
    applyStyling(); // Applique le style aux éléments
}


// NOUVELLE FONCTION : pour configurer le fond animé (copiée de playMenu)
void settingsMenu::setupAnimatedBackground(const QString &gifPath)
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

settingsMenu::~settingsMenu()
{
}

void settingsMenu::setupUi()
{
    // --- Ajout des éléments au contentLayout ---
    contentLayout->addStretch(); // Pousse le titre vers le bas

    // Titre "SETTINGS"
    titleLabel->setAlignment(Qt::AlignCenter);
    contentLayout->addWidget(titleLabel, 0, Qt::AlignCenter);

    contentLayout->addSpacing(40); // Espace sous le titre

    // Music Slider
    contentLayout->addWidget(musicLabel, 0, Qt::AlignCenter);
    musicSlider->setRange(0, 100); // Plage de 0 à 100
    musicSlider->setValue(50);    // Valeur initiale
    musicSlider->setFixedSize(300, 30); // Taille fixe pour le slider
    contentLayout->addWidget(musicSlider, 0, Qt::AlignCenter);

    contentLayout->addSpacing(30); // Espace entre les sliders

    // SFX Slider
    contentLayout->addWidget(sfxLabel, 0, Qt::AlignCenter);
    sfxSlider->setRange(0, 100);
    sfxSlider->setValue(50);
    sfxSlider->setFixedSize(300, 30);
    contentLayout->addWidget(sfxSlider, 0, Qt::AlignCenter);

    contentLayout->addSpacing(50); // Espace avant le bouton Back

    // Bouton Back
    backButton->setFixedSize(150, 50); // Taille du bouton Back
    contentLayout->addWidget(backButton, 0, Qt::AlignCenter);

    contentLayout->addStretch(); // Pousse le contenu vers le haut et le centre

    // Connexions des signaux
    connect(backButton, &QPushButton::clicked, this, &settingsMenu::goToBackSignal);

    // Connexions des sliders (si tu veux des actions quand leur valeur change)
    // connect(musicSlider, &QSlider::valueChanged, this, &settingsMenu::onMusicSliderValueChanged);
    // connect(sfxSlider, &QSlider::valueChanged, this, &settingsMenu::onSfxSliderValueChanged);
}

void settingsMenu::applyStyling()
{
    // On vide la feuille de style du widget principal, car le GIF gère le fond.
    this->setStyleSheet("");

    // Style pour le titre (QLabel)
    titleLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: white; background-color: transparent;");

    // Style pour les labels des sliders
    musicLabel->setStyleSheet("font-size: 24px; color: white; background-color: transparent;");
    sfxLabel->setStyleSheet("font-size: 24px; color: white; background-color: transparent;");

    // Style pour les sliders (rendu simple, la personnalisation est complexe)
    // Pour rendre le "groove" des sliders transparent et voir le GIF, c'est plus avancé
    // et demande des styles spécifiques aux sub-controls (QSlider::groove, QSlider::handle).
    // Pour l'instant, on assure juste que la "boîte" du slider est transparente.
    QString sliderStyle = "QSlider {"
                          "background-color: transparent;"
                          "}"
                          "QSlider::groove:horizontal {"
                          "border: 1px solid #999999;"
                          "height: 8px;"
                          "background: rgba(255, 255, 255, 50);" // Une bande légèrement transparente
                          "margin: 2px 0;"
                          "border-radius: 4px;"
                          "}"
                          "QSlider::handle:horizontal {"
                          "background: white;"
                          "border: 1px solid #555555;"
                          "width: 18px;"
                          "margin: -5px 0;" // Ajuste la position du handle
                          "border-radius: 9px;"
                          "}";
    musicSlider->setStyleSheet(sliderStyle);
    sfxSlider->setStyleSheet(sliderStyle);


    // Style pour le bouton Back (transparent avec animation hover)
    QString buttonStyle = "QPushButton {"
                          "background-color: transparent;"
                          "color: white;"
                          "border: 2px solid white;"
                          "border-radius: 5px;"
                          "}"
                          "QPushButton:hover { background-color: rgba(255, 255, 255, 50); }";
    backButton->setStyleSheet(buttonStyle);
}

// Implémentations des slots
void settingsMenu::goToBackSignal()
{
    qDebug() << "settingsMenu: Bouton Back cliqué. Émission du signal settingsMenuBack.";
    emit settingsMenuBack(); // Émet le signal settingsMenuBack
}

// Tu peux ajouter des implémentations pour les slots des sliders ici si besoin
// void settingsMenu::onMusicSliderValueChanged(int value) {
//     qDebug() << "Music Volume: " << value;
// }
// void settingsMenu::onSfxSliderValueChanged(int value) {
//     qDebug() << "SFX Volume: " << value;
// }
