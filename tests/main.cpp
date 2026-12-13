#include <QGuiApplication>
#include <QQuickItem>
#include <QQuickView>
#include <QTimer>
#include <QtPlugin>

Q_IMPORT_PLUGIN(SvgIconPlugin)

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    QQuickView view(QUrl("qrc:/test.qml"));
    if (!view.rootObject())
        return 1;
    view.show();
    QTimer timer;
    bool flipped = false;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        const auto image = view.grabWindow();
        if (image.isNull()) {
            app.exit(1);
            return;
        }
        const int scale = qRound(view.devicePixelRatio());
        if (image.size() != view.size() * scale) {
            qWarning() << "Unexpected capture size" << image.size() << scale;
            app.exit(1);
            return;
        }
        for (int row : {0, 1, 2}) {
            for (int i = 0; i < 5; ++i) {
                const int y = (row * 48 + 24) * scale;
                const bool mirror = (i == 1) != flipped;
                const int center = i < 2 ? 10 : 12;
                const int x = (48 * i + (mirror ? 48 - center : center)) * scale;
                const QColor expected(i == 4 ? "blue" : flipped ? "green" : "red");
                int painted = 0;
                for (int j = 0; j < 48 * scale; ++j)
                    painted += image.pixelColor(i * 48 * scale + j, y) != QColor(Qt::white);
                if (image.pixelColor(x, y) != expected || painted != scale * (i < 2 ? 12 : i == 3 ? 2 : 4)) {
                    qWarning() << "Unexpected pixel" << x << y << image.pixelColor(x, y)
                               << "width" << painted;
                    image.save("failure.png");
                    app.exit(1);
                    return;
                }
            }
        }
        if (flipped)
            app.quit();
        else {
            flipped = true;
            view.rootObject()->setProperty("flipped", true);
        }
    });
    timer.start(250);
    return app.exec();
}
