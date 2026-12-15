#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

typedef double (*Func)(double);

// Вирівнювання тексту з урахуванням кириличних символів (UTF-8: 2 байти на літеру)
string fit(const string& s, int width, bool leftAlign) {
    int len = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) len++;
    string pad(width > len ? width - len : 0, ' ');
    return leftAlign ? s + pad : pad + s;
}

// =====================================================================
//  Завдання 3 (варіант 5): інтеграл (1+t)/sqrt(2t) dt, [1; 4], eps = 1e-3
// =====================================================================
double g(double t) { return (1.0 + t) / sqrt(2.0 * t); }

typedef double (*Method)(Func, double, double, int);

double rectLeft(Func fn, double a, double b, int n) {
    double h = (b - a) / n, s = 0;
    for (int i = 0; i < n; i++) s += fn(a + i * h);
    return s * h;
}

double rectRight(Func fn, double a, double b, int n) {
    double h = (b - a) / n, s = 0;
    for (int i = 0; i < n; i++) s += fn(a + (i + 1) * h);
    return s * h;
}

double rectMiddle(Func fn, double a, double b, int n) {
    double h = (b - a) / n, s = 0;
    for (int i = 0; i < n; i++) s += fn(a + (i + 0.5) * h);
    return s * h;
}

double trapezoid(Func fn, double a, double b, int n) {
    double h = (b - a) / n;
    double s = (fn(a) + fn(b)) / 2;
    for (int i = 1; i < n; i++) s += fn(a + i * h);
    return s * h;
}

double simpson(Func fn, double a, double b, int n) {   // n - парне
    double h = (b - a) / n;
    double s = fn(a) + fn(b);
    for (int i = 1; i < n; i++)
        s += (i % 2 == 1 ? 4 : 2) * fn(a + i * h);
    return s * h / 3;
}

struct IntResult {
    double value;
    int n;
};

// Правило Рунге: подвоюємо n, поки |I(2n) - I(n)| / (2^p - 1) >= eps
IntResult integrate(Method m, int p, Func fn, double a, double b, double eps) {
    int n = 2;
    double prev = m(fn, a, b, n);
    while (n < (1 << 26)) {
        n *= 2;
        double cur = m(fn, a, b, n);
        if (fabs(cur - prev) / (pow(2.0, p) - 1.0) < eps) return { cur, n };
        prev = cur;
    }
    return { prev, n };
}

void printIntRow(const char* name, IntResult r, double exact) {
    cout << fit(name, 26, true)
         << setw(14) << fixed << setprecision(8) << r.value
         << setw(10) << r.n
         << setw(14) << scientific << setprecision(2) << fabs(r.value - exact) << endl;
}

void task3() {
    cout << "=== Завдання 3: інтеграл (1+t)/sqrt(2t) dt, [1; 4], eps = 1e-3 ===" << endl;
    double a = 1, b = 4, eps = 1e-3;
    // первісна: (2*sqrt(t) + (2/3)*t^(3/2)) / sqrt(2)
    double exact = 20.0 / (3.0 * sqrt(2.0));
    cout << "Точне значення: " << fixed << setprecision(8) << exact << endl << endl;

    cout << fit("Метод", 26, true)
         << fit("Значення", 14, false) << setw(10) << "n"
         << fit("Похибка", 14, false) << endl;

    printIntRow("Прямокутників (лівих)",   integrate(rectLeft,   1, g, a, b, eps), exact);
    printIntRow("Прямокутників (правих)",  integrate(rectRight,  1, g, a, b, eps), exact);
    printIntRow("Прямокутників (центр.)",  integrate(rectMiddle, 2, g, a, b, eps), exact);
    printIntRow("Трапецій",                integrate(trapezoid,  2, g, a, b, eps), exact);
    printIntRow("Парабол (Сімпсона)",      integrate(simpson,    4, g, a, b, eps), exact);
    cout << endl;
}

int main() {
    task3();
    return 0;
}