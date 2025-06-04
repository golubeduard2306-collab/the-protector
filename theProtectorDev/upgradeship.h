#ifndef UPGRADESHIP_H
#define UPGRADESHIP_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QList>
#include <QStackedWidget> // Si tu utilises un QStackedWidget DANS cette page

#include "upgrademenu.h" // <<< AJOUTÉ : Pour obtenir la définition de UpgradeNodeButton

// La définition de UpgradeNodeButton qui était ici est SUPPRIMÉE

class UpgradeShip : public QWidget // Le nom de la classe est bien UpgradeShip
{
    Q_OBJECT

public:
    explicit UpgradeShip(QWidget *parent = nullptr);
    ~UpgradeShip();

    void updateCurrencyDisplay(int yellowStones, int greenStones, int blueStones, int redStones);

private:
    QVBoxLayout *pageMainLayout;

    QLabel *currencyTitleLabel_us;
    QLabel *yellowStoneIconLabel_us;
    QLabel *yellowStoneCountLabel_us;
    QLabel *greenStoneIconLabel_us;
    QLabel *greenStoneCountLabel_us;
    QLabel *blueStoneIconLabel_us;
    QLabel *blueStoneCountLabel_us;
    QLabel *redStoneIconLabel_us;
    QLabel *redStoneCountLabel_us;

    UpgradeNodeButton *shieldTier1Button_us;
    UpgradeNodeButton *shieldTier2Button_us;
    UpgradeNodeButton *shieldTier3Button_us;
    UpgradeNodeButton *speedTier1Button_us;
    UpgradeNodeButton *speedTier2Button_us;
    UpgradeNodeButton *speedTier3Button_us;
    UpgradeNodeButton *speedTier4Button_us;

    UpgradeNodeButton *mainCannonChoice_us;
    UpgradeNodeButton *laserBeamChoice_us;
    QList<UpgradeNodeButton*> shipWeaponChoices_us;
    // QStackedWidget *shipWeaponDetailsStackedWidget_us; // Si tu as besoin d'un autre QStackedWidget ici

    void setupPageUI();
    void setupCurrencyDisplay_Internal(QHBoxLayout* currencyLayout);
    QGroupBox* createVesselCoreUpgradesGroup();
    QGroupBox* createVesselArmamentGroup();
    QWidget* createNode(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeShip::*slot)());

private slots:
    void onShieldTier1_us_Clicked();
    void onShieldTier2_us_Clicked();
    void onShieldTier3_us_Clicked();
    void onSpeedTier1_us_Clicked();
    void onSpeedTier2_us_Clicked();
    void onSpeedTier3_us_Clicked();
    void onSpeedTier4_us_Clicked();
    void onMainCannonChoice_us_Clicked();
    void onLaserBeamChoice_us_Clicked();

signals:
    void upgradeBoughtOnThisPage(const QString& upgradeName, int cost); // Garde ce signal
};

#endif // UPGRADESHIP_H
