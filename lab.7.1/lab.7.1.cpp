#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <cstdlib>

using namespace std;

// Підпрограма для генерації випадкового числа
int RandomNumber() {
    return std::rand() % 100;
}

// Підпрограма для заповнення вектора випадковими числами
void fillVector(vector<int>& v) {
    generate(v.begin(), v.end(), RandomNumber);
}

// Підпрограма для виведення вектора на екран
void printVector(const vector<int>& v) {
    for (int i : v) {
        cout << i << " ";
    }
    cout << endl;
}

// Підпрограма для обчислення середнього арифметичного індексів парних елементів
double calculateAvgOfEvenIndices(const vector<int>& a) {
    if (a.empty()) return 0.0;

    // Створюємо допоміжний вектор з усіма індексами (0, 1, 2, ..., n-1)
    vector<int> indices(a.size());
    iota(indices.begin(), indices.end(), 0);

    // Створюємо вектор для збереження індексів парних елементів
    vector<int> even_indices(a.size());

    // Використовуємо copy_if, щоб відібрати індекси, за якими в масиві 'a' знаходяться парні числа
    auto it = copy_if(indices.begin(), indices.end(), even_indices.begin(),
        [&a](int idx) { return a[idx] % 2 == 0; });

    // Очищаємо зайвий розмір вектора
    even_indices.resize(distance(even_indices.begin(), it));

    // Якщо парних елементів немає, повертаємо 0
    if (even_indices.empty()) {
        cout << "Парні елементи відсутні." << endl;
        return 0.0;
    }

    // Знаходимо суму відібраних індексів за допомогою accumulate
    double sum = accumulate(even_indices.begin(), even_indices.end(), 0.0);

    // Повертаємо середнє арифметичне індексів
    return sum / even_indices.size();
}

int main() {
    // Ініціалізація генератора випадкових чисел
    srand(unsigned(time(0)));

    int n;
    cout << "Введіть кількість елементів (n) = ? ";
    cin >> n;

    if (n <= 0) {
        cout << "Помилка: кількість елементів має бути більшою за 0." << endl;
        return 1;
    }

    // Формуємо колекцію-масив
    vector<int> v(n);
    fillVector(v);

    // Виводимо масив на екран
    cout << "Згенерований масив: ";
    printVector(v);

    // Виконуємо вказану дію (обчислюємо середнє арифметичне індексів)
    double avg = calculateAvgOfEvenIndices(v);

    // Виводимо результат
    cout << "Середнє арифметичне індексів парних елементів = " << avg << endl;

    // Оскільки сам масив за умовою не змінювався (ми лише читали його елементи),
    // виводити модифікований масив немає потреби.

    return 0;
}