#pragma once

#include <QWidget>
#include "ui_skinWindow.h"
#include "basicwindow.h"

class skinWindow : public BasicWindow
{
	Q_OBJECT

public:
	skinWindow(QWidget *parent = nullptr);
	~skinWindow();

public:
	void initcontrol();

public slots:
    void onShowClose();

private:
	Ui::skinWindow ui;
};

