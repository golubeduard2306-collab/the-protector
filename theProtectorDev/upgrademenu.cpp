#include "upgrademenu.h"
#include "upgradeship.h"
#include "uprgademachinegun.h"
#include "upgradesniper.h"
#include "upgradelaser.h"
#include "upgradeshotgun.h"

#include <QDebug>
#include <QPixmap>
#include <QPalette>
#include <QFont>
#include <QStyle>
#include <QFrame>

// Implémentation de UpgradeNodeButton
UpgradeNodeButton::UpgradeNodeButton(const QString &iconPath, QWidget *parent)
    : QPushButton(parent)
{
    applyStyle();
    this->setProperty("purchased", false);
    if (!iconPath.isEmpty()) {
        this->setIcon(QIcon(iconPath));    // Définit l'icône du bouton
        this->setIconSize(QSize(40, 40));  // Ajuste la taille de l'icône (un peu plus petit que le bouton de 50x50)
    }
}

UpgradeNodeButton::UpgradeNodeButton(QWidget *parent)
    : QPushButton(parent)
{
    applyStyle();
    this->setProperty("purchased", false);
}

void UpgradeNodeButton::applyStyle() {
    this->setFixedSize(50, 50);
    this->setStyleSheet(
        "UpgradeNodeButton {"
        "   border: 2px solid #FFFFFF;"
        "   border-radius: 25px;"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #505050, stop:1 #303030);"
        //"   color: white;"
        //"   font-size: 9px;"
        "   padding: 5px;"
        //"   text-align: center;"
        "}"
        "UpgradeNodeButton:hover {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #606060, stop:1 #404040);"
        "}"
        "UpgradeNodeButton:pressed {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #404040, stop:1 #202020);"
        "}"
        "UpgradeNodeButton[purchased=\"true\"] {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #008000, stop:1 #004000);"
        "   border: 2px solid #A0FFA0;"
        "}"
        );
}

void UpgradeNodeButton::setPurchased(bool purchased) {
    this->setProperty("purchased", purchased);
    if (style()) {
        style()->unpolish(this);
        style()->polish(this);
    }
    update();
}


UpgradeMenu::UpgradeMenu(QWidget *parent)
    : QWidget(parent),
    titleLabel(new QLabel("UPGRADE STATION", this)),
    backButton(new QPushButton("Back", this)),
    resetButton(new QPushButton("Reset", this)),
    mainLayout(new QVBoxLayout(this)),
    selectCurrentWeaponButton(nullptr),
    headerLayout(nullptr),
    contentAreaLayout(nullptr), // <<< AJOUT : Initialisation
    navigateToShipButton(nullptr),
    navigateToMachineGunButton(nullptr),
    navigateToSniperButton(nullptr),
    navigateToLaserButton(nullptr),
    navigateToShotgunButton(nullptr),
    navigationBarWidget(nullptr), // <<< AJOUT : Initialisation
    navigationBarLayout(nullptr), // <<< AJOUT : Initialisation
    pagesStackedWidget(nullptr),
    upgradeShipPage(nullptr),
    upgradeMachineGunPage(nullptr),
    upgradeSniperPage(nullptr),
    upgradeLaserPage(nullptr),
    upgradeShotgunPage(nullptr)
{
    setFixedSize(960, 540);
    setAutoFillBackground(true);
    setBackground();
    setupUi();
}

UpgradeMenu::~UpgradeMenu() {}

void UpgradeMenu::setBackground()
{
    QString backgroundImagePath = ":/images/images/backUpgradeMenu";
    QPixmap backgroundPixmap(backgroundImagePath);
    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond de l'UpgradeMenu n'a pas pu être chargée:" << backgroundImagePath;
        QPalette palette;
        palette.setColor(QPalette::Window, QColor("#2c3e50"));
        setPalette(palette);
    } else {
        QSize windowSize = size();
        QPixmap scaledPixmap = backgroundPixmap.scaled(windowSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        if (scaledPixmap.width() > windowSize.width() || scaledPixmap.height() > windowSize.height()) {
            int x = (scaledPixmap.width() - windowSize.width()) / 2;
            int y = (scaledPixmap.height() - windowSize.height()) / 2;
            scaledPixmap = scaledPixmap.copy(x, y, windowSize.width(), windowSize.height());
        }
        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette);
    }
}

