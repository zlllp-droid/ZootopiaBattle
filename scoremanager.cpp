#include "scoremanager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QDate>
#include <QDebug>
#include <QtMath>
//计算分数等级，本地存储
ScoreManager::ScoreManager() : QObject(nullptr)
{
    loadFromFile();
}

ScoreManager* ScoreManager::instance = nullptr;

QString ScoreManager::getSaveFilePath()
{
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/records.json";
}

int ScoreManager::calculateScore(int survivalSeconds)
{
    // 满分100，基于生存时间占比（游戏总时间150秒）
    int score = qRound(survivalSeconds * 100.0 / 150.0);
    if(score > 100) score = 100;
    if(score < 0) score = 0;
    return score;
}

QString ScoreManager::calculateGrade(int survivalSeconds)
{
    if(survivalSeconds >= 150)      return "S";
    else if(survivalSeconds >= 120) return "A";
    else if(survivalSeconds >= 90)  return "B";
    else if(survivalSeconds >= 60)  return "C";
    else if(survivalSeconds >= 30)  return "D";
    else                            return "E";
}

ScoreManager::GameResult ScoreManager::calculateAndSave(int level, int survivalSeconds)
{
    int score = calculateScore(survivalSeconds);
    QString grade = calculateGrade(survivalSeconds);

    // 判断是否破生存时间纪录
    bool isNewRecord = false;
    if(survivalSeconds > mBestSurvivalTime)
    {
        mBestSurvivalTime = survivalSeconds;
        isNewRecord = true;
    }

    // 创建新记录
    ScoreRecord record;
    record.score = score;
    record.grade = grade;
    record.level = level;
    record.survivalSeconds = survivalSeconds;
    record.date = QDate::currentDate().toString("yyyy-MM-dd");

    // 如果破纪录，独立保存最佳记录的完整信息
    if(isNewRecord)
    {
        mBestRecord = record;
    }

    // 插入到列表头部
    mHistory.insert(0, record);

    // 只保留最多 MAX_HISTORY 条
    while(mHistory.size() > MAX_HISTORY)
    {
        mHistory.removeLast();
    }

    saveToFile();

    return {score, grade, isNewRecord};
}

void ScoreManager::loadFromFile()
{
    QString path = getSaveFilePath();
    QFile file(path);
    if(!file.exists())
    {
        qDebug() << "ScoreManager: No existing records file, starting fresh.";
        return;
    }

    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug() << "ScoreManager: Failed to open records file for reading.";
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if(error.error != QJsonParseError::NoError)
    {
        qDebug() << "ScoreManager: JSON parse error:" << error.errorString();
        return;
    }

    QJsonObject root = doc.object();
    mBestSurvivalTime = root.value("bestSurvivalTime").toInt(0);

    // 加载最佳记录
    QJsonObject bestObj = root.value("bestRecord").toObject();
    if(!bestObj.isEmpty())
    {
        mBestRecord.score = bestObj.value("score").toInt();
        mBestRecord.grade = bestObj.value("grade").toString();
        mBestRecord.level = bestObj.value("level").toInt();
        mBestRecord.survivalSeconds = bestObj.value("survivalSeconds").toInt();
        mBestRecord.date = bestObj.value("date").toString();
    }

    QJsonArray arr = root.value("history").toArray();
    for(const QJsonValue& val : arr)
    {
        QJsonObject obj = val.toObject();
        ScoreRecord rec;
        rec.score = obj.value("score").toInt();
        rec.grade = obj.value("grade").toString();
        rec.level = obj.value("level").toInt();
        rec.survivalSeconds = obj.value("survivalSeconds").toInt();
        rec.date = obj.value("date").toString();
        mHistory.append(rec);
    }

    qDebug() << "ScoreManager: Loaded" << mHistory.size() << "records. Best survival:" << mBestSurvivalTime << "s";
}

void ScoreManager::saveToFile()
{
    QString path = getSaveFilePath();
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly))
    {
        qDebug() << "ScoreManager: Failed to open records file for writing.";
        return;
    }

    QJsonObject root;
    root["bestSurvivalTime"] = mBestSurvivalTime;

    // 独立保存最佳记录
    QJsonObject bestObj;
    bestObj["score"] = mBestRecord.score;
    bestObj["grade"] = mBestRecord.grade;
    bestObj["level"] = mBestRecord.level;
    bestObj["survivalSeconds"] = mBestRecord.survivalSeconds;
    bestObj["date"] = mBestRecord.date;
    root["bestRecord"] = bestObj;

    QJsonArray arr;
    for(const ScoreRecord& rec : mHistory)
    {
        QJsonObject obj;
        obj["score"] = rec.score;
        obj["grade"] = rec.grade;
        obj["level"] = rec.level;
        obj["survivalSeconds"] = rec.survivalSeconds;
        obj["date"] = rec.date;
        arr.append(obj);
    }
    root["history"] = arr;

    QJsonDocument doc(root);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    qDebug() << "ScoreManager: Saved" << mHistory.size() << "records to" << path;
}
