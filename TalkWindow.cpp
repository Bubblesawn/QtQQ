#include "TalkWindow.h"
#include "RootContactItem.h"
#include "ContactItem.h"
#include "CommonUtils.h"
#include "WindowManager.h"
#include <QToolTip>
#include <QFile>
#include "EmotionWindow.h"
#include <QMessageBox>
#include <QSqlQueryModel>
#include <QSqlQuery>



TalkWindow::TalkWindow(QWidget* parent, const QString& uid/*, GroupType groupType*/)
	: QWidget(parent),
	m_talkId(uid)
	//m_groupType(groupType)
{
	ui.setupUi(this);
	WindowManager::getInstance()->addWindowName(m_talkId, this);
	setAttribute(Qt::WA_DeleteOnClose);

	initGroupTalkStatus();
	initControl();
}

TalkWindow::~TalkWindow()
{
	WindowManager::getInstance()->deleteWindowName(m_talkId);

}

void TalkWindow::addEmotionImage(int emotionNum)
{
	ui.textEdit->setFocus();
	ui.textEdit->addEmotionUrl(emotionNum);
}

void TalkWindow::setWindowName(const QString& name)
{
	ui.nameLabel->setText(name);
}

QString TalkWindow::getTalkId() const
{
	return m_talkId;
}

void TalkWindow::initControl() 
{
	QList<int> rightWidgetSize;
	rightWidgetSize << 600 << 138;
	ui.bodySplitter->setSizes(rightWidgetSize);

	ui.textEdit->setFontPointSize(10);
	ui.textEdit->setFocus();

	connect(ui.sysmin,SIGNAL(clicked(bool)),parent(),SLOT(onShowMin(bool)));
	connect(ui.sysclose, SIGNAL(clicked(bool)),parent(), SLOT(onShowClose(bool)));
	connect(ui.closeBtn, SIGNAL(clicked(bool)), parent(), SLOT(onShowClose(bool)));

	connect(ui.faceBtn,SIGNAL(clicked(bool)),parent(),SLOT(onEmotionBtnClicked(bool)));
	connect(ui.sendBtn,SIGNAL(clicked(bool)),this, SLOT(onSendBtnClicked(bool)));

	connect(ui.treeWidget,SIGNAL(itemDoubleClicked(QTreeWidgetItem* ,int))
		,this,SLOT(onItemDoubleClicked(QTreeWidgetItem* ,int)));

	if (m_isGroupTalk)
	{
		initTalkWindow();
		
	}
	else
	{
		initPtoPTalk();
	}
	//switch (m_groupType) 
	//{
	//case COMPANY:
	//{
	//	initCompanyTalk();
	//	break;
	//}

	//case PERSONELGROUP: 
	//{
	//	initPersonalTalk();
	//	break;
	//}

	//case MARKETGROUP:
	//{
	//	initMarketTalk();
	//	break;
	//}
	//case DEVELOPMENTGROUP:
	//{
	//	initDevelopTalk();
	//	break;
	//}

	//default:   //一对一聊天
	//{
	//	initPtoPTalk();
	//	break;
	//
	//}

	//}

}
void TalkWindow::initGroupTalkStatus()
{
	QSqlQueryModel sqlDepModel;
	QString strSql = QString("SELECT * FROM tab_department WHERE departmentID = %1").arg(m_talkId);
	sqlDepModel.setQuery(strSql);
	int rows = sqlDepModel.rowCount();
	if(rows == 0)
	{
        m_isGroupTalk = false;
	}
	else
	{
		m_isGroupTalk = true;
	}


}
int TalkWindow::getCompDepID()
{
	QSqlQuery queryDepID(QString("SELECT departmentID FROM tab_department WHERE department_name = '%1'")
					.arg(QString::fromUtf8("公司群")));
	queryDepID.exec();
	queryDepID.next();
	int CompanyID = queryDepID.value(0).toInt();
    return CompanyID;


}
void TalkWindow::onSendBtnClicked(bool)
{
	if(ui.textEdit->toPlainText().isEmpty())
	{
		QToolTip::showText(this->mapToGlobal(QPoint(630,660))
					 ,QString::fromUtf8("发送的信息不能为空！")
					 ,this,QRect(0,0,120,100),2000);
		return;

	}

	 QString html = ui.textEdit->document()->toHtml();

	//文本html如果没有字体就添加 msgFont.txt
	if (!html.contains(".png") && !html.contains("</span>")) 
	{
		QString fontHtml;
		QString text = ui.textEdit->toPlainText();
		QFile file(":/Resources/MainWindow/MsgHtml/msgFont.txt");
		if (file.open(QIODevice::ReadOnly)) 
		{
			fontHtml = file.readAll();
			fontHtml.replace("%1", text);
			file.close();

		}
		else 
		{
			QMessageBox::information(this, QString::fromUtf8("提示"), QString::fromUtf8("文件msgFont.txt 不存在"));
			return;
		}

		if(!html.contains(fontHtml))
		{
			html.replace(text, fontHtml);
		}
	}


	ui.textEdit->clear();
	ui.textEdit->deleteAllEmotionImage();
	ui.msgWidget->appendMsg(html);//收信息窗口添加消息
	
}