void UpgradeMenu::setupUi() {
    // 1. Header global (INCHANGÉ)
    headerLayout = new QHBoxLayout();
    // ... (configuration du headerLayout, titleLabel, backButton, resetButton comme avant) ...
    backButton->setStyleSheet("QPushButton { font-size: 11pt; padding: 8px; color:white; background-color: #c62828; border-radius: 4px;} QPushButton:hover{background-color:#e53935;} QPushButton:pressed{background-color:#b71c1c;}");
    resetButton->setStyleSheet("QPushButton { font-size: 11pt; padding: 8px; color:white; background-color: #ff8f00; border-radius: 4px;} QPushButton:hover{background-color:#ffa000;} QPushButton:pressed{background-color:#ef6c00;}");
    headerLayout->addWidget(backButton, 0, Qt::AlignLeft);
    headerLayout->addStretch();
    titleLabel->setFont(QFont("Arial", 32, QFont::Bold));
    titleLabel->setStyleSheet("color: white; background-color: transparent; qproperty-alignment: AlignCenter;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(resetButton, 0, Qt::AlignRight);
    mainLayout->addLayout(headerLayout);
    mainLayout->addSpacing(10); // Espace sous le header

    // 2. --- NOUVELLE STRUCTURE : Zone de contenu principale (QHBoxLayout) ---
    contentAreaLayout = new QHBoxLayout();
    mainLayout->addLayout(contentAreaLayout, 1); // Le '1' permet à cette zone de prendre tout l'espace vertical restant

    // 2a. --- QStackedWidget (à gauche, 4/5 de l'espace) ---
    pagesStackedWidget = new QStackedWidget(this);
    pagesStackedWidget->setStyleSheet("background-color: transparent;"); // Ou un fond léger pour cette zone
    // pagesStackedWidget->setFrameShape(QFrame::StyledPanel); // Optionnel: pour voir ses limites

    upgradeShipPage = new UpgradeShip(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeShipPage);

    upgradeMachineGunPage = new UpgradeMachineGun(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeMachineGunPage);

    upgradeSniperPage = new UpgradeSniper(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeSniperPage);

    upgradeLaserPage = new upgradeLaser(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeLaserPage);

    upgradeShotgunPage = new UpgradeShotgun(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeShotgunPage);

    contentAreaLayout->addWidget(pagesStackedWidget, 4); // <<< Facteur d'étirement 4

    // 2b. --- Barre de Navigation Verticale (à droite, 1/5 de l'espace) ---
    navigationBarWidget = new QFrame(this); // Utiliser un QFrame pour pouvoir lui donner un style
    navigationBarWidget->setObjectName("navigationBar");
    // Style pour la barre de navigation (fond, bordure, etc.)
    // Tu peux ajuster la couleur de fond pour qu'elle soit distincte
    navigationBarWidget->setStyleSheet(
        "QFrame#navigationBar {"
        "   background-color: rgba(0, 0, 0, 0.2);" // Fond semi-transparent
        "   border-left: 1px solid #555;"          // Ligne de séparation
        "}"
        );
    navigationBarLayout = new QVBoxLayout(navigationBarWidget);
    navigationBarLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter); // Boutons en haut, centrés horizontalement
    navigationBarLayout->setContentsMargins(10, 20, 10, 10); // Marges intérieures (G, H, D, B)
    navigationBarLayout->setSpacing(15); // Espace entre les boutons de navigation

    mainNavigationButtons.clear(); // Vider la liste

    // Création des boutons de navigation comme des UpgradeNodeButton
    // Utilise des textes courts ou prépare des icônes pour les UpgradeNodeButton
    navigateToShipButton = new UpgradeNodeButton(":/images/images/ship.png", navigationBarWidget);
    navigateToShipButton->setToolTip("Améliorations du Vaisseau");
    navigationBarLayout->addWidget(navigateToShipButton, 0, Qt::AlignHCenter);
    mainNavigationButtons.append(navigateToShipButton);

    navigateToMachineGunButton = new UpgradeNodeButton(":/images/images/machine-gun.jpg", navigationBarWidget); // Texte court
    navigateToMachineGunButton->setToolTip("Améliorations de la Mitrailleuse");
    navigationBarLayout->addWidget(navigateToMachineGunButton, 0, Qt::AlignHCenter);
    mainNavigationButtons.append(navigateToMachineGunButton);

    navigateToSniperButton = new UpgradeNodeButton("M.G.", navigationBarWidget); // Texte court
    navigateToSniperButton->setToolTip("Améliorations du sniper");
    navigationBarLayout->addWidget(navigateToSniperButton, 0, Qt::AlignHCenter);
    mainNavigationButtons.append(navigateToSniperButton);

    navigateToLaserButton = new UpgradeNodeButton("M.G.", navigationBarWidget); // Texte court
    navigateToLaserButton->setToolTip("Améliorations du laser");
    navigationBarLayout->addWidget(navigateToLaserButton, 0, Qt::AlignHCenter);
    mainNavigationButtons.append(navigateToLaserButton);

    navigateToShotgunButton = new UpgradeNodeButton("M.G.", navigationBarWidget); // Texte court
    navigateToShotgunButton->setToolTip("Améliorations du Shotgun");
    navigationBarLayout->addWidget(navigateToShotgunButton, 0, Qt::AlignHCenter);
    mainNavigationButtons.append(navigateToShotgunButton);

    navigationBarLayout->addStretch(); // Pousse les boutons vers le haut

    selectCurrentWeaponButton = new QPushButton("SÉLECTIONNER", this);
    selectCurrentWeaponButton->setStyleSheet(
        "QPushButton { "
        "   background-color: #0277bd; " // Un bleu distinctif
        "   color: white; "
        "   font-size: 14pt; "
        "   font-weight: bold; "
        "   padding: 12px; "
        //"   margin: 5px 150px; " // Ajoute des marges horizontales pour le centrer
        "   border-radius: 5px; "
        "}"
        "QPushButton:hover { background-color: #0288d1; }"
        "QPushButton:pressed { background-color: #01579b; }"
        "QPushButton:disabled { background-color: #546e7a; }" // Style quand il est désactivé
        );
    navigationBarLayout->addWidget(selectCurrentWeaponButton);

    navigationBarWidget->setLayout(navigationBarLayout);

    contentAreaLayout->addWidget(navigationBarWidget, 1); // <<< Facteur d'étirement 1



    // 3. Connexions (restent les mêmes, mais les boutons sont maintenant des UpgradeNodeButton)
    connect(backButton, &QPushButton::clicked, this, &UpgradeMenu::onBackButtonClicked);
    connect(resetButton, &QPushButton::clicked, this, &UpgradeMenu::onResetButtonClicked);
    connect(navigateToShipButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::onNavigateToShipClicked);
    connect(navigateToMachineGunButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::onNavigateToMachineGunClicked);
    connect(navigateToSniperButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::onNavigateToSniperClicked);
    connect(navigateToLaserButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::onNavigateToLaserClicked);
    connect(navigateToShotgunButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::onNavigateToShotgunClicked);
    connect(backButton, &QPushButton::clicked, this, &UpgradeMenu::onBackButtonClicked);
    connect(selectCurrentWeaponButton, &QPushButton::clicked, this, &UpgradeMenu::onSelectCurrentWeaponClicked); // <<< AJOUTEZ CETTE LIGNE

    connect(upgradeShipPage, &UpgradeShip::upgradeSpeed, this, [this](double speed) {emit newSpeed(speed);} );////////////////////////////////////
    connect(upgradeMachineGunPage, &UpgradeMachineGun::upgradeFireRate, this, [this](int fireRate) {emit newFireRate(fireRate);} );////////////////////////////////////
    connect(upgradeMachineGunPage, &UpgradeMachineGun::upgradeDamage, this, [this](int damage) {emit newDamage(damage);} );////////////////////////////////////
    connect(upgradeShipPage, &UpgradeShip::upgradeShield, this, [this](int shield) {emit newShield(shield);} );////////////////////////////////////
    connect(upgradeMachineGunPage, &UpgradeMachineGun::upgradeCannon, this, [this](int cannon) {emit newCannon(cannon);} );////////////////////////////////////

    onNavigateToShipClicked(); // Afficher la page par défaut et styler le bouton
}

