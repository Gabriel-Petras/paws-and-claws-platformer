#include "serialization.h"

#include<QString>
#include<QJsonArray>

#include<QFile>
#include<QStandardPaths>
#include<QDir>

#include<QDebug>

QJsonObject LevelProgress::toJson() const{
    QJsonObject obj;

    obj["levelID"]= levelID;
    obj["unlocked"] = unlocked;
    obj["completed"] = completed;
    obj["bestTime"] = bestTime;
    obj["collectedItems"] = collectedItems;
    obj["totalItems"] = totalItems;

    return obj;
}
void LevelProgress::fromJson( const QJsonObject& object){
    levelID = object.value("levelID").toInt(1);
    unlocked = object.value("unlocked").toBool(false);
    completed = object.value("completed").toBool(false);
    bestTime = object.value("bestTime").toDouble();
    collectedItems = object.value("collectedItems").toInt(0);
    totalItems = object.value("totalItems").toInt(0);
}


void GameSettings::setDefaultSettings(){
    musicVolume = 0.2;
    sfxVolume = 0.2;

    keybinds.clear();
    keybinds["player1_left"] = "A";
    keybinds["player1_right"] = "D";
    keybinds["player1_jump"] = "W";

    keybinds["player2_left"] = "Left";
    keybinds["player2_right"] = "Right";
    keybinds["player2_jump"] = "Up";
}
QJsonObject GameSettings::toJson() const{

    QJsonObject obj;
    obj["musicVolume"] = musicVolume;
    obj["sfxVolume"] = sfxVolume;
    QJsonObject keysObject;
    for(auto it = keybinds.begin(); it != keybinds.end(); ++it)
        keysObject[it.key()] = it.value();
    obj["keybinds"] = keysObject;

    return obj;
}
void GameSettings::fromJson(const QJsonObject& object){
    setDefaultSettings();

    musicVolume = object.value("musicVolume").toDouble(0.2);
    sfxVolume = object.value("sfxVolume").toDouble(0.2);

    if(musicVolume < 0.0) musicVolume = 0.0;
    if(musicVolume > 1.0) musicVolume = 1.0;
    if(sfxVolume < 0.0) sfxVolume = 0.0;
    if(sfxVolume > 1.0) sfxVolume = 1.0;

    if(object.value("keybinds").isObject()){
        QJsonObject keys = object.value("keybinds").toObject();

        for( auto it = keys.begin(); it != keys.end(); ++it){
            QString keyName = it.value().toString();
            if(!keyName.isEmpty())
                keybinds[it.key()] = keyName;
        }
    }

}

void SaveData::setDefaults(int totalLevels){
    settings.setDefaultSettings();
    levels.clear();

    for (int i=1; i<=totalLevels; ++i){
        LevelProgress lvl;
        lvl.levelID = i;
        lvl.bestTime = 0.0;
        lvl.completed = false;
        lvl.unlocked = (i == 1);
        lvl.collectedItems = 0.0;
        lvl.totalItems = 0.0;
        levels.append(lvl);
    }
}
QJsonObject SaveData::toJson() const{
    QJsonObject o;
    o["settings"] = settings.toJson();

    QJsonArray levelsArray;
    for (int i=0; i<levels.size(); ++i){
        levelsArray.append(levels[i].toJson());
    }
    o["levels"] = levelsArray;
    return o;
}
void SaveData::fromJson( const QJsonObject& object){
    if( object.value("settings:").isObject() ){
        settings.fromJson(object.value("settings").toObject());
    }
    else settings.setDefaultSettings();


    levels.clear();
    if ( object.value("levels").isArray() ){
        QJsonArray importLevels = object.value("levels").toArray();
        for( int i=0; i<importLevels.size(); ++i ){
            LevelProgress lvl;
            lvl.fromJson(importLevels[i].toObject());
            levels.append(lvl);
        }

    }
    else setDefaults(5);
}

SerializationManager::SerializationManager(const QString& fileName, const QString& testFolder) {

    if (fileName.isEmpty()){
        gameSaveFileName = "savegame.json";
    }
    else gameSaveFileName = fileName;

}
QString SerializationManager::getSaveFilePath() const{

    QString folder = testFolder;
    if(folder.isEmpty())
        folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if(folder.isEmpty())
        folder = QDir::currentPath();
    return QDir(folder).filePath(gameSaveFileName);
}
bool SerializationManager::save(const SaveData& data){
    QString path = getSaveFilePath();

    QFileInfo fileInfo(path);
    QDir dir = fileInfo.dir();

    if(!dir.exists() && !dir.mkpath(".")){
        qWarning() << "Cant make save folder:" << dir.path();
        return false;
    }

    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        qWarning() << "Cant open save file to write:" << path;
        return false;
    }

    QJsonDocument docu(data.toJson());
    file.write(docu.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}
bool SerializationManager::load(SaveData& data){
    QString path = getSaveFilePath();
    QFile file(path);

    if(!file.exists()){
        data.setDefaults();
        return false;
    }

    if(!file.open(QIODevice::ReadOnly)){
        qWarning() << "Cant read save file:" << path;
        data.setDefaults();
        return false;
    }
    QByteArray rawData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(rawData, &parseError);

    if(parseError.error != QJsonParseError::NoError || !doc.isObject()){
        qWarning() << "Error while reading JSON file: " << parseError.errorString();
        data.setDefaults();
        return false;
    }
    data.fromJson(doc.object());

    return true;
}
void SerializationManager::updateLevelResult(SaveData &data, int levelIndex, double newBestTime, int newCollectedItems){
    int index = -1;
    for(int i=0; i<data.levels.size(); ++i){
        if(levelIndex==data.levels[i].levelID){
            index = i;
            break;
        }
    }

    if(index == -1){
        LevelProgress newLvl;
        newLvl.levelID = levelIndex;
        newLvl.unlocked = true;
        data.levels.append(newLvl);
        index = data.levels.size() -1;
    }

    LevelProgress& current = data.levels[index];
    current.unlocked = true;
    current.completed = true;

    if(newBestTime > 0.0 && newBestTime > current.bestTime){
        current.bestTime = newBestTime;
    }
    if(newCollectedItems > 0 && newCollectedItems > current.collectedItems){
        current.collectedItems = newCollectedItems;
    }

    if (index+1 < data.levels.size())
        data.levels[index+1].unlocked = true;

}


