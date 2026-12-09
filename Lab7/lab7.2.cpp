#include <iostream>
#include <clocale>
using namespace std;

int sum(int k, ...) {
    int *p = &k;
    int a[20];
    for (int i = 0; i < k; i++) {
        a[i] = *(++p);
    }
    
    int s = 0;
    for (int i = 0; i < k - 1; i++) {
        s += a[i] * a[i + 1];
    }
    return s;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    cout << "Сумма (5 параметров): " << sum(5, 1, 2, 3, 4, 5) << endl;
    cout << "Сумма (10 параметров): " << sum(10, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) << endl;
    cout << "Сумма (12 параметров): " << sum(12, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1) << endl;

    return 0;
}