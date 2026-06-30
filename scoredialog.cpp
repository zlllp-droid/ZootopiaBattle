#include "scoredialog.h"
#include "mybutton.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
//对游戏成绩积分表的ui设计
ScoreDialog::ScoreDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("游戏成绩");
    setFixedSize(460, 500);
    setModal(true);
    setStyleSheet("QDialog{background-color: rgb(40, 40, 50);}");

    setWindowFlags(Qt::Dialog | Qt::WindowStaysOnTopHint | Qt::CustomizeWindowHint | Qt::WindowTitleHint);

    if(parent)
    {
        int x = parent->x() + (parent->width() - width()) / 2;
        int y = parent->y() + (parent->height() - height()) / 2;
        move(x, y);
    }

    setupUI();
}

ScoreDialog::~ScoreDialog() {}

void ScoreDialog::setupUI()
{
    // 标题
    titleLabel = new QLabel("📊 本局成绩", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel{color: rgb(255, 220, 120);"
                              "font-family: 'Microsoft YaHei'; font-size: 22px; font-weight: bold;}");
    titleLabel->setFixedHeight(36);
    titleLabel->setGeometry(0, 12, 460, 36);

    // 等级大字
    gradeLabel = new QLabel(this);
    gradeLabel->setAlignment(Qt::AlignCenter);
    gradeLabel->setGeometry(150, 52, 160, 60);

    // 分数
    scoreLabel = new QLabel(this);
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setStyleSheet("QLabel{color: rgb(255, 255, 255);"
                              "font-family: 'Microsoft YaHei'; font-size: 18px;}");
    scoreLabel->setGeometry(0, 112, 460, 28);

    // 统计信息
    statsLabel = new QLabel(this);
    statsLabel->setAlignment(Qt::AlignCenter);
    statsLabel->setStyleSheet("QLabel{color: rgb(180, 200, 220);"
                              "font-family: 'Microsoft YaHei'; font-size: 14px;}");
    statsLabel->setGeometry(0, 142, 460, 30);

    // 破纪录提示
    recordLabel = new QLabel(this);
    recordLabel->setAlignment(Qt::AlignCenter);
    recordLabel->setStyleSheet("QLabel{color: rgb(255, 215, 0);"
                               "background-color: rgba(60, 50, 10, 200);"
                               "border: 2px solid rgb(255, 215, 0);"
                               "border-radius: 8px;"
                               "font-family: 'Microsoft YaHei'; font-size: 16px; font-weight: bold;"
                               "padding: 6px;}");
    recordLabel->setGeometry(60, 178, 340, 36);
    recordLabel->hide();

    // 最佳生存时间
    bestTimeLabel = new QLabel(this);
    bestTimeLabel->setAlignment(Qt::AlignCenter);
    bestTimeLabel->setStyleSheet("QLabel{color: rgb(255, 200, 100);"
                                 "font-family: 'Microsoft YaHei'; font-size: 13px;}");
    bestTimeLabel->setGeometry(0, 218, 460, 22);

    // 历史表格
    historyTable = new QTableWidget(this);
    historyTable->setGeometry(20, 246, 420, 200);
    historyTable->setColumnCount(5);
    historyTable->setHorizontalHeaderLabels({"#","分数","等级","生存(s)","日期"});
    historyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    historyTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    historyTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    historyTable->setSelectionMode(QAbstractItemView::NoSelection);
    historyTable->setFocusPolicy(Qt::NoFocus);
    historyTable->verticalHeader()->setVisible(false);
    historyTable->setStyleSheet(
        "QTableWidget{background-color: rgb(50, 50, 60);"
        "color: rgb(220, 220, 220);"
        "gridline-color: rgb(70, 70, 80);"
        "font-family: 'Microsoft YaHei'; font-size: 12px;}"
        "QHeaderView::section{background-color: rgb(60, 60, 70);"
        "color: rgb(255, 220, 120);"
        "border: 1px solid rgb(80, 80, 90);"
        "padding: 4px;"
        "font-weight: bold;}");

    // 关闭按钮
    closeBtn = new myButton(this);
    closeBtn->setFixedSize(140, 42);
    closeBtn->move(160, 452);
    closeBtn->setText("确 定");
    closeBtn->setStyleSheet("QToolButton{background-color: rgb(70, 70, 90);"
                            "color: rgb(255, 255, 255);"
                            "border: 2px solid rgb(120, 120, 150);"
                            "border-radius: 8px;"
                            "font-family: 'Microsoft YaHei'; font-size: 15px; font-weight: bold;}"
                            "QToolButton:hover{background-color: rgb(100, 100, 130);}");

    connect(closeBtn, &QToolButton::clicked, this, [this](){
        accept();
    });
}

void ScoreDialog::setData(const ScoreManager::GameResult& result,
                          int level, int survivalSeconds,
                          int bestSurvivalTime,
                          const QList<ScoreRecord>& history)
{
    // 本局分数
    scoreLabel->setText(QString("得分: %1 / 100").arg(result.score));

    // 等级颜色
    QString gradeColor;
    if(result.grade == "S") gradeColor = "#FFD700";
    else if(result.grade == "A") gradeColor = "#FF6B6B";
    else if(result.grade == "B") gradeColor = "#4ECDC4";
    else if(result.grade == "C") gradeColor = "#FFE66D";
    else if(result.grade == "D") gradeColor = "#AAAAAA";
    else gradeColor = "#888888";

    gradeLabel->setText(result.grade);
    gradeLabel->setStyleSheet(QString("QLabel{color: %1;"
                                      "font-family: 'Microsoft YaHei'; font-size: 48px; font-weight: bold;}")
                                      .arg(gradeColor));

    // 统计信息
    statsLabel->setText(QString("等级: Lv.%1  |  生存: %2 秒  |  满分: 100")
                        .arg(level).arg(survivalSeconds));

    // 破纪录提示
    if(result.isNewRecord)
    {
        recordLabel->setText(QString("🏆 新纪录！你坚持了最长时间：%1 秒！").arg(survivalSeconds));
        recordLabel->show();
    }
    else
    {
        recordLabel->hide();
    }

    bestTimeLabel->setText(QString("🏅 历史最佳生存时间: %1 秒").arg(bestSurvivalTime));

    // 填充历史表格
    historyTable->setRowCount(history.size());
    for(int i = 0; i < history.size(); i++)
    {
        const ScoreRecord& rec = history[i];

        QTableWidgetItem* rankItem = new QTableWidgetItem(QString::number(i + 1));
        rankItem->setTextAlignment(Qt::AlignCenter);
        historyTable->setItem(i, 0, rankItem);

        QTableWidgetItem* scoreItem = new QTableWidgetItem(QString::number(rec.score));
        scoreItem->setTextAlignment(Qt::AlignCenter);
        historyTable->setItem(i, 1, scoreItem);

        QTableWidgetItem* gradeItem = new QTableWidgetItem(rec.grade);
        gradeItem->setTextAlignment(Qt::AlignCenter);
        if(rec.grade == "S")
            gradeItem->setForeground(QColor("#FFD700"));
        else if(rec.grade == "A")
            gradeItem->setForeground(QColor("#FF6B6B"));
        else if(rec.grade == "B")
            gradeItem->setForeground(QColor("#4ECDC4"));
        else if(rec.grade == "C")
            gradeItem->setForeground(QColor("#FFE66D"));
        historyTable->setItem(i, 2, gradeItem);

        QTableWidgetItem* survivalItem = new QTableWidgetItem(QString::number(rec.survivalSeconds));
        survivalItem->setTextAlignment(Qt::AlignCenter);
        historyTable->setItem(i, 3, survivalItem);

        QTableWidgetItem* dateItem = new QTableWidgetItem(rec.date);
        dateItem->setTextAlignment(Qt::AlignCenter);
        historyTable->setItem(i, 4, dateItem);
    }
}
