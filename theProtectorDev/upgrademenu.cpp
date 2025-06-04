#include "upgrademenu.h"
#include <QDebug>
#include <QPixmap>
#include <QPalette>
#include <QApplication> // Pour QApplication::quit() si nécessaire
#include <QGridLayout> // Utile pour les arbres de compétences

UpgradeNodeButton::UpgradeNodeButton(const QString &text, QWidget *parent) //: QPushButton(text.replace(" ", "\n"), parent) // Permet le retour à la ligne
{
    this->setFixedSize(80, 80); // Taille fixe pour un cercle
    this->setStyleSheet(
        "UpgradeNodeButton {"
        "   border: 2px solid #FFFFFF;" // Bordure blanche
        "   border-radius: 40px;"      // Moitié de la taille pour faire un cercle
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #505050, stop:1 #303030);" // Gradient gris foncé
        "   color: white;"
        "   font-size: 9px;"
        "   padding: 5px;" // Un peu de padding pour le texte interne
        "   text-align: center;"
        "}"
        "UpgradeNodeButton:hover {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #606060, stop:1 #404040);"
        "}"
        "UpgradeNodeButton:pressed {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #404040, stop:1 #202020);"
        "}"
        "UpgradeNodeButton[purchased=\"true\"] {" // Style pour un bouton acheté
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #008000, stop:1 #004000);" // Vert
        "   border: 2px solid #A0FFA0;"
        "}"
        );
    this->setProperty("purchased", false); // Propriété dynamique pour le style
}

UpgradeNodeButton::UpgradeNodeButton(QWidget *parent) : QPushButton(parent) {
    this->setFixedSize(80, 80);
    this->setStyleSheet(
        "UpgradeNodeButton {"
        "   border: 2px solid #FFFFFF;"
        "   border-radius: 40px;"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #505050, stop:1 #303030);"
        "   color: white;"
        "   font-size: 9px;"
        "   padding: 5px;"
        "   text-align: center;"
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
    this->setProperty("purchased", false);
}

void UpgradeNodeButton::setPurchased(bool purchased) {
    this->setProperty("purchased", purchased);
    //this->style()->unpolish(this); // Pour forcer la réévaluation du style
    //this->style()->polish(this);
}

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

    updateSkillTreeCurrencyDisplay(0, 0, 0, 0);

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

    setupSkillTreeUI(mainLayout);

    // Connexions de l'en-tête
    connect(backButton, &QPushButton::clicked, this, &UpgradeMenu::onBackButtonClicked);
    connect(resetButton, &QPushButton::clicked, this, &UpgradeMenu::onResetButtonClicked);
}










void UpgradeMenu::updateSkillTreeCurrencyDisplay(int yellowStones, int greenStones, int blueStones, int redStones)
{
    // Utiliser des placeholders textuels pour les icônes en attendant les QPixmap
    // Assure-toi que les labels ont été créés dans setupSkillTreeCurrency_Internal avant d'appeler ceci.
    if(yellowStoneIconLabel_st) yellowStoneIconLabel_st->setText("[J]"); else qDebug() << "yellowStoneIconLabel_st is null";
    if(yellowStoneCountLabel_st) yellowStoneCountLabel_st->setText(QString("x%1").arg(yellowStones)); else qDebug() << "yellowStoneCountLabel_st is null";

    if(greenStoneIconLabel_st) greenStoneIconLabel_st->setText("[V]");
    if(greenStoneCountLabel_st) greenStoneCountLabel_st->setText(QString("x%1").arg(greenStones));

    if(blueStoneIconLabel_st) blueStoneIconLabel_st->setText("[B]");
    if(blueStoneCountLabel_st) blueStoneCountLabel_st->setText(QString("x%1").arg(blueStones));

    if(redStoneIconLabel_st) redStoneIconLabel_st->setText("[R]");
    if(redStoneCountLabel_st) redStoneCountLabel_st->setText(QString("x%1").arg(redStones));
}

