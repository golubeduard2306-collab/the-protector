#ifndef UPGRADEMENU_H
#define UPGRADEMENU_H

#include <QWidget>
#include <QVBoxLayout> // Pour l'organisation verticale générale
#include <QHBoxLayout> // Pour les sections horizontales (ex: stats, boutons d'arbre)
#include <QLabel>      // Pour les textes et les images
#include <QPushButton> // Pour les boutons
#include <QGroupBox>

class UpgradeNodeButton : public QPushButton
{
    Q_OBJECT
public:
    explicit UpgradeNodeButton(const QString &text, QWidget *parent = nullptr);
    explicit UpgradeNodeButton(QWidget *parent = nullptr); // Constructeur par défaut si besoin
    void setPurchased(bool purchased); // Pour changer le style si l'amélioration est achetée
};

class UpgradeMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UpgradeMenu(QWidget *parent = nullptr);
    ~UpgradeMenu();

    void updateSkillTreeCurrencyDisplay(int yellowStones, int greenStones, int blueStones, int redStones);

private:
    // Widgets principaux du menu d'amélioration
    QLabel *titleLabel;       // "UPGRADE STATION"
    QPushButton *backButton;  // Bouton "Back"
    QPushButton *resetButton; // Bouton "Reset"
    QVBoxLayout *mainLayout; // Layout principal de la page
    QHBoxLayout *headerLayout; // Layout pour "Back", "UPGRADE STATION", "Reset"

    // Affichage de la monnaie pour l'arbre
    QLabel *skillTreeTitleLabel; // "AMELIORATION" (titre spécifique à l'arbre)
    QLabel *yellowStoneIconLabel_st; // _st pour SkillTree, pour éviter conflits
    QLabel *yellowStoneCountLabel_st;
    QLabel *greenStoneIconLabel_st;
    QLabel *greenStoneCountLabel_st;
    QLabel *blueStoneIconLabel_st;
    QLabel *blueStoneCountLabel_st;
    QLabel *redStoneIconLabel_st;
    QLabel *redStoneCountLabel_st;

    // Colonne VAISSEAU
    UpgradeNodeButton *shieldTier1Button_st;
    UpgradeNodeButton *shieldTier2Button_st;
    UpgradeNodeButton *shieldTier3Button_st;
    UpgradeNodeButton *speedTier1Button_st;
    UpgradeNodeButton *speedTier2Button_st;
    UpgradeNodeButton *speedTier3Button_st;
    UpgradeNodeButton *speedTier4Button_st;

    // Colonne ARME (préparation)
    UpgradeNodeButton *vaisseauWeaponChoiceButton; // Renommé pour plus de clarté
    UpgradeNodeButton *machineGunWeaponChoiceButton; // Renommé pour plus de clarté
    QList<UpgradeNodeButton*> weaponChoiceButtons_st; // <<< AJOUT : Liste pour gérer la sélection exclusive

    // Méthode pour configurer l'UI
    void setupUi();
    void setBackground(); // Méthode pour définir l'image de fond

    void setupSkillTreeUI(QVBoxLayout* targetLayout); // Sera appelée dans setupUi
    void setupSkillTreeCurrency_Internal(QHBoxLayout* headerLayout); // Note: _Internal pour clarifier que c'est une sous-fonction de setupSkillTreeUI
    QGroupBox* createVesselUpgradesGroup_Internal();
    QGroupBox* createArmamentUpgradesGroup_Internal();
    QWidget* createUpgradeNode_Internal(UpgradeNodeButton** buttonPtr, const QString& name, const QString& costText, const QString& tooltip, QVBoxLayout* parentLayout, void (UpgradeMenu::*slot)());

private slots:
    // Slots pour les boutons de navigation
    void onBackButtonClicked();
    void onResetButtonClicked();
    void onBuyButtonClicked();

    // VAISSEAU > BOUCLIER
    void onShieldTier1_st_Clicked();
    void onShieldTier2_st_Clicked();
    void onShieldTier3_st_Clicked();

    // VAISSEAU > VITESSE
    void onSpeedTier1_st_Clicked();
    void onSpeedTier2_st_Clicked();
    void onSpeedTier3_st_Clicked();
    void onSpeedTier4_st_Clicked();

    void vaisseauWeaponChoiceClicked();  // Renommé pour correspondre au bouton
    void machineGunWeaponChoiceClicked();
signals:
    // Signal pour revenir à la page précédente (ex: menu principal ou écran de jeu)
    void backToPreviousPage();
    // Signal pour notifier le ViewManager d'une action spécifique (ex: Reset des améliorations)
    void upgradeReset();
    void upgradeBought();
};

#endif // UPGRADEMENU_H
