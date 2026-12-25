#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    const QUrl url(u"qrc:/CanvasPureQmlVisual/Main.qml"_qs);
#if QT_VERSION >= QT_VERSION_CHECK(6,4,0)
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
#else
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
        &app, [](QObject *obj, const QUrl &url) {
            if (!obj) {
                qWarning() << "QML load failed:" << url;
                QCoreApplication::exit(-1);
            }
        }, Qt::QueuedConnection);
#endif

    engine.load(url);

    return app.exec();
}
