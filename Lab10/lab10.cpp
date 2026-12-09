#include <iostream>
#include <ctime>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand(time(0));

    int r, c, k;
    cout << "Введите количество строк: ";
    cin >> r;
    cout << "Введите количество столбцов: ";
    cin >> c;

    int **a = new int*[r];
    for (int i = 0; i < r; i++) {
        a[i] = new int[c];
        for (int j = 0; j < c; j++) {
            a[i][j] = rand() % 20;
        }
    }

    cout << "\nИсходный массив:" << endl;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cout << a[i][j] << "\t";
        }
        cout << endl;
    }

    cout << "\nВведите номер столбца для добавления (0.." << c << "): ";
    cin >> k;
    if (k < 0) k = 0;
    if (k > c) k = c;

    int *v = new int[r];
    cout << "Введите элементы нового столбца:" << endl;
    for (int i = 0; i < r; i++) {
        cin >> v[i];
    }

    int **b = new int*[r];
    for (int i = 0; i < r; i++) {
        b[i] = new int[c + 1];
        for (int j = 0; j < k; j++) {
            b[i][j] = a[i][j];
        }
        b[i][k] = v[i];
        for (int j = k; j < c; j++) {
            b[i][j + 1] = a[i][j];
        }
    }

    cout << "\nНовый массив:" << endl;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c + 1; j++) {
            cout << b[i][j] << "\t";
        }
        cout << endl;
    }

    for (int i = 0; i < r; i++) {
        delete[] a[i];
        delete[] b[i];
    }
    delete[] a;
    delete[] b;
    delete[] v;

    return 0;
}