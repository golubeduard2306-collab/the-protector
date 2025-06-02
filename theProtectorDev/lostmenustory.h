#ifndef LOSTMENUSTORYMODE_H
#define LOSTMENUSTORYMODE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class LostMenuStoryMode : public QWidget
{
    Q_OBJECT

public:
    explicit LostMenuStoryMode(QWidget *parent = nullptr);
    ~LostMenuStoryMode();

    // Méthode pour mettre à jour les informations affichées à l'écran
    // Inspiré par l'écran "YOU LOSE" sur la page 8 du PDF 157 (1).pdf [cite: 1]
    void setGameStats(const QString &levelName, int score, int targetScore, bool canUnlockNext);

private slots:
    // Slots internes connectés aux clics des boutons
    // Les noms correspondent à ceux du diagramme de classe (Diagramme_de_Classe.drawio.pdf, Page 6) [cite: 16]
    void ChooseLvl();
    void RetryLvl();
    void GoToUprgade(); // Nommé ainsi à cause du diagramme [cite: 16]

signals:
    // Signaux pour notifier le gestionnaire de vues de l'action souhaitée
    void chooseLevelRequested(); // Émis par ChooseLvl()
    void retryLevelRequested();  // Émis par RetryLvl()
    void upgradeMenuRequested(); // Émis par GoToUprgade()

private:
    void setupUi();
    void applyStyling();

    // Éléments UI inspirés de 157 (1).pdf page 8 [cite: 1]
    QLabel *titleLabel;          // "YOU LOSE"
    QLabel *levelNameLabel;      // Ex: "EGYPT 1-1"
    QLabel *scoreLabel;          // Ex: "SCORE: 9250/12000"
    QLabel *unlockConditionLabel; // Ex: "YOU NEED 2750 POINT TO UNLOCKED THE NEXT LVL"

    // Boutons comme définis dans le diagramme de classe (Diagramme_de_Classe.drawio.pdf, Page 6) [cite: 16]
    // et correspondant aux textes de 157 (1).pdf page 8 [cite: 1]
    QPushButton *itsChooseLvl; // Texte: "LEVEL CHOICE"
    QPushButton *itsRetry;     // Texte: "TRY AGAIN"
    QPushButton *itsUprgade;   // Texte: "UPGRADE" (variable itsUprgade [cite: 16])

    // Layouts pour organiser les éléments
    QVBoxLayout *mainLayout;
    QHBoxLayout *buttonsLayout;
};

#endif // LOSTMENUSTORYMODE_H
