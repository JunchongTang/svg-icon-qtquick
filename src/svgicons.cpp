#include "svgicons.h"

using namespace Qt::StringLiterals;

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
        QString::number(options.value(u"strokeWidth"_s, 2).toDouble()),
        QString::number(options.value(u"absoluteStrokeWidth"_s).toBool()),
        QString::number(options.value(u"mirror"_s).toBool()), QString::fromLatin1(encoded)
    };
    return QUrl(u"image://svgicon/"_s + fields.join(u'/'));
}
