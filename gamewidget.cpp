/***********************************************************
* 版权所有 (C)2026, 张丹妮 团队
*
* 文件名称： gamewidget.cpp
* 文件标识：ZootopiaBattle_01_CPP
* 内容摘要：游戏主窗口GameWidget类实现文件，完成四大场景初始化、多定时器调度、玩家键鼠输入、倒序优化碰撞检测、怪物生成、道具弹窗、音频播放、游戏胜负结算、分数存档等全部核心业务逻辑，是游戏运行调度中枢。
* 其它说明：本文件由本人开发，包含碰撞算法、分段难度联动、道具暂停调度、多键同步移动等核心算法实现。
* 当前版本： V1.0
* 作   者：张丹妮
* 完成日期： 20260621
**********************************************************/
#include "gamewidget.h"
#include "ui_gamewidget.h"
#include"gamecontrol.h"
#include "scoredialog.h"
//游戏的主要界面和功能实现
GameWidget* GameWidget::widget = nullptr;

GameWidget::GameWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameWidget)
{
    ui->setupUi(this);
    widget =this;
    setWindowTitle("动物城大作战");
    setWindowIcon(QIcon(":/icons/img/windowicon.png"));
    setFixedSize(900, 700);

    mGameView.setParent(this);
    mGameView.setSceneRect(QRect(0,0,900,700));



    this->Init_Start();


}

GameWidget::~GameWidget()
{
    delete ui;
}

void GameWidget::Init_Start()//开始场景
{
    mStartScene.setSceneRect(QRect(0,0,900,700));
    //设置背景图
    mStartScene.addPixmap(QPixmap(":/backgrouds/img/StartBackground.png"));

    //按钮音效
    ButtonAudioplayer = new QMediaPlayer(this);
    ButtonAudioOutput = new QAudioOutput(this);
    ButtonAudioplayer->setAudioOutput(ButtonAudioOutput);
    ButtonAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_ui_button.ogg"));

    //开始按钮
    startBtn = new myButton(this);
    startBtn->setAutoRaise(true);
    startBtn->setFixedSize(182,52);
    startBtn->setIcon(QIcon(":/ui/img/ui/startBtn.png"));
    startBtn->setIconSize(QSize(182,52));
    startBtn->move(650, 480);

    //退出按钮
    exitBtn = new myButton(this);
    exitBtn->setAutoRaise(true);
    exitBtn->setFixedSize(182,52);
    exitBtn->setIcon(QIcon(":/ui/img/ui/exitBtn.png"));
    exitBtn->setIconSize(QSize(182,52));
    exitBtn->move(650, 550);

    connect(exitBtn,&QToolButton::clicked,[this](){
        close();
    });

    //返回主页按钮
    backBtn = new myButton(this);
    backBtn->setAutoRaise(true);
    backBtn->setFixedSize(182,52);
    backBtn->setIcon(QIcon(":/ui/img/ui/backBtn.png"));
    backBtn->setIconSize(QSize(182,52));
    backBtn->move(600,200);
    backBtn->hide();

    connect(backBtn,&QToolButton::clicked,[this](){
        pauseBTN->hide();
        ButtonAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_ui_button.ogg"));
        ButtonAudioplayer->play();
        WinBGMplayer->stop();
        GameOver();
        mGameView.setScene(&mStartScene);
        startBtn->show();
        restartBtn->hide();
        exitBtn->move(650, 570);
        backBtn->hide();
    });


    //重新开始按钮
    restartBtn = new myButton(this);
    restartBtn->setAutoRaise(true);
    restartBtn->setFixedSize(182,52);
    restartBtn->setIcon(QIcon(":/ui/img/ui/onceMoreBtn.png"));
    restartBtn->setIconSize(QSize(182,52));
    restartBtn->hide();

    connect(restartBtn,&QToolButton::clicked,[this](){
        ButtonAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_ui_button.ogg"));
        ButtonAudioplayer->play();
        WinBGMplayer->stop();
        restartGame();
        continueBtn->hide();
        restartBtn->hide();
        backBtn->hide();
    });

    //点击按钮后加载游戏场景
    connect(startBtn,&QToolButton::clicked,[this](){
        //加载游戏场景
        ButtonAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_ui_button.ogg"));
        ButtonAudioplayer->play();
        if(beginTimes == 0)
        {
            Init_Game();
            startBtn->hide();
            exitBtn->hide();
        }
        else
        {
            restartGame();
        }
        beginTimes++;
    });



    mGameView.setScene(&mStartScene);
    mGameView.show();

}

