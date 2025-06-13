#include "gameegypt.h"
#include "weapon.h"
#include "ship.h"
#include "machinegun.h"
#include "sniper.h"
// #include "upgradelaser.h"
// #include "upgradeshotgun.h"
#include <QDebug>
#include <QPixmap>   // Pour les images
#include <QPalette>  // Pour l'arrière-plan
#include <QKeyEvent>
#include <QApplication>

gameEgypt::gameEgypt(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);
    setAutoFillBackground(true); // Indispensable pour que la QPalette applique le fond

    // --- Configuration de l'arrière-plan avec l'image backEgypt ---
    QString backgroundImagePath = ":/images/images/backEgyptGame.jpg";
    QPixmap backgroundPixmap(backgroundImagePath);


    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond 'backEgyptGame.jpg' n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        // Redimensionne l'image pour qu'elle corresponde exactement à la taille fixe de la fenêtre.
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

        QPalette palette;
        // Applique le pixmap à la couleur de fond du rôle "Window" (le fond du widget)
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette); // Applique cette palette à ton widget gameEgypt
    }
    // --- Fin de la configuration de l'arrière-plan ---

    shipImage.load(":/images/images/ship.png");
    if (shipImage.isNull()) {
        qWarning() << "ERREUR: L'image du vaisseau 'ship.png' n'a pas pu être chargée.";
    }

    largeAsteroidTexture.load(":/images/images/asteroid_large.png");
    mediumAsteroidTexture.load(":/images/images/asteroid_medium.png");
    smallAsteroidTexture.load(":/images/images/asteroid_small.png");

    // On peut ajouter des vérifications si on veut être prudent
    if (largeAsteroidTexture.isNull()) qWarning() << "Erreur chargement texture large asteroide";
    if (mediumAsteroidTexture.isNull()) qWarning() << "Erreur chargement texture medium asteroide";
    if (smallAsteroidTexture.isNull()) qWarning() << "Erreur chargement texture small asteroide";

    baseTitanBoss.load(":/images/images/titanBossBlack.png");
    damagedTitanBoss.load(":/images/images/titanBossRed.png");
    invincibleTitanBoss.load(":/images/images/titanBossBlue.png");

    // On peut ajouter des vérifications si on veut être prudent
    if (baseTitanBoss.isNull()) qWarning() << "Erreur chargement de la texture BaseTitantBoss";
    if (damagedTitanBoss.isNull()) qWarning() << "Erreur chargement de la texture DamagedTitantBoss";
    if (invincibleTitanBoss.isNull()) qWarning() << "Erreur chargement de la texture InvincibleTitantBoss";



    // On peut ajouter des vérifications si on veut être prudent
    greenCrystalTexture.load(":/images/images/crystal_green.png");
    blueCrystalTexture.load(":/images/images/crystal_blue.png");
    redCrystalTexture.load(":/images/images/crystal_red.png");

    if (greenCrystalTexture.isNull()) qWarning() << "Erreur chargement crystal_green.png";
    if (blueCrystalTexture.isNull()) qWarning() << "Erreur chargement crystal_blue.png";
    if (redCrystalTexture.isNull()) qWarning() << "Erreur chargement crystal_red.png";

    EgypteSond= new QMediaPlayer(this);
    EgypteSond->setSource(QUrl("qrc:/sonds/EgypteSond.mp3"));
    audioOutput2 = new QAudioOutput(this);
    EgypteSond->setAudioOutput(audioOutput2);
    audioOutput2->setVolume(0.5);
    EgypteSond->setLoops(QMediaPlayer::Infinite);
    EgypteSond->play();


    //Permet d'avoir le son du tire
    machinegun = new QMediaPlayer();
    audioOutput = new QAudioOutput();
    machinegun->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.5);
    machinegun->setLoops(QMediaPlayer::Infinite);
    machinegun->setSource(QUrl("qrc:/sounds/machinegun.mp3"));
}

QMediaPlayer* gameEgypt::getEgypteMusic()
{
    return EgypteSond;
}
QAudioOutput* gameEgypt::getAudioOutput()
{
    return audioOutput;
}