void UpgradeMenu::setupSkillTreeCurrency_Internal(QHBoxLayout* sktHeaderLayout) { // skt = SkillTree
    QWidget *currencyWidget = new QWidget(this);
    QHBoxLayout *currencyLayout = new QHBoxLayout(currencyWidget);
    currencyLayout->setSpacing(5);
    currencyLayout->setContentsMargins(0,0,0,0);

    // Initialisation des labels (les pointeurs sont membres de la classe)
    yellowStoneIconLabel_st = new QLabel(this);
    yellowStoneCountLabel_st = new QLabel(this);
    currencyLayout->addWidget(yellowStoneIconLabel_st);
    currencyLayout->addWidget(yellowStoneCountLabel_st);
    currencyLayout->addSpacing(15);

    greenStoneIconLabel_st = new QLabel(this);
    greenStoneCountLabel_st = new QLabel(this);
    currencyLayout->addWidget(greenStoneIconLabel_st);
    currencyLayout->addWidget(greenStoneCountLabel_st);
    currencyLayout->addSpacing(15);

    blueStoneIconLabel_st = new QLabel(this);
    blueStoneCountLabel_st = new QLabel(this);
    currencyLayout->addWidget(blueStoneIconLabel_st);
    currencyLayout->addWidget(blueStoneCountLabel_st);
    currencyLayout->addSpacing(15);

    redStoneIconLabel_st = new QLabel(this);
    redStoneCountLabel_st = new QLabel(this);
    currencyLayout->addWidget(redStoneIconLabel_st);
    currencyLayout->addWidget(redStoneCountLabel_st);

    currencyWidget->setStyleSheet("QLabel { font-size: 12pt; color: white; background-color: transparent; }"); // Style pour la monnaie de l'arbre
    sktHeaderLayout->addStretch(); // Pousse la monnaie vers la droite
    sktHeaderLayout->addWidget(currencyWidget);
}

QWidget* UpgradeMenu::createUpgradeNode_Internal(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentBranchLayout, void (UpgradeMenu::*slot)())
{
    QWidget* nodeWidget = new QWidget(this);
    nodeWidget->setObjectName("UpgradeNodeWidget"); // Pour styling global si besoin
    nodeWidget->setStyleSheet("QWidget#UpgradeNodeWidget { background-color: transparent; }");

    QVBoxLayout* nodeLayout = new QVBoxLayout(nodeWidget);
    nodeLayout->setSpacing(2);
    nodeLayout->setContentsMargins(5,5,5,5);
    nodeLayout->setAlignment(Qt::AlignCenter);

    *buttonPtr = new UpgradeNodeButton(name, nodeWidget);
    (*buttonPtr)->setToolTip(tooltip);
    connect(*buttonPtr, &UpgradeNodeButton::clicked, this, slot);

    QLabel* costLabel = new QLabel(costText, nodeWidget);
    costLabel->setAlignment(Qt::AlignCenter);
    costLabel->setStyleSheet("font-size: 9pt; color: #dddddd; margin-top: 0px; background-color: transparent;");

    nodeLayout->addWidget(*buttonPtr, 0, Qt::AlignCenter);
    nodeLayout->addWidget(costLabel, 0, Qt::AlignCenter);
    nodeWidget->setLayout(nodeLayout);

    if (parentBranchLayout) {
        QHBoxLayout* hAlignLayout = new QHBoxLayout(); // Pour centrer le nodeWidget horizontalement
        hAlignLayout->addStretch();
        hAlignLayout->addWidget(nodeWidget);
        hAlignLayout->addStretch();
        parentBranchLayout->addLayout(hAlignLayout);
    }
    return nodeWidget;
}