void TalkWindow::onItemDoubleClicked(QTreeWidgetItem* item, int column)
{
	bool bisChild = item->data(0, Qt::UserRole).toBool();
	if(bisChild)
	{
		QString strPeopleName = m_groupPeopleMap.value(item);
		WindowManager::getInstance()->addNewTalkWindow(item->data(0,Qt::UserRole+1).toString()/*, PTOP, strPeopleName*/);

	}
}


//void TalkWindow::initCompanyTalk()
//{
//	QTreeWidgetItem* pRootItem = new QTreeWidgetItem();
//	pRootItem->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
//
//	//设置data,0表示是根节点，1表示子节点
//	pRootItem->setData(0,Qt::UserRole,0);
//	RootContactItem* pItemName = new RootContactItem(false, ui.treeWidget);
//
//	ui.treeWidget->setFixedHeight(646);  //shell高度减去shell头部高度
//	int nEmployeeNum = 50;
//	QString qsGroupName = QString::fromUtf8("公司群 %1/%2").arg(0).arg(nEmployeeNum);
//	pItemName->setText(qsGroupName);
//    
//	//插入分组结点
//	ui.treeWidget->addTopLevelItem(pRootItem);
//	ui.treeWidget->setItemWidget(pRootItem, 0, pItemName);
//
//	//展开
//	pRootItem->setExpanded(true);
//	for(int i = 0; i < nEmployeeNum; i++)
//	{
//		addPeopleInfo(pRootItem);
//	}
//
//}
//
//void TalkWindow::initPersonalTalk()
//{
//	QTreeWidgetItem* pRootItem = new QTreeWidgetItem();
//	pRootItem->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
//
//	//设置data,0表示是根节点，1表示子节点
//	pRootItem->setData(0, Qt::UserRole, 0);
//	RootContactItem* pItemName = new RootContactItem(false, ui.treeWidget);
//
//	ui.treeWidget->setFixedHeight(646);  //shell高度减去shell头部高度
//	int nEmployeeNum = 5;
//	QString qsGroupName = QString::fromUtf8("人事部 %1/%2").arg(0).arg(nEmployeeNum);
//	pItemName->setText(qsGroupName);
//
//	//插入分组结点
//	ui.treeWidget->addTopLevelItem(pRootItem);
//	ui.treeWidget->setItemWidget(pRootItem, 0, pItemName);
//
//	//展开
//	pRootItem->setExpanded(true);
//	for (int i = 0; i < nEmployeeNum; i++)
//	{
//		addPeopleInfo(pRootItem);
//	}
//}
//
//void TalkWindow::initMarketTalk()
//{
//	QTreeWidgetItem* pRootItem = new QTreeWidgetItem();
//	pRootItem->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
//
//	//设置data,0表示是根节点，1表示子节点
//	pRootItem->setData(0, Qt::UserRole, 0);
//	RootContactItem* pItemName = new RootContactItem(false, ui.treeWidget);
//
//	ui.treeWidget->setFixedHeight(646);  //shell高度减去shell头部高度
//	int nEmployeeNum = 8;
//	QString qsGroupName = QString::fromUtf8("市场部 %1/%2").arg(0).arg(nEmployeeNum);
//	pItemName->setText(qsGroupName);
//
//	//插入分组结点
//	ui.treeWidget->addTopLevelItem(pRootItem);
//	ui.treeWidget->setItemWidget(pRootItem, 0, pItemName);
//
//	//展开
//	pRootItem->setExpanded(true);
//	for (int i = 0; i < nEmployeeNum; i++)
//	{
//		addPeopleInfo(pRootItem);
//	}
//}
//
//void TalkWindow::initDevelopTalk()
//{
//	QTreeWidgetItem* pRootItem = new QTreeWidgetItem();
//	pRootItem->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
//
//	//设置data,0表示是根节点，1表示子节点
//	pRootItem->setData(0, Qt::UserRole, 0);
//	RootContactItem* pItemName = new RootContactItem(false, ui.treeWidget);
//
//	ui.treeWidget->setFixedHeight(646);  //shell高度减去shell头部高度
//	int nEmployeeNum = 32;
//	QString qsGroupName = QString::fromUtf8("研发部 %1/%2").arg(0).arg(nEmployeeNum);
//	pItemName->setText(qsGroupName);
//
//	//插入分组结点
//	ui.treeWidget->addTopLevelItem(pRootItem);
//	ui.treeWidget->setItemWidget(pRootItem, 0, pItemName);
//
//	//展开
//	pRootItem->setExpanded(true);
//	for (int i = 0; i < nEmployeeNum; i++)
//	{
//		addPeopleInfo(pRootItem);
//	}
//}

