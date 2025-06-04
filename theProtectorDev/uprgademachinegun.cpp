#include "uprgademachinegun.h" // Doit correspondre au nom de ton fichier .h
#include <QDebug>
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>

// L'implémentation de UpgradeNodeButton est SUPPRIMÉE d'ici

UpgradeMachineGun::UpgradeMachineGun(QWidget *parent)
    : QWidget(parent),
    pageMainLayout_umg(new QVBoxLayout(this)),
    mgDamageButton1_umg(nullptr), mgDamageButton2_umg(nullptr),
    mgFireRateButton1_umg(nullptr), mgFireRateButton2_umg(nullptr),
    mgAmmoCapacityButton1_umg(nullptr), mgProjectileSpeedButton1_umg(nullptr)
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
    QGroupBox *mgGroup = new QGroupBox("Améliorations Mitrailleuse", this);
    mgGroup->setStyleSheet("QGroupBox { font-size: 14pt; font-weight: bold; color: white; border: 1px solid #757575; border-radius: 6px; margin-top: 1ex; padding: 10px; background-color: rgba(0,0,0,0.2);} QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top center; padding: 2px 15px; background-color: rgba(40,40,40,0.7); border-radius: 4px;}");

    // Layout pour organiser les améliorations de la MG, par exemple en 2 colonnes
    QHBoxLayout *upgradesMainLayout = new QHBoxLayout(mgGroup);
    upgradesMainLayout->setSpacing(20);

    QVBoxLayout *column1Layout = new QVBoxLayout();
    column1Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    column1Layout->setSpacing(10);
    createNode(&mgDamageButton1_umg, "Dégâts +1", "50 J", "Augmente les dégâts", column1Layout, &UpgradeMachineGun::onMgDamageButton1_umg_Clicked);
    createNode(&mgDamageButton2_umg, "Dégâts +2", "100 J", "Augmente encore les dégâts", column1Layout, &UpgradeMachineGun::onMgDamageButton2_umg_Clicked);
    createNode(&mgAmmoCapacityButton1_umg, "Chargeur +", "60 B", "Plus de munitions", column1Layout, &UpgradeMachineGun::onMgAmmoCapacityButton1_umg_Clicked);
    column1Layout->addStretch();

    QVBoxLayout *column2Layout = new QVBoxLayout();
    column2Layout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    column2Layout->setSpacing(10);
    createNode(&mgFireRateButton1_umg, "Cadence +1", "70 V", "Tire plus vite", column2Layout, &UpgradeMachineGun::onMgFireRateButton1_umg_Clicked);
    createNode(&mgFireRateButton2_umg, "Cadence +2", "120 V", "Tire beaucoup plus vite", column2Layout, &UpgradeMachineGun::onMgFireRateButton2_umg_Clicked);
    createNode(&mgProjectileSpeedButton1_umg, "Vitesse Proj. +", "40 G", "Balles plus rapides", column2Layout, &UpgradeMachineGun::onMgProjectileSpeedButton1_umg_Clicked);
    column2Layout->addStretch();

    upgradesMainLayout->addLayout(column1Layout, 1);
    upgradesMainLayout->addLayout(column2Layout, 1);

    mgGroup->setLayout(upgradesMainLayout);
    return mgGroup;
}

void UpgradeMachineGun::setupPageUI() {
    pageMainLayout_umg->setContentsMargins(15, 10, 15, 10);
    pageMainLayout_umg->setSpacing(15);

    QLabel *pageTitle = new QLabel("Arsenal : Optimisation Mitrailleuse", this);
    pageTitle->setFont(QFont("Arial", 20, QFont::Bold));
    pageTitle->setAlignment(Qt::AlignCenter);
    pageTitle->setStyleSheet("color: #E0E0E0; padding: 5px; background-color: transparent;");
    pageMainLayout_umg->addWidget(pageTitle);

    // Tu peux ajouter un affichage de monnaie ici aussi si tu veux
    // QHBoxLayout *currencyDisplayLayout = new QHBoxLayout();
    // setupCurrencyDisplay_Internal(currencyDisplayLayout); // Tu créerais cette fonction pour UMG
    // pageMainLayout_umg->addLayout(currencyDisplayLayout);

    pageMainLayout_umg->addWidget(createCoreMachineGunUpgradesGroup(), 1); // Le 1 est pour le stretch
    // setLayout(pageMainLayout_umg); // Fait dans le constructeur
}

// --- Slots pour UpgradeMachineGun ---
void UpgradeMachineGun::onMgDamageButton1_umg_Clicked() {
    qDebug() << "UpgradeMachineGun: Achat Dégâts MG T1";
    // TODO: Logique d'achat...
    // if (achatReussi) {
    //    mgDamageButton1_umg->setPurchased(true);
    //    mgDamageButton1_umg->setEnabled(false);
    //    emit upgradeBoughtOnThisPage("Mitrailleuse Dégâts T1", 50);
    // }
}
void UpgradeMachineGun::onMgDamageButton2_umg_Clicked() { qDebug() << "UpgradeMachineGun: Dégâts MG T2"; emit upgradeBoughtOnThisPage("Mitrailleuse Dégâts T2", 100); }
void UpgradeMachineGun::onMgFireRateButton1_umg_Clicked() { qDebug() << "UpgradeMachineGun: Cadence MG T1"; emit upgradeBoughtOnThisPage("Mitrailleuse Cadence T1", 70); }
void UpgradeMachineGun::onMgFireRateButton2_umg_Clicked() { qDebug() << "UpgradeMachineGun: Cadence MG T2"; emit upgradeBoughtOnThisPage("Mitrailleuse Cadence T2", 120); }
void UpgradeMachineGun::onMgAmmoCapacityButton1_umg_Clicked() { qDebug() << "UpgradeMachineGun: Chargeur MG T1"; emit upgradeBoughtOnThisPage("Mitrailleuse Chargeur T1", 60); }
void UpgradeMachineGun::onMgProjectileSpeedButton1_umg_Clicked() { qDebug() << "UpgradeMachineGun: Vitesse Proj. MG T1"; emit upgradeBoughtOnThisPage("Mitrailleuse Vitesse Proj. T1", 40); }
