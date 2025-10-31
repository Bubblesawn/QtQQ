#pragma once

#include <QObject>
#include "TalkWindowShell.h"


class WindowManager  : public QObject
{
	Q_OBJECT

public:
	QWidget* findWindowName(const QString& qsWindowName);
	void deleteWindowName(const QString& qsWindowName);
	void addWindowName(const QString& qsWindowName,QWidget* qWidget);

	static WindowManager* getInstance();
	//添加新的聊天窗口
	TalkWindowShell* getTalkWindowShell();
	void addNewTalkWindow(const QString& uid /*,GroupType grouptype = COMPANY,const QString& strPeople =""*/);
	
	
private:
	TalkWindowShell* m_talkwindowshell;
	QMap<QString, QWidget*> m_windowMap;//所有打开的窗口
	

public:
	WindowManager();
	~WindowManager();
};

