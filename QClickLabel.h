#pragma once

#include <QLabel>

class QClickLabel  : public QLabel
{
	Q_OBJECT

signals:
	void clicked();

protected:

	void mousePressEvent(QMouseEvent* event);

public:
	QClickLabel(QWidget *parent);
	~QClickLabel();
};

