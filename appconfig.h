#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QObject>
#include <QJsonObject>

class AppConfig
{
public:
    static AppConfig& instance();

    bool loadAllConfigs();

    QJsonObject lteBandData;
    QJsonObject lteSsubConf;
    QJsonObject nrBandData;
    QJsonObject nrRbData;

private:
    AppConfig();
    ~AppConfig() = default;
    AppConfig(const AppConfig&) = delete;
    AppConfig& operator=(const AppConfig&) = delete;

    bool loadJson(const QString& path, QJsonObject& target);
};

#endif // APPCONFIG_H