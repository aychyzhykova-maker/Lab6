#include <iostream>
#include <string>
#include <limits>
#ifdef _WIN32
#include <windows.h>   // для коректного виведення кирилиці в консолі Windows
#endif
 
using namespace std;
 
const int N = 50;      // максимальний розмір масиву
const int N_MIN = 2;   // мінімальний розмір масиву
 
// ------------------------------------------------------------
// Допоміжні функції введення з перевіркою коректності
// ------------------------------------------------------------
 
// Очищення потоку введення після помилки
void clear_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
 
// Введення цілого числа в діапазоні [lo, hi]
int input_int_range(const string& prompt, int lo, int hi) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < lo || value > hi) {
            clear_input();
            cout << "Помилка! Введіть ціле число від " << lo
                 << " до " << hi << "!" << endl;
        } else {
            return value;
        }
    }
}
 
// Введення ненульового цілого числа
int input_nonzero_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value == 0) {
            clear_input();
            cout << "Помилка! Введіть ціле число, відмінне від 0!" << endl;
        } else {
            return value;
        }
    }
}
 
// Введення дійсного числа
double input_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            clear_input();
            cout << "Помилка! Введіть дійсне число!" << endl;
        } else {
            return value;
        }
    }
}
 
// ------------------------------------------------------------
// Функції введення / виведення масивів
// ------------------------------------------------------------
 
// Введення масиву ненульових цілих чисел
void input_nonzero_array(int in_arr[N], int& in_n) {
    in_n = input_int_range("Кількість елементів (2..50): ", N_MIN, N);
    for (int i = 0; i < in_n; i++) {
        in_arr[i] = input_nonzero_int("Елемент " + to_string(i + 1) + ": ");
    }
}
 
// Введення масиву дійсних чисел
void input_double_array(double in_arr[N], int& in_n) {
    in_n = input_int_range("Кількість елементів (2..50): ", N_MIN, N);
    for (int i = 0; i < in_n; i++) {
        in_arr[i] = input_double("Елемент " + to_string(i + 1) + ": ");
    }
}
 
// Виведення цілочисельного масиву в рядок
void output_int_array(const int out_arr[N], const int out_n) {
    for (int i = 0; i < out_n; i++) {
        cout << out_arr[i] << " ";
    }
    cout << endl;
}
 
// Виведення дійсного масиву в рядок
void output_double_array(const double out_arr[N], const int out_n) {
    for (int i = 0; i < out_n; i++) {
        cout << out_arr[i] << " ";
    }
    cout << endl;
}
 
// ------------------------------------------------------------
// Функції обробки масивів
// ------------------------------------------------------------
 
// Array25: перевірка, чи утворюють елементи геометричну прогресію.
// Повертає знаменник прогресії або 0, якщо прогресії немає.
// Три сусідні елементи a, b, c утворюють прогресію, якщо b/a == c/b,
// тобто b*b == a*c. Перевіряємо через множення, щоб уникнути
// похибок ділення дійсних чисел (тип long long – від переповнення).
double geometric_ratio(const int arr[N], const int n) {
    for (int i = 2; i < n; i++) {
        long long left  = (long long)arr[i - 1] * arr[i - 1];
        long long right = (long long)arr[i - 2] * arr[i];
        if (left != right) {
            return 0;               // закономірність порушено
        }
    }
    // знаменник може бути дробовим (напр. 8 4 2 -> 0.5)
    return (double)arr[1] / arr[0];
}
 
// Array65: збільшити кожен елемент на початкове значення A[K].
// Допоміжний масив не використовується.
void add_element_k(double arr[N], const int n, const int k) {
    double ak = arr[k - 1];         // запам'ятовуємо ПОЧАТКОВЕ значення A[K],
                                    // бо сам A[K] теж буде змінено
    for (int i = 0; i < n; i++) {
        arr[i] += ak;
    }
}
 
// ------------------------------------------------------------
// Завдання (функції без параметрів)
// ------------------------------------------------------------
 
// Array25. Дан масив ненульових цілих чисел розміру N.
// Перевірити, чи утворюють його елементи геометричну прогресію.
// Якщо так – вивести знаменник прогресії, якщо ні – вивести 0.
void task_array_25() {
    int array[N];   // масив
    int n;          // кількість елементів
 
    input_nonzero_array(array, n);              // введення
    cout << "Елементи масиву: ";
    output_int_array(array, n);                 // виведення
 
    double q = geometric_ratio(array, n);       // обробка
    cout << "Результат: " << q << endl;
}
 
// Array65. Дано масив A розміру N і ціле число K (1 <= K <= N).
// Перетворити масив, збільшивши кожен його елемент
// на початкове значення елемента A[K].
void task_array_65() {
    double array[N];    // масив
    int n, k;           // кількість елементів і номер K
 
    input_double_array(array, n);                           // введення масиву
    k = input_int_range("K (1.." + to_string(n) + "): ", 1, n); // введення K
 
    cout << "Заданий масив:  ";
    output_double_array(array, n);              // початковий масив
 
    add_element_k(array, n, k);                 // перетворення
 
    cout << "Змінений масив: ";
    output_double_array(array, n);              // результат
}
 
// ------------------------------------------------------------
// Завдання 3: багаторазовий вибір завдання в main()
// ------------------------------------------------------------
int main() {
#ifdef _WIN32
    SetConsoleCP(65001);        // UTF-8 для введення
    SetConsoleOutputCP(65001);  // UTF-8 для виведення
#endif
 
    int choice;
    do {
        cout << endl << "===== МЕНЮ =====" << endl;
        cout << "1 - Завдання 1 (Array25: геометрична прогресія)" << endl;
        cout << "2 - Завдання 2 (Array65: збільшення на A[K])" << endl;
        cout << "0 - Вихід" << endl;
        choice = input_int_range("Ваш вибір: ", 0, 2);
 
        switch (choice) {
        case 1:
            task_array_25();
            break;
        case 2:
            task_array_65();
            break;
        case 0:
            cout << "Завершення роботи." << endl;
            break;
        }
    } while (choice != 0);
 
    return 0;
}
 
