#ifndef UPGRADEShotgun_H // Nom de fichier et de classe cohérent
#define UPGRADEShotgun_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QList>
#include <QStackedWidget> // Ajouté pour la flexibilité des layouts

#include "upgrademenu.h" // <<< AJOUTÉ : Pour obtenir la définition de UpgradeNodeButton

// La définition de UpgradeNodeButton qui était ici (si copiée) est SUPPRIMÉE

class UpgradeShotgun : public QWidget // Nom de classe corrigé
{
    Q_OBJECT
public:
    explicit UpgradeShotgun(QWidget *parent = nullptr);
    ~UpgradeShotgun();

private:
    QVBoxLayout *pageMainLayout_usp;

    // Améliorations spécifiques au Shotgun
    UpgradeNodeButton *spDamageButton1_usp;
    UpgradeNodeButton *spDamageButton2_usp;
    UpgradeNodeButton *spDamageButton3_usp;
    UpgradeNodeButton *spDamageButton4_usp;
    UpgradeNodeButton *spFireRateButton1_usp;
    UpgradeNodeButton *spFireRateButton2_usp;
    UpgradeNodeButton *spFireRateButton3_usp;
    UpgradeNodeButton *spSecondCannon;
    UpgradeNodeButton *spThirdCannon;


    void setupPageUI();
    QGroupBox* createCoreShotgunUpgradesGroup();
    QWidget* createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeShotgun::*slot)());

private slots:
    void onspDamageButton1_usp_Clicked();
    void onspDamageButton2_usp_Clicked();
    void onspDamageButton3_usp_Clicked();
    void onspDamageButton4_usp_Clicked();
    void onspFireRateButton1_usp_Clicked();
    void onspFireRateButton2_usp_Clicked();
    void onspFireRateButton3_usp_Clicked();
    void onspSecondCannon_usp_Clicked();
    void onspThirdCannon_usp_Clicked();

signals:
    void upgradeBoughtOnThisPage(const QString& upgradeName, int cost);
    void upgradeFireRate(int fireRate);
    void upgradeDamage(int damage);
    void upgradeCannon(int canon);
};

#endif