QGroupBox* UpgradeMenu::createVesselUpgradesGroup_Internal() {
    QGroupBox *vesselGroup = new QGroupBox("VAISSEAU", this);
    vesselGroup->setStyleSheet("QGroupBox { font-size: 14pt; font-weight: bold; color: white; border: 2px solid white; border-radius: 8px; margin-top: 1ex; padding-top: 15px; background-color: rgba(0,0,0,0.3);} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top center; padding: 0 10px; background-color: #333;}");

    QVBoxLayout *vesselMainLayout = new QVBoxLayout(vesselGroup);
    QHBoxLayout *vesselSubBranchesLayout = new QHBoxLayout();
    vesselSubBranchesLayout->setSpacing(15);

    QGroupBox *shieldGroup = new QGroupBox("BOUCLIER", vesselGroup);
    shieldGroup->setStyleSheet("QGroupBox { font-size: 11pt; color: #aaffaa; border: 1px solid #aaffaa; border-radius: 5px; margin-top: 1ex; padding-top: 10px; background-color: transparent;} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 0 5px; background-color: #333;}");
    QVBoxLayout *shieldLayout = new QVBoxLayout(shieldGroup);
    shieldLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    shieldLayout->setSpacing(10);

    createUpgradeNode_Internal(&shieldTier1Button_st, "Bouclier T1", "Coût: 30 JVG", "Bouclier (taille 1)", shieldLayout, &UpgradeMenu::onShieldTier1_st_Clicked);
    createUpgradeNode_Internal(&shieldTier2Button_st, "Bouclier T2", "Coût: 70 JVG", "Bouclier (taille 2)", shieldLayout, &UpgradeMenu::onShieldTier2_st_Clicked);
    createUpgradeNode_Internal(&shieldTier3Button_st, "Bouclier T3", "Coût: 150 JVG", "Bouclier (taille 3)", shieldLayout, &UpgradeMenu::onShieldTier3_st_Clicked);
    shieldLayout->addStretch();
    vesselSubBranchesLayout->addWidget(shieldGroup);

    QGroupBox *speedGroup = new QGroupBox("VITESSE", vesselGroup);
    speedGroup->setStyleSheet("QGroupBox { font-size: 11pt; color: #ffffaa; border: 1px solid #ffffaa; border-radius: 5px; margin-top: 1ex; padding-top: 10px; background-color: transparent;} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 0 5px; background-color: #333;}");
    QVBoxLayout *speedLayout = new QVBoxLayout(speedGroup);
    speedLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    speedLayout->setSpacing(10);

    createUpgradeNode_Internal(&speedTier1Button_st, "Vitesse T1", "Coût: 60 J", "Vitesse Vaisseau I", speedLayout, &UpgradeMenu::onSpeedTier1_st_Clicked);
    createUpgradeNode_Internal(&speedTier2Button_st, "Vitesse T2", "Coût: 90 J", "Vitesse Vaisseau II", speedLayout, &UpgradeMenu::onSpeedTier2_st_Clicked);
    createUpgradeNode_Internal(&speedTier3Button_st, "Vitesse T3", "Coût: 115 J", "Vitesse Vaisseau III", speedLayout, &UpgradeMenu::onSpeedTier3_st_Clicked);
    createUpgradeNode_Internal(&speedTier4Button_st, "Vitesse T4", "Coût: 145 J", "Vitesse Vaisseau IV", speedLayout, &UpgradeMenu::onSpeedTier4_st_Clicked);
    speedLayout->addStretch();
    vesselSubBranchesLayout->addWidget(speedGroup);

    vesselMainLayout->addLayout(vesselSubBranchesLayout);
    vesselGroup->setLayout(vesselMainLayout);
    return vesselGroup;
}

QGroupBox* UpgradeMenu::createArmamentUpgradesGroup_Internal() {
    QGroupBox *armamentGroup = new QGroupBox("ARMEMENT", this);
    armamentGroup->setStyleSheet("QGroupBox { font-size: 14pt; font-weight: bold; color: white; border: 2px solid white; border-radius: 8px; margin-top: 1ex; padding-top: 15px; background-color: rgba(0,0,0,0.3);} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top center; padding: 0 10px; background-color: #333;}");

    QVBoxLayout *armamentMainLayout = new QVBoxLayout(armamentGroup);
    armamentMainLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    armamentMainLayout->setSpacing(15);

    // Vider la liste au cas où cette fonction serait appelée plusieurs fois (peu probable ici mais bonne pratique)
    weaponChoiceButtons_st.clear();

    // Instanciation des boutons de CHOIX D'ARME avec UpgradeNodeButton
    // Le texte sera formaté pour aller sur plusieurs lignes si besoin par le constructeur de UpgradeNodeButton
    vaisseauWeaponChoiceButton = new UpgradeNodeButton("Arme Vaisseau", armamentGroup); // Texte adapté
    armamentMainLayout->addWidget(vaisseauWeaponChoiceButton, 0, Qt::AlignCenter);
    connect(vaisseauWeaponChoiceButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::vaisseauWeaponChoiceClicked);
    weaponChoiceButtons_st.append(vaisseauWeaponChoiceButton); // Ajout à la liste

    machineGunWeaponChoiceButton = new UpgradeNodeButton("Mitrailleuse", armamentGroup);
    armamentMainLayout->addWidget(machineGunWeaponChoiceButton, 0, Qt::AlignCenter);
    connect(machineGunWeaponChoiceButton, &UpgradeNodeButton::clicked, this, &UpgradeMenu::machineGunWeaponChoiceClicked);
    weaponChoiceButtons_st.append(machineGunWeaponChoiceButton); // Ajout à la liste

    // TODO: Si tu ajoutes d'autres boutons de choix d'arme, crée-les comme UpgradeNodeButton
    //       et ajoute-les à armamentMainLayout et à la liste weaponChoiceButtons_st.

    armamentMainLayout->addStretch();

    armamentGroup->setLayout(armamentMainLayout);
    armamentGroup->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    return armamentGroup;
}