void GameWidget::Init_Game()//游戏场景
{


    //设置图片
    mGameScene.setSceneRect(QRect(0,0,900,700));
    mGameScene.addPixmap(QPixmap(":/backgrouds/img/GameBackground.png"));

    mPlayer.setScale(0.15);
    mPlayer.setPos(200,200);
    mPlayer.setZValue(1);
    mGameScene.addItem(&mPlayer);

    //设置光标
    QCursor cursor(QPixmap(":/icons/img/cursor.png"));
    QApplication::setOverrideCursor(cursor);


    //游戏背景音乐

    BGMplayer = new QMediaPlayer(this);
    BGMOutput = new QAudioOutput(this);
    BGMplayer->setAudioOutput(BGMOutput);
    BGMOutput->setVolume(0.5);
    BGMplayer->setSource(QUrl("qrc:/bgm/sounds/gameBGM.MP3"));

    // 监听播放状态，播放结束后自动循环
    connect(BGMplayer, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status){
        if(status == QMediaPlayer::EndOfMedia)
        {
            BGMplayer->setPosition(0);
            BGMplayer->play();
        }
    });
    // 监听错误
    connect(BGMplayer, &QMediaPlayer::errorOccurred, this, [](QMediaPlayer::Error error, const QString &errorString){
        qDebug() << "BGM error:" << error << errorString;
    });

    BGMplayer->play();

    //胜利音乐配置
    WinBGMplayer = new QMediaPlayer(this);
    WinBGMOutput = new QAudioOutput(this);
    WinBGMplayer->setAudioOutput(WinBGMOutput);
    WinBGMOutput->setVolume(0.5);
    //升级音效
    LevelUPAudioplayer = new QMediaPlayer(this);
    LevelUPAudioOutput = new QAudioOutput(this);
    LevelUPAudioplayer->setAudioOutput(LevelUPAudioOutput);
    LevelUPAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_sfx_levelup.ogg"));

    //开启定时器
    setTimer();
    startTimer();

    // 每30秒触发一次道具选择（在 setTimer 中实例化并启动）


    mGameView.setScene(&mGameScene);


    //设置暂停按钮
    pauseBTN = new myButton(this);
    pauseBTN->move(874,0);
    pauseBTN->setFixedSize(26,26);
    pauseBTN->setIcon(QIcon(":/icons/img/pausebtn.png"));
    pauseBTN->setIconSize(QSize(26,26));
    //pauseBTN->setAutoRaise(true);
    pauseBTN->show();
    connect(pauseBTN,&QToolButton::clicked,[this](){
        ButtonAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_ui_button.ogg"));
        ButtonAudioplayer->play();

        if(isChoosing)
        {
            return;
        }
        else if(!isStopped)
        {
            stopTimer();
            continueBtn->move(600,260);
            restartBtn->move(600,140);
            backBtn->move(600,200);
            grayBackground = new GameObject();
            grayBackground->setPixmap(QPixmap(":/backgrouds/img/grayBackground.png"));
            grayBackground->setZValue(1.5);
            mGameScene.addItem(grayBackground);
            continueBtn->show();
            restartBtn->show();
            backBtn->show();
            this->isStopped = !this->isStopped;
        }
        else
        {
            startTimer();
            mGameScene.removeItem(grayBackground);
            if(grayBackground != nullptr) delete grayBackground;
            continueBtn->hide();
            restartBtn->hide();
            backBtn->hide();
            this->isStopped = !this->isStopped;
        }

        //

    });


    //继续游戏按钮
    continueBtn = new myButton(this);
    continueBtn->setAutoRaise(true);
    continueBtn->setFixedSize(182,52);
    continueBtn->setIcon(QIcon(":/ui/img/ui/continueBtn.png"));
    continueBtn->setIconSize(QSize(182,52));
    continueBtn->hide();

    connect(continueBtn,&QToolButton::clicked,pauseBTN,&QToolButton::click);

    //设置属性栏
    setProperties();

    //初始化道具选择对话框
    initItemChooseUI();




    //连接游戏结束
    connect(&mPlayer,&Player::isDead,[this](){
        if(mIsGameOver) return;  // 防止重复结算
        mIsGameOver = true;
        this->stopTimer();
        BGMplayer->stop();
        this->showScoreDialog();
        this->GameOver();
        HPlabel->hide();
        HPRecoverylabel->hide();
        HPPlunderlabel->hide();
        AttackRatiolabel->hide();
        AttackPointlabel->hide();
        AttackSpeedlabel->hide();
        Defencelabel->hide();
        SpeedRatiolabel->hide();
        EXPRatiolabel->hide();
        pauseBTN->hide();
        HPBar->hide();
        experienceBar->hide();
        LevelLabel->hide();
    });
}

