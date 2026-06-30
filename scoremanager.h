#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <QObject>
#include <QList>
#include <QString>

struct ScoreRecord
{
    int score;           // 0~100
    QString grade;       // S/A/B/C/D/E
    int level;
    int survivalSeconds;
    QString date;        // yyyy-MM-dd
};

class ScoreManager : public QObject
{
    Q_OBJECT

    ScoreManager();
    static ScoreManager* instance;

public:
    static ScoreManager* Instance()
    {
        if(instance == nullptr)
        {
            return instance = new ScoreManager();
        }
        return instance;
    }

    ~ScoreManager() {}

    struct GameResult
    {
        int score;
        QString grade;
        bool isNewRecord;
    };

    // 计算分数并保存（分数基于生存时间，满分100）
    GameResult calculateAndSave(int level, int survivalSeconds);

    QList<ScoreRecord> getHistory() const { return mHistory; }
    int getBestSurvivalTime() const { return mBestSurvivalTime; }
    ScoreRecord getBestRecord() const { return mBestRecord; }

private:
    int calculateScore(int survivalSeconds);
    QString calculateGrade(int survivalSeconds);

    void loadFromFile();
    void saveToFile();
    QString getSaveFilePath();

    QList<ScoreRecord> mHistory;
    int mBestSurvivalTime = 0;
    ScoreRecord mBestRecord;
    static const int MAX_HISTORY = 10;
};

#endif // SCOREMANAGER_H
