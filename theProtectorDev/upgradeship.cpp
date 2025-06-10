#include "upgradeship.h" // Doit correspondre au nom de la classe et du fichier .h
#include <QDebug>
#include <QFont>
#include <QGroupBox>
// QHBoxLayout est inclus via upgrademenu.h > upgradeship.h > qhBoxLayout, mais c'est bien de l'avoir ici aussi pour la clarté
#include <QHBoxLayout>

// L'implémentation de UpgradeNodeButton est SUPPRIMÉE d'ici (elle est dans upgrademenu.cpp)

UpgradeShip::UpgradeShip(QWidget *parent)
    : QWidget(parent),
    pageMainLayout(new QVBoxLayout(this)),
    /**currencyTitleLabel_us(nullptr),
    yellowStoneIconLabel_us(nullptr), yellowStoneCountLabel_us(nullptr),
    greenStoneIconLabel_us(nullptr), greenStoneCountLabel_us(nullptr),
    blueStoneIconLabel_us(nullptr), blueStoneCountLabel_us(nullptr),
    redStoneIconLabel_us(nullptr), redStoneCountLabel_us(nullptr),*/
    shieldTier1Button_us(nullptr), shieldTier2Button_us(nullptr), shieldTier3Button_us(nullptr),
    speedTier1Button_us(nullptr), speedTier2Button_us(nullptr), speedTier3Button_us(nullptr), speedTier4Button_us(nullptr)
{
    setStyleSheet("background-color: transparent;");
    setupPageUI();
    //updateCurrencyDisplay(0,0,0,0);
}

UpgradeShip::~UpgradeShip() {}

// void UpgradeShip::updateCurrencyDisplay(int yellow, int green, int blue, int red) {
//     // ... (Implémentation comme dans ma réponse précédente)
//     if(yellowStoneIconLabel_us) yellowStoneIconLabel_us->setText("[J]");
//     if(yellowStoneCountLabel_us) yellowStoneCountLabel_us->setText(QString("x%1").arg(yellow));
//     if(greenStoneIconLabel_us) greenStoneIconLabel_us->setText("[V]");
//     if(greenStoneCountLabel_us) greenStoneCountLabel_us->setText(QString("x%1").arg(green));
//     if(blueStoneIconLabel_us) blueStoneIconLabel_us->setText("[B]");
//     if(blueStoneCountLabel_us) blueStoneCountLabel_us->setText(QString("x%1").arg(blue));
//     if(redStoneIconLabel_us) redStoneIconLabel_us->setText("[R]");
//     if(redStoneCountLabel_us) redStoneCountLabel_us->setText(QString("x%1").arg(red));
// }

// void UpgradeShip::setupCurrencyDisplay_Internal(QHBoxLayout* currencyLayout) {
//     // ... (Implémentation comme dans ma réponse précédente)
//     currencyTitleLabel_us = new QLabel("Ressources Vaisseau:", this);
//     currencyTitleLabel_us->setStyleSheet("font-size: 12pt; color: #eee; margin-right: 15px;");
//     currencyLayout->addWidget(currencyTitleLabel_us);

//     QString stoneLabelStyle = "font-size: 11pt; color: white; margin-left: 3px; margin-right: 8px;";
//     yellowStoneIconLabel_us = new QLabel("[J]", this); yellowStoneIconLabel_us->setStyleSheet(stoneLabelStyle);
//     yellowStoneCountLabel_us = new QLabel("x0", this); yellowStoneCountLabel_us->setStyleSheet(stoneLabelStyle);
//     greenStoneIconLabel_us = new QLabel("[V]", this); greenStoneIconLabel_us->setStyleSheet(stoneLabelStyle);
//     greenStoneCountLabel_us = new QLabel("x0", this); greenStoneCountLabel_us->setStyleSheet(stoneLabelStyle);
//     blueStoneIconLabel_us = new QLabel("[B]", this); blueStoneIconLabel_us->setStyleSheet(stoneLabelStyle);
//     blueStoneCountLabel_us = new QLabel("x0", this); blueStoneCountLabel_us->setStyleSheet(stoneLabelStyle);
//     redStoneIconLabel_us = new QLabel("[R]", this); redStoneIconLabel_us->setStyleSheet(stoneLabelStyle);
//     redStoneCountLabel_us = new QLabel("x0", this); redStoneCountLabel_us->setStyleSheet(stoneLabelStyle);

//     currencyLayout->addWidget(yellowStoneIconLabel_us); currencyLayout->addWidget(yellowStoneCountLabel_us);
//     currencyLayout->addWidget(greenStoneIconLabel_us); currencyLayout->addWidget(greenStoneCountLabel_us);
//     currencyLayout->addWidget(blueStoneIconLabel_us); currencyLayout->addWidget(blueStoneCountLabel_us);
//     currencyLayout->addWidget(redStoneIconLabel_us); currencyLayout->addWidget(redStoneCountLabel_us);
//     currencyLayout->addStretch();
// }

