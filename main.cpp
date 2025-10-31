#include "CCMainWindow.h"
#include "basicwindow.h"
#include "UserLogin.h"
#include "EmotionWindow.h"

#include <QtWidgets/QApplication>
#include <qDebug>
#include <QSqlDatabase>
#include <QSqlQuery>


//#include <QSystemTrayIcon>

int main(int argc, char *argv[])
{
    QCoreApplication::addLibraryPath("D:/sofeware/Qt/6.5.3/msvc2019_64/plugins");

    QApplication app(argc, argv);
   

    //CCMainWindow window;

    //window.show();

   // QObject::connect(&app, &QApplication::lastWindowClosed, &app, &QApplication::quit);


    app.setQuitOnLastWindowClosed(false);

    UserLogin* userlogin = new UserLogin;

    userlogin->show();

    
  

    return app.exec();

}
