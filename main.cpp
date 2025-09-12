#include "CCMainWindow.h"
#include <QtWidgets/QApplication>
#include "UserLogin.h"
#include <qDebug>
#include "basicwindow.h"

#include "skinWindow.h"\

//#include <QSystemTrayIcon>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //CCMainWindow window;

    //window.show();

   // QObject::connect(&app, &QApplication::lastWindowClosed, &app, &QApplication::quit);

    app.setQuitOnLastWindowClosed(false);

    UserLogin* userlogin = new UserLogin;

    userlogin->show();

    
   /* QSystemTrayIcon tray;
    tray.setIcon(QIcon(":/Resources/MainWindow/app/logo.ico"));
    tray.setToolTip("QtQQ - ²âÊÔÌáÊ¾");
    tray.show();*/

   /* skinWindow* skinwindow = new skinWindow;
	skinwindow->show();*/

    return app.exec();

}
