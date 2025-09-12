#include "skinWindow.h"
#include "QClickLabel.h"
#include "NotifyManager.h"

skinWindow::skinWindow(QWidget *parent)
	: BasicWindow(parent)
{
	ui.setupUi(this);
	loadStyleSheet("SkinWindow");

	setAttribute(Qt::WA_DeleteOnClose);
	initcontrol();

}

skinWindow::~skinWindow()
{}

void skinWindow::initcontrol()
{
	QList<QColor> colorlist{
	QColor(22,154,218),QColor(40,138,221),QColor(49,166,107),QColor(218,67,68),
	QColor(177,199,158),QColor(107,181,92),QColor(89,92,160),QColor(21,156,199),
	QColor(79,169,172),QColor(155,183,154),QColor(128,77,77),QColor(240,188,189)
	};

	for (int row = 0; row < 3; row++)
	{
		for(int column = 0;column<4;column++)
		{
			QClickLabel* label = new QClickLabel(this);
			label->setCursor(Qt::PointingHandCursor);//设置鼠标手型
			connect(label,&QClickLabel::clicked, [row, column, colorlist](){
				NotifyManager::getInstance()->notifyOtherWindowChangeSkin(colorlist[row * 4 + column]);
				});
			label->setFixedSize(84, 84);
			QPalette palette;//调色板
			palette.setColor(QPalette::Window, colorlist.at(row * 4 + column));
			label->setAutoFillBackground(true);
			label->setPalette(palette);

			ui.gridLayout->addWidget(label, row, column);
		}
	}

	connect(ui.sysmin, SIGNAL(clicked(bool)), this, SLOT(onShowMin(bool)));
	connect(ui.sysclose, SIGNAL(clicked()), this, SLOT(onShowClose()));

}

void skinWindow::onShowClose() 
{
	close();
}

