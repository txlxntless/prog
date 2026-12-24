#ifndef RECTCANVAS_H
#define RECTCANVAS_H

#include <QWidget>
#include <QRect>

class RectCanvas : public QWidget
{
    Q_OBJECT
public:
    explicit RectCanvas(QWidget *parent = nullptr);

    QRect getRect() const;
    void setRect(const QRect &newRect);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QRect currentRect; // единственный прямоугольник на форме
};

#endif // RECTCANVAS_H
