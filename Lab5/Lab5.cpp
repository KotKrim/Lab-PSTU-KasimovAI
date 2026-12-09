#include <iostream>
#include <ctime>
#include <clocale>
using namespace std;

int f(int a[20][20], int m) {
    int s = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < i; j++) {
            s += a[i][j];
        }
    }
    return s;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand(time(0));

    int n, m, a[20][20], mx = 0;
    cout << "Введите количество матриц n: ";
    cin >> n;
    cout << "Введите размер матрицы m: ";
    cin >> m;

    for (int k = 0; k < n; k++) {
        cout << "\nМатрица " << k + 1 << ":" << endl;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                a[i][j] = rand() % 20 - 10;
                cout << a[i][j] << "\t";
            }
            cout << endl;
        }

        int s = f(a, m);
        cout << "Сумма: " << s << endl;

        if (k == 0 || s > mx) {
            mx = s;
        }
    }

    cout << "\nМаксимальная сумма: " << mx << endl;
    return 0;
}