#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setText("->");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    if (toRight) {
        // Переносим текст из 1-го поля во 2-е и очищаем 1-е
        ui->lineEdit_2->setText(ui->lineEdit->text());
        ui->lineEdit->clear();
        ui->pushButton->setText("<-");
    } else {
        // Переносим текст из 2-го поля в 1-е и очищаем 2-е
        ui->lineEdit->setText(ui->lineEdit_2->text());
        ui->lineEdit_2->clear();
        ui->pushButton->setText("->");
    }
    toRight = !toRight; // меняем направление на противоположное
}



