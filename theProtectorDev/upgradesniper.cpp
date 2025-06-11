#include "upgradesniper.h" // Doit correspondre au nom de ton fichier .h
#include <QDebug>
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>

// L'implémentation de UpgradeNodeButton est SUPPRIMÉE d'ici

UpgradeSniper::UpgradeSniper(QWidget *parent)
    : QWidget(parent),
    pageMainLayout_usp(new QVBoxLayout(this)),
    spDamageButton1_usp(nullptr),
    spDamageButton2_usp(nullptr),
    spDamageButton3_usp(nullptr),
    spFireRateButton1_usp(nullptr),
    spFireRateButton2_usp(nullptr),
    spFireRateButton3_usp(nullptr),
    spFireRateButton4_usp(nullptr),
    spFireRateButton5_usp(nullptr),
    spSecondCannon(nullptr),
    spThirdCannon(nullptr)
{
    setStyleSheet("background-color: transparent;");
    setupPageUI();
}

UpgradeSniper::~UpgradeSniper() {}

QWidget* UpgradeSniper::createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeSniper::*slot)()) {
    QWidget* nodeWidget = new QWidget(this);
    nodeWidget->setStyleSheet("background-color:transparent;");
    QVBoxLayout* nodeLayout = new QVBoxLayout(nodeWidget);
    nodeLayout->setSpacing(3); nodeLayout->setContentsMargins(0,0,0,0); nodeLayout->setAlignment(Qt::AlignCenter);
    *buttonPtr = new UpgradeNodeButton(name, nodeWidget);
    (*buttonPtr)->setToolTip(tooltip);
    if(slot) connect(*buttonPtr, &UpgradeNodeButton::clicked, this, slot);
    else qWarning() << "Slot non fourni pour le bouton createNode (Sniper):" << name;
    QLabel* costLabel = new QLabel(costText, nodeWidget);
    costLabel->setAlignment(Qt::AlignCenter); costLabel->setStyleSheet("font-size: 9pt; color: #cccccc; margin-top: 2px; background-color:transparent;");
    nodeLayout->addWidget(*buttonPtr, 0, Qt::AlignCenter);
    nodeLayout->addWidget(costLabel, 0, Qt::AlignCenter);
    nodeWidget->setLayout(nodeLayout);
    if (parentLayout) parentLayout->addWidget(nodeWidget, 0, Qt::AlignCenter);
    return nodeWidget;
}