void UpgradeMenu::onBackButtonClicked() { emit backToPreviousPage(); }
void UpgradeMenu::onResetButtonClicked() { emit upgradeReset(); }

// --- MODIFICATION : Slots de navigation pour gérer la sélection des UpgradeNodeButton ---
void UpgradeMenu::onNavigateToShipClicked() {
    if (pagesStackedWidget && upgradeShipPage && navigateToShipButton && navigateToMachineGunButton && navigateToSniperButton && navigateToLaserButton && navigateToShotgunButton) {
        pagesStackedWidget->setCurrentWidget(upgradeShipPage);
        for(UpgradeNodeButton* btn : mainNavigationButtons){
            if(btn) btn->setPurchased(false); // Désélectionne tous
        }
        navigateToShipButton->setPurchased(true); // Sélectionne le bouton Vaisseau
        navigateToShipButton->setEnabled(false);  // Désactive le bouton actif
        navigateToMachineGunButton->setEnabled(true);
        navigateToSniperButton->setEnabled(true);
        navigateToLaserButton->setEnabled(true);
        navigateToShotgunButton->setEnabled(true);
        selectCurrentWeaponButton->setEnabled(true); // On active le bouton pour les armes
        selectCurrentWeaponButton->setText("SÉLECTIONNER");
    }
    qDebug() << "Navigation vers la page des améliorations du Vaisseau.";
}

