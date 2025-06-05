#include "titanboss.h"

TitanBoss::TitanBoss()
{
    itsTitanBoss = QRectF(405, itsY, 150, 150);
}

void TitanBoss::updateBossPos(Ship *itsShip)
{
    if (isClimb) // si on est en phase montante
    {
        itsX = 0; // Pas de déplacemen horizontal
        itsVy += itsGravity;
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
        itsY = 0;
        // Suis le vaisseau
        if (itsX < itsShip->getRect().x())
        {
            itsVx = 1;
        }
        else if (itsX > itsShip->getRect().x())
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
        itsX = 0;
        itsVy += itsGravity;
        itsY = itsTitanBoss.y() + itsVy;
        if (itsTitanBoss.bottom() >= Groundlvl)
        {
            itsTitanBoss.moveBottom(Groundlvl);

            itsVy = sqrt(2 * itsGravity * 510);
            isClimb = true;
        }
    }
    itsTitanBoss.translate(itsX, itsY);
}

QRectF TitanBoss::getItsTitanBoss()
{
    return itsTitanBoss;
}
