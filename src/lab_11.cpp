#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "lab_11.h"

using namespace std;

namespace lab11 {


// zamiana . na ,

double f1(double x)
{
    return exp(-x) * sin(x) + x / 5.0;
}

double df1(double x)
{
    return exp(-x) * (cos(x) - sin(x)) + 1.0 / 5.0;
}

double f2(double x)
{
    return ((x - 1.0) * (x + 1.0)) / (x * x + 1.0) + 0.2 * cos(x);
}

double df2(double x)
{
    double licznik = 4.0 * x - 0.2 * (x * x + 1.0)*(x * x + 1.0)*sin(x);
    double mianownik = (x * x + 1.0) * (x * x + 1.0);
    return licznik / mianownik;
}

double f3(double x)
{
    return sin(x) * log(x * x + 1.0);
}

double df3(double x)
{
    return cos(x) * log(x * x + 1.0) + ((2.0 * sin(x) *x) / (x * x + 1.0));
}

double newton(double (*f)(double), double (*df)(double), double x0, string filename, double eps, int maxIter)
{
    ofstream file(filename);
    file << "iteracja;x;f(x)\n";

    cout << "\n NEWTON \n";

    for (int i = 0; i < maxIter; i++)
    {
        double d = df(x0);

        if (fabs(d) < eps)
        {
            cout << "Pochodna bliska 0\n";
            file.close();
            return NAN;
        }

        double x1 = x0 - f(x0) / d;

        if (liczbaDoCSV(x1) == liczbaDoCSV(x0))
        {
            file.close();
            return x1;
        }

        cout << "Iteracja " << i + 1
             << " x = " << x1
             << " f(x) = " << f(x1)
             << endl;

        file << i + 1
             << ";" << liczbaDoCSV(x1)
             << ";" << liczbaDoCSV(f(x1))
             << "\n";

        x0 = x1;
    }

    file.close();
    return x0;
}

double df_num(double (*f)(double), double x)
{
    double h = 1e-6;
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double newton_numeryczny(double (*f)(double), double x0, string filename, double eps, int maxIter)
{
    ofstream file(filename);
    file << "iteracja;x;f(x)\n";

    cout << "\n NEWTON NUMERYCZNY \n";

    for (int i = 0; i < maxIter; i++)
    {
        double d = df_num(f, x0);

        if (fabs(d) < eps)
        {
            cout << "Pochodna bliska 0\n";
            file.close();
            return NAN;
        }

        double x1 = x0 - f(x0) / d;

        if (liczbaDoCSV(x1) == liczbaDoCSV(x0))
        {
            file.close();
            return x1;
        }

        cout << "Iteracja " << i + 1
             << " x = " << x1
             << " f(x) = " << f(x1)
             << endl;

        file << i + 1
             << ";" << liczbaDoCSV(x1)
             << ";" << liczbaDoCSV(f(x1))
             << "\n";

        x0 = x1;
    }

    file.close();
    return x0;
}

double sieczne(double (*f)(double), double x0, double x1, string filename, double eps, int maxIter)
{
    ofstream file(filename);
    file << "iteracja;x;f(x)\n";

    double x2;

    cout << "\n SIECZNE \n";

    for (int i = 0; i < maxIter; i++)
    {
        double mianownik = f(x1) - f(x0);

        if (fabs(mianownik) < eps)
        {
            cout << "Dzielenie przez 0\n";
            return NAN;
        }

        x2 = x1 - f(x1) * (x1 - x0) / mianownik;

        cout << "Iteracja " << i + 1
             << " x = " << x2
             << " f(x) = " << f(x2)
             << endl;

        file << i + 1
             << ";" << liczbaDoCSV(x2)
             << ";" << liczbaDoCSV(f(x2))
             << "\n";

        if (fabs(x2 - x1) < eps)
            break;

        x0 = x1;
        x1 = x2;
    }

    file.close();
    return x2;
}

} // namespace lab11
