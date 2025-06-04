#ifndef UPGRADEMENU_H
#define UPGRADEMENU_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QString> // Nécessaire pour UpgradeNodeButton

// --- DÉCLARATION DE UpgradeNodeButton EST MAINTENANT ICI ---
class UpgradeNodeButton : public QPushButton
{
    Q_OBJECT
public:
    explicit UpgradeNodeButton(const QString &text, QWidget *parent = nullptr);
    explicit UpgradeNodeButton(QWidget *parent = nullptr);
    void setPurchased(bool purchased);

private:
    void applyStyle();
};
// --- FIN DÉCLARATION UpgradeNodeButton ---

// --- Forward declarations pour éviter les inclusions circulaires ---
class UpgradeShip;
class UpgradeMachineGun;
// --- FIN Forward declarations ---

class UpgradeMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UpgradeMenu(QWidget *parent = nullptr);
    ~UpgradeMenu();

private:
    // Widgets du header global
    QLabel *titleLabel;
    QPushButton *backButton;
    QPushButton *resetButton;
    QVBoxLayout *mainLayout;
    QHBoxLayout *headerLayout;

    // Éléments pour la navigation entre les pages principales
    QHBoxLayout *navigationLayout;
    QPushButton *navigateToShipButton;
    QPushButton *navigateToMachineGunButton;

    QStackedWidget *pagesStackedWidget;
    UpgradeShip *upgradeShipPage;             // Utilise la forward declaration
    UpgradeMachineGun *upgradeMachineGunPage; // Utilise la forward declaration

    void setupUi();
    void setBackground();

private slots:
    void onBackButtonClicked();
    void onResetButtonClicked();
    void onNavigateToShipClicked();
    void onNavigateToMachineGunClicked();

signals:
    void backToPreviousPage();
    void upgradeReset();
};

#endif // UPGRADEMENU_H
