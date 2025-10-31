#include "MsgWebView.h"
#include "TalkWindowShell.h"
#include "WindowManager.h"



#include <QFile>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>
#include <QWebChannel>

MsgHtmlObj::MsgHtmlObj(QObject* parent):QObject(parent)
{
	initHtmlTmpl();
}

void MsgHtmlObj::initHtmlTmpl()
{
	m_msgLHtmlTmpl = getMsgTmplHtml("msgleftTmpl");
	m_msgRHtmlTmpl = getMsgTmplHtml("msgrightTmpl");
}

QString MsgHtmlObj::getMsgTmplHtml(const QString& code)
{
	QFile file(":/Resources/MainWindow/MsgHtml/"+code+".html");
	file.open(QFile::ReadOnly);
	QString strData;
	if (file.isOpen()) 
	{
		strData = QLatin1String(file.readAll());
	}
	else 
	{
		QMessageBox::information(nullptr, "Tips", "Failed to init html!");
		return QString("");
	}

	file.close();
	return strData;
}

MsgWebView::MsgWebView(QWidget *parent)
	: QWebEngineView(parent)
{
	MsgWebPage* page = new MsgWebPage(this);	
	setPage(page);

	QWebChannel* channel = new QWebChannel(this);
	m_msgHtmlObj = new MsgHtmlObj(this);

	channel->registerObject("external", m_msgHtmlObj);
	this->page()->setWebChannel(channel);

	TalkWindowShell* talkWindowShell = WindowManager::getInstance()->getTalkWindowShell();
	connect(this,&MsgWebView::signalSendMsg,talkWindowShell,&TalkWindowShell::updateSendTcpMsg);
	//初始化收信息页面
	this->load(QUrl("qrc:/Resources/MainWindow/MsgHtml/msgTmpl.html"));
}

MsgWebView::~MsgWebView()
{}

void MsgWebView::appendMsg(const QString& html,QString strObj)
{
	QJsonObject msgObj;
	QString qsMsg;
	const QList<QStringList> msgLst = parseHtml(html); //解析html

	int imageNum = 0;
	int msgType = 1;//信息类型：0是表情，1是文本，2是文件
	bool isImageMsg = false;
	QString strData;//055 008 155 三个宽度表示表情



	for (int i = 0;i<msgLst.size();++i) 
	{
		if (msgLst.at(i).at(0) == "img") 
		{
			QString imagePath = msgLst.at(i).at(1);
			QPixmap pixmap;

			//获取表情名称
			QString strEmotionPath = "qrc:/Resources/MainWindow/emotion/";
			int pos = strEmotionPath.size();

			//获取表情名称的位置
			QString  strEmotionName = imagePath.mid(pos);
			strEmotionName.replace(".png", "");

			//根据表情名称的长度设置表情的数据，不足三位补足三位
			int emotionNameL = strEmotionName.size();
			if (emotionNameL == 1)
			{
				strData = strData + "00" + strEmotionName;
			}
			if (emotionNameL == 2)
			{
				strData += strData + "0" + strEmotionName;
			}
			if (emotionNameL == 3)
			{
				strData +=strEmotionName;
			}

			msgType = 0;
			imageNum++;



			if (imagePath.left(3) == "qrc") //如果是qrc资源
			{
				pixmap.load(imagePath.mid(3));
			}
			else
			{
				pixmap.load(imagePath);

			}

		

			//表情图片的html格式组合

			QString imgPath = QString("<img src=\"%1\" width=\"%2\" height=\"%3\"/>")
				.arg(imagePath).arg(pixmap.width()).arg(pixmap.height());
			qsMsg += imgPath;

		
		}
		else if (msgLst.at(i).at(0) == "text")
		{
			qsMsg += msgLst.at(i).at(1);
			strData=qsMsg;
		}
	}
	msgObj.insert("MSG", qsMsg);

	const QString& Msg = QJsonDocument(msgObj).toJson(QJsonDocument::Compact);//将json对象转换为字符串

	if(strObj == "0")//来信息
	{
		this->page()->runJavaScript(QString("appendHtml0%1)").arg(Msg));

		if(isImageMsg)
		{
			strData = QString::number(imageNum)+"image"+strData;
		}

		emit signalSendMsg(strData, msgType);
	}
	else//发信息
	{
		this->page()->runJavaScript(QString("recvHtml1_%1(%2)").arg(strObj).arg(Msg));
	}
	/*this->page()->runJavaScript(QString("appendHtml(%1)").arg(Msg));
    emit signalSendMsg(strData,msgType);*/
}

QList<QStringList> MsgWebView::parseHtml(const QString & html)
{
	QDomDocument doc;
	doc.setContent(html);

	const QDomElement& root = doc.documentElement(); //节点元素
	const QDomNode& node = root.firstChildElement("body"); //第一个子节点
	
	return parseDocNode(node);

}

QList<QStringList> MsgWebView::parseDocNode(const QDomNode& node)
{
	QList<QStringList> attribute;
	const QDomNodeList& list = node.childNodes();//返货左右子节点
	for (int i = 0; i < list.count(); ++i) 
	{

		const QDomNode& node = list.at(i);
		if (node.isElement()) 
		{
			//转换元素
			const QDomElement& element = node.toElement();
			if (element.tagName() == "img")
			{
				QStringList attributeList;
				attributeList << "img" << element.attribute("src");
				attribute << attributeList;
			}
			if (element.tagName() == "span")
			{
				QStringList attributeList;
				attributeList << "text" << element.text();
				attribute << attributeList;
			}
			if (node.hasChildNodes())
			{
				attribute << parseDocNode(node);
			}

		}

	}
	return attribute;
}

bool MsgWebPage::acceptNavigationRequest(const QUrl& url, NavigationType type, bool isMainFrame)
{
	//仅接受qrc:/*.html
	if (url.scheme() == QString("qrc"))//判断url类型
		return true;
	return false;
}
