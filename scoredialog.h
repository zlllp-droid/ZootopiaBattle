#ifndef SCOREDIALOG_H
#define SCOREDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QTableWidget>
#include "scoremanager.h"

class myButton;

class ScoreDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ScoreDialog(QWidget *parent = nullptr);
    ~ScoreDialog();

    void setData(const ScoreManager::GameResult& result,
                 int level, int survivalSeconds,
                 int bestSurvivalTime,
                 const QList<ScoreRecord>& history);

private:
    void setupUI();

    QLabel* titleLabel = nullptr;
    QLabel* scoreLabel = nullptr;
    QLabel* gradeLabel = nullptr;
    QLabel* statsLabel = nullptr;
    QLabel* recordLabel = nullptr;
    QLabel* bestTimeLabel = nullptr;
    QTableWidget* historyTable = nullptr;
    myButton* closeBtn = nullptr;
};

#endif // SCOREDIALOG_H