void TalkWindow::initPtoPTalk()
{
	QPixmap pixSkin;
	pixSkin.load(":/Resources/MainWindow/skin.png");

	ui.widget->setFixedSize(pixSkin.size());

	QLabel* skinLabel = new QLabel(ui.widget);
	skinLabel->setPixmap(pixSkin);
	skinLabel->setFixedSize(ui.widget->size());
	
}

void TalkWindow::initTalkWindow()
{
	QTreeWidgetItem* pRootItem = new QTreeWidgetItem();
	pRootItem->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
	
	//设置data,0表示是根节点，1表示子节点
	pRootItem->setData(0, Qt::UserRole, 0);
	RootContactItem* pItemName = new RootContactItem(false, ui.treeWidget);
	
	ui.treeWidget->setFixedHeight(646);  //shell高度减去shell头部高度

	//当前聊天的群组名或人名
	QString strGroupName;
	QSqlQuery queryGroupName(QString("SELECT department_name FROM tab_department WHERE departmentID = %1").arg(m_talkId));
    queryGroupName.exec();
	if(queryGroupName.next())
	{
		strGroupName = queryGroupName.value(0).toString();
	}

   
	QSqlQueryModel queryEmployeeModel;
	if(getCompDepID() == m_talkId.toInt())//公司群
	{
		queryEmployeeModel.setQuery("SELECT employeeID FROM tab_employees WHERE status = 1");
	}
	else
	{
		queryEmployeeModel.setQuery(QString::fromUtf8("SELECT employeeID FROM tab_employees WHERE status = 1 AND departmentID						= %1")
							.arg(m_talkId));
	}

	int nEmployeeNum = queryEmployeeModel.rowCount();


	QString qsGroupName = QString::fromUtf8("%1 %2/%3")
		.arg(strGroupName)
		.arg(0)
		.arg(nEmployeeNum);
	pItemName->setText(qsGroupName);
	
	//插入分组结点
	ui.treeWidget->addTopLevelItem(pRootItem);
	ui.treeWidget->setItemWidget(pRootItem, 0, pItemName);
	
	//展开
	pRootItem->setExpanded(true);
	for (int i = 0; i < nEmployeeNum; i++)
	{
		QModelIndex modelIndex = queryEmployeeModel.index(i, 0);
		int employeeID = queryEmployeeModel.data(modelIndex).toInt();

		//添加子节点
		addPeopleInfo(pRootItem,employeeID);
	}

}

void TalkWindow::addPeopleInfo(QTreeWidgetItem* pRootGroupItem,int employeeID)
{
	QTreeWidgetItem* pChild = new QTreeWidgetItem();

	//添加子节点
	pChild->setData(0, Qt::UserRole, 1);//子项数据设为1
	pChild->setData(0, Qt::UserRole + 1, employeeID);
	ContactItem* pContactItem = new ContactItem(ui.treeWidget);
	

	QPixmap pix1;
	pix1.load(":/Resources/MainWindow/head_mask.png");
	
	//获取名、签名、头像
	QString strName, strSign, strPicturePath;
	QSqlQueryModel queryInfoModel;
	queryInfoModel.setQuery(QString("SELECT employee_name,employee_sign,picture FROM tab_employees WHERE employeeID = %1").arg(employeeID));

	QModelIndex nameIndex, signIndex, pictureIndex;
	nameIndex = queryInfoModel.index(0, 0);//行，列
	signIndex = queryInfoModel.index(0, 1);
	pictureIndex = queryInfoModel.index(0, 2);

	strName = queryInfoModel.data(nameIndex).toString();
	strSign = queryInfoModel.data(signIndex).toString();
	strPicturePath = queryInfoModel.data(pictureIndex).toString();


	QImage imageHead;
	imageHead.load(strPicturePath);

	pContactItem->setHeadPixmap(CommonUtils::getRoundImage(QPixmap::fromImage(imageHead), pix1, pContactItem->getHeadLabelSize()));
	pContactItem->setUserName(strName);
	pContactItem->setSignName(strSign);

	pRootGroupItem->addChild(pChild);
	ui.treeWidget->setItemWidget(pChild, 0, pContactItem);

	QString str = pContactItem->getUserName();
	m_groupPeopleMap.insert(pChild, str);                                                              

}