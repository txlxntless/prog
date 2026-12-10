#include "task.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>

using namespace std;

vector<int> readFromFile(const string& filename) {
    ifstream fin(filename);
    vector<int> data;
    if (!fin.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return data;
    }

    int value;
    while (fin >> value) {
        data.push_back(value);
    }
    fin.close();
    return data;
}

void printVector(const vector<int>& vec, const string& label) {
    cout << label << ": ";
    for (int x : vec) {
        cout << x << " ";
    }
    cout << endl;
}

void task1_findNumber(const vector<int>& vec, int n) {
    cout << "\n>>> Задание 1" << endl;
    // Подсчёт количества вхождений числа n с помощью std::count
    auto occurrences = count(vec.begin(), vec.end(), n);
    cout << "Число " << n << " встречается в наборе: " << occurrences << " раз(а)." << endl;

    if (occurrences > 0) {
        cout << "Позиции (индексы с 0): ";
        auto it = vec.begin();
        // Последовательный поиск всех вхождений с помощью std::find
        while ((it = find(it, vec.end(), n)) != vec.end()) {
            cout << (it - vec.begin()) << " ";
            ++it; // сдвигаем итератор за найденный элемент
        }
        cout << endl;
    }
}

void task2_evenAnalysis(const vector<int>& vec) {
    cout << "\n>>> Задание 2" << endl;
    auto isEven = [](int x) { return x % 2 == 0; };

    // Подсчёт количества чётных элементов с помощью std::count_if
    size_t evenCount = count_if(vec.begin(), vec.end(), isEven);
    size_t oddCount = vec.size() - evenCount;

    cout << "Количество чётных элементов: " << evenCount << endl;
    cout << "Количество нечётных элементов: " << oddCount << endl;

    if (evenCount > 0) {
        cout << "Номера (индексы с 0) чётных элементов: ";
        auto it = vec.begin();
        // Поиск позиций всех чётных элементов с помощью std::find_if
        while ((it = find_if(it, vec.end(), isEven)) != vec.end()) {
            cout << (it - vec.begin()) << " ";
            ++it;
        }
        cout << endl;
    }

    long long sum = 0;
    if (evenCount > oddCount) {
        for (int x : vec) {
            if (isEven(x)) {
                sum += x;
            }
        }
        cout << "Чётных больше, чем нечётных. Сумма чётных элементов: " << sum << endl;
    } else {
        sum = accumulate(vec.begin(), vec.end(), 0LL);
        cout << "Чётных не больше, чем нечётных. Сумма всех элементов: " << sum << endl;
    }
}

void task3_sortVector(vector<int>& vec) {
    cout << "\n>>> Задание 3" << endl;
    vector<int> original = vec; // сохраняем копию исходного вектора

    // Сортировка по возрастанию с помощью std::sort
    sort(vec.begin(), vec.end());

    printVector(original, "Исходный набор данных");
    printVector(vec, "Отсортированный набор данных");
}

void task4_swapFirstNLast(vector<int>& vec) {
    cout << "\n>>> Задание 4" << endl;
    if (vec.size() < 2) {
        cout << "Недостаточно элементов для перестановки." << endl;
        return;
    }

    // Перестановка первого и последнего элементов с помощью std::swap
    swap(vec.front(), vec.back());
    printVector(vec, "Вектор после перестановки первого и последнего элементов");
}
