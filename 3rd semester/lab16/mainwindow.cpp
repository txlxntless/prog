#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QMessageBox>
#include <stack>
#include <cctype>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->lineEdit->setText("0");
    on_checkBox_alg_toggled(false);

    // Подключаем все кнопки к одному слоту
    QList<QPushButton*> symbolButtons = {
        ui->pushButton_0, ui->pushButton_1, ui->pushButton_2, ui->pushButton_3,
        ui->pushButton_4, ui->pushButton_5, ui->pushButton_6, ui->pushButton_7,
        ui->pushButton_8, ui->pushButton_9, ui->pushButton_dot,
        ui->pushButton_open, ui->pushButton_close
    };
    for (QPushButton* btn : symbolButtons) {
        if (btn) connect(btn, &QPushButton::clicked, this, &MainWindow::digitOrSymbolClicked);
    }

    // Подключаем кнопки арифметических операций
    QList<QPushButton*> opButtons = {
        ui->pushButton_add, ui->pushButton_sub,
        ui->pushButton_mul, ui->pushButton_div
    };
    for (QPushButton* btn : opButtons) {
        if (btn) connect(btn, &QPushButton::clicked, this, &MainWindow::operatorClicked);
    }

    // Дизайн в стиле второго фото (светлый экран, серо-синий корпус, сиреневые акценты)
    ui->lineEdit->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    this->setStyleSheet(R"(
        QMainWindow {
            background-color: #444c66;
        }
        QLineEdit {
            background-color: #eef2f9;
            color: #1e2336;
            border: none;
            border-radius: 25px;
            padding: 16px 18px;
            font-size: 28px;
        }
        QCheckBox {
            color: #eef2f9;
            font-size: 13px;
            spacing: 6px;
        }
        QCheckBox::indicator {
            width: 16px;
            height: 16px;
            border-radius: 25px;
            border: 2px solid #8c94a8;
            background-color: #363d54;
        }
        QCheckBox::indicator:checked {
            background-color: #889cf0;
            border-color: #889cf0;
        }
        QPushButton {
            background-color: #8c94a8;
            color: #ffffff;
            border: none;
            border-radius: 25px;
            font-size: 20px;
            font-weight: bold;
            min-height: 48px;
        }
        QPushButton:hover {
            background-color: #9da5b8;
        }
        QPushButton:pressed {
            background-color: #788094;
        }
    )");

    // Верхний ряд вспомогательных кнопок (светло-лавандовые с темным текстом)
    QString topBtnStyle = R"(
        QPushButton {
            background-color: #e4e9f5;
            color: #2b3248;
            border-radius: 25px;
            font-size: 18px;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #f0f4fc; }
        QPushButton:pressed { background-color: #cfd6e8; }
    )";
    QList<QPushButton*> topButtons = {
        ui->pushButton_clear, ui->pushButton_open,
        ui->pushButton_close, ui->pushButton_sign
    };
    for (QPushButton* btn : topButtons) {
        if (btn) btn->setStyleSheet(topBtnStyle);
    }

    // Кнопки операций и равно (мягкий сиренево-синий цвет как в правом столбце на фото)
    QString accentOpStyle = R"(
        QPushButton {
            background-color: #889cf0;
            color: #ffffff;
            border-radius: 25px;
            font-size: 22px;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #9bacf5; }
        QPushButton:pressed { background-color: #7387db; }
    )";
    for (QPushButton* btn : opButtons) {
        if (btn) btn->setStyleSheet(accentOpStyle);
    }
    if (ui->pushButton_eq) {
        ui->pushButton_eq->setStyleSheet(accentOpStyle);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Ввод цифр и символов
void MainWindow::digitOrSymbolClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    QString val = btn->text();

    // В алгебраическом режиме просто дописываем символы в строку
    if (ui->checkBox_alg->isChecked()) {
        if (ui->lineEdit->text() == "0" && val != ".") {
            ui->lineEdit->setText(val);
        } else {
            ui->lineEdit->setText(ui->lineEdit->text() + val);
        }
        return;
    }

    // В обычном режиме скобки не нужны
    if (val == "(" || val == ")") return;

    // Если операция еще не выбрана — вводим первое число
    if (pendingOp.isEmpty()) {
        if (waitingForNewNumber) {
            ui->lineEdit->setText(val == "." ? "0." : val);
            waitingForNewNumber = false;
        } else {
            if (val == "." && ui->lineEdit->text().contains(".")) return;
            if (ui->lineEdit->text() == "0" && val != ".") {
                ui->lineEdit->setText(val);
            } else {
                ui->lineEdit->setText(ui->lineEdit->text() + val);
            }
        }
        return;
    }

    // Если операция уже выбрана (например, на экране "12 + ") — дописываем второе число после знака
    QString prefix = QString::number(firstNum, 'g', 12) + " " + pendingOp + " ";
    if (waitingForNewNumber) {
        ui->lineEdit->setText(prefix + (val == "." ? "0." : val));
        waitingForNewNumber = false;
    } else {
        QString secondPart = ui->lineEdit->text().mid(prefix.length());
        if (val == "." && secondPart.contains(".")) return;
        if (secondPart == "0" && val != ".") {
            ui->lineEdit->setText(prefix + val);
        } else {
            ui->lineEdit->setText(prefix + secondPart + val);
        }
    }
}

// Смена знака (кнопка +/-)
void MainWindow::on_pushButton_sign_clicked()
{
    if (ui->checkBox_alg->isChecked()) {
        ui->lineEdit->setText(ui->lineEdit->text() + "-");
        return;
    }

    if (pendingOp.isEmpty()) {
        double current = ui->lineEdit->text().toDouble();
        ui->lineEdit->setText(QString::number(-current, 'g', 12));
    } else if (!waitingForNewNumber) {
        QString prefix = QString::number(firstNum, 'g', 12) + " " + pendingOp + " ";
        double second = ui->lineEdit->text().mid(prefix.length()).toDouble();
        ui->lineEdit->setText(prefix + QString::number(-second, 'g', 12));
    }
}

// Очистка (кнопка C)
void MainWindow::on_pushButton_clear_clicked()
{
    ui->lineEdit->setText("0");
    firstNum = 0.0;
    pendingOp.clear();
    waitingForNewNumber = true;
}

// Нажатие операции (+, -, *, /)
void MainWindow::operatorClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    QString op = btn->text();

    // В алгебраическом режиме знак операции добавляется к выражению
    if (ui->checkBox_alg->isChecked()) {
        ui->lineEdit->setText(ui->lineEdit->text() + op);
        return;
    }

    // В обычном режиме выполняем предыдущую операцию последовательно и показываем новую
    if (!pendingOp.isEmpty() && !waitingForNewNumber) {
        QString prefix = QString::number(firstNum, 'g', 12) + " " + pendingOp + " ";
        double currentNum = ui->lineEdit->text().mid(prefix.length()).toDouble();

        if (pendingOp == "+") firstNum += currentNum;
        else if (pendingOp == "-") firstNum -= currentNum;
        else if (pendingOp == "*") firstNum *= currentNum;
        else if (pendingOp == "/") {
            if (qFuzzyIsNull(currentNum)) {
                QMessageBox::critical(this, "Ошибка", "Деление на ноль невозможно");
                on_pushButton_clear_clicked();
                return;
            }
            firstNum /= currentNum;
        }
    } else if (pendingOp.isEmpty()) {
        firstNum = ui->lineEdit->text().toDouble();
    }

    pendingOp = op;
    waitingForNewNumber = true;
    ui->lineEdit->setText(QString::number(firstNum, 'g', 12) + " " + pendingOp + " ");
}

// Равно
void MainWindow::on_pushButton_eq_clicked()
{
    // Алгебраический калькулятор
    if (ui->checkBox_alg->isChecked()) {
        std::string expr = ui->lineEdit->text().toStdString();
        std::vector<std::string> tokens = tokenize(expr);
        std::vector<std::string> postfix = toPostfix(tokens);

        bool ok = true;
        QString errMsg;
        double res = evaluatePostfix(postfix, ok, errMsg);

        if (!ok) {
            QMessageBox::critical(this, "Ошибка вычисления", errMsg);
        } else {
            ui->lineEdit->setText(QString::number(res, 'g', 12));
        }
        return;
    }

    // Обычный последовательный калькулятор
    if (pendingOp.isEmpty() || waitingForNewNumber) return;

    QString prefix = QString::number(firstNum, 'g', 12) + " " + pendingOp + " ";
    double secondNum = ui->lineEdit->text().mid(prefix.length()).toDouble();
    double result = 0.0;

    if (pendingOp == "+") result = firstNum + secondNum;
    else if (pendingOp == "-") result = firstNum - secondNum;
    else if (pendingOp == "*") result = firstNum * secondNum;
    else if (pendingOp == "/") {
        if (qFuzzyIsNull(secondNum)) {
            QMessageBox::critical(this, "Ошибка", "Деление на ноль невозможно");
            on_pushButton_clear_clicked();
            return;
        }
        result = firstNum / secondNum;
    }

    ui->lineEdit->setText(QString::number(result, 'g', 12));
    firstNum = result;
    pendingOp.clear();
    waitingForNewNumber = true;
}

// Алгоритм постфиксной записи из лекции
int MainWindow::getPriority(const std::string& op)
{
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0; // для '('
}

std::vector<std::string> MainWindow::tokenize(const std::string& expr)
{
    std::vector<std::string> tokens;
    size_t i = 0;
    while (i < expr.size()) {
        if (std::isspace(static_cast<unsigned char>(expr[i]))) {
            ++i;
            continue;
        }

        // Проверка на унарный минус
        bool isUnaryMinus = (expr[i] == '-') &&
                            (tokens.empty() || tokens.back() == "(" ||
                             tokens.back() == "+" || tokens.back() == "-" ||
                             tokens.back() == "*" || tokens.back() == "/");

        if (std::isdigit(static_cast<unsigned char>(expr[i])) || isUnaryMinus) {
            std::string num;
            if (isUnaryMinus) {
                num.push_back(expr[i++]);
            }
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) {
                num.push_back(expr[i++]);
            }
            tokens.push_back(num);
        } else {
            // Скобки или бинарные операторы +, -, *, /
            tokens.push_back(std::string(1, expr[i++]));
        }
    }
    return tokens;
}