void GameWidget::restartGame()//重新开始
{
    mGameView.setScene(&mGameScene);
    if(isStopped)
    {
        mGameScene.removeItem(grayBackground);
        if(grayBackground != nullptr) delete grayBackground;
        backBtn->hide();
        continueBtn->hide();
        isStopped = 0;
    }
    startBtn->hide();
    // detailBtn->hide();
    exitBtn->hide();

    //重置光标
    QCursor cursor(QPixmap(":/icons/img/cursor.png"));
    QApplication::setOverrideCursor(cursor);

    //重置角色
    mPlayer.resetPlayer();
    mPlayer.setPos(200,200);

    //显示信息
    pauseBTN->show();
    LevelLabel->show();
    LevelLabel->setText(" Lv:1");
    resetHPBar();
    HPBar->show();
    experienceBar->show();
    experienceBar->setValue(0);
    experienceBar->setFormat(" EXP:0/100");

    //时间重置
    gameClock->show();
    gameClock->display(GameDefine::GameTime);
    resetProperties();
    // 重置游戏状态
    mIsGameOver = false;
    // 重置道具选择状态
    isChoosing = 0;
    initItemChooseUI();
    startTimer();
    BGMplayer->setSource(QUrl("qrc:/bgm/sounds/gameBGM.MP3"));
    BGMplayer->play();

    //清除怪物与子弹
    int enemyNum = mEnemyList.size();
    for(int i = enemyNum-1; i >= 0; i--)
    {
        //qDebug()<<"delete enemy";
        mGameScene.removeItem(mEnemyList[i]);
        if(mEnemyList[i] != nullptr) mEnemyList[i]->deleteLater();
        mEnemyList.removeOne(mEnemyList[i]);
    }
    int enemyBulletNum = mEnemyBulletList.size();
    for(int i = enemyBulletNum-1; i >= 0; i--)
    {
        mGameScene.removeItem(mEnemyBulletList[i]);
        if(mEnemyBulletList[i] != nullptr) mEnemyBulletList[i]->deleteLater();
        mEnemyBulletList.removeOne(mEnemyBulletList[i]);
    }
    int playerBulletNum = mBulletList.size();
    for(int i = playerBulletNum-1; i >= 0; i--)
    {
        mGameScene.removeItem(mBulletList[i]);
        if(mBulletList[i] != nullptr) mBulletList[i]->deleteLater();
        mBulletList.removeOne(mBulletList[i]);
    }
    int expBallNum = mExpBallList.size();
    for(int i = expBallNum-1; i >= 0; i--)
    {
        mGameScene.removeItem(mExpBallList[i]);
        if(mExpBallList[i] != nullptr) mExpBallList[i]->deleteLater();
        mExpBallList.removeOne(mExpBallList[i]);
    }

}

void GameWidget::setTimer()//定时器
{
    playerMoveTimer = new QTimer(this);
    playerShootTimer = new QTimer(this);
    bulletMoveTimer = new QTimer(this);
    playerUpdateTimer = new QTimer(this);
    enemyMoveTimer = new QTimer(this);

    connect(playerMoveTimer,&QTimer::timeout,[this](){
        playerMove();
        getExp();
        player_enemyCollision();
    });
    connect(bulletMoveTimer,&QTimer::timeout,[this](){
        for(auto bullet : mBulletList){
            bullet->BulletMove();
        }
        for(auto enemyBullet : mEnemyBulletList){
            enemyBullet->BulletMove();
        }
        bullet_enemyCollision();
        bullet_playerCollision();
        releaseOutBullet();
        releaseOutEnemyBullet();
    });
    connect(playerUpdateTimer,&QTimer::timeout,&mPlayer,&Player::picUpdate);
    connect(enemyMoveTimer,&QTimer::timeout,[this](){
        for(auto enemy : mEnemyList){
            enemy->enemyMove();
            enemy->setMirrorPixmap();
        }
    });

    // 游戏倒计时（道具触发检查在timeout中）
    standardTimer = new QTimer(this);
    gameClock = new QLCDNumber(this);
    gameClock->setFixedSize(80,40);
    gameClock->move(410,35);
    gameClock->display(GameDefine::GameTime);
    gameClock->setStyleSheet("QLCDNumber{padding: 1px;color: rgb(255,0,0);border-style: solid;border: 2px solid black;border-radius: 8px;width:50px;background-color: rgb(255,255,255);}");
    gameClock->setSegmentStyle(QLCDNumber::Flat);
    gameClock->show();

    connect(standardTimer,&QTimer::timeout,[this](){
        int val = this->gameClock->intValue();
        GameControl::Instance()->EnemySummonControl(val);
        if(val <= 0)
        {
            stopTimer();
            GameWin();
        }
        else
        {
            this->gameClock->display(val-1);
            int newVal = val - 1;
            if( (newVal == 120 || newVal == 90 || newVal == 60 || newVal == 30) && !isChoosing )
            {
                triggerItemChoose();
            }
        }
    });
}

void GameWidget::startTimer()
{
    isRunning = 1;
    playerMoveTimer->start(GameDefine::GameViewUpdateTime);
    bulletMoveTimer->start(GameDefine::GameViewUpdateTime);
    enemyMoveTimer->start(GameDefine::GameViewUpdateTime);
    playerShootTimer->start(30);
    playerUpdateTimer->start(30);
    standardTimer->start(1000);
}