void gameEgypt::startGame(int lvl)
{
    const int egyptWorldID = 1;
    itsGame = new Game(width(), height(), lvl, itsSpeed, itsFireRate, itsDamage,
                       itsShield, itsCannon, egyptWorldID,
                       itsSelectedWeaponName, this);
    itsLevel = lvl;

    // connect the signal when a asteroid is destroyed
    connect(itsGame, &Game::signalAsteroidDestroyed, [this]() {
        score += 1000;
        qDebug() << "Score actuel :" << score;
        update();  // Forcer le repaint
    });

    connect(itsGame, &Game::signalShipHit, this, [this]() {emit signalKilled(); machinegun->stop();});

    connect(itsGame, &Game::signalNewLevel, this, [this]() {++itsLevel;emit signalNextLvlUnlocked(itsLevel);});

    connect(itsGame, &Game::signalVictory, this, [this]() {emit signalWin();});

    connect(itsGame, &Game::explosionAt, this, &gameEgypt::onExplosion); //pour les explosions

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(10); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::restartGame()
{
    if(!itsGame)
    {
        delete itsGame;
    }

    if (!itsTimer)
    {
        delete itsTimer;
    }

    score = 0;

    qDebug() << itsLevel;

    itsGame = new Game(width(), height(), itsLevel, itsSpeed, itsFireRate, itsDamage,
                       itsShield, itsCannon, egyptWorldID,
                       itsSelectedWeaponName, this);

    connect(itsGame, &Game::signalShipHit, this, [this]() {emit signalKilled(); machinegun->stop();});

    connect(itsGame, &Game::signalNewLevel, this, [this]() {qDebug("Signal");++itsLevel;});

    connect(itsGame, &Game::signalVictory, this, [this]() {emit signalWin();});

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(17); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        // qDebug() << "Escape pressé !";
        itsGame->setPaused(true);
        emit goToPause();
    }
    if (event->key() == Qt::Key_Right) {
        // qDebug() << "Right pressé !";
        itsGame->moveRight(true);
    }
    if (event->key() == Qt::Key_Left) {
        // qDebug() << "Left pressé !";
        itsGame->moveLeft(true);
    }
    if (event->key() == Qt::Key_Space) {
        // itsGame->startShooting();
        // machinegun->play();
        // machinegun->setLoops(QMediaPlayer::Infinite);
        if(itsGame && itsGame->getItsShip())
        {
            itsGame->startShooting();
        }
    }
}

/**
 * @brief Handles key release events.
 *
 * @param event The key event.
 */
void gameEgypt::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left)
    {
        itsGame->moveLeft(false);
    }
    if (event->key() == Qt::Key_Right)
    {
        itsGame->moveRight(false);
    }
    if (event->key() == Qt::Key_Space) {
        itsGame->stopShooting();
        machinegun->stop();
        if (itsGame) {
            itsGame->stopShooting();
        }

    }

}



void gameEgypt::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    drawShip(&painter);
    drawAsteroid(&painter);
    drawBullet(&painter);
    drawScore(&painter);
    drawLevel(&painter);
    if(itsGame->getItsTitanBoss() != nullptr)
    {
        drawTitanBoss(&painter);
    }

    drawExplosions(&painter);
    drawCrystals(&painter);
}



void gameEgypt::drawShip(QPainter* aPainter)
{
    // S'il n'y a pas d'image, on ne dessine rien pour éviter un crash
    if (shipImage.isNull()) {
        return;
    }

    // On récupère le rectangle du vaisseau (position et taille)
    // Ce rectangle est toujours utilisé pour la logique de collision !
    QRect shipRect = itsGame->getItsShip()->getRect();

    // On demande au painter de dessiner l'image du vaisseau (shipImage)
    // en l'ajustant à la taille du rectangle de collision (shipRect).
    aPainter->drawPixmap(shipRect, shipImage);
}

void gameEgypt::drawScore(QPainter * aPainter)
{
    aPainter->setPen(Qt::white);
    aPainter->setFont(QFont("Arial", 16, QFont::Bold));
    QString scoreText = QString("Score: %1").arg(score);
    aPainter->drawText(420, 30, scoreText);
}

void gameEgypt::drawLevel(QPainter * aPainter)
{
    if (itsLevel <= 4)
    {
        aPainter->setPen(Qt::white);
        aPainter->setFont(QFont("Arial", 16, QFont::Bold));
        QString levelText = QString("Level: %1").arg(itsLevel);
        aPainter->drawText(20, 30, levelText);
    }
    else
    {
        aPainter->setPen(Qt::white);
        aPainter->setFont(QFont("Arial", 16, QFont::Bold));
        QString levelText = QString("Level : BOSS");
        aPainter->drawText(20, 30, levelText);
    }
}


