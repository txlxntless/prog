// Задана строка, содержащая скобки " ( , ) , { , }".
// Проверить баланс скобок (для каждой открывающейся
// скобки должна быть закрывающаяся скобка такого же вида)
// (для решения использовать контейнерный класс stack)

#include <iostream>
#include <string>
#include <stack>

int main() {
    std::stack<char> st;
    bool balance = true;
    std::string text;

    // Считываем строку целиком, включая пробелы
    std::getline(std::cin, text);

    for (char symbol : text) {
        if (symbol == '(' || symbol == '{') {
            st.push(symbol);
        } else if (symbol == ')') {
            if (st.empty() || st.top() != '(') {
                balance = false;
                break;
            }
            st.pop();
        } else if (symbol == '}') {
            if (st.empty() || st.top() != '{') {
                balance = false;
                break;
            }
            st.pop();
        }
    }

    // Баланс только если не было ошибок и стек полностью пуст
    if (balance && st.empty()) {
        std::cout << "Есть баланс" << std::endl;
    } else {
        std::cout << "Нет баланса" << std::endl;
    }

    return 0;
}

