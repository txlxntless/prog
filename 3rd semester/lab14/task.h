#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>

// Чтение чисел из файла в вектор
std::vector<int> readFromFile(const std::string& filename);

// Вывод вектора на экран
void printVector(const std::vector<int>& vec, const std::string& label);

// 1: подсчёт вхождений числа n и вывод его позиций
void task1_findNumber(const std::vector<int>& vec, int n);

// 2: подсчёт чётных, вывод их позиций и вычисление суммы по условию
void task2_evenAnalysis(const std::vector<int>& vec);

// 3: сортировка и вывод исходного и отсортированного векторов
void task3_sortVector(std::vector<int>& vec);

// 4: перестановка первого и последнего элементов
void task4_swapFirstNLast(std::vector<int>& vec);

#endif
