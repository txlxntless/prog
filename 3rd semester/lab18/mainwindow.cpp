#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Сохранение координат прямоугольника в файл
void MainWindow::on_pushButton_save_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "Сохранить положение прямоугольника", "", "Текстовые файлы (*.txt);;Все файлы (*)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи!");
        return;
    }

    QRect r = ui->widget->getRect();
    QTextStream out(&file);
    out << r.x() << " " << r.y() << " " << r.width() << " " << r.height() << "\n";
    file.close();
}

// Загрузка координат прямоугольника из файла и перерисовка
void MainWindow::on_pushButton_load_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this, "Загрузить положение прямоугольника", "", "Текстовые файлы (*.txt);;Все файлы (*)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для чтения!");
        return;
    }

    QTextStream in(&file);
    int x = 0, y = 0, w = 0, h = 0;
    in >> x >> y >> w >> h;

    if (in.status() != QTextStream::Ok || w <= 0 || h <= 0) {
        QMessageBox::warning(this, "Ошибка", "Файл поврежден или имеет неверный формат!");
        return;
    }

    ui->widget->setRect(QRect(x, y, w, h));
    file.close();
}