QWidget* UpgradeShip::createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeShip::*slot)()) {
    // ... (Implémentation comme dans ma réponse précédente)
    QWidget* nodeWidget = new QWidget(this);
    nodeWidget->setStyleSheet("background-color:transparent;");
    QVBoxLayout* nodeLayout = new QVBoxLayout(nodeWidget);
    nodeLayout->setSpacing(3);
    nodeLayout->setContentsMargins(0,0,0,0);
    nodeLayout->setAlignment(Qt::AlignCenter);

    *buttonPtr = new UpgradeNodeButton(name, nodeWidget); // UpgradeNodeButton est maintenant connu via upgrademenu.h
    (*buttonPtr)->setToolTip(tooltip);
    if (slot) {
        connect(*buttonPtr, &UpgradeNodeButton::clicked, this, slot);
    } else {
        qWarning() << "Slot non fourni pour le bouton createNode:" << name;
    }

    QLabel* costLabel = new QLabel(costText, nodeWidget);
    costLabel->setAlignment(Qt::AlignCenter);
    costLabel->setStyleSheet("font-size: 9pt; color: #cccccc; margin-top: 2px; background-color:transparent;");

    nodeLayout->addWidget(*buttonPtr, 0, Qt::AlignCenter);
    nodeLayout->addWidget(costLabel, 0, Qt::AlignCenter);
    nodeWidget->setLayout(nodeLayout); // Appliquer le layout au widget noeud

    if (parentLayout) {
        parentLayout->addWidget(nodeWidget, 0, Qt::AlignCenter);
    }
    return nodeWidget;
}

QGroupBox* UpgradeShip::createVesselCoreUpgradesGroup() {
    QGroupBox *vesselGroup = new QGroupBox("Amélioration Vaisseau", this);
    vesselGroup->setStyleSheet("QGroupBox { font-size: 14pt; "
                               "font-weight: bold; color: white; "
                               "border: 1px solid #757575; "
                               "border-radius: 6px; "
                               "margin-top: 1ex;"
                               " padding: 10px; background-color: rgba(0,0,0,0.2);"
                               "} QGroupBox::title { subcontrol-origin: margin; "
                               "subcontrol-position: top center; padding: 2px 15px; "
                               "background-color: rgba(40,40,40,0.7); "
                               "border-radius: 4px;}");
    QHBoxLayout *coreMainLayout = new QHBoxLayout(vesselGroup);

    QGroupBox *shieldGroup = new QGroupBox("Bouclier", vesselGroup);
    shieldGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                               "color: #aaffaa; "
                               "border: 1px solid #558B2F; "
                               "border-radius: 4px; "
                               "margin-top: 1ex; "
                               "padding: 8px; "
                               "background-color: transparent;"
                               "} QGroupBox::title { subcontrol-origin: margin; "
                               "subcontrol-position: top left; "
                               "padding: 1px 5px;}");
    QVBoxLayout *shieldLayout = new QVBoxLayout(shieldGroup);
    shieldLayout->setSpacing(8);
    shieldLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&shieldTier1Button_us, "Bouclier T1",
               "30 JVG", "Permet au vaisseau d'encaisser un coup d'astéroide de la plus petite taille",
               shieldLayout, &UpgradeShip::onShieldTier1_us_Clicked);
    createNode(&shieldTier2Button_us, "Bouclier T2",
               "70 JVG", "Permet au vaisseau d'encaisser un coup d'astéroide de taille Moyenne",
               shieldLayout, &UpgradeShip::onShieldTier2_us_Clicked);
    createNode(&shieldTier3Button_us, "Bouclier T3",
               "150 JVG", "Permet au vaisseau d'encaisser un coup d'astéroide de la plus grosse taille",
               shieldLayout, &UpgradeShip::onShieldTier3_us_Clicked);
    shieldLayout->addStretch();
    coreMainLayout->addWidget(shieldGroup,1);

    QGroupBox *speedGroup = new QGroupBox("Vitesse de déplacement", vesselGroup);
    speedGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                              "color: #ffffaa; border: 1px solid #F9A825; "
                              "border-radius: 4px; "
                              "margin-top: 1ex; "
                              "padding: 8px; "
                              "background-color: transparent;"
                              "} QGroupBox::title { subcontrol-origin: margin; "
                              "subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *speedLayout = new QVBoxLayout(speedGroup);
    speedLayout->setSpacing(8); speedLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&speedTier1Button_us, "Vitesse T1", "60 J", "vitesse +", speedLayout, &UpgradeShip::onSpeedTier1_us_Clicked);
    createNode(&speedTier2Button_us, "Vitesse T2", "90 J", "Vitesse ++", speedLayout, &UpgradeShip::onSpeedTier2_us_Clicked);
    createNode(&speedTier3Button_us, "Vitesse T3", "115 J", "Vitesse +++", speedLayout, &UpgradeShip::onSpeedTier3_us_Clicked);
    createNode(&speedTier4Button_us, "Vitesse T4", "145 J", "Vitesse Max", speedLayout, &UpgradeShip::onSpeedTier4_us_Clicked);
    speedLayout->addStretch();
    coreMainLayout->addWidget(speedGroup,1);

    vesselGroup->setLayout(coreMainLayout);
    return vesselGroup;
}

