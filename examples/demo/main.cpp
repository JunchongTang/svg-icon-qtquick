#include <QGuiApplication>
#include <QImage>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QTimer>
#include <QtPlugin>
#include <QUrl>

Q_IMPORT_PLUGIN(SvgIconPlugin)

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/SvgIconDemo/Main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    const QByteArray shot = qgetenv("SVGICON_SHOT");
    if (!shot.isEmpty()) {
        auto *win = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
        if (win) {
            QTimer::singleShot(1200, [win, shot]() {
                win->grabWindow().save(QString::fromUtf8(shot));
                QGuiApplication::quit();
            });
        }
    }

    return app.exec();
}
