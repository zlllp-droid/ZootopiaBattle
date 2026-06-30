#include "itemchoose.h"
#include "mybutton.h"
#include <QLabel>
#include <QPixmap>
//道具选择
struct ItemInfo
{
    QString name;
    QString desc;
};
static const ItemInfo kItemInfo[10] =
{
    {"胡萝卜笔", "远程攻击距离提升 20%"},
    { "草莓冰棒", "每秒恢复 2 点生命值" },
    { "警用腰带套装", "防御力 +2，移动速度 + 5%" },
    { "ZPD 警徽", "击杀怪物额外获得 10 积分" },
    { "违章罚单", "拾取道具范围扩大 15%" },
    { "警官墨镜", "暴击概率提升 8%" },
    { "动物城特快车票", "技能冷却缩减 12%" },
    { "危险蓝花盆栽", "攻击附带持续毒素伤害" },
    { "甜甜圈礼盒", "所有属性小幅提升 5%" },
    { "备用手铐", "控制敌人持续时间延长 1 秒" }
};

ItemChoose::ItemChoose(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("选择道具");
    setFixedSize(640, 360);
    setModal(true);
    setStyleSheet("QDialog{background-color: rgb(40, 40, 50);}"
                  "QDialog QLabel{font-family: 'Microsoft YaHei';}"
                  "QDialog QToolButton{font-family: 'Microsoft YaHei';}");

    setWindowFlags(Qt::Dialog | Qt::WindowStaysOnTopHint | Qt::CustomizeWindowHint | Qt::WindowTitleHint);

    // 居中显示
    if(parent)
    {
        int x = parent->x() + (parent->width() - width()) / 2;
        int y = parent->y() + (parent->height() - height()) / 2;
        move(x, y);
    }

    tipLabel = new QLabel("请选择一个道具", this);
    tipLabel->setAlignment(Qt::AlignCenter);
    tipLabel->setStyleSheet("QLabel{color: rgb(255, 220, 120);"
                            "font-family: 'Microsoft YaHei'; font-size: 22px; font-weight: bold;}");
    tipLabel->setFixedHeight(40);
    tipLabel->move(0, 20);
    tipLabel->resize(640, 40);

    itemBtn1 = new myButton(this);
    itemBtn1->setFixedSize(160, 160);
    itemBtn1->move(70, 80);
    itemBtn1->setIconSize(QSize(160, 160));
    itemBtn1->setStyleSheet("QToolButton{background-color: rgb(70, 70, 80);"
                            "border: 3px solid rgb(255, 200, 120);"
                            "border-radius: 12px;}"
                            "QToolButton:hover{background-color: rgb(100, 100, 120);}");

    nameLabel1 = new QLabel(this);
    nameLabel1->setAlignment(Qt::AlignCenter);
    nameLabel1->setStyleSheet("QLabel{color: rgb(255, 255, 255);"
                              "font-family: 'Microsoft YaHei'; font-size: 16px; font-weight: bold;}");
    nameLabel1->setFixedSize(180, 24);
    nameLabel1->move(60, 248);

    descLabel1 = new QLabel(this);
    descLabel1->setAlignment(Qt::AlignCenter);
    descLabel1->setStyleSheet("QLabel{color: rgb(180, 230, 180);"
                              "font-family: 'Microsoft YaHei'; font-size: 14px;}");
    descLabel1->setFixedSize(180, 24);
    descLabel1->move(60, 278);

    itemBtn2 = new myButton(this);
    itemBtn2->setFixedSize(160, 160);
    itemBtn2->move(410, 80);
    itemBtn2->setIconSize(QSize(160, 160));
    itemBtn2->setStyleSheet("QToolButton{background-color: rgb(70, 70, 80);"
                            "border: 3px solid rgb(255, 200, 120);"
                            "border-radius: 12px;}"
                            "QToolButton:hover{background-color: rgb(100, 100, 120);}");

    nameLabel2 = new QLabel(this);
    nameLabel2->setAlignment(Qt::AlignCenter);
    nameLabel2->setStyleSheet("QLabel{color: rgb(255, 255, 255);"
                              "font-family: 'Microsoft YaHei'; font-size: 16px; font-weight: bold;}");
    nameLabel2->setFixedSize(180, 24);
    nameLabel2->move(400, 248);

    descLabel2 = new QLabel(this);
    descLabel2->setAlignment(Qt::AlignCenter);
    descLabel2->setStyleSheet("QLabel{color: rgb(180, 230, 180);"
                              "font-family: 'Microsoft YaHei'; font-size: 14px;}");
    descLabel2->setFixedSize(180, 24);
    descLabel2->move(400, 278);

    connect(itemBtn1, &QToolButton::clicked, this, [this](){
        emit itemPicked(mIdx1);
        accept();
    });
    connect(itemBtn2, &QToolButton::clicked, this, [this](){
        emit itemPicked(mIdx2);
        accept();
    });
}

ItemChoose::~ItemChoose() {}

void ItemChoose::setItems(int _idx1, int _idx2)
{
    mIdx1 = _idx1;
    mIdx2 = _idx2;

    itemBtn1->setIcon(QIcon(QString(":/items/img/items/itemicon%1.png").arg(mIdx1)));
    itemBtn2->setIcon(QIcon(QString(":/items/img/items/itemicon%1.png").arg(mIdx2)));

    nameLabel1->setText(kItemInfo[mIdx1].name);
    descLabel1->setText(kItemInfo[mIdx1].desc);
    nameLabel2->setText(kItemInfo[mIdx2].name);
    descLabel2->setText(kItemInfo[mIdx2].desc);
}
