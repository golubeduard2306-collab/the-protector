#ifndef SAVEMENU_H
#define SAVEMENU_H

#include <QWidget>
#include <QVBoxLayout> // Pour l'organisation verticale générale
#include <QLabel>      // Pour le titre
#include <QPushButton> // Pour les boutons de sauvegarde et le bouton "Back"

class SaveMenu : public QWidget
{
    Q_OBJECT

public:
    explicit SaveMenu(QWidget *parent = nullptr);
    ~SaveMenu();

private:

    // Ajoute un QLabel pour le fond animé et un QMovie
    QLabel *backgroundGifLabel; // Le label qui affichera le GIF
    QMovie *backgroundMovie;    // L'objet QMovie pour gérer l'animation
    QLabel *titleLabel; // "CHOOSE YOUR SAVE"
    QPushButton *saveSlot1Button; // Bouton "NEW SAVE" 1
    QPushButton *saveSlot2Button; // Bouton "NEW SAVE" 2
    QPushButton *saveSlot3Button; // Bouton "NEW SAVE" 3
    QPushButton *backButton;    // Bouton "BACK"

    QVBoxLayout *mainLayout; // Layout principal de la page
    // Tu peux ajouter un QHBoxLayout pour le bouton "Back" si tu veux le positionner précisément en bas à gauche
    QHBoxLayout *bottomLayout;

    // Méthodes
    void setupUi();

private slots:
    // Slots pour les clics des boutons de sauvegarde
    void onSaveSlot1Clicked();
    void onSaveSlot2Clicked();
    void onSaveSlot3Clicked();
    void onBackButtonClicked(); // Slot pour le bouton "Back"

signals:
    // Signaux à émettre vers le ViewManager pour changer de page ou déclencher une action
    void saveSlotSelected(int slotIndex); // Émis quand un slot de sauvegarde est cliqué (avec l'index)
    void backToPreviousPage();            // Émis quand le bouton "Back" est cliqué
};

#endif // SAVEMENU_H
