#pragma once

#include <QWidget>
#include "ui_TalkWindow.h"
#include "TalkWindowShell.h"

class TalkWindow : public QWidget
{
	Q_OBJECT

public:
	TalkWindow(QWidget *parent,const QString& uid/*,GroupType groupType*/);
	~TalkWindow();

public:
	void addEmotionImage(int emotionNum);
	void setWindowName(const QString& name);
	QString getTalkId() const;

private slots:
	void onSendBtnClicked(bool);
	void onItemDoubleClicked(QTreeWidgetItem* item, int column);

private:
	void initControl();
	void initGroupTalkStatus();
	int getCompDepID();

	//void initCompanyTalk(); //初始化公司聊天
	//void initPersonalTalk(); //初始化人事群聊
	//void initMarketTalk(); //初始化市场群聊
	//void initDevelopTalk(); //初始化研发部群聊

	void initPtoPTalk(); //初始化个人聊天
	void initTalkWindow();//初始化群聊

	void addPeopleInfo(QTreeWidgetItem* pRootGroupItem,int employeeID); //添加人员信息

private:
	Ui::TalkWindow ui;
	QString m_talkId;
	//GroupType m_groupType;
	bool m_isGroupTalk;//是否为群聊
	QMap<QTreeWidgetItem*, QString> m_groupPeopleMap;   //所有分组人员信息

};

