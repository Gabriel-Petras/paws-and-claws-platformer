#ifndef CUSTOM_LEVEL_STORAGE_H
#define CUSTOM_LEVEL_STORAGE_H

#include <QString>
#include <QVector>

struct CustomLevelLayer {
    QString name;
    bool visible = true;
    QVector<int> tiles;
};

struct CustomLevel {
    QString id;
    QString name;
    QVector<CustomLevelLayer> layers;
};

class CustomLevelStorage {
public:
    static QString filePath();
    static bool loadAll(QVector<CustomLevel> &levels, QString *errorMessage = nullptr);
    static bool save(const CustomLevel &level, QString *errorMessage = nullptr);
    static bool remove(const QString &levelId, QString *errorMessage = nullptr);
};

#endif
