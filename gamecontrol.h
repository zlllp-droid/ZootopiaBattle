/***********************************************************
* 版权所有 (C)2026, 张丹妮 团队
*
* 文件名称： gamecontrol.h
* 文件标识：ZootopiaBattle_02
* 内容摘要：全局单例难度控制类头文件，采用懒汉式单例模式，根据游戏剩余时间划分三档难度，控制不同类型怪物的生成频率与属性。
* 其它说明：本文件由本人开发，隔离怪物生成与难度计算逻辑，降低GameWidget业务复杂度。
* 当前版本： V1.0
* 作   者：张丹妮
* 完成日期： 20260621
**********************************************************/
#ifndef GAMECONTROL_H
#define GAMECONTROL_H

#include<QObject>

class GameControl : public QObject
{
    GameControl();
    static GameControl* instance;
public:
    static GameControl* Instance()
    {
        if(instance == nullptr)
        {
            return instance = new GameControl();
        }
        return instance;
    }

    ~GameControl()
    {
    }

    void EnemySummonControl(int _time);

private:
    int GameTime;

};

#endif // GAMECONTROL_H
