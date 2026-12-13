#include "svgiconloader.h"

#include <QCache>
#include <QFile>
#include <QMutex>
#include <QRegularExpression>
#include <QStringView>
#include <QXmlStreamReader>

using namespace Qt::StringLiterals;

namespace {

QString num(double v)
{
    return QString::number(v, 'g', 6);
}

double attr(const QXmlStreamAttributes &a, QStringView name, double dflt = 0.0)
{
    if (!a.hasAttribute(name))
        return dflt;
    bool ok = false;
    const double v = a.value(name).toDouble(&ok);
    return ok ? v : dflt;
}

// A subpath whose leading moveto is relative (lowercase m) is absolute when the
// path stands alone, but relative-to-current-point once concatenated with other
// subpaths. Rewrite the leading `m x y` to absolute `M x y`, keeping the rest
// relative via an explicit `l`.
QString normalizeLeadingMoveto(QString d)
{
    d = d.trimmed();
    if (d.isEmpty() || d.at(0) == u'M')
        return d;
    static const QRegularExpression re(
        QStringLiteral("^m\\s*(-?(?:\\d+\\.?\\d*|\\.\\d+))[\\s,]+(-?(?:\\d+\\.?\\d*|\\.\\d+))(.*)$"),
        QRegularExpression::DotMatchesEverythingOption);
    const QRegularExpressionMatch m = re.match(d);
    if (!m.hasMatch())
        return d;
    const QString rest = m.captured(3);
    QString out = u"M"_s + m.captured(1) + u' ' + m.captured(2);
    const QString s = rest.trimmed();
    if (!s.isEmpty() && (s.at(0) == u'-' || s.at(0) == u'.' || s.at(0).isDigit()))
        return out + u'l' + rest;
    return out + rest;
}

QString circleToD(double cx, double cy, double r)
{
    return u"M"_s + num(cx - r) + u' ' + num(cy)
         + u"a"_s + num(r) + u' ' + num(r) + u" 0 1 0 "_s + num(2 * r) + u" 0"_s
         + u"a"_s + num(r) + u' ' + num(r) + u" 0 1 0 "_s + num(-2 * r) + u" 0"_s;
}

QString ellipseToD(double cx, double cy, double rx, double ry)
{
    return u"M"_s + num(cx - rx) + u' ' + num(cy)
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 1 0 "_s + num(2 * rx) + u" 0"_s
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 1 0 "_s + num(-2 * rx) + u" 0"_s;
}

QString rectToD(const QXmlStreamAttributes &a)
{
    const double x = attr(a, u"x"), y = attr(a, u"y");
    const double w = attr(a, u"width"), h = attr(a, u"height");
    double rx = a.hasAttribute(u"rx") ? attr(a, u"rx") : attr(a, u"ry");
    double ry = a.hasAttribute(u"ry") ? attr(a, u"ry") : rx;
    rx = qMin(rx, w / 2);
    ry = qMin(ry, h / 2);
    if (rx <= 0 && ry <= 0)
        return u"M"_s + num(x) + u' ' + num(y) + u"h"_s + num(w) + u"v"_s + num(h) + u"h"_s + num(-w) + u"z"_s;
    return u"M"_s + num(x + rx) + u' ' + num(y)
         + u"h"_s + num(w - 2 * rx)
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 0 1 "_s + num(rx) + u' ' + num(ry)
         + u"v"_s + num(h - 2 * ry)
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 0 1 "_s + num(-rx) + u' ' + num(ry)
         + u"h"_s + num(-(w - 2 * rx))
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 0 1 "_s + num(-rx) + u' ' + num(-ry)
         + u"v"_s + num(-(h - 2 * ry))
         + u"a"_s + num(rx) + u' ' + num(ry) + u" 0 0 1 "_s + num(rx) + u' ' + num(-ry) + u"z"_s;
}

QString pointsToD(const QString &points, bool close)
{
    static const QRegularExpression sep(QStringLiteral("[\\s,]+"));
    const QStringList n = points.trimmed().split(sep, Qt::SkipEmptyParts);
    if (n.size() < 4)
        return {};
    QString d = u"M"_s + n[0] + u' ' + n[1];
    for (int i = 2; i + 1 < n.size(); i += 2)
        d += u"L"_s + n[i] + u' ' + n[i + 1];
    return close ? d + u'Z' : d;
}

QString elementToD(QStringView tag, const QXmlStreamAttributes &a)
{
    if (tag == u"path")
        return normalizeLeadingMoveto(a.value(u"d").toString());
    if (tag == u"circle")
        return circleToD(attr(a, u"cx"), attr(a, u"cy"), attr(a, u"r"));
    if (tag == u"ellipse")
        return ellipseToD(attr(a, u"cx"), attr(a, u"cy"), attr(a, u"rx"), attr(a, u"ry"));
    if (tag == u"rect")
        return rectToD(a);
    if (tag == u"line")
        return u"M"_s + num(attr(a, u"x1")) + u' ' + num(attr(a, u"y1"))
             + u"L"_s + num(attr(a, u"x2")) + u' ' + num(attr(a, u"y2"));
    if (tag == u"polyline")
        return pointsToD(a.value(u"points").toString(), false);
    if (tag == u"polygon")
        return pointsToD(a.value(u"points").toString(), true);
    return {};
}

QString urlToLocalPath(const QUrl &url)
{
    if (url.scheme() == u"qrc")
        return u':' + url.path();
    if (url.isLocalFile())
        return url.toLocalFile();
    if (url.scheme().isEmpty()) {
        const QString s = url.toString();
        return s.startsWith(u":/") ? s : (u':' + s);
    }
    return url.toString();
}

} // namespace