void gameEgypt::drawAsteroid(QPainter* aPainter)
{
    if (itsGame->getItsAsteroids().empty()) return; // si pas d'asteroid a dessiner ne rien faire optimisation

    const std::list<asteroid*>* asteroidList = itsGame->getItsAsteroids().front();
    for (asteroid* ast : *asteroidList)
    {
        if (!ast) continue; // pour ne pas crash en essayant de chercher les caracteristique d'un asteroides qui n'est plus pointé


        QPixmap selectedTexture;
        switch (ast->getSize()) {
        case LARGE:  selectedTexture = largeAsteroidTexture;  break;
        case MEDIUM: selectedTexture = mediumAsteroidTexture; break;
        case SMALL:  selectedTexture = smallAsteroidTexture;  break;
        }

        QRectF r = ast->getQRectF();

        // Dessiner la texture avec la rotation
        aPainter->save(); //sauvegarde etat actuielle du pinceau
        aPainter->translate(r.center()); // rotation autour du centre et non en haut a gauche de l'objet, le centre est maintenant le milieu du rectangle
        aPainter->rotate(ast->getAngle()); // rotation par rapport a la valeur de rotation de l'asteroid
        QRectF centeredRect(-r.width() / 2, -r.height() / 2, r.width(), r.height()); // Crée un nouveau rectangle qui a la même taille que l'astéroïde, mais qui est centré sur la nouvelle origine

        if (!selectedTexture.isNull()) {
            // Si la texture est valide, on la dessine
            aPainter->drawPixmap(centeredRect.toRect(), selectedTexture);
        } else {
            // en cas de problème, on dessine une ellipse grise pour voir l'astéroïde quand même
            aPainter->setBrush(Qt::gray);
            aPainter->setPen(Qt::darkGray);
            aPainter->drawEllipse(centeredRect);
        }
        aPainter->restore();

        //  Dessiner les points de vie
        QFont font = aPainter->font();
        font.setBold(true);
        switch (ast->getSize()) {
        case LARGE:  font.setPointSize(16); break;
        case MEDIUM: font.setPointSize(12); break;
        case SMALL:  font.setPointSize(9);  break;
        }

        aPainter->setFont(font);
        aPainter->setPen(Qt::white);
        QString healthText = QString::number(ast->getHealth());
        aPainter->drawText(r, Qt::AlignCenter, healthText);
    }
}

void gameEgypt::drawTitanBoss(QPainter *aPainter)
{
    TitanBoss* boss = itsGame->getItsTitanBoss();
    if (!boss) return;

    QPixmap selectedImage;

    // on vérifie si il est touché
    if (boss->getIsHit()) {
        selectedImage = damagedTitanBoss;
    }
    // on vérifie s'il grimpe.
    else if (boss->getIsClimb()) {
        selectedImage = invincibleTitanBoss;
    }
    // sinon il est normal
    else {
        selectedImage = baseTitanBoss;
    }

    // Le reste de la logique de dessin est la même
    QRectF bossRect = boss->getItsTitanBoss();

    if (!selectedImage.isNull()) {
        aPainter->drawPixmap(bossRect.toRect(), selectedImage);
    }
    else {
        // Solution de secours si une image manque
        if (boss->getIsClimb()) {
            aPainter->setBrush(Qt::red);
        } else {
            aPainter->setBrush(Qt::blue);
        }
        aPainter->drawEllipse(bossRect);
    }
}

void gameEgypt::drawBullet(QPainter* aPainter)
{
    aPainter->setPen(Qt::red);
    aPainter->setBrush(Qt::red);

    const std::vector<bullet*>& bullets = itsGame->getItsWeapon()->getBullets();

    for (bullet* b : bullets)
    {
        if (b)
            aPainter->drawRect(b->getRect());
    }
}


void gameEgypt::resumeGame() {
    if (itsGame) {
        itsGame->setPaused(false);
    }
}


void gameEgypt::deleteGame()
{
    qDebug("deleteGame");
    delete itsGame;
    itsGame = nullptr;
    qDebug("delete itsGame");
    delete itsTimer;
    itsTimer = nullptr;
    qDebug("delete itsTimer");
}

void gameEgypt::setItsSpeed(double speed)
{
    itsSpeed = speed;
}

void gameEgypt::setItsFireRate(int fireRate)
{
    itsFireRate = fireRate;
}

void gameEgypt::setItsDamage(int damage)
{
    itsDamage = damage;
}

void gameEgypt::setItsShield(int shield)
{
    itsShield = shield;
}

void gameEgypt::setItsCannon(int cannon)
{
    itsCannon = cannon;
}

