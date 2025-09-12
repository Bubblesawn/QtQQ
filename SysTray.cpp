#include "SysTray.h"
#include "CustomMenu.h"
#include <QApplication>

SysTray::SysTray(QWidget *parent)
  : QSystemTrayIcon(parent)  // 基类必须先初始化
  , m_parent(parent)         // 成员变量后初始化
{
    initSystemTray();
}

SysTray::~SysTray()
{}

void SysTray::initSystemTray()
{
    setIcon(QIcon(":/Resources/MainWindow/app/logo.ico"));

    show(); // 先显示托盘图标
    setToolTip(QStringLiteral("QtQQ")); // 再设置提示文字

    connect(this, &QSystemTrayIcon::activated,
            this, &SysTray::onIconActivated);
}

void SysTray::addSysTrayMenu()
{
    CustomMenu* customMenu = new CustomMenu(m_parent);
    customMenu->addCustomMenu("onShow",":/Resources/MainWindow/app/logo.png",QStringLiteral("显示"));
    customMenu->addCustomMenu("onQuit",":/Resources/MainWindow/app/page_close_btn_hover.png",QStringLiteral("退出"));

    // 修复后的 connect 语句
    connect(customMenu->getAction("onShow"), &QAction::triggered, [this]() { m_parent->show(); });
    connect(customMenu->getAction("onQuit"), &QAction::triggered, []() {
        QApplication::quit();  // 退出整个应用程序
        });



    customMenu->exec(QCursor::pos());
	delete customMenu; // 使用完后删除菜单，防止内存泄漏
	customMenu = nullptr;
}

void SysTray::onIconActivated(QSystemTrayIcon::ActivationReason reason) 
{
	if (reason == QSystemTrayIcon::Trigger) 
	{
		m_parent->show();
		m_parent->activateWindow();
	}
    else if (reason == QSystemTrayIcon::Context) 
    {
		addSysTrayMenu();
    }
}