QVariantMap SvgIconLoader::load(const QUrl &source) const
{
    return document(source);
}

QVariantMap SvgIconLoader::document(const QUrl &source)
{
    // QML and asynchronous image requests share immutable geometry only.
    static QMutex mutex;
    static QCache<QUrl, QVariantMap> cache(512);
    QMutexLocker lock(&mutex);
    if (auto cached = cache.object(source))
        return *cached;

    QVariantMap result{{u"d"_s, QString()}, {u"x"_s, 0.0}, {u"y"_s, 0.0},
                       {u"w"_s, 24.0}, {u"h"_s, 24.0}};

    QFile file(urlToLocalPath(source));
    if (!source.isEmpty() && file.open(QIODevice::ReadOnly)) {
        QStringList parts, strokes, fills;
        QString rootFill, rootStroke;
        QXmlStreamReader xml(&file);
        while (!xml.atEnd()) {
            if (xml.readNext() != QXmlStreamReader::StartElement)
                continue;
            const QStringView name = xml.name();
            const QXmlStreamAttributes a = xml.attributes();
            if (name == u"svg") {
                rootFill = a.value(u"fill").toString();
                rootStroke = a.value(u"stroke").toString();
                const auto vb = a.value(u"viewBox").toString().split(
                    QRegularExpression(QStringLiteral("[\\s,]+")), Qt::SkipEmptyParts);
                if (vb.size() == 4 && vb[2].toDouble() > 0 && vb[3].toDouble() > 0) {
                    result[u"x"_s] = vb[0].toDouble();
                    result[u"y"_s] = vb[1].toDouble();
                    result[u"w"_s] = vb[2].toDouble();
                    result[u"h"_s] = vb[3].toDouble();
                }
            } else {
                const QString d = elementToD(name, a);
                if (d.isEmpty())
                    continue;
                const auto paint = [&](QStringView key, const QString &fallback) {
                    return a.hasAttribute(key) ? a.value(key).toString() : fallback;
                };
                const QString fill = paint(u"fill", rootFill);
                const QString stroke = paint(u"stroke", rootStroke);
                // Keep legacy unstyled icons outlined. Explicit paint selects
                // the channels tinted by the caller, including currentColor.
                const bool outline = (stroke.isEmpty() && fill.isEmpty())
                                     || (!stroke.isEmpty() && stroke != u"none");
                const bool solid = !fill.isEmpty() && fill != u"none";
                if (outline || solid)
                    parts << d;
                if (outline)
                    strokes << d;
                if (solid)
                    fills << d;
            }
        }
        if (!xml.hasError()) {
            result[u"d"_s] = parts.join(u' ');
            result[u"stroke"_s] = strokes.join(u' ');
            result[u"fill"_s] = fills.join(u' ');
            cache.insert(source, new QVariantMap(result));
        }
    }

    return result;
}

QUrl SvgIcons::source(const QUrl &file, int size, const QColor &color,
                      const QVariantMap &options) const
{
    if (file.isEmpty() || size <= 0)
        return {};
    const auto rgba = [](QColor value) { return QString::number(value.rgba(), 16); };
    const auto channel = [&](QString key) {
        const auto value = options.value(key).value<QColor>();
        return value.isValid() ? rgba(value) : u"auto"_s;
    };
    // URL-safe path segments keep resource names and colors out of URL fragments.
    const QByteArray encoded = file.toEncoded().toBase64(QByteArray::Base64UrlEncoding
                                                         | QByteArray::OmitTrailingEquals);
    const QStringList fields{
        QString::number(size), rgba(color), channel(u"strokeColor"_s), channel(u"fillColor"_s),
        num(options.value(u"strokeWidth"_s, 2).toDouble()),
        QString::number(options.value(u"absoluteStrokeWidth"_s).toBool()),
        QString::number(options.value(u"mirror"_s).toBool()), QString::fromLatin1(encoded)
    };
    return QUrl(u"image://svgicon/"_s + fields.join(u'/'));
}
