#include "upgradeLaser.h" // Doit correspondre au nom de ton fichier .h
#include <QDebug>
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>

// L'implémentation de UpgradeNodeButton est SUPPRIMÉE d'ici

upgradeLaser::upgradeLaser(QWidget *parent)
    : QWidget(parent),
    pageMainLayout_usp(new QVBoxLayout(this)),
    spDamageButton1_usp(nullptr),
    spDamageButton2_usp(nullptr),
    spDamageButton3_usp(nullptr),
    spOverheatedButton1_usp(nullptr),
    spOverheatedButton2_usp(nullptr),
    spOverheatedButton3_usp(nullptr),
    spOverheatedButton4_usp(nullptr),
    spSecondCannon(nullptr),
    spThirdCannon(nullptr)
{
    setStyleSheet("background-color: transparent;");
    setupPageUI();
}

upgradeLaser::~upgradeLaser() {}

QWidget* upgradeLaser::createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (upgradeLaser::*slot)()) {
    QWidget* nodeWidget = new QWidget(this);
    nodeWidget->setStyleSheet("background-color:transparent;");
    QVBoxLayout* nodeLayout = new QVBoxLayout(nodeWidget);
    nodeLayout->setSpacing(3); nodeLayout->setContentsMargins(0,0,0,0); nodeLayout->setAlignment(Qt::AlignCenter);
    *buttonPtr = new UpgradeNodeButton(name, nodeWidget);
    (*buttonPtr)->setToolTip(tooltip);
    if(slot) connect(*buttonPtr, &UpgradeNodeButton::clicked, this, slot);
    else qWarning() << "Slot non fourni pour le bouton createNode (Laser):" << name;
    QLabel* costLabel = new QLabel(costText, nodeWidget);
    costLabel->setAlignment(Qt::AlignCenter); costLabel->setStyleSheet("font-size: 9pt; color: #cccccc; margin-top: 2px; background-color:transparent;");
    nodeLayout->addWidget(*buttonPtr, 0, Qt::AlignCenter);
    nodeLayout->addWidget(costLabel, 0, Qt::AlignCenter);
    nodeWidget->setLayout(nodeLayout);
    if (parentLayout) parentLayout->addWidget(nodeWidget, 0, Qt::AlignCenter);
    return nodeWidget;
}

QGroupBox* upgradeLaser::createCoreLaserUpgradesGroup() {
    QGroupBox *spGroup = new QGroupBox("Améliorations du Laser", this);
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
    createNode(&spDamageButton1_usp, "Dégâts 1", "50 J", "Augmente les dégâts T1", column1Layout, &upgradeLaser::onspDamageButton1_usp_Clicked);
    createNode(&spDamageButton2_usp, "Dégâts 2", "100 J", "Augmente les dégâts T2", column1Layout, &upgradeLaser::onspDamageButton2_usp_Clicked);
    createNode(&spDamageButton3_usp, "Dégâts 3", "60 B", "Augmente les dégâts T3", column1Layout, &upgradeLaser::onspDamageButton3_usp_Clicked);
    column1Layout->addStretch();
    upgradesMainLayout->addWidget(shieldGroup,1);

    QGroupBox *damageGroup = new QGroupBox("Diminution de la surchauffe", spGroup);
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
    createNode(&spOverheatedButton1_usp, "Cadence de tir 1", "50 J", "Cadence de tir T1", column2Layout, &upgradeLaser::onspOverheatedButton1_usp_Clicked);
    createNode(&spOverheatedButton2_usp, "Cadence de tir 2", "100 J", "Cadence de tir T2", column2Layout, &upgradeLaser::onspOverheatedButton2_usp_Clicked);
    createNode(&spOverheatedButton3_usp, "Cadence de tir 3", "60 B", "Cadence de tir T3", column2Layout, &upgradeLaser::onspOverheatedButton3_usp_Clicked);
    createNode(&spOverheatedButton4_usp, "Cadence de tir 4", "60 B", "Cadence de tir T4", column2Layout, &upgradeLaser::onspOverheatedButton4_usp_Clicked);
    column2Layout->addStretch();
    upgradesMainLayout->addWidget(damageGroup,1);

    QGroupBox *canonGroup = new QGroupBox("Nombre de canon", spGroup);
    canonGroup->setStyleSheet("QGroupBox { font-size: 12pt; "
                              "color: #4dff4d; border: 1px solid #00ff00; "
                              "border-radius: 4px; margin-top: 1ex; padding: 8px; background-color: transparent;} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 1px 5px;}");
    QVBoxLayout *column3Layout = new QVBoxLayout(canonGroup);
    column3Layout->setSpacing(10);
    column3Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    createNode(&spSecondCannon, "Cadence de tir 1", "50 J", "Cadence de tir T1", column3Layout, &upgradeLaser::onspSecondCannon_usp_Clicked);
    createNode(&spThirdCannon, "Cadence de tir 2", "100 J", "Cadence de tir T2", column3Layout, &upgradeLaser::onspThirdCannon_usp_Clicked);
    // createNode(&spFourthCannon, "Cadence de tir 3", "60 B", "Cadence de tir T3", column3Layout, &upgradeLaser::onspFourthCannon_usp_Clicked);
    column3Layout->addStretch();
    upgradesMainLayout->addWidget(canonGroup,1);

    upgradesMainLayout->addLayout(column1Layout, 1);
    upgradesMainLayout->addLayout(column2Layout, 1);

    spGroup->setLayout(upgradesMainLayout);
    return spGroup;
}

