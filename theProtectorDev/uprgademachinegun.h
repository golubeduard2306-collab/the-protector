#ifndef UPGRADEMACHINEGUN_H // Nom de fichier et de classe cohérent
#define UPGRADEMACHINEGUN_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QHBoxLayout> // Ajouté pour la flexibilité des layouts

#include "upgrademenu.h" // <<< AJOUTÉ : Pour obtenir la définition de UpgradeNodeButton

// La définition de UpgradeNodeButton qui était ici (si copiée) est SUPPRIMÉE

class UpgradeMachineGun : public QWidget // Nom de classe corrigé
{
    Q_OBJECT
public:
    explicit UpgradeMachineGun(QWidget *parent = nullptr);
    ~UpgradeMachineGun();

private:
    QVBoxLayout *pageMainLayout_umg;

    // Améliorations spécifiques à la Mitrailleuse
    UpgradeNodeButton *mgDamageButton1_umg;
    UpgradeNodeButton *mgDamageButton2_umg;
    UpgradeNodeButton *mgDamageButton3_umg;
    UpgradeNodeButton *mgFireRateButton1_umg;
    UpgradeNodeButton *mgFireRateButton2_umg;
    UpgradeNodeButton *mgFireRateButton3_umg;
    UpgradeNodeButton *mgFireRateButton4_umg;
    UpgradeNodeButton *mgFireRateButton5_umg;
    UpgradeNodeButton *mgSecondCannon;
    UpgradeNodeButton *mgThirdCannon;
    //UpgradeNodeButton *mgFourthCannon;


    void setupPageUI();
    QGroupBox* createCoreMachineGunUpgradesGroup();
    QWidget* createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeMachineGun::*slot)());

private slots:
    void onMgDamageButton1_umg_Clicked();
    void onMgDamageButton2_umg_Clicked();
    void onMgDamageButton3_umg_Clicked();
    void onMgFireRateButton1_umg_Clicked();
    void onMgFireRateButton2_umg_Clicked();
    void onMgFireRateButton3_umg_Clicked();
    void onMgFireRateButton4_umg_Clicked();
    void onMgFireRateButton5_umg_Clicked();
    void onMgSecondCannon_umg_Clicked();
    void onMgThirdCannon_umg_Clicked();
    //void onMgFourthCannon_umg_Clicked();

signals:
    void upgradeBoughtOnThisPage(const QString& upgradeName, int cost);
    void upgradeFireRate(int fireRate);
    void upgradeDamage(int damage);
    void upgradeCannon(int canon);
};

#endif // UPGRADEMACHINEGUN_H
