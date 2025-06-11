#include "uprgademachinegun.h" // Doit correspondre au nom de ton fichier .h
#include <QDebug>
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>

// L'implémentation de UpgradeNodeButton est SUPPRIMÉE d'ici

UpgradeMachineGun::UpgradeMachineGun(QWidget *parent)
    : QWidget(parent),
    pageMainLayout_umg(new QVBoxLayout(this)),
    mgDamageButton1_umg(nullptr),
    mgDamageButton2_umg(nullptr),
    mgDamageButton3_umg(nullptr),
    mgFireRateButton1_umg(nullptr),
    mgFireRateButton2_umg(nullptr),
    mgFireRateButton3_umg(nullptr),
    mgFireRateButton4_umg(nullptr),
    mgFireRateButton5_umg(nullptr),
    mgSecondCannon(nullptr),
    mgThirdCannon(nullptr)
    //mgFourthCannon(nullptr)
{
    setStyleSheet("background-color: transparent;");
    setupPageUI();
}

UpgradeMachineGun::~UpgradeMachineGun() {}

QWidget* UpgradeMachineGun::createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeMachineGun::*slot)()) {
    QWidget* nodeWidget = new QWidget(this);
    nodeWidget->setStyleSheet("background-color:transparent;");
    QVBoxLayout* nodeLayout = new QVBoxLayout(nodeWidget);
    nodeLayout->setSpacing(3); nodeLayout->setContentsMargins(0,0,0,0); nodeLayout->setAlignment(Qt::AlignCenter);
    *buttonPtr = new UpgradeNodeButton(name, nodeWidget);
    (*buttonPtr)->setToolTip(tooltip);
    if(slot) connect(*buttonPtr, &UpgradeNodeButton::clicked, this, slot);
    else qWarning() << "Slot non fourni pour le bouton createNode (MachineGun):" << name;
    QLabel* costLabel = new QLabel(costText, nodeWidget);
    costLabel->setAlignment(Qt::AlignCenter); costLabel->setStyleSheet("font-size: 9pt; color: #cccccc; margin-top: 2px; background-color:transparent;");
    nodeLayout->addWidget(*buttonPtr, 0, Qt::AlignCenter);
    nodeLayout->addWidget(costLabel, 0, Qt::AlignCenter);
    nodeWidget->setLayout(nodeLayout);
    if (parentLayout) parentLayout->addWidget(nodeWidget, 0, Qt::AlignCenter);
    return nodeWidget;
}

