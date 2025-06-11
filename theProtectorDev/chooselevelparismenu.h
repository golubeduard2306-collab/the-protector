#ifndef CHOOSELEVELPARISMENU_H
#define CHOOSELEVELPARISMENU_H

#include <QWidget>
#include <QVBoxLayout> // Pour l'organisation verticale générale
#include <QHBoxLayout> // Pour organiser les boutons dans les rangées
#include <QLabel>      // Pour le titre et les images
#include <QPushButton> // Pour les boutons de niveau et les boutons de navigation

class ChooseLevelParisMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ChooseLevelParisMenu(QWidget *parent = nullptr);
    void unlockLevel(int level);
    void setItsLevel(int level);
    int getItsLevel();
    ~ChooseLevelParisMenu();

private:
    QLabel *titleLabel; // "EGYPT"
    QPushButton *level1Button; // "LEVEL 1"
    QPushButton *level2Button; // "LEVEL 2"
    QPushButton *level3Button; // "LEVEL 3"
    QPushButton *level4Button; // "LEVEL 4"
    QPushButton *bossButton;   // "BOSS"
    QPushButton *backButton;   // "BACK"
    QPushButton *upgradeButton; // "UPGRADE"

    // Layouts
    QVBoxLayout *mainLayout; // Layout principal
    QHBoxLayout *topButtonsLayout; // Pour LEVEL 1, LEVEL 2, LEVEL 3
    QHBoxLayout *middleButtonsLayout; // Pour LEVEL 4, BOSS
    QHBoxLayout *bottomNavigationLayout; // Pour BACK, UPGRADE

    int itsLevel = 1;

    // Méthodes
    void setupUi();
    void setBackground(); // Pour l'image de fond "backParis"

private slots:
    // Slots pour les clics des boutons de niveau
    void onLevel1Clicked();
    void onLevel2Clicked();
    void onLevel3Clicked();
    void onLevel4Clicked();
    void onBossClicked();
    void onBackClicked();
    void onUpgradeClicked();

signals:
    // Signaux à émettre vers le ViewManager pour changer de page ou lancer le niveau
    void levelSelected(int levelIndex); // Pour lancer un niveau (1, 2, 3, 4, 5 pour Boss)
    void backToWorldSelection();       // Pour revenir à la sélection du monde
    void goToUpgradeMenu();            // Pour aller au menu d'amélioration
};

#endif
