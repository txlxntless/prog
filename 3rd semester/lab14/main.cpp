#include "task.h"
#include <iostream>

using namespace std;

int main() {
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");

    const string filename = "input.txt";
    vector<int> numbers = readFromFile(filename);

    if (numbers.empty()) {
        cout << "Вектор пуст. Проверьте наличие и содержимое файла " << filename << endl;
        return 1;
    }

    printVector(numbers, "Загруженный вектор");

    int n;
    cout << "\nВведите число n для поиска: ";
    cin >> n;

    task1_findNumber(numbers, n);
    task2_evenAnalysis(numbers);
    task3_sortVector(numbers);
    task4_swapFirstNLast(numbers);

    return 0;
}
