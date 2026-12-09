#include <iostream>
#include <cstring>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    char s[255], r[255] = "";
    cout << "Введите строку : ";
    cin.getline(s, 255);

    char *w = strtok(s, " .");

    while (w != NULL) {
        char t[255] = "";
        int k = 0, b = 0;

        for (int i = 0; w[i] != '\0'; i++) {
            if ((w[i] >= 'a' && w[i] <= 'z') || (w[i] >= 'A' && w[i] <= 'Z') || w[i] == '_') {
                t[k++] = w[i];
                b = 1;
            } else if (w[i] >= '0' && w[i] <= '9') {
                if (k > 0) {
                    t[k++] = w[i];
                }
            }
        }
        t[k] = '\0';

        if (b == 1 && k > 0) {
            if (strlen(r) > 0) {
                strcat(r, " ");
            }
            strcat(r, t);
        }

        w = strtok(NULL, " .");
    }

    strcat(r, ".");
    cout << "Результат: " << r << endl;

    return 0;
}