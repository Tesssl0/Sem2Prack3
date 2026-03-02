#ifndef TASKS_H
#define TASKS_H

#include <string>
#include <vector>
#include <iostream>

using namespace std;

struct Task {
    int id;
    string name;
    string description;
    bool needsSecondVector;
};

vector<Task> getTasks() {
    return {
        {1, "sort", "Отсортировать студентов по полученным биткоинам по возрастанию", false},
        {2, "sort descending", "Отсортировать студентов по полученным биткоинам по убыванию", false},
        {3, "all_of >0", "Проверить, все ли студенты сдали летнюю практику", false},
        {4, "any_of <0", "Проверить, есть ли студенты, спящие на паре", false},
        {5, "count_if even", "Посчитать количество студентов с четным количеством кофе", false},
        {6, "min_element", "Найти студента с минимальным количеством долгов", false},
        {7, "max_element", "Найти студента с максимальным количеством пиццы", false},
        {8, "replace_if <0->0", "Заменить все долги на автоматы", false},
        {9, "shuffle", "Перемешать студентов перед экзаменом", false},
        {10, "remove 0", "Отчислить всех безбилетников", false},
        {11, "remove duplicates", "Удалить клонов студента", false},
        {12, "copy_if even", "Скопировать всех студентов с четным ID в группу отличников", false},
        {13, "reverse", "Развернуть очередь за стипендией", false},
        {14, "merge with v2", "Объединить две группы студентов", true},
        {15, "transform *2", "Удвоить всем студентам количество кофе", false},
        {16, "is_sorted", "Проверить, отсортированы ли студенты по росту", false},
        {17, "find_if >5", "Найти первого студента с оценкой выше 5", false},
        {18, "partial_sort first 3", "Выбрать топ-3 студента для олимпиады", false},
        {19, "remove_if odd", "Отчислить всех нечетных студентов", false},
        {20, "set_difference with v2", "Найти студентов, которых нет в списке присутствующих", true}
    };
}

void printTasks() {
    auto tasks = getTasks();
    cout << "Выбирай алгоритм, если осмелишься:\n";
    cout << "0 - Выход из программы\n";
    for (const auto& task : tasks) {
        cout << task.id << " - " << task.name << " (" << task.description << ")";
        if (task.needsSecondVector) cout << " [нужен второй вектор]";
        cout << "\n";
    }
    cout << "Введите номер алгоритма: ";
}

#endif