void GameWidget::stopTimer()
{
    isRunning = 0;
    playerMoveTimer->stop();
    bulletMoveTimer->stop();
    enemyMoveTimer->stop();
    playerShootTimer->stop();
    playerUpdateTimer->stop();
    standardTimer->stop();
}
void GameWidget::GameWin()
{
    if(mIsGameOver) return;  // 防止重复结算
    mIsGameOver = true;
    isChoosing = 0;
    hideItemChooseUI();
    stopTimer();
    WinBGMplayer->setSource(QUrl("qrc:/bgm/sounds/winBGM.mp3"));
    WinBGMplayer->play();

    BGMplayer->stop();

    pauseBTN->hide();
    HPBar->hide();
    experienceBar->hide();
    LevelLabel->hide();

    HPlabel->hide();
    HPRecoverylabel->hide();
    HPPlunderlabel->hide();
    AttackRatiolabel->hide();
    AttackPointlabel->hide();
    AttackSpeedlabel->hide();
    Defencelabel->hide();
    SpeedRatiolabel->hide();
    EXPRatiolabel->hide();
    //配置结束场景
    gameClock->hide();
    mWinScene.setSceneRect(QRect(0,0,900,700));
    mWinScene.addPixmap(QPixmap(":/backgrouds/img/gamewinBackground.png"));
    continueBtn->hide();
    restartBtn->show();
    restartBtn->move(650, 450);
    backBtn->show();
    backBtn->move(650, 510);
    exitBtn->show();
    exitBtn->move(650, 570);

    //重置光标
    QCursor cursor;
    cursor.setShape(Qt::ArrowCursor);
    QApplication::setOverrideCursor(cursor);

    mGameView.setScene(&mWinScene);

    WinBGMplayer->stop();
    showScoreDialog();
}

void GameWidget::GameOver()
{
    isChoosing = 0;
    hideItemChooseUI();
    stopTimer();
    BGMplayer->pause();

    HPlabel->hide();
    HPRecoverylabel->hide();
    HPPlunderlabel->hide();
    AttackRatiolabel->hide();
    AttackPointlabel->hide();
    AttackSpeedlabel->hide();
    Defencelabel->hide();
    SpeedRatiolabel->hide();
    EXPRatiolabel->hide();
    HPBar->hide();
    experienceBar->hide();
    LevelLabel->hide();
    //配置结束场景
    gameClock->hide();
    mOverScene.setSceneRect(QRect(0,0,900,700));
    mOverScene.addPixmap(QPixmap(":/backgrouds/img/gameoverBackground.png"));
    continueBtn->hide();
    restartBtn->show();
    restartBtn->move(650, 450);
    backBtn->show();
    backBtn->move(650, 510);
    exitBtn->show();
    exitBtn->move(650, 570);

    //重置光标
    QCursor cursor;
    cursor.setShape(Qt::ArrowCursor);
    QApplication::setOverrideCursor(cursor);

    mGameView.setScene(&mOverScene);
}

void GameWidget::resetHPBar()//血条显示
{
    if(mPlayer.getHP() > 0)
    {
        HPBar->setMaximum(mPlayer.getMaxHP());
        HPBar->setValue(mPlayer.getHP());
        HPBar->setFormat(" HP:"+QString::number(mPlayer.getHP())+"/"+QString::number(mPlayer.getMaxHP()));
    }
    else
    {
        emit mPlayer.isDead();
        HPBar->setValue(0);
        HPBar->setFormat(" HP:0/"+QString::number(mPlayer.getMaxHP()));
    }
}

void GameWidget::playerMove()//键盘控制上下左右移动
{
    qreal speedX = mPlayer.getSpeed()*(1+mPlayer.getSpeedRatio()*2);
    if(mKeyList.size() > 1) speedX /= sqrt(2);
    for(int keyCode : mKeyList)
    {
        switch(keyCode)
        {
        case Qt::Key_W: mPlayer.moveBy(0,-2*speedX);break;
        case Qt::Key_S: mPlayer.moveBy(0,2*speedX);break;
        case Qt::Key_A:
        {
            mPlayer.moveBy(-2*speedX, 0);
            mPlayer.setFaceDir(0);
            break;
        }
        case Qt::Key_D:
        {
            mPlayer.moveBy(2*speedX, 0);
            mPlayer.setFaceDir(1);
            break;
        }
        }
    }
    if(mPlayer.pos().x()<0)
        mPlayer.setX(0);
    if(mPlayer.pos().y()<100)
        mPlayer.setY(100);
    if(mPlayer.pos().x()>900-mPlayer.scale()*mPlayer.pixmap().width())
        mPlayer.setX(900-mPlayer.scale()*mPlayer.pixmap().width());
    if(mPlayer.pos().y()>700-mPlayer.scale()*mPlayer.pixmap().height())
        mPlayer.setY(700-mPlayer.scale()*mPlayer.pixmap().height());
}