QGroupBox* UpgradeSniper::createCoreSniperUpgradesGroup() {
    QGroupBox *spGroup = new QGroupBox("Améliorations du Sniper", this);
    spGroup->setStyleSheet("QGroupBox { font-size: 14pt; "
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
    QHBoxLayout *upgradesMainLayout = new QHBoxLayout(spGroup);

    QGroupBox *shieldGroup = new QGroupBox("Dégats", spGroup);
    shieldGroup->setStyleSheet("QGroupBox { font-size: 12pt; color: #ff3333; "
                               "border: 1px solid #ff0000; border-radius: 4px; "
                               "margin-top: 1ex; padding: 8px; "
                               "background-color: transparent;"
                               "} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *column1Layout = new QVBoxLayout(shieldGroup);
    column1Layout->setSpacing(10);
    column1Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&spDamageButton1_usp, "Dégâts 1", "50 J", "Augmente les dégâts T1", column1Layout, &UpgradeSniper::onspDamageButton1_usp_Clicked);
    createNode(&spDamageButton2_usp, "Dégâts 2", "100 J", "Augmente les dégâts T2", column1Layout, &UpgradeSniper::onspDamageButton2_usp_Clicked);
    createNode(&spDamageButton3_usp, "Dégâts 3", "60 B", "Augmente les dégâts T3", column1Layout, &UpgradeSniper::onspDamageButton3_usp_Clicked);
    column1Layout->addStretch();
    upgradesMainLayout->addWidget(shieldGroup,1);

    QGroupBox *damageGroup = new QGroupBox("Cadence de tir", spGroup);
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
    createNode(&spFireRateButton1_usp, "Cadence de tir 1", "50 J", "Cadence de tir T1", column2Layout, &UpgradeSniper::onspFireRateButton1_usp_Clicked);
    createNode(&spFireRateButton2_usp, "Cadence de tir 2", "100 J", "Cadence de tir T2", column2Layout, &UpgradeSniper::onspFireRateButton2_usp_Clicked);
    createNode(&spFireRateButton3_usp, "Cadence de tir 3", "60 B", "Cadence de tir T3", column2Layout, &UpgradeSniper::onspFireRateButton3_usp_Clicked);
    createNode(&spFireRateButton4_usp, "Cadence de tir 4", "60 B", "Cadence de tir T4", column2Layout, &UpgradeSniper::onspFireRateButton4_usp_Clicked);
    createNode(&spFireRateButton5_usp, "Cadence de tir 5", "60 B", "Cadence de tir T5", column2Layout, &UpgradeSniper::onspFireRateButton5_usp_Clicked);
    column2Layout->addStretch();
    upgradesMainLayout->addWidget(damageGroup,1);

    QGroupBox *canonGroup = new QGroupBox("Nombre de canon", spGroup);
    canonGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                              "color: #4dff4d; border: 1px solid #00ff00; "
                              "border-radius: 4px; margin-top: 1ex; padding: 8px; background-color: transparent;} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *column3Layout = new QVBoxLayout(canonGroup);
    column3Layout->setSpacing(10);
    column3Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&spSecondCannon, "Cadence de tir 1", "50 J", "Cadence de tir T1", column3Layout, &UpgradeSniper::onspSecondCannon_usp_Clicked);
    createNode(&spThirdCannon, "Cadence de tir 2", "100 J", "Cadence de tir T2", column3Layout, &UpgradeSniper::onspThirdCannon_usp_Clicked);
    // createNode(&spFourthCannon, "Cadence de tir 3", "60 B", "Cadence de tir T3", column3Layout, &UpgradeSniper::onspFourthCannon_usp_Clicked);
    column3Layout->addStretch();
    upgradesMainLayout->addWidget(canonGroup,1);

    upgradesMainLayout->addLayout(column1Layout, 1);
    upgradesMainLayout->addLayout(column2Layout, 1);

    spGroup->setLayout(upgradesMainLayout);
    return spGroup;
}

void UpgradeSniper::setupPageUI() {
    pageMainLayout_usp->setContentsMargins(15, 10, 15, 10);
    pageMainLayout_usp->setSpacing(15);

    // QLabel *pageTitle = new QLabel("Arsenal : Optimisation Mitrailleuse", this);
    // pageTitle->setFont(QFont("Arial", 20, QFont::Bold));
    // pageTitle->setAlignment(Qt::AlignCenter);
    // pageTitle->setStyleSheet("color: #E0E0E0; padding: 5px; background-color: transparent;");
    // pageMainLayout_usp->addWidget(pageTitle);

    // Tu peux ajouter un affichage de monnaie ici aussi si tu veux
    // QHBoxLayout *currencyDisplayLayout = new QHBoxLayout();
    // setupCurrencyDisplay_Internal(currencyDisplayLayout); // Tu créerais cette fonction pour Usp
    // pageMainLayout_usp->addLayout(currencyDisplayLayout);

    pageMainLayout_usp->addWidget(createCoreSniperUpgradesGroup(), 1); // Le 1 est pour le stretch
    // setLayout(pageMainLayout_usp); // Fait dans le constructeur
}

// --- Slots pour UpgradeSniper ---
void UpgradeSniper::onspDamageButton1_usp_Clicked() {
    qDebug() << "UpgradeSniper: Achat Dégats T1";
    spDamageButton1_usp->setIsBuy();
    spDamageButton1_usp->setPurchased(true);
    emit upgradeBoughtOnThisPage("Dégats T1 Machine Gun", 30);
    emit upgradeDamage(4);
}

