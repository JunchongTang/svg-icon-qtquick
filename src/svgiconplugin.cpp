#include "svgiconplugin.h"
#include "svgiconimageprovider.h"

#include <QQmlEngine>

using namespace Qt::StringLiterals;

extern void qml_register_types_SvgIcon();

SvgIconPlugin::SvgIconPlugin()
{
    // Keep the generated type registration linked into static builds.
    volatile auto registration = &qml_register_types_SvgIcon;
    Q_UNUSED(registration);
}

void SvgIconPlugin::initializeEngine(QQmlEngine *engine, const char *)
{
    engine->addImageProvider(u"svgicon"_s, new SvgIconImageProvider);
}
