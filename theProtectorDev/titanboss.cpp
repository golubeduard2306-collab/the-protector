#include "titanboss.h"

TitanBoss::TitanBoss()
{
    itsTitanBoss = QRectF(405, -160, 150, 150);
}

void TitanBoss::updateBossPos(Ship *itsShip, QTimer* itsPhaseTimer, QTimer* itsBossTimer)
{
    if (isClimb) // si on est en phase montante
    {
        if(itsBossTimer->interval() != 8)
        {
            itsBossTimer->setInterval(8);
        }
        itsX = 0; // Pas de déplacemen horizontal
        itsVy = -itsGravity;
        itsY = itsTitanBoss.y()+itsVy; // Déplacement horizontal du boss

        if (itsY <= itsMaxHeight) {
            itsY = itsMaxHeight;
            isClimb = false;
            isSeek = true; // Passage en phase de recherche
            itsVy = 0;
        }
    }
    else if(isSeek) // si on est on phase de recherche
    {
        if(!itsPhaseTimer->isActive())
        {
            itsPhaseTimer->start(3000);
        }
        if(itsBossTimer->interval() != 5)
        {
            itsBossTimer->setInterval(5);
        }
        itsY = 0;
        // Suis le vaisseau
        if ((itsX < (itsShip->getRect().x() -52.5)) && (itsX < (960 - 150)))
        {
            itsVx = 1;
        }
        else if ((itsX > (itsShip->getRect().x()-52.5)) && itsX > 0)
        {
            itsVx = -1;
        }
        else
        {
            itsVx = 0;
        }
        itsX = itsTitanBoss.x() + itsVx;
    }else
    {
        itsVx = 0;
        itsVy = itsGravity;
        itsY = itsTitanBoss.y() + itsVy;
        if (itsTitanBoss.bottom() >= Groundlvl)
        {
            itsTitanBoss.moveBottom(Groundlvl);

            itsVy = sqrt(2 * itsGravity * 510);
            isClimb = true;
            itsBossTimer->setInterval(500);
        }
    }
    itsTitanBoss.moveLeft(itsTitanBoss.left() + itsVx);
    itsTitanBoss.moveTop(itsTitanBoss.top() + itsVy);
}

bool TitanBoss::getIsClimb()
{
    return isClimb;
}

bool TitanBoss::getIsSeek()
{
    return isSeek;
}

QRectF TitanBoss::getItsTitanBoss()
{
    return itsTitanBoss;
}

void TitanBoss::setIsSeek(bool seekState)
{
    isSeek = seekState;
}


void TitanBoss::takeDamage(int damageAmount) {
    if (health <= 0) return; // Déjà vaincu

    health -= damageAmount;
    qDebug() << "TitanBoss a pris" << damageAmount << "dégâts. PV restants:" << health;




    if (health <= 0) {
        health = 0;
        qDebug() << "TitanBoss VAINCU!";
        // Gérer la défaite (animation, son, etc.)
        //setVisible(false); // Le cacher, GameEgypt s'occupera de le supprimer
    }
}

int TitanBoss::getHealth() const {
    return health;
}

bool TitanBoss::isDefeated() const {
    return health <= 0;
}

bool TitanBoss::getIsHit() const
{
    return this->isHit;
}


void TitanBoss::setHitState(bool state)
{
    this->isHit = state;
}

