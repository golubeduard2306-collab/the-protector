#include "titanboss.h"

TitanBoss::TitanBoss()
{
    itsTitanBoss = QRectF(405, 30, 150, 150);
}

QRectF TitanBoss::getItsTitanBoss()
{
    return itsTitanBoss;
}
