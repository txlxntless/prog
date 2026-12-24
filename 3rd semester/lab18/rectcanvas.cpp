#include "rectcanvas.h"
#include <QPainter>
#include <QMouseEvent>

RectCanvas::RectCanvas(QWidget *parent)
    : QWidget(parent)
{
    // Начальное положение и размер прямоугольника
    currentRect = QRect(60, 60, 120, 70);
}

QRect RectCanvas::getRect() const
{
    return currentRect;
}

void RectCanvas::setRect(const QRect &newRect)
{
    currentRect = newRect;
    update();
}

void RectCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Белый фон области рисования
    painter.fillRect(rect(), Qt::white);

    // Рисуем один прямоугольник
    painter.setPen(QPen(Qt::darkBlue, 2));
    painter.setBrush(QColor(135, 206, 250));
    painter.drawRect(currentRect);
}

void RectCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // Перемещаем прямоугольник так, чтобы его центр оказался в точке клика ЛКМ
        currentRect.moveCenter(event->pos());
        update();
    }
}
