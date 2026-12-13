#pragma once

#include <QQmlEngineExtensionPlugin>

class SvgIconPlugin final : public QQmlEngineExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlEngineExtensionInterface_iid)

public:
    SvgIconPlugin();
    void initializeEngine(QQmlEngine *engine, const char *uri) override;
};
