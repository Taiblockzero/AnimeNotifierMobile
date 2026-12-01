#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "searchListModel.h"

int main(int argc, char *argv[])
{
    // Force the Material style to look closer to mobile while debugging
    qputenv("QT_QUICK_CONTROLS_STYLE", "Material");

    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    SearchListModel searchModel;
    // Expose model directly to QML engine as "searchModel"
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