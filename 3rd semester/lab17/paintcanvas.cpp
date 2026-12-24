#include "paintcanvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QColorDialog>

PaintCanvas::PaintCanvas(QWidget *parent)
    : QWidget(parent)
{
    // Заливаем начальный холст белым цветом
    canvasImage = QImage(800, 600, QImage::Format_RGB32);
    canvasImage.fill(Qt::white);
}

void PaintCanvas::setBrushStyle(BrushStyle style)
{
    currentStyle = style;
}

void PaintCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.drawImage(0, 0, canvasImage);
}

void PaintCanvas::resizeEvent(QResizeEvent *event)
{
    // Расширяем холст без потери нарисованного при растяжении окна
    if (width() > canvasImage.width() || height() > canvasImage.height()) {
        int newWidth = qMax(width() + 128, canvasImage.width());
        int newHeight = qMax(height() + 128, canvasImage.height());
        QImage newImage(newWidth, newHeight, QImage::Format_RGB32);
        newImage.fill(Qt::white);

        QPainter painter(&newImage);
        painter.drawImage(0, 0, canvasImage);
        canvasImage = newImage;
    }
    QWidget::resizeEvent(event);
}

void PaintCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // Начинаем рисовать при зажатии ЛКМ
        lastPoint = event->pos();
        isDrawing = true;
        drawAt(lastPoint);
    } else if (event->button() == Qt::RightButton) {
        // Щелчок ПКМ открывает диалог выбора цвета пера
        QColor chosenColor = QColorDialog::getColor(penColor, this, "Выберите цвет пера");
        if (chosenColor.isValid()) {
            penColor = chosenColor;
        }
    }
}

void PaintCanvas::mouseMoveEvent(QMouseEvent *event)
{
    // Рисуем только пока зажата ЛКМ
    if ((event->buttons() & Qt::LeftButton) && isDrawing) {
        drawAt(event->pos());
    }
}

void PaintCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isDrawing) {
        drawAt(event->pos());
        isDrawing = false;
    }
}

void PaintCanvas::drawAt(const QPoint &endPoint)
{
    QPainter painter(&canvasImage);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (currentStyle == BrushStyle::Line) {
        // 1. Линия
        painter.setPen(QPen(penColor, penWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(lastPoint, endPoint);
    } else if (currentStyle == BrushStyle::Circle) {
        // 2. Кружки
        painter.setPen(Qt::NoPen);
        painter.setBrush(penColor);
        painter.drawEllipse(endPoint, penWidth, penWidth);
    } else if (currentStyle == BrushStyle::Square) {
        // 3. Квадратики
        painter.setPen(Qt::NoPen);
        painter.setBrush(penColor);
        painter.drawRect(endPoint.x() - penWidth, endPoint.y() - penWidth,
                         penWidth * 2, penWidth * 2);
    }

    lastPoint = endPoint;
    update();
}