void GameWidget::keyPressEvent(QKeyEvent *event)
{
    //Q键暂停
    if(event->key() == Qt::Key_Q)
    {
        pauseBTN->click();
    }

    switch(event->key())
    {
    case Qt::Key_W:
    case Qt::Key_S:
    case Qt::Key_A:
    case Qt::Key_D:
        mKeyList.append(event->key());
        break;
    }


}

void GameWidget::keyReleaseEvent(QKeyEvent *event)//松开就不动了
{
    if(mKeyList.contains(event->key())){
        mKeyList.removeAll(event->key());
    }

}



void GameWidget::mouseMoveEvent(QMouseEvent *event)//鼠标瞄准
{
    if(!isRunning) return;
    QPointF moveDir = event->pos() - mPlayer.getCenterPos();
    qreal _x = moveDir.x();
    qreal _y = moveDir.y();
    qreal _r = qSqrt(qPow(_x,2) + qPow(_y,2));
    if(_r == 0) return;
    playerBulletDir = QPointF(_x/_r, _y/_r);
}


void GameWidget::mouseReleaseEvent(QMouseEvent *event)//鼠标射击
{
    if(!isRunning) return;

    //左键
    if (event->button() != Qt::LeftButton) return;
//冷却发射
    if (isAttackCoolDown) return;
    mPlayer.playerShoot(playerBulletDir);
    isAttackCoolDown = true;
    QTimer::singleShot(attackCoolDown, this, [=]() {
        isAttackCoolDown = false; // 冷却结束，可再次射击
    });
}
void GameWidget::enemySummon(int _HP, int _Attack, qreal _Speed, int _exp, int _No)
{//生成怪物
    EnemyBase *Enemy = nullptr;
    switch(_No)
    {
    case 1:
    {
        Enemy = new enemyInsect(GameWidget::widget->getPlayer(),_HP,_Attack,_Speed,_exp);
        break;
    }
    case 2:
    {
        Enemy = new enemyChimera(GameWidget::widget->getPlayer(),_HP,_Attack,_Speed,_exp);
        break;
    }
    case 3:
    {
        Enemy = new enemyBig(GameWidget::widget->getPlayer(),_HP,_Attack,_Speed,_exp);
        break;
    }
    case 4:
    {
        Enemy = new enemyBubble(GameWidget::widget->getPlayer(),_HP,_Attack,_Speed,_exp);
        break;
    }

    }
    //生成随机位置
    QPointF tpos(0,0);
    do
    {
        QPointF _pos(QRandomGenerator::global()->bounded(-50,950),QRandomGenerator::global()->bounded(100,750));
        tpos = _pos + QPointF(Enemy->pixmap().width()*Enemy->scale()/2,Enemy->pixmap().height()*Enemy->scale()/2);

    }while(abs((tpos - mPlayer.getCenterPos()).x()) < 200 && abs((tpos - mPlayer.getCenterPos()).y()) < 200);
    if(_No == 5)
    {
        Enemy->setPos(0,100);
    }
    else Enemy->setPos(tpos);
    Enemy->setZValue(0.9);


    //绑定怪物死亡与经验球生成
    connect(Enemy,&EnemyBase::isDead,[this,Enemy](){
        auto expBall = new ExpBall(Enemy->getExpDropped(),Enemy->getCenterPos());
        expBall->setZValue(0.8);
        mGameScene.addItem(expBall);
        mExpBallList.append(expBall);
    });
    getGameScene().addItem(Enemy);
    mEnemyList.append(Enemy);

}

QGraphicsScene &GameWidget::getGameScene()
{
    return mGameScene;
}

Player *GameWidget::getPlayer()
{
    return &mPlayer;
}

