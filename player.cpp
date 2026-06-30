#include "player.h"
#include"playerbullet.h"
#include"gamewidget.h"


int Player::pixStatus = 0;


Player::Player()
{
    setPixmap(QPixmap(":/roles/img/roles/usagi1.png"));
    mSpeed = 2;
    mExp = 0;
    mLevel = 1;

    mHP = 30;       // 初始血量
    maxHP = 30;     // 初始最大血量

    mHPRecovery = 0;//生命再生
    mHPPlunder = 0;//生命窃取
    mAttackPoint = 1;//初始攻击力
    mDefence = 0;//防御力
    mAttackRatio = 0;//攻击倍率
    mAttackSpeed = 0;//攻击速度
    mSpeedRatio = 0;//移速加成
    mEXPratio = 0;//经验倍率
    mBulletNum = 1;//子弹个数
    mExtraBullet = 0;//额外子弹

    InvincibleTimes = 0;//无敌次数
    recessionIndex = 0;//击退系数
    bloodAttack = 0;//生命值扣血

    HPRecoveryTimer = new QTimer(this);
    connect(HPRecoveryTimer,&QTimer::timeout,this,&Player::HPRecover);

    InvincibleTimer = new QTimer(this);
    connect(InvincibleTimer,&QTimer::timeout,[this](){
        isInvincible = 0;
    });

    // 音效（保留）
    SFXshoot = new QMediaPlayer(this);
    audiooutputShoot = new QAudioOutput(this);
    SFXshoot->setAudioOutput(audiooutputShoot);
    SFXshoot->setSource(QUrl("qrc:/sfx/sounds/effcet_sfx_playershoot.ogg"));

    SFXhurt = new QMediaPlayer(this);
    audiooutputHurt = new QAudioOutput(this);
    SFXhurt->setAudioOutput(audiooutputHurt);
    SFXhurt->setSource(QUrl("qrc:/sfx/sounds/usagiHurtSFX0.MP3"));
}

QPointF Player::getPos()
{
    return pos();
}

int Player::getAttackInterval()
{
    qreal _attackSpeed = mAttackSpeed;
    _attackSpeed /= 80;
    qreal deltaT = GameDefine::OriginalAttackInterval * pow(0.5,_attackSpeed);
    return (int)deltaT < GameDefine::LimitedAttackInterval ? GameDefine::LimitedAttackInterval : (int)deltaT;
}

int Player::getRecoveryInterval()
{
    qreal _Recovery = mHPRecovery;
    _Recovery /= 8;
    qreal deltaT = 10000 * pow(0.5,_Recovery);
    return (int)deltaT;
}

void Player::HPRecoverControl()
{
    if(mHPRecovery > 0)
    {
        HPRecoveryTimer->start(getRecoveryInterval());
    }
    else
    {
        HPRecoveryTimer->stop();
    }
}

void Player::HPRecover()
{
    if(!GameWidget::widget->isRunning || mHP == maxHP) return;
    mHP++;
    GameWidget::widget->resetHPBar();
}

void Player::canPlunder()
{
    int x = QRandomGenerator::global()->bounded(0,100);
    if(x < mHPPlunder*100 && mHP < maxHP)
    {
        mHP += 1;
    }
}

void Player::playerShoot(QPointF _dir)
{
    int _attack =  (int)(getAttackPoint() * (1+getAttackRatio()));//攻击力计算
    if(_attack < 1) _attack = 1;

    //主子弹
    for(int i=0;i<mBulletNum;i++)
    {
        auto* playerBT = new playerBullet(this,_dir,_attack);
        GameWidget::widget->getGameScene().addItem(playerBT);
        GameWidget::widget->mBulletList.append(playerBT);
        playerBT->setZValue(0.9);
        for(int j=0;j<5 * i;j++)
        {
            playerBT->BulletMove();
        }
    }


    //额外散射子弹
    int _extraNum = mExtraBullet / 2;
    int _extraAttack = _attack/2;
    if(_extraAttack < 1) _extraAttack = 1;
    if(mExtraBullet > 4)
    {
        _extraNum = 2;
        _extraAttack *= pow(1.2,mExtraBullet/2 - 2);
    }
    for(int i=0;i<_extraNum;i++)
    {
        QPointF dirUpper(_dir.x()*0.966-_dir.y()*0.259,
                         _dir.y()*0.966+_dir.x()*0.259);
        QPointF dirLower(_dir.x()*0.966+_dir.y()*0.259,
                         _dir.y()*0.966-_dir.x()*0.259);
        auto* playerBTUpper = new playerBullet(this,dirUpper,_extraAttack);
        GameWidget::widget->getGameScene().addItem(playerBTUpper);
        GameWidget::widget->mBulletList.append(playerBTUpper);
        playerBTUpper->setZValue(0.9);

        auto* playerBTLower = new playerBullet(this,dirLower,_extraAttack);
        GameWidget::widget->getGameScene().addItem(playerBTLower);
        GameWidget::widget->mBulletList.append(playerBTLower);
        playerBTLower->setZValue(0.9);
        for(int j=0;j<5 * i;j++)
        {
            playerBTUpper->BulletMove();
            playerBTLower->BulletMove();
        }

    }
    SFXshoot->setSource(QUrl("qrc:/sfx/sounds/effcet_sfx_playershoot.ogg"));
    SFXshoot->play();
}

