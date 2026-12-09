#include <iostream>
#include <clocale>
using namespace std;

struct Fraction {
    int num;
    int den;
};

double add(double a, double b) {
    return a + b;
}

Fraction add(Fraction a, Fraction b) {
    Fraction res;
    res.num = a.num * b.den + b.num * a.den;
    res.den = a.den * b.den;
    return res;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    double d1 = 2.5, d2 = 3.1;
    cout << "Сложение десятичных дробей: " << add(d1, d2) << endl;

    Fraction f1 = {1, 2};
    Fraction f2 = {1, 3};
    Fraction f3 = add(f1, f2);
    cout << "Сложение обыкновенных дробей: " << f3.num << "/" << f3.den << endl;

    return 0;
}