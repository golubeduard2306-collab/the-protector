#ifndef STARTMENU_H
#define STARTMENU_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMovie> // Pour le GIF
#include <QApplication> // Si tu as un bouton quitter qui utilise QApplication::quit()

class startMenu : public QWidget
{
    Q_OBJECT // Indispensable pour les signaux/slots

public:
    explicit startMenu(QWidget *parent = nullptr);
    ~startMenu();

private:
    // Membres pour le GIF
    QLabel *backgroundGifLabel;
    QMovie *backgroundMovie;

    // Membres pour les boutons
    QPushButton *playButton;
    QPushButton *settButton;
    QPushButton *quitButton;

    // Le layout principal pour le contenu (sera utilisé dans contentContainer)
    QVBoxLayout *mainLayout;

    // Fonction utilitaire pour configurer le fond animé
    void setupAnimatedBackground(const QString &gifPath);

    // Méthode pour configurer l'interface
    void setupUi();

private slots:
    // Slots qui seront appelés par les clics des boutons, et qui émettront les signaux
    void playClickedSlot(); // Renommé pour clarté, utilisera playButton->clicked()
    void settClickedSlot(); // Renommé pour clarté
    void quitClickedSlot(); // Renommé pour clarté

signals:
    // Signaux émis par ce menu vers le ViewManager
    void goToPlaySignal();
    void goToSettSignal();
    void quitWindowSignal();
};

#endif // STARTMENU_H