// Перевод из инфиксной формы в постфиксную (слайды 15, 19-20)
std::vector<std::string> MainWindow::toPostfix(const std::vector<std::string>& tokens)
{
    std::vector<std::string> postfix;
    std::stack<std::string> st;

    for (const auto& tok : tokens) {
        if (tok == "(") {
            st.push(tok);
        } else if (tok == ")") {
            while (!st.empty() && st.top() != "(") {
                postfix.push_back(st.top());
                st.pop();
            }
            if (!st.empty()) st.pop(); // удаляем '('
        } else if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            while (!st.empty() && st.top() != "(" && getPriority(tok) <= getPriority(st.top())) {
                postfix.push_back(st.top());
                st.pop();
            }
            st.push(tok);
        } else {
            // Число
            postfix.push_back(tok);
        }
    }

    while (!st.empty()) {
        postfix.push_back(st.top());
        st.pop();
    }
    return postfix;
}

// Вычисление постфиксного выражения (слайды 10-13)
double MainWindow::evaluatePostfix(const std::vector<std::string>& postfix, bool& ok, QString& errMsg)
{
    std::stack<double> st;
    ok = true;

    for (const auto& tok : postfix) {
        if (tok == "+" || tok == "-" || tok == "*" || tok == "/") {
            if (st.size() < 2) {
                ok = false;
                errMsg = "Некорректное выражение";
                return 0.0;
            }
            double op2 = st.top(); st.pop();
            double op1 = st.top(); st.pop();

            if (tok == "+") st.push(op1 + op2);
            else if (tok == "-") st.push(op1 - op2);
            else if (tok == "*") st.push(op1 * op2);
            else if (tok == "/") {
                if (qFuzzyIsNull(op2)) {
                    ok = false;
                    errMsg = "Деление на ноль невозможно";
                    return 0.0;
                }
                st.push(op1 / op2);
            }
        } else {
            try {
                st.push(std::stod(tok));
            } catch (...) {
                ok = false;
                errMsg = "Ошибка разбора числа";
                return 0.0;
            }
        }
    }

    if (st.size() != 1) {
        ok = false;
        errMsg = "Некорректное выражение (проверьте скобки)";
        return 0.0;
    }
    return st.top();
}

// Переключение между обычным и алгебраическим режимами
void MainWindow::on_checkBox_alg_toggled(bool checked)
{
    on_pushButton_clear_clicked(); // сбрасываем экран при смене режима

    // Скобки доступны только в алгебраическом режиме
    ui->pushButton_open->setVisible(checked);
    ui->pushButton_close->setVisible(checked);

    // Меняем подсказку на экране, чтобы режим был сразу виден
    if (checked) {
        ui->lineEdit->setPlaceholderText("Введите выражение");
        ui->lineEdit->clear();
    } else {
        ui->lineEdit->setPlaceholderText("");
        ui->lineEdit->setText("0");
    }
}