void UpgradeMenu::onNavigateToMachineGunClicked() {
    if (pagesStackedWidget && upgradeMachineGunPage && navigateToShipButton && navigateToMachineGunButton && navigateToSniperButton && navigateToLaserButton && navigateToShotgunButton) {
        pagesStackedWidget->setCurrentWidget(upgradeMachineGunPage);
        for(UpgradeNodeButton* btn : mainNavigationButtons){
            if(btn) btn->setPurchased(false); // Désélectionne tous
        }
        navigateToMachineGunButton->setPurchased(true); // Sélectionne le bouton Mitrailleuse
        navigateToShipButton->setEnabled(true);
        navigateToMachineGunButton->setEnabled(false); // Désactive le bouton actif
        navigateToSniperButton->setEnabled(true);
        navigateToLaserButton->setEnabled(true);
        navigateToShotgunButton->setEnabled(true);
        selectCurrentWeaponButton->setEnabled(true); // On active le bouton pour les armes
        selectCurrentWeaponButton->setText("SÉLECTIONNER");
    }
    qDebug() << "Navigation vers la page des améliorations de la Mitrailleuse.";
}

void UpgradeMenu::onNavigateToSniperClicked() {
    if (pagesStackedWidget && upgradeSniperPage && navigateToShipButton && navigateToMachineGunButton && navigateToSniperButton && navigateToLaserButton && navigateToShotgunButton) {
        pagesStackedWidget->setCurrentWidget(upgradeSniperPage);
        for(UpgradeNodeButton* btn : mainNavigationButtons){
            if(btn) btn->setPurchased(false); // Désélectionne tous
        }
        navigateToSniperButton->setPurchased(true); // Sélectionne le bouton Mitrailleuse
        navigateToShipButton->setEnabled(true);
        navigateToSniperButton->setEnabled(false); // Désactive le bouton actif
        navigateToMachineGunButton->setEnabled(true);
        navigateToLaserButton->setEnabled(true);
        navigateToShotgunButton->setEnabled(true);
        selectCurrentWeaponButton->setEnabled(true); // On active le bouton pour les armes
        selectCurrentWeaponButton->setText("SÉLECTIONNER");
    }
    qDebug() << "Navigation vers la page des améliorations du sniper.";
}