void UpgradeSniper::onspDamageButton2_usp_Clicked() {
    if (spDamageButton1_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Dégats T2";
        emit upgradeBoughtOnThisPage("Dégats T2 Machine Gun", 150);
        spDamageButton2_usp->setPurchased(true);
        spDamageButton2_usp->setIsBuy();
        emit upgradeDamage(7);
    }
    else
    {
        qDebug() << "le Dégats T1 doit etre acheter avant";
    }
}

void UpgradeSniper::onspDamageButton3_usp_Clicked() {
    if (spDamageButton2_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Dégats T3";
        emit upgradeBoughtOnThisPage("Dégats T3 Machine Gun", 150);
        spDamageButton3_usp->setPurchased(true);
        spDamageButton3_usp->setIsBuy();
        emit upgradeDamage(10);
    }
    else
    {
        qDebug() << "le Dégats T2 doit etre acheter avant";
    }
}

void UpgradeSniper::onspFireRateButton1_usp_Clicked() {
    qDebug() << "UpgradeSniper: Achat Cadence de tir T1";
    spFireRateButton1_usp->setIsBuy();
    spFireRateButton1_usp->setPurchased(true);
    emit upgradeBoughtOnThisPage("Cadence de tir T1 Machine Gun", 30);
    emit upgradeFireRate(110);
}

void UpgradeSniper::onspFireRateButton2_usp_Clicked() {
    if (spFireRateButton1_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Cadence de tir T2";
        emit upgradeBoughtOnThisPage("Cadence de tir T2 Machine Gun", 150);
        spFireRateButton2_usp->setPurchased(true);
        spFireRateButton2_usp->setIsBuy();
        emit upgradeFireRate(100);
    }
    else
    {
        qDebug() << "le Cadence de tir T1 doit etre acheter avant";
    }
}

void UpgradeSniper::onspFireRateButton3_usp_Clicked() {
    if (spFireRateButton2_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Cadence de tir T3";
        emit upgradeBoughtOnThisPage("Cadence de tir T3 Machine Gun", 150);
        spFireRateButton3_usp->setPurchased(true);
        spFireRateButton3_usp->setIsBuy();
        emit upgradeFireRate(90);

    }
    else
    {
        qDebug() << "le Cadence de tir T2 doit etre acheter avant";
    }
}

void UpgradeSniper::onspFireRateButton4_usp_Clicked() {
    if (spFireRateButton3_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Cadence de tir T4";
        emit upgradeBoughtOnThisPage("Cadence de tir T4 Machine Gun", 150);
        spFireRateButton4_usp->setPurchased(true);
        spFireRateButton4_usp->setIsBuy();
        emit upgradeFireRate(80);

    }
    else
    {
        qDebug() << "le Cadence de tir T3 doit etre acheter avant";
    }
}

void UpgradeSniper::onspFireRateButton5_usp_Clicked() {
    if (spFireRateButton4_usp->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat Cadence de tir T5";
        emit upgradeBoughtOnThisPage("Cadence de tir T5 Machine Gun", 150);
        spFireRateButton5_usp->setPurchased(true);
        spFireRateButton5_usp->setIsBuy();
        emit upgradeFireRate(70);

    }
    else
    {
        qDebug() << "le Cadence de tir T4 doit etre acheter avant";
    }
}

void UpgradeSniper::onspSecondCannon_usp_Clicked() {
    qDebug() << "UpgradeSniper: Achat d'un second canon";
    spSecondCannon->setIsBuy();
    spSecondCannon->setPurchased(true);
    emit upgradeBoughtOnThisPage("Canon T1 Machine Gun", 30);
    emit upgradeCannon(1);
}

void UpgradeSniper::onspThirdCannon_usp_Clicked() {
    if (spSecondCannon->getIsBuy())
    {
        qDebug() << "UpgradeSniper: Achat d'un troisième canon";
        emit upgradeBoughtOnThisPage("Canon T2 Machine Gun", 150);
        spThirdCannon->setPurchased(true);
        spThirdCannon->setIsBuy();
        emit upgradeCannon(2);
    }
    else
    {
        qDebug() << "le second canon doit etre acheter avant";
    }
}
