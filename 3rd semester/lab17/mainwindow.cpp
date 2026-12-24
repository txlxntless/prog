#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Группируем пункты меню, чтобы активным был только один стиль
    styleGroup = new QActionGroup(this);
    styleGroup->addAction(ui->actionLine);
    styleGroup->addAction(ui->actionCircle);
    styleGroup->addAction(ui->actionSquare);
    styleGroup->setExclusive(true);
    ui->actionLine->setChecked(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionLine_triggered()
{
    ui->widget->setBrushStyle(BrushStyle::Line);
}

void MainWindow::on_actionCircle_triggered()
{
    ui->widget->setBrushStyle(BrushStyle::Circle);
}

void MainWindow::on_actionSquare_triggered()
{
    ui->widget->setBrushStyle(BrushStyle::Square);
}