QGroupBox* UpgradeMachineGun::createCoreMachineGunUpgradesGroup() {
    QGroupBox *mgGroup = new QGroupBox("Améliorations Machine Gun", this);
    mgGroup->setStyleSheet("QGroupBox { font-size: 14pt; "
                           "font-weight: bold; "
                           "color: white; "
                           "border: 1px solid #757575; "
                           "border-radius: 6px; "
                           "margin-top: 1ex; "
                           "padding: 10px; "
                           "background-color: rgba(0,0,0,0.2);"
                           "} QGroupBox::title { subcontrol-origin: margin; "
                           "subcontrol-position: top center; "
                           "padding: 2px 15px; "
                           "background-color: rgba(40,40,40,0.7); "
                           "border-radius: 4px;}");
    QHBoxLayout *upgradesMainLayout = new QHBoxLayout(mgGroup);

    QGroupBox *shieldGroup = new QGroupBox("Dégats", mgGroup);
    shieldGroup->setStyleSheet("QGroupBox { font-size: 12pt; color: #ff3333; "
                               "border: 1px solid #ff0000; border-radius: 4px; "
                               "margin-top: 1ex; padding: 8px; "
                               "background-color: transparent;"
                               "} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *column1Layout = new QVBoxLayout(shieldGroup);
    column1Layout->setSpacing(10);
    column1Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&mgDamageButton1_umg, "Dégâts 1", "50 J", "Augmente les dégâts T1", column1Layout, &UpgradeMachineGun::onMgDamageButton1_umg_Clicked);
    createNode(&mgDamageButton2_umg, "Dégâts 2", "100 J", "Augmente les dégâts T2", column1Layout, &UpgradeMachineGun::onMgDamageButton2_umg_Clicked);
    createNode(&mgDamageButton3_umg, "Dégâts 3", "60 B", "Augmente les dégâts T3", column1Layout, &UpgradeMachineGun::onMgDamageButton3_umg_Clicked);
    column1Layout->addStretch();
    upgradesMainLayout->addWidget(shieldGroup,1);

    QGroupBox *damageGroup = new QGroupBox("Cadence de tir", mgGroup);
    damageGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                               "color: #4d4dff; border: 1px solid #0000ff; "
                               "border-radius: 4px; "
                               "margin-top: 1ex; "
                               "padding: 8px; "
                               "background-color: transparent;"
                               "} QGroupBox::title { subcontrol-origin: margin; "
                               "subcontrol-position: top left; "
                               "padding: 1px 5px;}");
    QVBoxLayout *column2Layout = new QVBoxLayout(damageGroup);
    column2Layout->setSpacing(10);
    column2Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&mgFireRateButton1_umg, "Cadence de tir 1", "50 J", "Cadence de tir T1", column2Layout, &UpgradeMachineGun::onMgFireRateButton1_umg_Clicked);
    createNode(&mgFireRateButton2_umg, "Cadence de tir 2", "100 J", "Cadence de tir T2", column2Layout, &UpgradeMachineGun::onMgFireRateButton2_umg_Clicked);
    createNode(&mgFireRateButton3_umg, "Cadence de tir 3", "60 B", "Cadence de tir T3", column2Layout, &UpgradeMachineGun::onMgFireRateButton3_umg_Clicked);
    createNode(&mgFireRateButton4_umg, "Cadence de tir 4", "60 B", "Cadence de tir T4", column2Layout, &UpgradeMachineGun::onMgFireRateButton4_umg_Clicked);
    createNode(&mgFireRateButton5_umg, "Cadence de tir 5", "60 B", "Cadence de tir T5", column2Layout, &UpgradeMachineGun::onMgFireRateButton5_umg_Clicked);
    column2Layout->addStretch();
    upgradesMainLayout->addWidget(damageGroup,1);

    QGroupBox *canonGroup = new QGroupBox("Nombre de canon", mgGroup);
    canonGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                              "color: #4dff4d; border: 1px solid #00ff00; "
                              "border-radius: 4px; margin-top: 1ex; padding: 8px; background-color: transparent;} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *column3Layout = new QVBoxLayout(canonGroup);
    column3Layout->setSpacing(10);
    column3Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&mgSecondCannon, "Cadence de tir 1", "50 J", "Cadence de tir T1", column3Layout, &UpgradeMachineGun::onMgSecondCannon_umg_Clicked);
    createNode(&mgThirdCannon, "Cadence de tir 2", "100 J", "Cadence de tir T2", column3Layout, &UpgradeMachineGun::onMgThirdCannon_umg_Clicked);
    // createNode(&mgFourthCannon, "Cadence de tir 3", "60 B", "Cadence de tir T3", column3Layout, &UpgradeMachineGun::onMgFourthCannon_umg_Clicked);
    column3Layout->addStretch();
    upgradesMainLayout->addWidget(canonGroup,1);

    upgradesMainLayout->addLayout(column1Layout, 1);
    upgradesMainLayout->addLayout(column2Layout, 1);

    mgGroup->setLayout(upgradesMainLayout);
    return mgGroup;
}

void UpgradeMachineGun::setupPageUI() {
    pageMainLayout_umg->setContentsMargins(15, 10, 15, 10);
    pageMainLayout_umg->setSpacing(15);

    // QLabel *pageTitle = new QLabel("Arsenal : Optimisation Mitrailleuse", this);
    // pageTitle->setFont(QFont("Arial", 20, QFont::Bold));
    // pageTitle->setAlignment(Qt::AlignCenter);
    // pageTitle->setStyleSheet("color: #E0E0E0; padding: 5px; background-color: transparent;");
    // pageMainLayout_umg->addWidget(pageTitle);

    // Tu peux ajouter un affichage de monnaie ici aussi si tu veux
    // QHBoxLayout *currencyDisplayLayout = new QHBoxLayout();
    // setupCurrencyDisplay_Internal(currencyDisplayLayout); // Tu créerais cette fonction pour UMG
    // pageMainLayout_umg->addLayout(currencyDisplayLayout);

    pageMainLayout_umg->addWidget(createCoreMachineGunUpgradesGroup(), 1); // Le 1 est pour le stretch
    // setLayout(pageMainLayout_umg); // Fait dans le constructeur
}

// --- Slots pour UpgradeMachineGun ---
void UpgradeMachineGun::onMgDamageButton1_umg_Clicked() {
    qDebug() << "UpgradeMachineGun: Achat Dégats T1";
    mgDamageButton1_umg->setIsBuy();
    mgDamageButton1_umg->setPurchased(true);
    emit upgradeBoughtOnThisPage("Dégats T1 Machine Gun", 30);
    emit upgradeDamage(4);
}