void GameWidget::setProperties()//经验条血条等级设置
{
    QFont font("宋体",11,75);
    //经验条配置
    experienceBar = new QProgressBar(this);
    experienceBar->setMaximum(100);
    experienceBar->setValue(0);
    experienceBar->move(60,100);
    experienceBar->setFixedSize(200,20);
    experienceBar->setFormat(" EXP:0/100");
    experienceBar->setFont(font);
    experienceBar->setOrientation(Qt::Horizontal);

    experienceBar->setStyleSheet(
        "QProgressBar{color:rgb(245,245,245);border-radius: 10px;"
        "background: rgb(0, 0, 0);}"
        "QProgressBar::chunk {border-radius: 10px;"
        "background: rgb(0, 160, 230);}");



    experienceBar->show();

    //绑定经验值与经验条
    connect(&mPlayer,&Player::getExp,[this](){
        if(mPlayer.getPlayerExp() < 100)
        {
            experienceBar->setValue(mPlayer.getPlayerExp());
            experienceBar->setFormat(" EXP:"+QString::number(mPlayer.getPlayerExp())+"/100");
        }
        else
        {
            mPlayer.LevelBeUp();
            emit mPlayer.LevelUp();//发送升级信号

            experienceBar->setValue(mPlayer.getPlayerExp());
            experienceBar->setFormat(" EXP:"+QString::number(mPlayer.getPlayerExp())+"/100");
        }
    });

    //配置等级信息
    LevelLabel = new QLabel(this);
    LevelLabel->move(60,40);
    LevelLabel->setText(" Lv:1");
    LevelLabel->setFixedSize(50,20);
    LevelLabel->setStyleSheet("QLabel{border-radius: 6px;"
                              "background-color: rgb(60, 60, 60);"
                              "color: rgb(255, 255, 255);}");

    LevelLabel->setFont(font);
    connect(&mPlayer,&Player::LevelUp,[this](){
        LevelLabel->setText(" Lv:"+QString::number(mPlayer.getPlayerLevel()));
        //qDebug()<<mPlayer.getPlayerLevel();
        //LevelUPAudioplayer->setSource(QUrl("qrc:/sfx/sounds/effcet_sfx_levelup.ogg"));
        LevelUPAudioplayer->play();
    });

    LevelLabel->show();


    //血量条配置
    HPBar = new QProgressBar(this);
    HPBar->setMaximum(100);
    HPBar->setMaximum(mPlayer.getMaxHP());
    HPBar->setValue(mPlayer.getHP());
    HPBar->move(60,70);
    HPBar->setFixedSize(200,20);
    HPBar->setFormat(" HP:"+QString::number(mPlayer.getHP())+"/"+QString::number(mPlayer.getMaxHP()));
    HPBar->setFont(font);
    HPBar->setOrientation(Qt::Horizontal);

    HPBar->setStyleSheet(
        "QProgressBar{color:rgb(245,245,245);border-radius: 10px;"
        "background: rgb(0, 0, 0);}"
        "QProgressBar::chunk {border-radius: 10px;"
        "background: rgb(240, 40, 40);}");

    HPBar->show();

    //绑定生命值改变与血条变化
    connect(&mPlayer,&Player::LevelUp,[this](){
        resetHPBar();
    });
    connect(this,&GameWidget::isSelected,[this](){
        resetHPBar();
        mPlayer.HPRecoverControl();
    });
    connect(&mPlayer,&Player::isHurt,[this](){
        resetHPBar();
    });


    //细节属性栏配置
    mProperties.setPixmap(QPixmap(":/ui/img/ui/propertiesicons.png"));
    mProperties.setPos(50,310);
    mProperties.setScale(0.7);
    mProperties.setZValue(2);
    mGameScene.addItem(&mProperties);

    HPlabel = new QLabel(this);
    HPRecoverylabel= new QLabel(this);
    HPPlunderlabel= new QLabel(this);
    AttackRatiolabel= new QLabel(this);
    AttackPointlabel= new QLabel(this);
    AttackSpeedlabel= new QLabel(this);
    Defencelabel= new QLabel(this);
    SpeedRatiolabel= new QLabel(this);
    EXPRatiolabel= new QLabel(this);


    //样式表
    QString qssPositive = "QLabel{border-radius: 6px;"
                          "background-color: rgb(60, 60, 60);"
                          "color: rgb(255, 255, 255);}";

    QString qssNegative = "QLabel{border-radius: 6px;"
                          "background-color: rgb(60, 60, 60);"
                          "color: rgb(255, 0, 0);}";

    HPlabel->move(158,325);
    HPlabel->setText("5");
    HPlabel->setFixedSize(30,24);
    HPlabel->setStyleSheet(qssPositive);
    HPlabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    HPlabel->show();

    HPRecoverylabel->move(158,353);
    HPRecoverylabel->setText("0");
    HPRecoverylabel->setFixedSize(30,24);
    HPRecoverylabel->setStyleSheet(qssPositive);
    HPRecoverylabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    HPRecoverylabel->show();

    HPPlunderlabel->move(158,381);
    HPPlunderlabel->setText("0%");
    HPPlunderlabel->setFixedSize(30,24);
    HPPlunderlabel->setStyleSheet(qssPositive);
    HPPlunderlabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    HPPlunderlabel->show();

    AttackRatiolabel->move(158,409);
    AttackRatiolabel->setText("0%");
    AttackRatiolabel->setFixedSize(30,24);
    AttackRatiolabel->setStyleSheet(qssPositive);
    AttackRatiolabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    AttackRatiolabel->show();

    AttackPointlabel->move(158,437);
    AttackPointlabel->setText("1");
    AttackPointlabel->setFixedSize(30,24);
    AttackPointlabel->setStyleSheet(qssPositive);
    AttackPointlabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    AttackPointlabel->show();

    AttackSpeedlabel->move(158,467);
    AttackSpeedlabel->setText("0%");
    AttackSpeedlabel->setFixedSize(30,24);
    AttackSpeedlabel->setStyleSheet(qssPositive);
    AttackSpeedlabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    AttackSpeedlabel->show();

    Defencelabel->move(158,497);
    Defencelabel->setText("0");
    Defencelabel->setFixedSize(30,24);
    Defencelabel->setStyleSheet(qssPositive);
    Defencelabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    Defencelabel->show();

    SpeedRatiolabel->move(158,527);
    SpeedRatiolabel->setText("0%");
    SpeedRatiolabel->setFixedSize(30,24);
    SpeedRatiolabel->setStyleSheet(qssPositive);
    SpeedRatiolabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    SpeedRatiolabel->show();

    EXPRatiolabel->move(158,557);
    EXPRatiolabel->setText("0%");
    EXPRatiolabel->setFixedSize(30,24);
    EXPRatiolabel->setStyleSheet(qssPositive);
    EXPRatiolabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    EXPRatiolabel->show();

    connect(this,&GameWidget::isSelected,[this](){
        isChoosing = 0;
        resetProperties();
    });


}

