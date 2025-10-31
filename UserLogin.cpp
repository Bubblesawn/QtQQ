#include "CCMainWindow.h"
#include "UserLogin.h"
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

QString gLoginEmployeeID; //登陆者的账号

UserLogin::UserLogin(QWidget *parent)
	: BasicWindow(parent)
{
	ui.setupUi(this);
	setAttribute(Qt::WA_DeleteOnClose);
	//setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint);
	initTitleBar();
	setTitleBarTitle("",":/Resources/MainWindow/qqlogoclassic.png");
	loadStyleSheet("UserLogin");
	initControl();
}   

UserLogin::~UserLogin()
{
}

void UserLogin::initControl() {
	QLabel* headlabel = new QLabel(this);
	headlabel->setFixedSize(68, 68);
	QPixmap pix(":/Resources/MainWindow/head_mask.png");
	headlabel->setPixmap(getRoundImage(QPixmap(":/Resources/MainWindow/app/logo.ico"),pix,headlabel->size()));
	headlabel->move(width() / 2 - 34, ui.titleWidget->height() - 34);
	connect(ui.loginBtn, &QPushButton::clicked, this, &UserLogin::onLoginBtnClicked);

	if(!connectMySql())
	{
		QMessageBox::information(NULL, QString::fromUtf8("提示")
			,QString::fromUtf8("连接数据库失败！"));
		close();
	}

}

bool UserLogin::connectMySql()
{
	//qputenv("QT_DEBUG_PLUGINS", "1"); //显示所有插件
	//qDebug() << QSqlDatabase::drivers();
	//qDebug() << "Is QMYSQL available?" << QSqlDatabase::isDriverAvailable("QMYSQL");


	QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
	db.setHostName("localhost");
	db.setDatabaseName("qtqq");
	db.setUserName("root");
	db.setPassword("123456");
	db.setPort(3306);
	if(db.open())
	{
		return true;
	}
	else
	{
		qDebug() << "真实错误:" << db.lastError().text();
		return false;
	}

}

bool UserLogin::veryfyAccountCode(bool& isAccountLogin, QString& strAccount)
{
	QString strAccountInput = ui.editUserAccount->text();
	QString strCodeInput = ui.editPassword->text();

	//输入员工号登录(QQ号)`
	QString strSqlCode = QString("SELECT code FROM tab_accounts WHERE employeeID = %1").arg(strAccountInput);
	QSqlQuery queryEmployeeID(strSqlCode);
	queryEmployeeID.exec();

	if (queryEmployeeID.first())//指向结果集第一条
	{
		//数据库中QQ号对应的密码
		QString strCode = queryEmployeeID.value(0).toString();
		if (strCode == strCodeInput)
		{
			gLoginEmployeeID = strAccountInput;
			isAccountLogin = false;
			strAccount = strAccountInput;

			return true;

		}
		else
		{
			return false;
		}

	}
		//账号登陆
		strSqlCode = QString("SELECT code,employeeID FROM tab_accounts WHERE account = '%1'").arg(strAccountInput);
		QSqlQuery queryAccount(strSqlCode);
		queryAccount.exec();

		if (queryAccount.first()) {
			QString strCode = queryAccount.value(0).toString();
			if (strCode == strCodeInput)
			{
				gLoginEmployeeID = queryAccount.value(1).toString();
                isAccountLogin = true;
				strAccount = strAccountInput;
				return true;
			}
			else
			{
				return false;
			}

		}


	return false;
}

void UserLogin::onLoginBtnClicked() {
	bool isAccountLogin;
    QString strAccount;//账号或者员工号
	if(!veryfyAccountCode(isAccountLogin, strAccount))
	{
		QMessageBox::information(NULL, QString::fromUtf8("提示")
			, QString::fromUtf8("您输入的账号或密码有误，请重新输入！"));
		/*ui.editPassword->setText("");
		ui.editUserAccount->setText("");*/
		return;
		
	}

	close();
	CCMainWindow* mainwindow = new CCMainWindow(strAccount,isAccountLogin);
	mainwindow->show();
}

