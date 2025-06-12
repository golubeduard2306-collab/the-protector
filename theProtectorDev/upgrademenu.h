#ifndef UPGRADEMENU_H
#define UPGRADEMENU_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QString>
#include <QFrame> // Ajouté pour la barre de navigation

// Déclaration de UpgradeNodeButton (reste ici)
class UpgradeNodeButton : public QPushButton {
    Q_OBJECT
public:
    explicit UpgradeNodeButton(const QString &iconPath, QWidget *parent = nullptr);
    explicit UpgradeNodeButton(QWidget *parent = nullptr);
    void setPurchased(bool purchased);
    bool getIsBuy();
    void setIsBuy();
private:
    void applyStyle();
    bool isBuy = false;
};

class UpgradeShip;
class UpgradeMachineGun;
class UpgradeSniper;
class upgradeLaser;
class UpgradeShotgun;

class UpgradeMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UpgradeMenu(QWidget *parent = nullptr);
    ~UpgradeMenu();

private:
    // Widgets du header global (CONSERVÉS)
    QLabel *titleLabel;
    QPushButton *backButton;
    QPushButton *resetButton;
    QVBoxLayout *mainLayout; // Layout vertical principal
    QHBoxLayout *headerLayout;
    QPushButton *selectCurrentWeaponButton;

    // --- MODIFICATION : Layout pour la zone de contenu principale ---
    QHBoxLayout *contentAreaLayout; // Pour QStackedWidget (gauche) et Barre de Nav (droite)
    // --- FIN MODIFICATION ---

    // --- MODIFICATION : Boutons de navigation deviennent des UpgradeNodeButton ---
    // Le QHBoxLayout navigationLayout n'est plus nécessaire tel quel,
    // les boutons seront dans un QVBoxLayout à droite.
    UpgradeNodeButton *navigateToShipButton;    // <<< CHANGÉ DE TYPE
    UpgradeNodeButton *navigateToMachineGunButton; // <<< CHANGÉ DE TYPE
    UpgradeNodeButton *navigateToSniperButton;
    UpgradeNodeButton *navigateToLaserButton;
    UpgradeNodeButton *navigateToShotgunButton;
    QList<UpgradeNodeButton*> mainNavigationButtons; // Pour gérer la sélection exclusive
    // --- FIN MODIFICATION ---

    QWidget *navigationBarWidget; // Widget conteneur pour la barre de navigation de droite
    QVBoxLayout *navigationBarLayout; // Layout vertical pour les boutons dans la barre

    QStackedWidget *pagesStackedWidget;
    UpgradeShip *upgradeShipPage;
    UpgradeMachineGun *upgradeMachineGunPage;
    UpgradeSniper *upgradeSniperPage;
    upgradeLaser *upgradeLaserPage;
    UpgradeShotgun *upgradeShotgunPage;

    void setupUi();
    void setBackground();

private slots:
    void onBackButtonClicked();
    void onResetButtonClicked();
    void onNavigateToShipClicked();
    void onNavigateToMachineGunClicked();
    void onNavigateToSniperClicked();
    void onNavigateToLaserClicked();
    void onNavigateToShotgunClicked();
    void onSelectCurrentWeaponClicked();

signals:
    void backToPreviousPage();
    void upgradeReset();
    void newSpeed(double speed);//////////////////////////
    void newFireRate(int fireRate);
    void newDamage(int damage);
    void newShield(int shield);
    void newCannon(int cannon);
    void weaponHasBeenSelected(const QString& weaponName);
};

#endif // UPGRADEMENU_H
