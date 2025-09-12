#include "RootContactItem.h"
#include <QPainter>

RootContactItem::RootContactItem(bool hasArrow, QWidget* parent)
	: QLabel(parent)
	,m_rotation(0)
	,m_hasArrow(hasArrow)
{
	setFixedHeight(32);
	setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

	//属性动画初始化
	m_animation = new QPropertyAnimation(this, "rotation");
	m_animation->setDuration(300); //设置单词动画时长是300毫秒
	m_animation->setEasingCurve(QEasingCurve::InQuad);//动画的缓和曲线的类型t^2从0加速


}

RootContactItem::~RootContactItem()
{}

void RootContactItem::setText(const QString & title)
{
	m_titleText = title;
	update();
}

void RootContactItem::setExpanded(bool expand)
{
	if (expand) 
	{
		m_animation->setEndValue(90); //设箭头旋转90度
	}
	else
	{
		m_animation->setEndValue(0);
	}
	m_animation->start();
}

int RootContactItem::rotation()
{
	return m_rotation;
}

void RootContactItem::setRotation(int rotation)
{
	m_rotation = rotation;
	update();
}

void RootContactItem::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    // 绘制文字
    QFont font;
    font.setPointSize(10);
    painter.setFont(font);
    painter.drawText(24, 0, width() - 24, height(),
        Qt::AlignLeft | Qt::AlignVCenter,
        m_titleText);

    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.save();

    // 绘制箭头
    if (!m_hasArrow)
    {
        QPixmap pixmap(":/Resources/MainWindow/arrow.png");

        if (!pixmap.isNull()) {
            QPixmap temPixmap(pixmap.size());
            temPixmap.fill(Qt::transparent);

            QPainter p(&temPixmap);
            p.setRenderHint(QPainter::SmoothPixmapTransform, true);

            // 平移到中心，再旋转
            p.translate(pixmap.width() / 2, pixmap.height() / 2);
            p.rotate(m_rotation);
            p.drawPixmap(-pixmap.width() / 2, -pixmap.height() / 2, pixmap);

            painter.drawPixmap(6, (height() - pixmap.height()) / 2, temPixmap);
        }

        painter.restore();
       
    }

    QLabel::paintEvent(event);

    // 不再调用 QLabel::paintEvent(event)，避免多余的箭头
    // 如果你还需要 QWidget 的背景样式，可以用下面这一行：
    // QWidget::paintEvent(event);
}


