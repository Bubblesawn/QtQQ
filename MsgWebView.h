#pragma once

#include <QWebEngineView>
#include <QDomNode>

class MsgHtmlObj : public QObject
{
	Q_OBJECT

	Q_PROPERTY(QString msgLHtmlTmpl MEMBER m_msgLHtmlTmpl NOTIFY signalMsgHtml)
	Q_PROPERTY(QString msgRHtmlTmpl MEMBER m_msgRHtmlTmpl NOTIFY signalMsgHtml)

public:
	MsgHtmlObj(QObject* parent);

signals:
	void signalMsgHtml(const QString& html);



private:
	void initHtmlTmpl();//初始化聊天消息网页
	QString getMsgTmplHtml(const QString& code);




private:
	QString m_msgLHtmlTmpl;//发来的消息
	QString m_msgRHtmlTmpl;//发出的消息


};

class MsgWebPage :public QWebEnginePage
{
	Q_OBJECT
public:
	MsgWebPage(QObject* parent = nullptr) :QWebEnginePage(parent) {}

protected:
	bool acceptNavigationRequest(const QUrl& url, NavigationType type, bool isMainFrame) override;
};

//QWebEngineView用于显示网页内容
class MsgWebView  : public QWebEngineView
{
	Q_OBJECT

public:
	MsgWebView(QWidget *parent);
	~MsgWebView();//external
	void appendMsg(const QString& html,QString strObj ="0");//指定网页中的对象

private:
	QList<QStringList> parseHtml(const QString& html);//解析html
	//Qt中所有的DOM节点 （属性、说明、文本等）等都可以用QDMNode类来表示
	QList<QStringList> parseDocNode(const QDomNode& node);//解析节点

signals:
	void signalSendMsg(QString& strData, int& msgType, QString sFile = "");

private:
	MsgHtmlObj* m_msgHtmlObj;

};

