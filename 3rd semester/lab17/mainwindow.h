#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QActionGroup>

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
    void on_actionLine_triggered();
    void on_actionCircle_triggered();
    void on_actionSquare_triggered();

private:
    Ui::MainWindow *ui;
    QActionGroup *styleGroup;
};
#endif // MAINWINDOW_H