void upgradeLaser::setupPageUI() {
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

    pageMainLayout_usp->addWidget(createCoreLaserUpgradesGroup(), 1); // Le 1 est pour le stretch
    // setLayout(pageMainLayout_usp); // Fait dans le constructeur
}

// --- Slots pour upgradeLaser ---
void upgradeLaser::onspDamageButton1_usp_Clicked() {
    qDebug() << "upgradeLaser: Achat Dégats T1";
    spDamageButton1_usp->setIsBuy();
    spDamageButton1_usp->setPurchased(true);
    emit upgradeBoughtOnThisPage("Dégats T1 Machine Gun", 30);
    emit upgradeDamage(4);
}

void upgradeLaser::onspDamageButton2_usp_Clicked() {
    if (spDamageButton1_usp->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat Dégats T2";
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

void upgradeLaser::onspDamageButton3_usp_Clicked() {
    if (spDamageButton2_usp->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat Dégats T3";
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

void upgradeLaser::onspOverheatedButton1_usp_Clicked() {
    qDebug() << "upgradeLaser: Achat Cadence de tir T1";
    spOverheatedButton1_usp->setIsBuy();
    spOverheatedButton1_usp->setPurchased(true);
    emit upgradeBoughtOnThisPage("Cadence de tir T1 Machine Gun", 30);
    emit upgradeOverheated(110);
}

void upgradeLaser::onspOverheatedButton2_usp_Clicked() {
    if (spOverheatedButton1_usp->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat Cadence de tir T2";
        emit upgradeBoughtOnThisPage("Cadence de tir T2 Machine Gun", 150);
        spOverheatedButton2_usp->setPurchased(true);
        spOverheatedButton2_usp->setIsBuy();
        emit upgradeOverheated(100);
    }
    else
    {
        qDebug() << "le Cadence de tir T1 doit etre acheter avant";
    }
}

void upgradeLaser::onspOverheatedButton3_usp_Clicked() {
    if (spOverheatedButton2_usp->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat Cadence de tir T3";
        emit upgradeBoughtOnThisPage("Cadence de tir T3 Machine Gun", 150);
        spOverheatedButton3_usp->setPurchased(true);
        spOverheatedButton3_usp->setIsBuy();
        emit upgradeOverheated(90);

    }
    else
    {
        qDebug() << "le Cadence de tir T2 doit etre acheter avant";
    }
}

void upgradeLaser::onspOverheatedButton4_usp_Clicked() {
    if (spOverheatedButton3_usp->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat Cadence de tir T4";
        emit upgradeBoughtOnThisPage("Cadence de tir T4 Machine Gun", 150);
        spOverheatedButton4_usp->setPurchased(true);
        spOverheatedButton4_usp->setIsBuy();
        emit upgradeOverheated(80);

    }
    else
    {
        qDebug() << "le Cadence de tir T3 doit etre acheter avant";
    }
}


void upgradeLaser::onspSecondCannon_usp_Clicked() {
    qDebug() << "upgradeLaser: Achat d'un second canon";
    spSecondCannon->setIsBuy();
    spSecondCannon->setPurchased(true);
    emit upgradeBoughtOnThisPage("Canon T1 Machine Gun", 30);
    emit upgradeCannon(1);
}

void upgradeLaser::onspThirdCannon_usp_Clicked() {
    if (spSecondCannon->getIsBuy())
    {
        qDebug() << "upgradeLaser: Achat d'un troisième canon";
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
