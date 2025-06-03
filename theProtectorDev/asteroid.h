#ifndef ASTEROID_H
#define ASTEROID_H
#include <QTimer>



class asteroid
{
public:
    asteroid();
    updateAsteroid(int xSpeed, int ySpeed);

private:
    int lvl;
    int pv;
    int ySpeed;
    int xSpeed;
    QTimer itsTimer;
};

#endif // ASTEROID_H
