#include <QApplication>
#include "LogParserStudioWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Log Parser Studio");
    app.setOrganizationName("LogParserStudio");
    app.setApplicationVersion("1.0");

    LogParserStudioWindow window;
    window.show();

    return app.exec();
}
