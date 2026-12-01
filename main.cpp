#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "authManager.h"
#include "searchListModel.h"

int main(int argc, char *argv[])
{
    qputenv("QT_QUICK_CONTROLS_STYLE", "Material");

    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    AuthManager authManager;
    SearchListModel searchModel;

    engine.rootContext()->setContextProperty("authManager", &authManager);
    engine.rootContext()->setContextProperty("searchModel", &searchModel);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("AnimeNotifierMobile", "Main");

    return QGuiApplication::exec();
}