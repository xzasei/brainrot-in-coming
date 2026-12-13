#include <iostream>
#include <iomanip>
#include <windows.h>

double oprdelet_unter(double x, const double t[], const double c[], int n) // для себя фигня x время | t момент время | с  коэф ню | n  исходные точки 
{
    double res = c[n - 1];
    for (int i = n - 2; i >= 0; --i)
    {
        res = res * (x - t[i]) + c[i];
    }
    return res;
}

double trap(double a, double b, int n, const double t[], const double c[], int m) // а начало | b конец | разбиение n | t c m 
{
    double h = (b - a) / n;
    double s = 0.5 * (oprdelet_unter(a, t, c, m) + oprdelet_unter(b, t, c, m));

    for (int i = 1; i < n; ++i)
    {
        s += oprdelet_unter(a + i * h, t, c, m);
    }
    return s * h;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    const int n = 4;
    double t[n] = { 0, 1, 2, 3 };
    double e[n] = { 2, 8, 10, 8 };
    double c[n];



    for (int i = 0; i < n; ++i)
    {
        c[i] = e[i];
    }


    for (int j = 1; j < n; ++j)
    {
        for (int i = n - 1; i >= j; --i)
        {
            c[i] = (c[i] - c[i - 1]) / (t[i] - t[i - j]);
        }
    }

    // 1
    std::cout << std::fixed << std::setprecision(4) << "Коэф Ньютона \n";

    for (int i = 0; i < n; ++i)
    {
        std::cout << c[i] << " ";
    }
    std::cout << "\nE 1.5 = " << oprdelet_unter(1.5, t, c, n) << "\n\n";

    double a = 1.0, b = 2.0, mid = 0.0;

    for (int i = 0; i < 3; ++i)
    {
        mid = 0.5 * (a + b);
        if ((oprdelet_unter(a, t, c, n) - 9.0) * (oprdelet_unter(mid, t, c, n) - 9.0) <= 0) b = mid;
        else
        {
            a = mid;
        }
    }

    // 2
    std::cout << "бисекция 3 : t = " << mid << " погр = " << 0.5 * (b - a) << "\n\n";

    double i3 = trap(0, 3, 3, t, c, n);
    double i6 = trap(0, 3, 6, t, c, n);
    double baka = (i6 - i3) / 3.0;


    // 3
    if (baka < 0) baka = -baka;

    std::cout << "i3 = " << i3 << ",\n i6 = " << i6 << "\n";
    std::cout << "Погрешность = " << baka << " доза = " << i6 + (i6 - i3) / 3.0 << "\n";

    return 0;
}