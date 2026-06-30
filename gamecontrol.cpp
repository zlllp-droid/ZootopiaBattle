/***********************************************************
* 版权所有 (C)2026, 张丹妮 团队
*
* 文件名称： gamecontrol.cpp
* 文件标识：ZootopiaBattle_02_CPP
* 内容摘要：GameControl单例难度控制类实现文件，根据游戏剩余倒计时分三个难度阶段，通过取模运算控制四种怪物的刷新频率、血量、攻击、移速等属性，实现平滑递增的游戏难度曲线。
* 其它说明：本人开发，全局唯一单例，统一管理敌人生成逻辑，降低GameWidget代码耦合度。
* 当前版本： V1.0
* 作   者：张丹妮
* 完成日期： 20260621
**********************************************************/
#include "gamecontrol.h"
#include"gamewidget.h"
//根据剩余时间刷新怪物，以及怪物的血量技能
GameControl::GameControl() {
    setParent(GameWidget::widget);
}

GameControl* GameControl::instance = nullptr;

void GameControl::EnemySummonControl(int _time)
{
    GameTime = _time;

    // 倒计时：120~150秒（开局，最弱）
    if(GameTime > 120)
    {
        for(int i=0;i<QRandomGenerator::global()->bounded(0,2);i++)
            GameWidget::widget->enemySummon(1,0.5,0.5,QRandomGenerator::global()->bounded(5,16),1);
    }
    // 90~120秒（中期，中等）
    else if(GameTime > 90)
    {
        if(GameTime %8 == 0)
        {
            int x = QRandomGenerator::global()->bounded(1,2); // 固定1只
            for(int i=0;i<x;i++)
                GameWidget::widget->enemySummon(2,0.7,0.6,QRandomGenerator::global()->bounded(5,12),1);
        }
        if(GameTime %10 == 1)
            GameWidget::widget->enemySummon(3,0.7,0.6,QRandomGenerator::global()->bounded(5,14),2);
    }
    // 0~90秒（后期，强怪）
    else
    {
        if(GameTime %10 == 0) // 10秒一次
        {
            int x = QRandomGenerator::global()->bounded(1,2);
            for(int i=0;i<x;i++)
                GameWidget::widget->enemySummon(20,8,2,QRandomGenerator::global()->bounded(6,10),2);
        }
        else if(GameTime %12 == 1)
        {
            int x = QRandomGenerator::global()->bounded(1,2);
            for(int i=0;i<x;i++)
                GameWidget::widget->enemySummon(40,20,1.5,QRandomGenerator::global()->bounded(6,10),3);
        }
        else if(GameTime %14 == 2)
        {
            GameWidget::widget->enemySummon(60,1,0.5,QRandomGenerator::global()->bounded(6,10),4);
        }
    }
}