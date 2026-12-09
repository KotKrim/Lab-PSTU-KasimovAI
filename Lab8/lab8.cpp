#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

struct P {
    char f[100];
    char a[100];
    int m;
    int s;
};

P inp() {
    P x;
    cout << "ФИО: ";
    cin.getline(x.f, 100);
    cout << "Адрес: ";
    cin.getline(x.a, 100);
    cout << "Номер медкарты: ";
    cin >> x.m;
    cout << "Номер полиса: ";
    cin >> x.s;
    cin.ignore();
    return x;
}

void makeF(const char *fn, int n) {
    FILE *f = fopen(fn, "wb");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << "\nПациент " << i + 1 << ":" << endl;
        P x = inp();
        if (fwrite(&x, sizeof(P), 1, f) != 1) {
            cout << "Ошибка записи" << endl;
            break;
        }
    }
    fclose(f);
}

void printF(const char *fn) {
    FILE *f = fopen(fn, "rb");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }
    P x;
    int i = 1;
    cout << "\nСписок пациентов:" << endl;
    while (fread(&x, sizeof(P), 1, f) == 1) {
        cout << i++ << ") " << x.f << " | " << x.a << " | карта: " << x.m << " | полис: " << x.s << endl;
    }
    if (ferror(f)) {
        cout << "Ошибка чтения" << endl;
    }
    fclose(f);
}

int findM(FILE *f, int m) {
    long pos = ftell(f);
    rewind(f);
    P x;
    int idx = 0;
    while (fread(&x, sizeof(P), 1, f) == 1) {
        if (x.m == m) {
            fseek(f, pos, SEEK_SET);
            return idx;
        }
        idx++;
    }
    fseek(f, pos, SEEK_SET);
    return -1;
}

void delM(const char *fn, int m) {
    FILE *f = fopen(fn, "rb");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }
    FILE *t = fopen("temp.dat", "wb");
    if (!t) {
        cout << "Ошибка создания временного файла" << endl;
        fclose(f);
        return;
    }
    int idx = findM(f, m);
    P x;
    int cur = 0;
    while (fread(&x, sizeof(P), 1, f) == 1) {
        if (cur != idx) {
            fwrite(&x, sizeof(P), 1, t);
        }
        cur++;
    }
    fclose(f);
    fclose(t);
    remove(fn);
    rename("temp.dat", fn);
}

void add2(const char *fn) {
    FILE *f = fopen(fn, "rb");
    if (!f) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }
    FILE *t = fopen("temp.dat", "wb");
    if (!t) {
        cout << "Ошибка создания временного файла" << endl;
        fclose(f);
        return;
    }
    for (int i = 0; i < 2; i++) {
        cout << "\nНовый пациент " << i + 1 << ":" << endl;
        P x = inp();
        fwrite(&x, sizeof(P), 1, t);
    }
    P x;
    while (fread(&x, sizeof(P), 1, f) == 1) {
        fwrite(&x, sizeof(P), 1, t);
    }
    fclose(f);
    fclose(t);
    remove(fn);
    rename("temp.dat", fn);
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    const char *fn = "pac.dat";
    int n, m;

    cout << "Сколько пациентов ввести: ";
    cin >> n;
    cin.ignore();

    makeF(fn, n);
    printF(fn);

    cout << "\nВведите номер медкарты для удаления: ";
    cin >> m;
    cin.ignore();
    delM(fn, m);
    printF(fn);

    add2(fn);
    printF(fn);

    return 0;
}