void UpgradeMenu::onNavigateToLaserClicked() {
    if (pagesStackedWidget && upgradeLaserPage && navigateToShipButton && navigateToMachineGunButton && navigateToSniperButton && navigateToLaserButton && navigateToShotgunButton) {
        pagesStackedWidget->setCurrentWidget(upgradeLaserPage);
        for(UpgradeNodeButton* btn : mainNavigationButtons){
            if(btn) btn->setPurchased(false); // Désélectionne tous
        }
        navigateToLaserButton->setPurchased(true); // Sélectionne le bouton Mitrailleuse
        navigateToShipButton->setEnabled(true);
        navigateToLaserButton->setEnabled(false); // Désactive le bouton actif
        navigateToMachineGunButton->setEnabled(true);
        navigateToSniperButton->setEnabled(true);
        navigateToShotgunButton->setEnabled(true);
        selectCurrentWeaponButton->setEnabled(true); // On active le bouton pour les armes
        selectCurrentWeaponButton->setText("SÉLECTIONNER");
    }
    qDebug() << "Navigation vers la page des améliorations du laser.";
}

void UpgradeMenu::onNavigateToShotgunClicked() {
    if (pagesStackedWidget && upgradeShotgunPage && navigateToShipButton && navigateToMachineGunButton && navigateToSniperButton && navigateToLaserButton && navigateToShotgunButton) {
        pagesStackedWidget->setCurrentWidget(upgradeShotgunPage);
        for(UpgradeNodeButton* btn : mainNavigationButtons){
            if(btn) btn->setPurchased(false); // Désélectionne tous
        }
        navigateToShotgunButton->setPurchased(true); // Sélectionne le bouton Mitrailleuse
        navigateToShipButton->setEnabled(true);
        navigateToShotgunButton->setEnabled(false); // Désactive le bouton actif
        navigateToMachineGunButton->setEnabled(true);
        navigateToSniperButton->setEnabled(true);
        navigateToLaserButton->setEnabled(true);
        selectCurrentWeaponButton->setEnabled(true); // On active le bouton pour les armes
        selectCurrentWeaponButton->setText("SÉLECTIONNER");
    }
    qDebug() << "Navigation vers la page des améliorations du Shotgun.";
}

void UpgradeNodeButton::setIsBuy(){
    isBuy = true;
}

bool UpgradeNodeButton::getIsBuy(){
    return isBuy;
}

void UpgradeMenu::onSelectCurrentWeaponClicked()
{
    if (!pagesStackedWidget) return;

    QWidget* currentPage = pagesStackedWidget->currentWidget();
    QString weaponName = "Inconnu";

    if (currentPage == upgradeMachineGunPage) {
        weaponName = "MachineGun";
    } else if (currentPage == upgradeSniperPage) {
        weaponName = "Sniper";
    } else if (currentPage == upgradeLaserPage) {
        weaponName = "Laser";
    } else if (currentPage == upgradeShotgunPage) {
        weaponName = "Shotgun";
    } else if (currentPage == upgradeShipPage) {
        qDebug() << "La page du vaisseau ne peut pas être sélectionnée comme arme.";
        return; // On ne fait rien si c'est la page du vaisseau
    }

    if (weaponName != "Inconnu") {
        qDebug() << "Arme sélectionnée : " << weaponName;
        emit weaponHasBeenSelected(weaponName); // On envoie le signal
        titleLabel->setText(weaponName.toUpper() + " SÉLECTIONNÉ !");
    }
}
