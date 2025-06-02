#ifndef UPGRADEMENU_H
#define UPGRADEMENU_H

#include <QWidget>
#include <QVBoxLayout> // Pour l'organisation verticale générale
#include <QHBoxLayout> // Pour les sections horizontales (ex: stats, boutons d'arbre)
#include <QLabel>      // Pour les textes et les images
#include <QPushButton> // Pour les boutons

class UpgradeMenu : public QWidget
{
    Q_OBJECT

public:
    explicit UpgradeMenu(QWidget *parent = nullptr);
    ~UpgradeMenu();

private:
    // Widgets principaux du menu d'amélioration
    QLabel *titleLabel;       // "UPGRADE STATION"
    QPushButton *backButton;  // Bouton "Back"
    QPushButton *resetButton; // Bouton "Reset"
    QVBoxLayout *mainLayout; // Layout principal de la page
    QHBoxLayout *headerLayout; // Layout pour "Back", "UPGRADE STATION", "Reset"



    // Méthode pour configurer l'UI
    void setupUi();
    void setBackground(); // Méthode pour définir l'image de fond

private slots:
    // Slots pour les boutons de navigation
    void onBackButtonClicked();
    void onResetButtonClicked();
    void onBuyButtonClicked();


signals:
    // Signal pour revenir à la page précédente (ex: menu principal ou écran de jeu)
    void backToPreviousPage();
    // Signal pour notifier le ViewManager d'une action spécifique (ex: Reset des améliorations)
    void upgradeReset();
    void upgradeBought();
};

#endif // UPGRADEMENU_H
