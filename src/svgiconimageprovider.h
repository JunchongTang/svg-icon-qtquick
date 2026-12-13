#pragma once

#include <QQuickImageProvider>

class SvgIconImageProvider final : public QQuickImageProvider
{
public:
    SvgIconImageProvider();
    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;
};
