#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QString>
#include <vector>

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
    // Универсальные слоты для кнопок интерфейса
    void digitOrSymbolClicked();
    void operatorClicked();
    void on_pushButton_sign_clicked();
    void on_pushButton_clear_clicked();
    void on_pushButton_eq_clicked();
    void on_checkBox_alg_toggled(bool checked);

private:
    Ui::MainWindow *ui;

    // Переменные для обычного (последовательного) режима
    double firstNum = 0.0;
    QString pendingOp = "";
    bool waitingForNewNumber = true;

    // Методы для алгебраического режима (из лекции и лабы №5)
    int getPriority(const std::string& op);
    std::vector<std::string> tokenize(const std::string& expr);
    std::vector<std::string> toPostfix(const std::vector<std::string>& tokens);
    double evaluatePostfix(const std::vector<std::string>& postfix, bool& ok, QString& errMsg);
};

#endif // MAINWINDOW_H
