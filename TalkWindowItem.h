#pragma once

#include <QWidget>
#include "ui_TalkWindowItem.h"

class TalkWindowItem : public QWidget
{
	Q_OBJECT

public:
	TalkWindowItem(QWidget *parent = nullptr);
	~TalkWindowItem();

	void setHeadPixmap(const QPixmap& pixmap);
	void setMsgLabelContent(const QString& msg);
	QString getMsgLabelText();
private:
	void initControl();//³õÊ¼»¯¿Ø¼þ

signals:
	void signalCloseClicked();

private:
	void enterEvent(QEnterEvent* event);
	void leaveEvent(QEnterEvent* event);
	void resizeEvent(QResizeEvent* event);

private:
	Ui::TalkWindowItemClass ui;
};

