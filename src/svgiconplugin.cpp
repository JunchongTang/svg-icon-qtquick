#include "svgiconloader.h"

#include <QQmlEngine>
#include <QQmlEngineExtensionPlugin>
#include <QQuickImageProvider>
#include <QPainter>
#include <QSvgRenderer>
#include <QXmlStreamWriter>

using namespace Qt::StringLiterals;

namespace {
class IconImages final : public QQuickImageProvider
{
public:
    IconImages() : QQuickImageProvider(Image) {}

    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override
    {
        const QStringList fields = id.split(u'/');
        if (fields.size() != 8)
            return {};
        const int logical = fields[0].toInt();
        const int width = requestedSize.width() > 0 ? requestedSize.width() : logical;
        const int height = requestedSize.height() > 0 ? requestedSize.height() : logical;
        if (logical <= 0 || width > 4096 || height > 4096)
            return {};
        const QUrl file = QUrl::fromEncoded(QByteArray::fromBase64(fields[7].toLatin1(),
                                                                  QByteArray::Base64UrlEncoding));
        if (!file.isLocalFile() && file.scheme() != u"qrc")
            return {};
        const auto doc = SvgIconLoader::document(file);
        if (doc.value(u"d"_s).toString().isEmpty())
            return {};
        if (size)
            *size = QSize(logical, logical);

        const qreal w = doc.value(u"w"_s).toReal();
        const qreal h = doc.value(u"h"_s).toReal();
        const qreal stroke = fields[4].toDouble() * (fields[5] == u"1" ? qMax(w, h) / logical : 1);
        // Render only normalized paths. Match the two ShapePaths in SvgIcon.qml.
        QByteArray svg;
        QXmlStreamWriter xml(&svg);
        xml.writeStartElement(u"svg"_s);
        xml.writeDefaultNamespace(u"http://www.w3.org/2000/svg"_s);
        xml.writeAttribute(u"viewBox"_s, u"%1 %2 %3 %4"_s.arg(doc.value(u"x"_s).toString(),
            doc.value(u"y"_s).toString(), QString::number(w), QString::number(h)));
        const auto path = [&](QString channel, QString overrideColor) {
            QString d = doc.value(channel).toString();
            if (overrideColor == u"auto" && d.isEmpty())
                return;
            const QColor color = QColor::fromRgba((overrideColor == u"auto" ? fields[1] : overrideColor).toUInt(nullptr, 16));
            if (!color.alpha())
                return;
            xml.writeEmptyElement(u"path"_s);
            xml.writeAttribute(u"d"_s, d.isEmpty() ? doc.value(u"d"_s).toString() : d);
            xml.writeAttribute(channel, color.name());
            xml.writeAttribute(channel + u"-opacity"_s, QString::number(color.alphaF()));
            if (channel == u"stroke") {
                xml.writeAttribute(u"fill"_s, u"none"_s);
                xml.writeAttribute(u"stroke-width"_s, QString::number(stroke));
                xml.writeAttribute(u"stroke-linecap"_s, u"round"_s);
                xml.writeAttribute(u"stroke-linejoin"_s, u"round"_s);
            }
        };
        path(u"fill"_s, fields[3]);
        if (stroke > 0)
            path(u"stroke"_s, fields[2]);
        xml.writeEndElement();

        QSvgRenderer renderer(svg);
        if (!renderer.isValid())
            return {};
        QImage image(width, height, QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::transparent);
        QPainter painter(&image);
        painter.translate(width / 2., height / 2.);
        if (fields[6] == u"1")
            painter.scale(-1, 1);
        const qreal scale = qMin(width / w, height / h);
        renderer.render(&painter, QRectF(-w * scale / 2, -h * scale / 2, w * scale, h * scale));
        return image;
    }
};
}

extern void qml_register_types_SvgIcon();

class SvgIconPlugin final : public QQmlEngineExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlEngineExtensionInterface_iid)
public:
    SvgIconPlugin() { volatile auto registration = &qml_register_types_SvgIcon; Q_UNUSED(registration); }

    void initializeEngine(QQmlEngine *engine, const char *) override
    {
        engine->addImageProvider(u"svgicon"_s, new IconImages);
    }
};

#include "svgiconplugin.moc"
