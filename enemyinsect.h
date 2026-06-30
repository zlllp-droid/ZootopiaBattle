#ifndef ENEMYINSECT_H
#define ENEMYINSECT_H

#include"enemybase.h"


class enemyInsect : public EnemyBase
{
public:
    enemyInsect(Player* _player, int _HP, int _AttackPoint, qreal _Speed, int _exp);

private:

};

#endif // ENEMYINSECT_H
