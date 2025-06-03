#ifndef CHOOSEWORLDMENU_H
#define CHOOSEWORLDMENU_H

#include <QWidget>
#include <QPushButton> // S'assurer que QpushButton est bien QPushButton
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpacerItem>

// Forward declaration si nécessaire pour d'autres classes
// class Game;

class ChooseWorldMenu : public QWidget
{
    Q_OBJECT

public:
    explicit ChooseWorldMenu(QWidget *parent = nullptr);
    ~ChooseWorldMenu();

    // Les slots doivent être déclarés dans une section public slots ou private slots
    // La convention Qt est de les mettre en private slots s'ils ne sont pas appelés de l'extérieur
    // ou public slots si c'est le cas. Le diagramme les montre comme publics.
private slots:
    void GoToEgyptMenu();
    void GoToAlaskaMenu();
    void GoToParisMenu();
    void GoToGameMenu(); // Pour le bouton "BACK"
    void GoToUpgrade();  // Pour le bouton "UPGRADE"

signals:
    // Signaux pour notifier le gestionnaire de fenêtres/menus
    void egyptMenuRequested();
    void alaskaMenuRequested();
    void parisMenuRequested(); // Même si le bouton est potentiellement désactivé
    void gameMenuRequested();  // Émis par GoToGameMenu (BACK)
    void upgradeRequested();   // Émis par GoToUpgrade

private:
    void setupUi();
    void applyStyling();
    void setbackground();

    // Membres UI comme définis dans le diagramme de classe (image_90beb6.png)
    QPushButton *itsWorldEgypt;
    QPushButton *itsWorldAlaska;
    QPushButton *itsWorldParis;
    QPushButton *itsBackButton;
    QPushButton *itsUpgrade; // Nommé 'itsUpgrade' dans le diagramme, c'est un QPushButton

    // Éléments additionnels pour la mise en page et le style inspirés du PDF
    QLabel *titleLabel;
    QVBoxLayout *mainLayout;
    QVBoxLayout *worldsLayout;
    QHBoxLayout *bottomButtonsLayout;


};

#endif // CHOOSEWORLDMENU_H
