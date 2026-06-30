#ifndef PLAYERBULLET_H
#define PLAYERBULLET_H

#include"bullet.h"
#include"player.h"
class playerBullet : public Bullet
{
public:
    playerBullet(Player *_player,QPointF _dir,int _Attack, qreal _speed = 8);
    ~playerBullet()
    {

    }


private:
    Player* mPlayer;


    void PlaySound();

};

#endif // PLAYERBULLET_H
