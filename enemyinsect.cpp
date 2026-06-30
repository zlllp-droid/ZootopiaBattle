#include "enemyinsect.h"
//最小的小怪

enemyInsect::enemyInsect(Player *_player, int _HP, int _AttackPoint, qreal _Speed,int _exp)
    :EnemyBase(_player,_HP,_AttackPoint,_Speed,_exp)
{
    this->setPixmap(QPixmap(":/roles/img/roles/chimera1.png"));
    this->setScale(0.15);
    mNo = 1;
}

