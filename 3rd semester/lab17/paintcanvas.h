#ifndef PAINTCANVAS_H
#define PAINTCANVAS_H

#include <QWidget>
#include <QImage>
#include <QPoint>
#include <QColor>

// Cтили пера
enum class BrushStyle {
    Line,
    Circle,
    Square
};

class PaintCanvas : public QWidget
{
    Q_OBJECT
public:
    explicit PaintCanvas(QWidget *parent = nullptr);

    void setBrushStyle(BrushStyle style);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawAt(const QPoint &endPoint);

    QImage canvasImage;               // буфер изображения для рисования
    bool isDrawing = false;           // флаг зажатой левой кнопки мыши
    QPoint lastPoint;                 // последняя координата курсора
    QColor penColor = Qt::blue;       // текущий цвет пера
    int penWidth = 6;                 // толщина линии / радиус фигур
    BrushStyle currentStyle = BrushStyle::Line; // по умолчанию линия
};

#endif // PAINTCANVAS_H
