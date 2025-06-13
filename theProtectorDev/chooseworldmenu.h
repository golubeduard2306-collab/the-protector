#ifndef CHOOSEWORLDMENU_H
#define CHOOSEWORLDMENU_H

#include <QWidget>
#include <QVBoxLayout> // Pour l'organisation verticale générale
#include <QHBoxLayout> // Pour organiser les boutons dans les rangées
#include <QLabel>      // Pour le titre et les images
#include <QPushButton> // Pour les boutons de niveau et les boutons de navigation
#include <QMovie>      // <-- NOUVEAU : Pour le GIF
#include <QGridLayout> // <-- NOUVEAU : Pour la superposition du GIF et du contenu

class ChooseWorldMenu : public QWidget
{
    Q_OBJECT

public:
    ChooseWorldMenu(QWidget *parent = nullptr);
    ~ChooseWorldMenu();
    void updateUnlockedLevelEgypt(int level);
    void unlockedWorld(int world);
    void setItsLevel(int level);
    int getItsWorld();

private:
    // NOUVEAU : Membres pour le fond animé
    QLabel *backgroundGifLabel;
    QMovie *backgroundMovie;

    QLabel *titleLabel;
    QPushButton *itsWorldEgypt;
    QPushButton *itsWorldAlaska;
    QPushButton *itsWorldParis;
    QPushButton *itsBackButton;
    QPushButton *itsUpgrade;

    int unlockedLevel;
    int itsWorld;

    QVBoxLayout *mainLayout; // Layout principal pour le contenu (sera dans contentContainer)
    QVBoxLayout *worldsLayout;
    // Si tu as d'autres layouts de type QHBoxLayout pour des rangées, déclare-les ici
    // QHBoxLayout *topButtonsLayout;    // Par exemple, si tu as une rangée pour Level 1, 2, 3
    // QHBoxLayout *middleButtonsLayout; // Par exemple, pour Level 4, Boss
    QHBoxLayout *bottomButtonsLayout; // Pour les boutons BACK et UPGRADE

    // NOUVEAU : Méthode utilitaire pour configurer le fond animé
    void setupAnimatedBackground(const QString &gifPath);
    void setupUi();
    void applyStyling(); // Pour les styles des widgets

private slots:
    void GoToEgyptMenu();
    void GoToAlaskaMenu();
    void GoToParisMenu();
    void GoToGameMenu(); // Correspond au bouton "BACK"
    void GoToUpgrade();

signals:
    void egyptMenuRequested();
    void alaskaMenuRequested();
    void parisMenuRequested();
    void gameMenuRequested();
    void upgradeRequested();
};

#endif // CHOOSEWORLDMENU_H
