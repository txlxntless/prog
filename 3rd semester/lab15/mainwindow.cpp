#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Задание 1: Начальная настройка
    ui->pushButton->setText("->");


    // Задание 2: Начальная настройка
    // Связываем каждый чекбокс со своим виджетом
    widgetMap[ui->checkBox]   = ui->pushButton_2;
    widgetMap[ui->checkBox_2] = ui->label;
    widgetMap[ui->checkBox_3] = ui->progressBar;

    // Подключаем чекбоксы универсальному слоту
    for (QCheckBox *cb : widgetMap.keys()) {
        connect(cb, &QCheckBox::toggled, this, &MainWindow::toggleWidgetVisibility);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Задание 1: Логика перекидывателя
void MainWindow::on_pushButton_clicked()
{
    if (toRight) {
        ui->lineEdit_2->setText(ui->lineEdit->text());
        ui->lineEdit->clear();
        ui->pushButton->setText("<-");
    } else {
        ui->lineEdit->setText(ui->lineEdit_2->text());
        ui->lineEdit_2->clear();
        ui->pushButton->setText("->");
    }
    toRight = !toRight;
}

// Задание 2: Универсальный обработчик
void MainWindow::toggleWidgetVisibility(bool checked)
{
    // Узнаем, какой именно чекбокс нажали
    QCheckBox *cb = qobject_cast<QCheckBox*>(sender());

    if (cb && widgetMap.contains(cb)) {
        // Показываем (true) или прячем (false) привязанный виджет
        widgetMap[cb]->setVisible(checked);
    }
}
