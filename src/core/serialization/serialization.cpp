#include "serialization.h"

#include<QString>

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

    if(object.contains("keybinds")){
        QJsonObject keys = object.value("keybinds").toObject();

        for( auto it = keys.begin(); it != keys.end(); ++it){
            QString keyName = it.value().toString();
            if(!keyName.isEmpty())
                keybinds[it.key()] = keyName;
        }
    }

}

QJsonObject SaveData::toJson() const{
    QJsonObject o;
    return o;
}
void SaveData::fromJson( const QJsonObject& object){}

SerializationManager::SerializationManager(const QString& fileName){

    if (fileName.isEmpty()){
        gameSaveFileName = "savegame.json";
    }
    else gameSaveFileName = fileName;

}
QString SerializationManager::getSaveFilePath() const{ //TODO
    QString str;
    return str;
}
bool SerializationManager::save(const SaveData& data){ //TODO
    return false;
}
bool SerializationManager::load(SaveData& data){ // TODO
    return false;
}