void GameWidget::resetProperties()
{
    HPlabel->setText(QString::number(mPlayer.getMaxHP()));
    HPRecoverylabel->setText(QString::number(mPlayer.getHPRecovery()));
    HPPlunderlabel->setText(QString::number(mPlayer.getHPPlunder()*100)+"%");
    AttackRatiolabel->setText(QString::number(mPlayer.getAttackRatio()*100)+"%");
    AttackPointlabel->setText(QString::number(mPlayer.getAttackPoint()));
    AttackSpeedlabel->setText(QString::number(mPlayer.getAttackSpeed())+"%");
    Defencelabel->setText(QString::number(mPlayer.getDefence()));
    SpeedRatiolabel->setText(QString::number(mPlayer.getSpeedRatio()*100)+"%");
    EXPRatiolabel->setText(QString::number(mPlayer.getEXPRatio()*100)+"%");
    HPlabel->show();
    HPRecoverylabel->show();
    HPPlunderlabel->show();
    AttackRatiolabel->show();
    AttackPointlabel->show();
    AttackSpeedlabel->show();
    Defencelabel->show();
    SpeedRatiolabel->show();
    EXPRatiolabel->show();
}

//碰撞
void GameWidget::player_enemyCollision()//朱迪碰到怪物
{
    if(mPlayer.isInvincible) return;//判断无敌
    int enemyNum = mEnemyList.size();
    for(int i=0;i<enemyNum;i++)
    {
        if(mPlayer.collidesWithItem(mEnemyList[i]))
        {
            mPlayer.getHurt(mEnemyList[i]->getAttackPoint());
            emit mPlayer.isHurt();
            if(mPlayer.getHP() <= 0)//死亡
            {
                emit mPlayer.isDead();
            }
            mPlayer.isInvincible = 1;
            mPlayer.InvincibleTimer->start(GameDefine::InvincibleTime);


        }
    }
}

void GameWidget::bullet_enemyCollision()//子弹打怪物
{
    //子弹与敌人碰撞  倒序遍历
    for(int i = mBulletList.size()-1; i >= 0; i--)
    {
        Bullet* bullet = mBulletList[i];
        if(!bullet) continue;
        bool bulletRemoved = false;

        for(int j = mEnemyList.size()-1; j >= 0; j--)
        {
            EnemyBase* enemy = mEnemyList[j];
            if(!enemy) continue;

            if(bullet->collidesWithItem(enemy))
            {
                // 移除子弹
                if(!bulletRemoved)
                {
                    mGameScene.removeItem(bullet);
                    bulletRemoved = true;
                }

                emit enemy->isHurt();
                enemy->getHurt(bullet->getAttackPoint());

                if(enemy->getHP() <= 0)
                {
                    emit enemy->isDead();
                    mGameScene.removeItem(enemy);
                    if(enemy != nullptr) enemy->deleteLater();
                    mEnemyList.removeOne(enemy);
                }

                mPlayer.canPlunder();
                resetHPBar();
            }
        }

        // 子弹处理完所有碰撞后移除
        if(bulletRemoved)
        {
            if(bullet != nullptr) bullet->deleteLater();
            mBulletList.removeOne(bullet);
        }
    }
}

void GameWidget::bullet_playerCollision()//敌人子弹打朱迪
{
    if(mPlayer.isInvincible) return;//判断无敌
    int bulletNum = mEnemyBulletList.size();
    for(int i=0;i<bulletNum;i++)
    {
        if(mEnemyBulletList[i]->collidesWithItem(&mPlayer))
        {
            mPlayer.getHurt(mEnemyBulletList[i]->getAttackPoint());
            emit mPlayer.isHurt();
            if(mPlayer.getHP() <= 0)//死亡
            {
                emit mPlayer.isDead();
            }
            mPlayer.isInvincible = 1;
            mPlayer.InvincibleTimer->start(GameDefine::InvincibleTime);

            if (mEnemyBulletList[i] != nullptr) mEnemyBulletList[i]->deleteLater();
            mEnemyBulletList.removeOne(mEnemyBulletList[i]);

            return;

        }
    }
}

