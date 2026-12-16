#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCheckBox>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Задание 1: Перекидыватель слов
    void on_pushButton_clicked();

    // Задание 2: Видимость виджетов
    void toggleWidgetVisibility(bool checked);

private:
    Ui::MainWindow *ui;

    // Переменные для Задания 1
    bool toRight = true; // направление переброса: true = вправо, false = влево

    // Переменные для Задания 2
    QMap<QCheckBox*, QWidget*> widgetMap; // связка "чекбокс и его виджет"
};

#endif // MAINWINDOW_H