void UpgradeShip::setupPageUI() {
    // ... (Implémentation comme dans ma réponse précédente)
    pageMainLayout->setContentsMargins(15, 10, 15, 10);
    pageMainLayout->setSpacing(15);

    /**QLabel *pageTitle = new QLabel("Arbre : VAISSEAU", this);
    pageTitle->setFont(QFont("Arial", 20, QFont::Bold));
    pageTitle->setAlignment(Qt::AlignCenter);
    pageTitle->setStyleSheet("color: #E0E0E0; padding: 5px; background-color: transparent;");
    pageMainLayout->addWidget(pageTitle);*/

    /**QHBoxLayout *currencyDisplayLayout = new QHBoxLayout();
    currencyDisplayLayout->setContentsMargins(0,5,0,10);
    setupCurrencyDisplay_Internal(currencyDisplayLayout);
    pageMainLayout->addLayout(currencyDisplayLayout);*/

    pageMainLayout->addWidget(createVesselCoreUpgradesGroup(), 1);
}

// --- Implémentation des Slots pour UpgradeShip ---
void UpgradeShip::onShieldTier1_us_Clicked() {
    qDebug() << "UpgradeShip: Achat Bouclier T1";
    shieldTier1Button_us->setIsBuy();
    shieldTier1Button_us->setPurchased(true);
    emit upgradeBoughtOnThisPage("Bouclier T1 Vaisseau", 30);
    emit upgradeShield(1);
}

void UpgradeShip::onShieldTier2_us_Clicked() {
    if (shieldTier1Button_us->getIsBuy())
    {
        qDebug() << "UpgradeShip: Bouclier T2";
        emit upgradeBoughtOnThisPage("Bouclier T2 Vaisseau", 150);
        shieldTier2Button_us->setPurchased(true);
        shieldTier2Button_us->setIsBuy();
        emit upgradeShield(2);
    }
    else
    {
        qDebug() << "le bouclier T1 doit etre acheter avant";
    }
}

void UpgradeShip::onShieldTier3_us_Clicked() {
    //if (shieldTier3Button_us)
    qDebug() << shieldTier2Button_us->getIsBuy();
    if (shieldTier2Button_us->getIsBuy())
    {
        qDebug() << "UpgradeShip: Bouclier T3";
        emit upgradeBoughtOnThisPage("Bouclier T3 Vaisseau", 150);
        shieldTier3Button_us->setPurchased(true);
        shieldTier3Button_us->setIsBuy();
        emit upgradeShield(3);
    }
    else
    {
        qDebug() << "le bouclier T2 doit etre acheter avant";
    }
}

void UpgradeShip::onSpeedTier1_us_Clicked() {
    qDebug() << "UpgradeShip: Achat vitesse T1";
    speedTier1Button_us->setIsBuy();
    speedTier1Button_us->setPurchased(true);
    emit upgradeBoughtOnThisPage("Vitesse T1 vaisseau", 30);
    emit upgradeSpeed(3.5);
}

void UpgradeShip::onSpeedTier2_us_Clicked() {
    if (speedTier1Button_us->getIsBuy())
    {
        qDebug() << "UpgradeShip: vitesse T2";
        emit upgradeBoughtOnThisPage("Vitesse T2 Vaisseau", 150);
        speedTier2Button_us->setPurchased(true);
        speedTier2Button_us->setIsBuy();
        emit upgradeSpeed(3.0);
    }
    else
    {
        qDebug() << "le vitesse T1 doit etre acheter avant";
    }
}

void UpgradeShip::onSpeedTier3_us_Clicked() {
    if (speedTier2Button_us->getIsBuy())
    {
        qDebug() << "UpgradeShip: vitesse T3";
        emit upgradeBoughtOnThisPage("Vitesse T3 Vaisseau", 150);
        speedTier3Button_us->setPurchased(true);
        speedTier3Button_us->setIsBuy();
        emit upgradeSpeed(2.5);
    }
    else
    {
        qDebug() << "le vitesse T2 doit etre acheter avant";
    }
}

void UpgradeShip::onSpeedTier4_us_Clicked() {
    if (speedTier3Button_us->getIsBuy())
    {
        qDebug() << "UpgradeShip: vitesse T4";
        emit upgradeBoughtOnThisPage("Vitesse T4 Vaisseau", 150);
        speedTier4Button_us->setPurchased(true);
        speedTier4Button_us->setIsBuy();
        emit upgradeSpeed(2.0);
    }
    else
    {
        qDebug() << "le vitesse T3 doit etre acheter avant";
    }
}
