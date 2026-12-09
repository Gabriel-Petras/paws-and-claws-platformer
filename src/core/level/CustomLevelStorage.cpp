#include "CustomLevelStorage.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

namespace {
void setError(QString *errorMessage, const QString &message)
{
    if (errorMessage) {
        *errorMessage = message;
    }
}

QJsonObject toJson(const CustomLevel &level)
{
    QJsonObject levelObject;
    levelObject["id"] = level.id;
    levelObject["name"] = level.name;

    QJsonArray layers;
    for (const CustomLevelLayer &layer : level.layers) {
        QJsonObject layerObject;
        layerObject["name"] = layer.name;
        layerObject["visible"] = layer.visible;

        QJsonArray tiles;
        for (int tile : layer.tiles) {
            tiles.append(tile);
        }
        layerObject["tiles"] = tiles;
        layers.append(layerObject);
    }
    levelObject["layers"] = layers;
    return levelObject;
}

bool writeLevels(const QVector<CustomLevel> &levels, QString *errorMessage)
{
    QJsonArray levelsArray;
    for (const CustomLevel &level : levels) {
        levelsArray.append(toJson(level));
    }
    QJsonObject root;
    root["levels"] = levelsArray;

    const QString path = CustomLevelStorage::filePath();
    const QFileInfo fileInfo(path);
    if (!fileInfo.dir().exists() && !QDir().mkpath(fileInfo.dir().path())) {
        setError(errorMessage, QString("Cannot create custom-level folder: %1").arg(fileInfo.dir().path()));
        return false;
    }

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        setError(errorMessage, QString("Cannot write %1: %2").arg(path, file.errorString()));
        return false;
    }

    const QByteArray json = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (file.write(json) != json.size()) {
        setError(errorMessage, QString("Cannot write %1: %2").arg(path, file.errorString()));
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        setError(errorMessage, QString("Cannot save %1: %2").arg(path, file.errorString()));
        return false;
    }
    return true;
}
}

QString CustomLevelStorage::filePath()
{
    QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (folder.isEmpty()) {
        folder = QDir::currentPath();
    }
    return QDir(folder).filePath("custom_levels.json");
}

bool CustomLevelStorage::loadAll(QVector<CustomLevel> &levels, QString *errorMessage)
{
    levels.clear();
    const QString path = filePath();
    QFile file(path);
    if (!file.exists()) {
        return true;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        setError(errorMessage, QString("Cannot open %1: %2").arg(path, file.errorString()));
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        setError(errorMessage, QString("Cannot parse %1: %2").arg(path, parseError.errorString()));
        return false;
    }

    const QJsonValue levelsValue = document.object().value("levels");
    if (!levelsValue.isArray()) {
        setError(errorMessage, QString("Invalid custom-level data in %1").arg(path));
        return false;
    }

    const QJsonArray levelsArray = levelsValue.toArray();
    for (const QJsonValue &levelValue : levelsArray) {
        if (!levelValue.isObject()) {
            setError(errorMessage, QString("Invalid custom-level entry in %1").arg(path));
            levels.clear();
            return false;
        }

        const QJsonObject levelObject = levelValue.toObject();
        const QJsonValue layersValue = levelObject.value("layers");
        CustomLevel level;
        level.id = levelObject.value("id").toString();
        level.name = levelObject.value("name").toString();
        if (level.id.isEmpty() || level.name.isEmpty() || !layersValue.isArray()) {
            setError(errorMessage, QString("Invalid custom-level entry in %1").arg(path));
            levels.clear();
            return false;
        }

        for (const QJsonValue &layerValue : layersValue.toArray()) {
            if (!layerValue.isObject()) {
                setError(errorMessage, QString("Invalid layer in %1").arg(path));
                levels.clear();
                return false;
            }

            const QJsonObject layerObject = layerValue.toObject();
            const QJsonValue tilesValue = layerObject.value("tiles");
            if (layerObject.value("name").toString().isEmpty() ||
                !layerObject.value("visible").isBool() ||
                !tilesValue.isArray()) {
                setError(errorMessage, QString("Invalid layer in %1").arg(path));
                levels.clear();
                return false;
            }

            CustomLevelLayer layer;
            layer.name = layerObject.value("name").toString();
            layer.visible = layerObject.value("visible").toBool();
            for (const QJsonValue &tileValue : tilesValue.toArray()) {
                const int tile = tileValue.toInt(-1);
                if (tile < 0 || tile > 6) {
                    setError(errorMessage, QString("Invalid tile data in %1").arg(path));
                    levels.clear();
                    return false;
                }
                layer.tiles.append(tile);
            }
            level.layers.append(layer);
        }
        levels.append(level);
    }
    return true;
}

bool CustomLevelStorage::save(const CustomLevel &level, QString *errorMessage)
{
    if (level.id.isEmpty() || level.name.trimmed().isEmpty() || level.layers.isEmpty()) {
        setError(errorMessage, "A custom level must have a name, an ID, and at least one layer.");
        return false;
    }

    QVector<CustomLevel> levels;
    if (!loadAll(levels, errorMessage)) {
        return false;
    }

    bool replaced = false;
    for (CustomLevel &savedLevel : levels) {
        if (savedLevel.id == level.id) {
            savedLevel = level;
            replaced = true;
            break;
        }
    }
    if (!replaced) {
        levels.append(level);
    }

    return writeLevels(levels, errorMessage);
}

bool CustomLevelStorage::remove(const QString &levelId, QString *errorMessage)
{
    if (levelId.isEmpty()) {
        setError(errorMessage, "A custom-level ID is required.");
        return false;
    }

    QVector<CustomLevel> levels;
    if (!loadAll(levels, errorMessage)) {
        return false;
    }

    int levelIndex = -1;
    for (int i = 0; i < levels.size(); ++i) {
        if (levels[i].id == levelId) {
            levelIndex = i;
            break;
        }
    }
    if (levelIndex == -1) {
        setError(errorMessage, "The custom level was not found.");
        return false;
    }

    levels.removeAt(levelIndex);
    return writeLevels(levels, errorMessage);
}