void UpgradeMachineGun::onMgDamageButton2_umg_Clicked() {
    if (mgDamageButton1_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Dégats T2";
        emit upgradeBoughtOnThisPage("Dégats T2 Machine Gun", 150);
        mgDamageButton2_umg->setPurchased(true);
        mgDamageButton2_umg->setIsBuy();
        emit upgradeDamage(7);
    }
    else
    {
        qDebug() << "le Dégats T1 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgDamageButton3_umg_Clicked() {
    if (mgDamageButton2_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Dégats T3";
        emit upgradeBoughtOnThisPage("Dégats T3 Machine Gun", 150);
        mgDamageButton3_umg->setPurchased(true);
        mgDamageButton3_umg->setIsBuy();
        emit upgradeDamage(10);
    }
    else
    {
        qDebug() << "le Dégats T2 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgFireRateButton1_umg_Clicked() {
    qDebug() << "UpgradeMachineGun: Achat Cadence de tir T1";
    mgFireRateButton1_umg->setIsBuy();
    mgFireRateButton1_umg->setPurchased(true);
    emit upgradeBoughtOnThisPage("Cadence de tir T1 Machine Gun", 30);
    emit upgradeFireRate(110);
}

void UpgradeMachineGun::onMgFireRateButton2_umg_Clicked() {
    if (mgFireRateButton1_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Cadence de tir T2";
        emit upgradeBoughtOnThisPage("Cadence de tir T2 Machine Gun", 150);
        mgFireRateButton2_umg->setPurchased(true);
        mgFireRateButton2_umg->setIsBuy();
        emit upgradeFireRate(100);
    }
    else
    {
        qDebug() << "le Cadence de tir T1 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgFireRateButton3_umg_Clicked() {
    if (mgFireRateButton2_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Cadence de tir T3";
        emit upgradeBoughtOnThisPage("Cadence de tir T3 Machine Gun", 150);
        mgFireRateButton3_umg->setPurchased(true);
        mgFireRateButton3_umg->setIsBuy();
        emit upgradeFireRate(90);

    }
    else
    {
        qDebug() << "le Cadence de tir T2 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgFireRateButton4_umg_Clicked() {
    if (mgFireRateButton3_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Cadence de tir T4";
        emit upgradeBoughtOnThisPage("Cadence de tir T4 Machine Gun", 150);
        mgFireRateButton4_umg->setPurchased(true);
        mgFireRateButton4_umg->setIsBuy();
        emit upgradeFireRate(80);

    }
    else
    {
        qDebug() << "le Cadence de tir T3 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgFireRateButton5_umg_Clicked() {
    if (mgFireRateButton4_umg->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat Cadence de tir T5";
        emit upgradeBoughtOnThisPage("Cadence de tir T5 Machine Gun", 150);
        mgFireRateButton5_umg->setPurchased(true);
        mgFireRateButton5_umg->setIsBuy();
        emit upgradeFireRate(70);

    }
    else
    {
        qDebug() << "le Cadence de tir T4 doit etre acheter avant";
    }
}

void UpgradeMachineGun::onMgSecondCannon_umg_Clicked() {
    qDebug() << "UpgradeMachineGun: Achat d'un second canon";
    mgSecondCannon->setIsBuy();
    mgSecondCannon->setPurchased(true);
    emit upgradeBoughtOnThisPage("Canon T1 Machine Gun", 30);
    emit upgradeCannon(1);
}

void UpgradeMachineGun::onMgThirdCannon_umg_Clicked() {
    if (mgSecondCannon->getIsBuy())
    {
        qDebug() << "UpgradeMachineGun: Achat d'un troisième canon";
        emit upgradeBoughtOnThisPage("Canon T2 Machine Gun", 150);
        mgThirdCannon->setPurchased(true);
        mgThirdCannon->setIsBuy();
        emit upgradeCannon(2);
    }
    else
    {
        qDebug() << "le second canon doit etre acheter avant";
    }
}

// void UpgradeMachineGun::onMgFourthCannon_umg_Clicked() {
//     if (mgThirdCannon->getIsBuy())
//     {
//         qDebug() << "UpgradeMachineGun: Achat d'un quatrième canon";
//         emit upgradeBoughtOnThisPage("Canon T3 Machine Gun", 150);
//         mgFourthCannon->setPurchased(true);
//         mgFourthCannon->setIsBuy();
//         emit upgradeCannon(3);
//     }
//     else
//     {
//         qDebug() << "le troisième canon doit etre acheter avant";
//     }
// }
