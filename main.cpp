#include "mainwindow.h"

#include <QApplication>
#include <QSettings>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName("HexToJpg");
    QCoreApplication::setApplicationName("hex_to_jpg");

    MainWindow w;
    w.show();
    return QCoreApplication::exec();
}
