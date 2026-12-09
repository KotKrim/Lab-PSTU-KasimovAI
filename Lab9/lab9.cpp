#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    FILE *f1 = fopen("f1.txt", "w");
    const char *s[10] = {
        "hello\n",
        "two words\n",
        "programming\n",
        "one two three\n",
        "superlongword\n",
        "a b\n",
        "word\n",
        "some line\n",
        "test\n",
        "end line\n"
    };
    for (int i = 0; i < 10; i++) {
        fputs(s[i], f1);
    }
    fclose(f1);

    f1 = fopen("f1.txt", "r");
    FILE *f2 = fopen("f2.txt", "w");
    char buf[256];
    char mx[256] = "";

    cout << "Строки с одним словом в F2:" << endl;
    while (fgets(buf, 256, f1) != NULL) {
        char copy[256];
        strcpy(copy, buf);
        char *w = strtok(copy, " \n\r\t");
        int k = 0;
        char lastW[256] = "";
        while (w != NULL) {
            k++;
            strcpy(lastW, w);
            w = strtok(NULL, " \n\r\t");
        }
        if (k == 1) {
            fputs(buf, f2);
            cout << buf;
            if (strlen(lastW) > strlen(mx)) {
                strcpy(mx, lastW);
            }
        }
    }

    fclose(f1);
    fclose(f2);

    cout << "Самое длинное слово в F2: " << mx << endl;
    return 0;
}