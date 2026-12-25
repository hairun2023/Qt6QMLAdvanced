#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle("Material");

    QQmlApplicationEngine engine;
    const QUrl url(u"qrc:/AbstractListModel/main.qml"_qs);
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
