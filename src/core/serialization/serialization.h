#ifndef SERIALIZATION_H
#define SERIALIZATION_H

#include <QString>
#include <QMap>
#include <QJsonObject>
#include <QVector>

struct GameSettings {
    double musicVolume = 0.7;
    double sfxVolume = 0.8;
    QMap<QString,QString> keybinds;

    void setDefaultSettings();
    QJsonObject toJson() const;
    void fromJson( const QJsonObject& object);
};

struct LevelProgress {
    int levelID = 1;
    bool unlocked = false;
    bool completed = false;
    double bestTime = 0.0;
    int collectedItems = 0;
    int totalItems = 0;

    QJsonObject toJson() const;
    void fromJson( const QJsonObject& object);
};

struct SaveData {
    GameSettings settings;
    QVector<LevelProgress> levels;

    void setDefaults(int totalLevels=5);
    QJsonObject toJson() const;
    void fromJson( const QJsonObject& object);
};

class SerializationManager {
public:
    SerializationManager(const QString& fileName = "savegame.json", const QString& testFolder = QString());
    QString getSaveFilePath() const;

    bool save(const SaveData& data);
    bool load(SaveData& data);

    void updateLevelResult(SaveData &data, int levelID, double timeSeconds, int collectedIt);
private:
    QString gameSaveFileName;
    QString testFolder;

};
#endif