void GameWidget::releaseOutBullet()//子弹飞出去清理
{
    for(int i=0;i<mBulletList.size();i++)
    {
        if(mBulletList[i]->getCenterPos().x()>950 || mBulletList[i]->getCenterPos().x()<-50
            || mBulletList[i]->getCenterPos().y()>750 || mBulletList[i]->getCenterPos().y()<-50)
        {
            mGameScene.removeItem(mBulletList[i]);
            if (mBulletList[i] != nullptr) mBulletList[i]->deleteLater();
            mBulletList.removeOne(mBulletList[i]);
            return;
        }
    }
}

void GameWidget::releaseOutEnemyBullet()
{
    for(int i=0;i<mEnemyBulletList.size();i++)
    {
        if(mEnemyBulletList[i]->getCenterPos().x()>1000 || mEnemyBulletList[i]->getCenterPos().x()<-100
            || mEnemyBulletList[i]->getCenterPos().y()>800 || mEnemyBulletList[i]->getCenterPos().y()<-100)
        {
            mGameScene.removeItem(mEnemyBulletList[i]);
            if (mEnemyBulletList[i] != nullptr) mEnemyBulletList[i]->deleteLater();
            mEnemyBulletList.removeOne(mEnemyBulletList[i]);
            return;
        }
    }
}

void GameWidget::getExp()//吸经验球
{
    int expNum = mExpBallList.size();
    for(int i=0;i<expNum;i++)
    {
        if(abs((mExpBallList[i]->getCenterPos()-mPlayer.getCenterPos()).x())<120//小于120个像素直接吸入
            && abs((mExpBallList[i]->getCenterPos()-mPlayer.getCenterPos()).y())<120)
        {
            mExpBallList[i]->expBallMove();
        }
    }
    for(int i=0;i<expNum;i++)
    {
        if(mExpBallList[i]->collidesWithItem(&mPlayer))
        {
            mPlayer.PlayerGetExp(mExpBallList[i]->getVal());
            emit mPlayer.getExp();
            mGameScene.removeItem(mExpBallList[i]);
            if (mExpBallList[i] != nullptr) mExpBallList[i]->deleteLater();
            mExpBallList.removeOne(mExpBallList[i]);
            return;
        }
    }
}
//道具
void GameWidget::triggerItemChoose()
{
    // 防重复弹窗
    if(isChoosing || isStopped) return;

    qDebug() << "triggerItemChoose called, game time:" << gameClock->intValue();

    isChoosing = 1;

    mKeyList.clear();

    // 暂停所有游戏定时器
    playerMoveTimer->stop();
    bulletMoveTimer->stop();
    enemyMoveTimer->stop();
    playerShootTimer->stop();
    playerUpdateTimer->stop();
    standardTimer->stop();

    // 随机两个不同道具
    int idx1 = QRandomGenerator::global()->bounded(0, 10);
    int idx2 = idx1;
    while(idx2 == idx1)
    {
        idx2 = QRandomGenerator::global()->bounded(0, 10);
    }

    if(itemChooseDialog)
    {
        itemChooseDialog->setItems(idx1, idx2);
        itemChooseDialog->move(x() + (width() - itemChooseDialog->width()) / 2,
                               y() + (height() - itemChooseDialog->height()) / 2);
        itemChooseDialog->open();
    }
}

void GameWidget::initItemChooseUI()
{
    // 如果对话框已存在，直接返回
    if(itemChooseDialog != nullptr)
    {
        return;
    }

    // 创建道具选择对话框
    itemChooseDialog = new ItemChoose(this);

    // 连接道具选择信号（只创建一次，持久有效）
    connect(itemChooseDialog, &ItemChoose::itemPicked, this, [this](int idx){
        qDebug() << "Item picked:" << idx;
        mPlayer.getItem(idx);
        resetHPBar();
        emit isSelected();

        isRunning = 1;

        // 恢复键盘焦点，确保 WASD 正常响应
        this->setFocus();
        this->activateWindow();

        // 恢复游戏定时器
        playerMoveTimer->start(GameDefine::GameViewUpdateTime);
        bulletMoveTimer->start(GameDefine::GameViewUpdateTime);
        enemyMoveTimer->start(GameDefine::GameViewUpdateTime);
        playerShootTimer->start(30);
        playerUpdateTimer->start(30);
        standardTimer->start(1000);
    });
}

void GameWidget::hideItemChooseUI()
{
    if(itemChooseDialog)
    {
        itemChooseDialog->hide();
    }
}
//结算积分榜
void GameWidget::showScoreDialog()
{
    int survivalSeconds = GameDefine::GameTime - gameClock->intValue();
    if(survivalSeconds < 0) survivalSeconds = 0;
    int level = mPlayer.getPlayerLevel();

    ScoreManager::GameResult result =
        ScoreManager::Instance()->calculateAndSave(level, survivalSeconds);

    ScoreDialog dialog(this);
    dialog.setData(result, level, survivalSeconds,
                   ScoreManager::Instance()->getBestSurvivalTime(),
                   ScoreManager::Instance()->getHistory());
    dialog.exec();
}