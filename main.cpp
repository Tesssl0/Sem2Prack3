#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <sstream>
#include "tasks.h"

using namespace std;

void printVector(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << "\n";
}

vector<int> inputVector(const string& prompt) {
    cout << prompt;

    string line;
    getline(cin, line);

    vector<int> result;
    stringstream ss(line);
    int num;

    while (ss >> num) {
        result.push_back(num);
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Ru");

    while (true) {
        // Сначала выбираем задание
        int choice;
        printTasks();
        cin >> choice;
        cin.ignore(); // Очищаем буфер после ввода числа

        // Выход из программы
        if (choice == 0) {
            cout << "Программа завершена.\n";
            break;
        }

        // Получаем информацию о выбранном задании
        auto tasks = getTasks();
        Task selectedTask;
        bool validChoice = false;

        for (const auto& task : tasks) {
            if (task.id == choice) {
                selectedTask = task;
                validChoice = true;
                break;
            }
        }

        if (!validChoice) {
            cout << "Неверный выбор!\n\n";
            continue;
        }

        cout << "\n=== Выбрано задание: " << selectedTask.description << " ===\n";

        // Ввод данных в зависимости от выбранного задания
        vector<int> v, v2;

        cout << "\nВведите элементы основного вектора через пробел: ";
        v = inputVector("");

        if (selectedTask.needsSecondVector) {
            cout << "Введите элементы второго вектора через пробел: ";
            v2 = inputVector("");
        }

        cout << "\nИсходный вектор: ";
        printVector(v);
        if (!v2.empty()) {
            cout << "Второй вектор: ";
            printVector(v2);
        }
        cout << "\n";

        bool shouldContinue = true;

        switch (choice) {
        case 1:
            cout << "Условие задачи: Отсортировать вектор по возрастанию\n";
            sort(v.begin(), v.end());
            break;
        case 2:
            cout << "Условие задачи: Отсортировать вектор по убыванию\n";
            sort(v.begin(), v.end(), greater<int>());
            break;
        case 3:
            cout << "Условие задачи: Проверить, все ли элементы положительные\n";
            cout << "Результат: " << boolalpha << all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n";
            shouldContinue = false;
            break;
        case 4:
            cout << "Условие задачи: Проверить, есть ли отрицательные элементы\n";
            cout << "Результат: " << boolalpha << any_of(v.begin(), v.end(), [](int x) { return x < 0; }) << "\n";
            shouldContinue = false;
            break;
        case 5:
            cout << "Условие задачи: Посчитать количество четных элементов\n";
            cout << "Результат: " << count_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }) << "\n";
            shouldContinue = false;
            break;
        case 6:
            cout << "Условие задачи: Найти минимальный элемент\n";
            cout << "Результат: " << *min_element(v.begin(), v.end()) << "\n";
            shouldContinue = false;
            break;
        case 7:
            cout << "Условие задачи: Найти максимальный элемент\n";
            cout << "Результат: " << *max_element(v.begin(), v.end()) << "\n";
            shouldContinue = false;
            break;
        case 8:
        {
            cout << "Условие задачи: Заменить все отрицательные элементы на 0\n"; 
            int s = 5;
            replace_if(v.begin(), v.end(), [s](int x) { return x < s; }, 0);
            break;
        }
        case 9:
            cout << "Условие задачи: Перемешать элементы в случайном порядке\n";
            shuffle(v.begin(), v.end(), mt19937{ random_device{}() });
            break;
        case 10:
            cout << "Условие задачи: Удалить все нули\n";
            v.erase(remove(v.begin(), v.end(), 0), v.end());
            break;
        case 11:
            cout << "Условие задачи: Удалить дубликаты элементов\n";
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
            break;
        case 12: {
            cout << "Условие задачи: Скопировать все четные элементы в другой вектор\n";
            vector<int> evens;
            copy_if(v.begin(), v.end(), back_inserter(evens), [](int x) { return x % 2 == 0; });
            cout << "Результат: ";
            printVector(evens);
            shouldContinue = false;
            break;
        }
        case 13:
            cout << "Условие задачи: Развернуть элементы вектора\n";
            reverse(v.begin(), v.end());
            break;
        case 14: {
            cout << "Условие задачи: Объединить два отсортированных вектора\n";
            vector<int> v1_sorted = v;
            vector<int> v2_sorted = v2;
            sort(v1_sorted.begin(), v1_sorted.end());
            sort(v2_sorted.begin(), v2_sorted.end());

            vector<int> merged(v1_sorted.size() + v2_sorted.size());
            merge(v1_sorted.begin(), v1_sorted.end(), v2_sorted.begin(), v2_sorted.end(), merged.begin());
            cout << "Результат: ";
            printVector(merged);
            shouldContinue = false;
            break;
        }
        case 15:
            cout << "Условие задачи: Умножить каждый элемент на 2\n";
            transform(v.begin(), v.end(), v.begin(), [](int x) { return x * 2; });
            break;
        case 16:
            cout << "Условие задачи: Проверить, отсортирован ли вектор\n";
            cout << "Результат: " << boolalpha << is_sorted(v.begin(), v.end()) << "\n";
            shouldContinue = false;
            break;
        case 17: {
            cout << "Условие задачи: Найти первый элемент больше 5\n";
            auto it = find_if(v.begin(), v.end(), [](int x) { return x > 5; });
            cout << "Результат: ";
            if (it != v.end()) cout << *it << "\n";
            else cout << "Не найдено\n";
            shouldContinue = false;
            break;
        }
        case 18:
            cout << "Условие задачи: Частично отсортировать первые 3 элемента\n";
            partial_sort(v.begin(), v.begin() + min(3, (int)v.size()), v.end());
            break;
        case 19:
            cout << "Условие задачи: Удалить все нечетные элементы\n";
            v.erase(remove_if(v.begin(), v.end(), [](int x) { return x % 2 != 0; }), v.end());
            break;
        case 20: {
            cout << "Условие задачи: Найти элементы, которых нет во втором векторе\n";
            vector<int> v_sorted = v;
            vector<int> v2_sorted = v2;
            sort(v_sorted.begin(), v_sorted.end());
            sort(v2_sorted.begin(), v2_sorted.end());

            vector<int> diff;
            set_difference(v_sorted.begin(), v_sorted.end(), v2_sorted.begin(), v2_sorted.end(), back_inserter(diff));
            cout << "Результат: ";
            printVector(diff);
            shouldContinue = false;
            break;
        }
        default:
            cout << "Неверный выбор\n";
            shouldContinue = false;
            break;
        }

        if (shouldContinue) {
            cout << "\nВектор после выполнения алгоритма: ";
            printVector(v);
        }

        cout << "\n" << string(50, '=') << "\n\n";
    }

    return 0;
}