void Player::setFaceDir(bool _fac)
{
    faceDir = _fac;
}

void Player::getHurt(int _attack)
{
    qreal defen = mDefence;
    defen /= 8;//免伤计算
    int oriHP = mHP;
    mHP -= (int)(_attack *  pow(0.5,defen))==0 ? 1 : (int)(_attack *  pow(0.5,defen));

    if(mHP <=0 && InvincibleTimes > 0)
    {
        InvincibleTimes -= 1;
        mHP = 0;
        mHP += maxHP * 0.8;
        SFXhurt->setSource(QUrl("qrc:/sfx/sounds/usagiHurtSFX0.MP3"));
        audiooutputHurt->setVolume(1);
        SFXhurt->play();
    }
    else if(oriHP - mHP  >= 3)
    {
        SFXhurt->setSource(QUrl("qrc:/sfx/sounds/usagiHurtSFX.MP3"));
        audiooutputHurt->setVolume(0.5);
        SFXhurt->play();
    }
}



void Player::picUpdate()
{
    // 1. 受伤/无敌状态，显示变色帧
    if (isInvincible)
    {
        QPixmap hurt(":/roles/img/roles/usagi1-invincible.png");
        if (faceDir == 1) // 朝左，翻转图片
        {
            QTransform flip;
            flip.scale(-1, 1);
            setPixmap(hurt.transformed(flip));
        }
        else // 朝右，直接用原图
        {
            setPixmap(hurt);
        }
    }
    // 2. 正常状态，显示主图 + 左右转向
    else
    {
        QPixmap normal(":/roles/img/roles/usagi1.png");
        if (faceDir == 1) // 朝左，翻转图片
        {
            QTransform flip;
            flip.scale(-1, 1);
            setPixmap(normal.transformed(flip));
        }
        else // 朝右，直接用原图
        {
            setPixmap(normal);
        }
    }
}

void Player::PlayerGetExp(int _val)
{
    mExp += (int)(_val * (1+getEXPRatio()));
}



void Player::resetPlayer()
{
    setPixmap(QPixmap(":/roles/img/roles/usagi1.png"));
    mSpeed = 2;
    mExp = 0;
    mLevel = 1;
    mHP = 5;
    maxHP = 5;
    mHPRecovery = 0;//生命再生
    mHPPlunder = 0;//生命窃取
    mAttackPoint = 1;//初始攻击力
    mDefence = 0;//防御力
    mAttackRatio = 0;//攻击倍率
    mAttackSpeed = 0;//攻击速度
    mSpeedRatio = 0;//移速加成
    mEXPratio = 0;//经验倍率
    mBulletNum = 1;//子弹个数
    mExtraBullet = 0;//额外子弹

    InvincibleTimes = 0;
    recessionIndex = 0;
    bloodAttack = 0;

    HPRecoveryTimer->stop();

}
void Player::levelUpHP()
{
    // 等级1：+10；等级2：+20；等级3：+30……
    int addHP = mLevel * 10;
    maxHP += addHP;
    mHP = maxHP; // 升级满血
}

void Player::getItem(int num)
{
    // 根据道具编号施加不同效果
    switch(num)
    {
    case 0: // 胡萝卜笔：远程攻击距离提升 20%
        mExtraBullet += 2;
        break;
    case 1: // 草莓冰棒：每秒恢复 2 点生命值
        mHPRecovery += 2;
        HPRecoverControl();
        break;
    case 2: // 警用腰带套装：防御力 +2，移动速度 +5%
        mDefence += 2;
        mSpeedRatio += 0.05;
        break;
    case 3: // ZPD 警徽：击杀怪物额外获得 10 积分
        mEXPratio += 0.1;
        break;
    case 4: // 违章罚单：拾取道具范围扩大 15%
        mSpeedRatio += 0.1;
        break;
    case 5: // 警官墨镜：暴击概率提升 8%
        mAttackRatio += 0.08;
        break;
    case 6: // 动物城特快车票：技能冷却缩减 12%
        mAttackSpeed += 12;
        break;
    case 7: // 危险蓝花盆栽：攻击附带持续毒素伤害
        bloodAttack += 1;
        break;
    case 8: // 甜甜圈礼盒：所有属性小幅提升 5%
        maxHP += 3;
        mHP += 3;
        if(mHP > maxHP) mHP = maxHP;
        mAttackPoint += 1;
        mSpeedRatio += 0.03;
        mAttackRatio += 0.03;
        mEXPratio += 0.03;
        break;
    case 9: // 备用手铐：控制敌人持续时间延长 1 秒
        recessionIndex += 1;
        break;
    default:
        break;
    }
}