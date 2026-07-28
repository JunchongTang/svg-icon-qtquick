#pragma once

#include <QHash>
#include <QObject>
#include <QUrl>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

// Reads an icon-style .svg (via QFile, supporting qrc: and file: URLs) and
// reduces its drawable elements to a single SVG path `d` plus its viewBox,
// returned to QML as { d, x, y, w, h }. Results are cached per URL so a grid of
// icons parses each file only once. Aimed at single-layer icon SVGs (Lucide),
// not a general SVG renderer.
class SvgIconLoader : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit SvgIconLoader(QObject *parent = nullptr);

    Q_INVOKABLE QVariantMap load(const QUrl &source);

private:
    QHash<QString, QVariantMap> m_cache;
};
