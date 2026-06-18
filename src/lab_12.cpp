#include <iostream>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <vector>
#include "lab_12.h"

using namespace std;

namespace lab12 {



// double f1(double x)
// {
//     return exp(-x) * sin(x) + x / 5.0;
// }

double f1(double x)
{
    return pow(x, 6)
         - 9.0 * pow(x, 5)
         + 29.0 * pow(x, 4)
         - 39.0 * pow(x, 3)
         + 23.0 * pow(x, 2)
         - 6.0 * x
         - 3.0;
}

double f2(double x)
{
    return pow(x, 3) + cos(x) - 1.0 / x;
}

double f3(double x)
{
    return 2.0 * sin(x) + pow(cos(x), 2);
}

bool czyJuzZnaleziony(const vector<double>& zera, double x, double tol)
{
    for(double z : zera)
    {
        if(fabs(z - x) < tol)
            return true;
    }

    return false;
}

double bisekcja(double (*f)(double), double a, double b, double eps, int maxIter, ofstream& file, int nrZera)
{
    double fa = f(a);
    double fb = f(b);

    if(!isfinite(fa) || !isfinite(fb))
        return NAN;

    if(fa * fb > 0.0)
        return NAN;

    double c = a;

    for(int i = 0; i < maxIter; i++)
    {
        c = (a + b) / 2.0;
        double fc = f(c);

        file << nrZera
             << ";" << i + 1
             << ";" << liczbaDoCSV(a)
             << ";" << liczbaDoCSV(b)
             << ";" << liczbaDoCSV(c)
             << ";" << liczbaDoCSV(fc)
             << "\n";

        if(fabs(fc) < eps || fabs(b - a) / 2.0 < eps)
            return c;

        if(fa * fc < 0.0)
        {
            b = c;
            fb = fc;
        }
        else
        {
            a = c;
            fa = fc;
        }
    }

    return c;
}

double regula_falsi(double (*f)(double), double a, double b, double eps, int maxIter,ofstream& file, int nrZera)
{
    double fa = f(a);
    double fb = f(b);

    if(!isfinite(fa) || !isfinite(fb))
        return NAN;

    if(fa * fb > 0.0)
        return NAN;

    double x = a;

    for(int i = 0; i < maxIter; i++)
    {
        double mianownik = fb - fa;

        if(fabs(mianownik) < eps)
            return NAN;

        x = a - fa * (b - a) / mianownik;

        double fx = f(x);

        file << nrZera
             << ";" << i + 1
             << ";" << liczbaDoCSV(a)
             << ";" << liczbaDoCSV(b)
             << ";" << liczbaDoCSV(x)
             << ";" << liczbaDoCSV(fx)
             << "\n";

        if(fabs(fx) < eps)
            return x;

        if(fa * fx < 0.0)
        {
            b = x;
            fb = fx;
        }
        else
        {
            a = x;
            fa = fx;
        }
    }

    return x;
}

void znajdzWszystkieZeraBisekcja( double (*f)(double), double poczatek, double koniec, int liczbaPodprzedzialow, double eps,int maxIter, const string& filename)
{
    ofstream file(filename);

    file << "nr_zera;iteracja;a;b;c;f(c)\n";

    vector<double> zera;

    double h = (koniec - poczatek) / liczbaPodprzedzialow;

    int nrZera = 0;

    for(int i = 0; i < liczbaPodprzedzialow; i++)
    {
        double a = poczatek + i * h;
        double b = a + h;

        double fa = f(a);
        double fb = f(b);

        if(!isfinite(fa) || !isfinite(fb))
            continue;

        if(fabs(fa) > 1e6 || fabs(fb) > 1e6)
            continue;

        if(fabs(fa) < eps)
        {
            if(!czyJuzZnaleziony(zera, a))
            {
                zera.push_back(a);
                nrZera++;
                cout << "Zero " << nrZera << " = " << a << endl;
            }
        }

        if(fa * fb <= 0.0)
        {
            double zero = bisekcja(f, a, b, eps, maxIter, file, nrZera + 1);

            if(!isnan(zero) && !czyJuzZnaleziony(zera, zero))
            {
                zera.push_back(zero);
                nrZera++;
                cout << "Zero " << nrZera<< " = " << zero << endl;
            }
        }
    }

    file.close();
}

void znajdzWszystkieZeraFalsi( double (*f)(double), double poczatek, double koniec, int liczbaPodprzedzialow, double eps, int maxIter, const string& filename)
{
    ofstream file(filename);

    file << "nr_zera;iteracja;a;b;x;f(x)\n";

    vector<double> zera;

    double h = (koniec - poczatek) / liczbaPodprzedzialow;

    int nrZera = 0;

    for(int i = 0; i < liczbaPodprzedzialow; i++)
    {
        double a = poczatek + i * h;
        double b = a + h;

        double fa = f(a);
        double fb = f(b);

        if(!isfinite(fa) || !isfinite(fb))
            continue;

        if(fabs(fa) > 1e6 || fabs(fb) > 1e6)
            continue;

        if(fabs(fa) < eps)
        {
            if(!czyJuzZnaleziony(zera, a))
            {
                zera.push_back(a);
                nrZera++;
                cout << "Zero " << nrZera << " = " << a << endl;
            }
        }

        if(fa * fb <= 0.0)
        {
            double zero = regula_falsi( f, a, b, eps, maxIter, file, nrZera + 1);

            if(!isnan(zero) && !czyJuzZnaleziony(zera, zero))
            {
                zera.push_back(zero);
                nrZera++;
                cout << "Zero " << nrZera << " = " << zero << endl;
            }
        }
    }

    file.close();
}

} // namespace lab12
