/***********************************************************
* 版权所有 (C)2026, 张丹妮 团队
*
* 文件名称： gamewidget.h
* 文件标识：ZootopiaBattle_01
* 内容摘要：游戏主窗口核心调度头文件，定义游戏场景切换、定时器、碰撞检测、怪物生成、道具弹窗、玩家输入、音频播放等全部游戏调度接口与成员变量，是整个游戏的控制中枢。
* 其它说明：本文件由本人开发，承担项目核心业务调度逻辑，聚合全部游戏实体对象，串联整套游戏运行流程。
* 当前版本： V1.0
* 作   者：张丹妮
* 完成日期： 20260621
**********************************************************/
#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>
#include<QKeyEvent>
#include<QMouseEvent>
#include<QList>
#include<QProgressBar>
#include<QLabel>
#include<QCursor>
#include<QApplication>
#include "gamedefine.h"
#include"player.h"
#include"mybutton.h"
#include"bullet.h"
#include"enemyinsect.h"
#include"enemychimera.h"
#include"enemybig.h"
#include"enemybubble.h"
#include "enemybullet.h"
#include "expball.h"
#include "itemchoose.h"
#include "scoremanager.h"
#include<QGraphicsPixmapItem>
#include<QLCDNumber>
#include<mygraphicsview.h>
#include<QMediaPlayer>
#include<QAudioOutput>

QT_BEGIN_NAMESPACE
namespace Ui {
class GameWidget;
}
QT_END_NAMESPACE

class GameWidget : public QWidget
{
    Q_OBJECT

public:
    GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    void Init_Start();
    void Init_Game();
    void restartGame();
    void setTimer();
    void startTimer();
    void stopTimer();
    void GameWin();
    void GameOver();

    bool isRunning = 0;//游戏是否进行中
    bool isChoosing = 0;//是否在选择物品
    bool isStopped = 0;//是否按暂停
    bool isPressed = 0;//鼠标是否按住

    //背景音乐
    QMediaPlayer *BGMplayer = nullptr;
    QAudioOutput *BGMOutput = nullptr;

    //胜利音乐
    QMediaPlayer *WinBGMplayer = nullptr;
    QAudioOutput *WinBGMOutput = nullptr;

    //按钮音效
    QMediaPlayer *ButtonAudioplayer = nullptr;
    QAudioOutput *ButtonAudioOutput = nullptr;

    //升级音效
    QMediaPlayer *LevelUPAudioplayer = nullptr;
    QAudioOutput *LevelUPAudioOutput = nullptr;

    void resetHPBar();//重置血条

    QLCDNumber* getGameTime(){return gameClock;}


    void playerMove();

    void keyPressEvent(QKeyEvent* event);
    void keyReleaseEvent(QKeyEvent* event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    QPointF playerBulletDir = QPointF(1,0);

    //生成怪物
    void enemySummon(int _HP, int _Attack, qreal _Speed,int _exp, int _No);

    // 30秒道具选择
    void triggerItemChoose();
    void initItemChooseUI();
    void hideItemChooseUI();

    void player_enemyCollision();//玩家与敌人碰撞检测
    void bullet_enemyCollision();//子弹碰撞检测
    void bullet_playerCollision();//玩家与子弹碰撞
    void releaseOutBullet();//清除出界子弹
    void releaseOutEnemyBullet();
    void getExp();//玩家获取经验

    void showScoreDialog();

    QGraphicsScene &getGameScene();
    Player* getPlayer();

    static GameWidget* widget;


    QList<Bullet*> mBulletList;//玩家子弹列表
    QList<enemyBullet*> mEnemyBulletList;//怪物子弹列表
    QList<EnemyBase*> mEnemyList;//怪物列表
    QList<ExpBall*> mExpBallList;//经验球列表

signals:
    void isSelected();//完成选择

private:
    Ui::GameWidget *ui;
    bool isAttackCoolDown = false; // 是否在冷却
    int attackCoolDown = 300; // 冷却时间（毫秒），0.3秒



    myGraphicsView mGameView; //视图
    QGraphicsScene mStartScene;//开始场景
    QGraphicsScene mGameScene;//游戏场景
    QGraphicsScene mWinScene;//胜利场景
    QGraphicsScene mOverScene;//结束场景

    Player mPlayer;

    myButton* startBtn = nullptr;//开始按钮
    myButton* exitBtn = nullptr;//退出按钮
    myButton* backBtn = nullptr;//返回主页
    myButton* restartBtn = nullptr;//再玩一次
    myButton* continueBtn = nullptr;//继续游戏
    GameObject* winText = nullptr;
    GameObject* loseText = nullptr;

    int beginTimes = 0;//开始次数
    bool mIsGameOver = false;//防止重复结算


    myButton* pauseBTN;
    GameObject* grayBackground = nullptr;
    //倒计时
    QLCDNumber* gameClock;
    QTimer* standardTimer;
    //左上角信息
    QProgressBar* experienceBar;
    QProgressBar* HPBar;
    QLabel* LevelLabel;

    //属性栏
    QGraphicsPixmapItem mProperties;
    QLabel* HPlabel;
    QLabel* HPRecoverylabel;
    QLabel* HPPlunderlabel;
    QLabel* AttackRatiolabel;
    QLabel* AttackPointlabel;
    QLabel* AttackSpeedlabel;
    QLabel* Defencelabel;
    QLabel* SpeedRatiolabel;
    QLabel* EXPRatiolabel;

    void setProperties();
    void resetProperties();//重置属性

    //定时器
    QTimer* playerMoveTimer;
    QTimer* playerUpdateTimer;//角色动画
    QTimer* playerShootTimer;
    QTimer* bulletMoveTimer;

    QTimer* enemyMoveTimer;//怪物移动

    // 道具选择对话框
    ItemChoose* itemChooseDialog = nullptr;

    QList<int> mKeyList;
};


#endif // GAMEWIDGET_H