void gameEgypt::onExplosion(QPointF position)
{
    // Crée un nouvel objet QMovie avec votre fichier GIF
    QMovie *explosionMovie = new QMovie(":/images/images/explosion.gif", QByteArray(), this);

    if (!explosionMovie->isValid()) {
        qWarning() << "Le GIF d'explosion n'est pas valide ou n'a pas été trouvé.";
        delete explosionMovie;
        return;
    }

    explosionMovie->setSpeed(200); //vitesse du gif ici 200%

    // On ajoute le film à notre liste pour qu'il soit dessiné
    activeExplosions.push_back({position, explosionMovie});


    // Après 150 millisecondes on execute ce code
    QTimer::singleShot(150, this, [this, explosionMovie]() {
        // On retire l'explosion de notre liste "activeExplosions"
        activeExplosions.remove_if([explosionMovie](const auto& pair) {
            return pair.second == explosionMovie;
        });

        // On supprimer l'objet QMovie
        explosionMovie->deleteLater();
    });


    explosionMovie->start(); // On lance l'animation du GIF
}

void gameEgypt::drawExplosions(QPainter* aPainter)
{

    QSize explosionDisplaySize(200, 150);


    // On parcourt la liste des explosions actives
    for (const auto& pair : activeExplosions) {
        QPointF pos = pair.first; // récupère la position de l'explosion (un QPointF) et on la stocke dans une variable pos
        QMovie* movie = pair.second; //récupère l'objet QMovie qui gère l'animation GIF et on le stocke dans une variable movie

        // On récupère l'image actuelle du GIF
        QPixmap currentFrame = movie->currentPixmap();


        // On crée un rectangle dans lequel on va dessiner
        QRectF destinationRect(QPointF(0, 0), explosionDisplaySize);
        // On centre ce rectangle sur la position de l'explosion
        destinationRect.moveCenter(pos);

        // On demande au painter de dessiner l'image (currentFrame)
        aPainter->drawPixmap(destinationRect, currentFrame, currentFrame.rect());

    }

}

void gameEgypt::drawCrystals(QPainter* aPainter)
{
    // On récupère la liste des cristaux depuis l'objet Game
    const auto& crystals = itsGame->getItsCrystals();

    // On parcourt chaque cristal de la liste
    for (const Crystal* crystal : crystals)
    {
        // On choisit la bonne image en fonction du type de cristal
        QPixmap selectedTexture;
        switch (crystal->getType()) {
        case GREEN_CRYSTAL: selectedTexture = greenCrystalTexture; break;
        case BLUE_CRYSTAL:  selectedTexture = blueCrystalTexture;  break;
        case RED_CRYSTAL:   selectedTexture = redCrystalTexture;   break;
            // case GOLD_CRYSTAL: selectedTexture = goldCrystalTexture; break; // Pour plus tard
        }

        // On dessine l'image du cristal si elle est valide
        if (!selectedTexture.isNull()) {
            aPainter->drawPixmap(crystal->getRect().toRect(), selectedTexture);
        } else {
            // en cas de problème, on dessine une ellipse grise pour voir l'astéroïde quand même
            aPainter->setBrush(Qt::gray);
            aPainter->setPen(Qt::darkGray);
            aPainter->drawRect(crystal->getRect());
        }
        aPainter->restore();
    }
}

void gameEgypt::onWeaponChanged(const QString& weaponName)
{
    qDebug() << "[DEBUG] onWeaponChanged: Ordre de changer pour" << weaponName;

    // 1. On mémorise le choix pour la prochaine partie.
    itsSelectedWeaponName = weaponName;
    qDebug() << "[INFO] onWeaponChanged: Arme" << weaponName << "sélectionnée.";

    // 2. Si une partie est DÉJÀ en cours, on change l'arme immédiatement.
    if (itsGame)
    {
        qDebug() << "[INFO] onWeaponChanged: Partie en cours détectée. Changement d'arme en direct.";
        Weapon* newWeapon = nullptr;

        if (weaponName == "MachineGun") {
            newWeapon = new MachineGun(itsCannon, itsGame->getItsShip());
        }
        else if (weaponName == "Sniper") {
            newWeapon = new Sniper(itsCannon, itsGame->getItsShip());
        }

        if (newWeapon) {
            itsGame->setWeapon(newWeapon);
        }
    }
    else
    {
        qDebug() << "[INFO] onWeaponChanged: Pas de partie en cours. Le choix sera appliqué au prochain lancement.";
    }
}