void UpgradeMenu::setupSkillTreeUI(QVBoxLayout* targetLayout)
{
    // --- Header de l'arbre de compétences : Titre "AMELIORATION" et Monnaie ---
    QHBoxLayout *skillTreeHeaderLayout = new QHBoxLayout();
    skillTreeTitleLabel = new QLabel("AMELIORATION", this); // Titre spécifique pour l'arbre
    skillTreeTitleLabel->setFont(QFont("Arial", 18, QFont::Bold)); // Police un peu plus petite que le titre principal
    skillTreeTitleLabel->setAlignment(Qt::AlignCenter);
    skillTreeTitleLabel->setStyleSheet("color: white; padding: 5px; background-color: transparent;");
    skillTreeHeaderLayout->addWidget(skillTreeTitleLabel, 1, Qt::AlignCenter); // Le '1' donne de l'espace extensible

    setupSkillTreeCurrency_Internal(skillTreeHeaderLayout); // Configure et ajoute l'affichage de la monnaie au skillTreeHeaderLayout
    targetLayout->addLayout(skillTreeHeaderLayout); // Ajoute ce header au layout principal (sous le header existant)

    // --- Contenu de l'arbre : Branches VAISSEAU et ARMEMENT ---
    QHBoxLayout *skillTreeContentLayout = new QHBoxLayout();
    skillTreeContentLayout->setSpacing(20);

    QGroupBox *vesselGroup = createVesselUpgradesGroup_Internal();
    vesselGroup->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    skillTreeContentLayout->addWidget(vesselGroup, 10); // Le '1' est le facteur d'étirement

    QGroupBox *armamentGroup = createArmamentUpgradesGroup_Internal();
    armamentGroup->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    skillTreeContentLayout->addWidget(armamentGroup, 01);

    targetLayout->addLayout(skillTreeContentLayout, 1); // Le '1' permet à ce layout de prendre plus d'espace vertical
    targetLayout->addStretch(0); // Pour éviter que l'arbre ne s'étire trop si la fenêtre est grande et qu'il y a peu de contenu en dessous.
}


void UpgradeMenu::vaisseauWeaponChoiceClicked() {
    // Désélectionner tous les boutons de choix d'arme
    for (UpgradeNodeButton* btn : weaponChoiceButtons_st) {
        if (btn) { // Sécurité au cas où un pointeur serait nul
            btn->setPurchased(false); // Utilise l'état "non acheté" pour "non sélectionné"
        }
    }
    // Sélectionner le bouton cliqué
    if (vaisseauWeaponChoiceButton) {
        vaisseauWeaponChoiceButton->setPurchased(true); // Utilise l'état "acheté" (vert) pour "sélectionné"
    }
    qDebug("Choix 'Arme Vaisseau' sélectionné !");
    // TODO: Logique pour afficher les améliorations de l'arme du vaisseau
}

void UpgradeMenu::machineGunWeaponChoiceClicked() {
    // Désélectionner tous les boutons de choix d'arme
    for (UpgradeNodeButton* btn : weaponChoiceButtons_st) {
        if (btn) {
            btn->setPurchased(false);
        }
    }
    // Sélectionner le bouton cliqué
    if (machineGunWeaponChoiceButton) {
        machineGunWeaponChoiceButton->setPurchased(true);
    }
    qDebug("Choix 'Mitrailleuse' sélectionné !");
    // TODO: Logique pour afficher les améliorations de la mitrailleuse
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

void UpgradeMenu::onShieldTier1_st_Clicked() {
    qDebug("Bouton 'Bouclier T1' de l'arbre cliqué !");
    // Ici, tu mettras la logique:
    // 1. Vérifier si le joueur a assez de pierres (ex: `playerCurrency.yellow >= 30 && playerCurrency.green >= 30 ...`)
    // 2. Si oui, déduire le coût.
    // 3. Appliquer l'amélioration au vaisseau.
    // 4. Mettre à jour l'UI (ex: `shieldTier1Button_st->setPurchased(true); shieldTier1Button_st->setEnabled(false);`)
    // 5. Émettre `upgradeBought()` ou appeler `onBuyButtonClicked()` si tu veux une action commune.
    // onBuyButtonClicked(); // Exemple d'appel du slot générique
}
void UpgradeMenu::onShieldTier2_st_Clicked() { qDebug("Bouton 'Bouclier T2' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }
void UpgradeMenu::onShieldTier3_st_Clicked() { qDebug("Bouton 'Bouclier T3' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }

void UpgradeMenu::onSpeedTier1_st_Clicked() { qDebug("Bouton 'Vitesse T1' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }
void UpgradeMenu::onSpeedTier2_st_Clicked() { qDebug("Bouton 'Vitesse T2' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }
void UpgradeMenu::onSpeedTier3_st_Clicked() { qDebug("Bouton 'Vitesse T3' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }
void UpgradeMenu::onSpeedTier4_st_Clicked() { qDebug("Bouton 'Vitesse T4' de l'arbre cliqué !"); /* TODO: Logique d'achat */ }
