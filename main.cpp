#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "core/models/clienttabsmodel.h"
#include "core/models/requesthistorymodel.h"
#include "core/models/requesthistoryproxymodel.h"
#include "core/transport/unixsocketclient.h"
#include "core/transport/unixsocketserver.h"
#include "core/ui/thememanager.h"

int main(int argc, char *argv[])
{
    QQuickStyle::setStyle(QStringLiteral("Fusion"));

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QGuiApplication app(argc, argv);

    UnixSocketClient unixSocketClient;
    UnixSocketServer unixSocketServer;
    RequestHistoryModel requestHistoryModel;
    RequestHistoryProxyModel requestHistoryProxyModel;
    requestHistoryProxyModel.setSourceHistoryModel(&requestHistoryModel);
    ClientTabsModel clientTabsModel;
    clientTabsModel.setHistoryModel(&requestHistoryModel);
    ThemeManager themeManager;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("unixSocketClient", &unixSocketClient);
    engine.rootContext()->setContextProperty("unixSocketServer", &unixSocketServer);
    engine.rootContext()->setContextProperty("requestHistoryModel", &requestHistoryModel);
    engine.rootContext()->setContextProperty("requestHistoryProxyModel", &requestHistoryProxyModel);
    engine.rootContext()->setContextProperty("clientTabsModel", &clientTabsModel);
    engine.rootContext()->setContextProperty("themeManager", &themeManager);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
