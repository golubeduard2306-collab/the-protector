#ifndef UPGRADELASER_H // Nom de fichier et de classe cohérent
#define UPGRADELASER_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QList>
#include <QStackedWidget> // Ajouté pour la flexibilité des layouts

#include "upgrademenu.h" // <<< AJOUTÉ : Pour obtenir la définition de UpgradeNodeButton

// La définition de UpgradeNodeButton qui était ici (si copiée) est SUPPRIMÉE

class upgradeLaser : public QWidget // Nom de classe corrigé
{
    Q_OBJECT
public:
    explicit upgradeLaser(QWidget *parent = nullptr);
    ~upgradeLaser();

private:
    QVBoxLayout *pageMainLayout_usp;

    // Améliorations spécifiques au sniper
    UpgradeNodeButton *spDamageButton1_usp;
    UpgradeNodeButton *spDamageButton2_usp;
    UpgradeNodeButton *spDamageButton3_usp;
    UpgradeNodeButton *spOverheatedButton1_usp;
    UpgradeNodeButton *spOverheatedButton2_usp;
    UpgradeNodeButton *spOverheatedButton3_usp;
    UpgradeNodeButton *spOverheatedButton4_usp;
    UpgradeNodeButton *spSecondCannon;
    UpgradeNodeButton *spThirdCannon;

    void setupPageUI();
    QGroupBox* createCoreLaserUpgradesGroup();
    QWidget* createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (upgradeLaser::*slot)());

private slots:
    void onspDamageButton1_usp_Clicked();
    void onspDamageButton2_usp_Clicked();
    void onspDamageButton3_usp_Clicked();
    void onspOverheatedButton1_usp_Clicked();
    void onspOverheatedButton2_usp_Clicked();
    void onspOverheatedButton3_usp_Clicked();
    void onspOverheatedButton4_usp_Clicked();
    void onspSecondCannon_usp_Clicked();
    void onspThirdCannon_usp_Clicked();

signals:
    void upgradeBoughtOnThisPage(const QString& upgradeName, int cost);
    void upgradeOverheated(int fireRate);
    void upgradeDamage(int damage);
    void upgradeCannon(int canon);
};

#endif
