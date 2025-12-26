#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "websocketserver.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    WebSocketServer *server = new WebSocketServer(12345);

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty("webSocketServer", server);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
