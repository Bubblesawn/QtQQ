#pragma once

#include <BasicWindow.h>
#include "ui_TalkWindowShell.h"
#include <QMap>
#include <QTcpSocket>

class TalkWindow;
class TalkWindowItem;
class QListWidgetItem;
class EmotionWindow;

const int gtcPort = 6666;

enum GroupType
{
	//SingleChat = 0,//单聊
	//GroupChat = 1,//群聊
	//SystemChat = 2//系统消息
	COMPANY = 0,//公司聊天
	PERSONELGROUP,//人事
	DEVELOPMENTGROUP,//研发
	MARKETGROUP,//市场
	PTOP       //单聊
};

class TalkWindowShell : public BasicWindow
{
	Q_OBJECT

public:
	TalkWindowShell(QWidget *parent = nullptr);
	~TalkWindowShell();

public:
	void addTalkWindow(TalkWindow* talkWindow, TalkWindowItem* talkWindowItem, const QString& uid/*,GroupType grouptype*/);//添加聊天窗口
	void setCurrentWidget(QWidget* widget);//设置当前显示的窗口

	const QMap<QListWidgetItem*, QWidget*>& getTalkWindowItemMap() const;

private:
	void initControl();//初始化控件
	void initTcpScoket();//初始化TCP客户端
	void getEmployeesID(QStringList& employeesList);
		//获取所有的员工的QQ号
	bool createJSFile(QStringList& employeesList);

public slots:
	void onEmotionBtnClicked(bool);//表情按钮点击

	void updateSendTcpMsg(QString& strData, int& msgType,QString fileName = "");//客户端发送TCP消息（数据，数据类型，文件）

private slots:
	void onTalkWindowItemClicked(QListWidgetItem*);//左侧列表点击后执行的槽函数
	void onEmotionItemClicked(int emotionNum);//表情选择后执行的槽函数

	
private:
	Ui::TalkWindowClass ui;
	QMap<QListWidgetItem*, QWidget*> m_talkwindowItemMap;//打开的聊天窗口
	EmotionWindow* m_emotionWindow;//表情窗口
private:
	QTcpSocket * m_tcpClientSocket;//TCP客户端

};

