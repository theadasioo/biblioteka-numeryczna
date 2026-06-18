#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include "lab_08.h"

using namespace std;

namespace lab08 {

double f(double x)
{
    return exp(x) * sin(5.0 * x) - x * x * x;
}

double potega(double x, int n)
{
    double wynik = 1.0;

    for(int i = 0; i < n; i++)
    {
        wynik *= x;
    }

    return wynik;
}

double trapezy(double (*funkcja)(double), double A, double B, int N)
{
    if(N <= 0)
    {
        cout << "Blad: N musi byc > 0\n";
        return 0.0;
    }

    if(A == B)
    {
        return 0.0;
    }

    double znak = 1.0;

    if(A > B)
    {
        swap(A, B);
        znak = -1.0;
    }

    double h = (B - A) / N;
    double suma = funkcja(A) + funkcja(B);

    for(int i = 1; i < N; i++)
    {
        double x = A + i * h;
        suma += 2.0 * funkcja(x);
    }

    return znak * suma * h / 2.0;
}

double aproksymacja(double x, const vector<double>& a)
{
    double wynik = 0.0;

    for(int i = 0; i < (int)a.size(); i++)
    {
        wynik += a[i] * potega(x, i);
    }

    return wynik;
}

double elementA(int i, int j, double A, double B)
{
    int n = i + j + 1;
    return (potega(B, n) - potega(A, n)) / n;
}

double elementB(double (*funkcja)(double), int i, double A, double B)
{
    if(A == B)
    {
        return 0.0;
    }

    double znak = 1.0;
    if(A > B)
    {
        swap(A, B);
        znak = -1.0;
    }

    const int N = 10000;
    double h = (B - A) / N;

    auto calkowana = [funkcja, i](double x) -> double
    {
        return funkcja(x) * potega(x, i);
    };

    double suma = calkowana(A) + calkowana(B);

    for(int k = 1; k < N; k++)
    {
        double x = A + k * h;
        suma += 2.0 * calkowana(x);
    }

    return znak * suma * h / 2.0;
}

void printMatrix(const vector<vector<double>>& macierz)
{
    cout << fixed << setprecision(6);

    for(int i = 0; i < (int)macierz.size(); i++)
    {
        for(int j = 0; j < (int)macierz[i].size(); j++)
        {
            cout << setw(20) << right << macierz[i][j];
        }

        cout << "\n";
    }

    cout << endl;
}

bool gauss(vector<vector<double>>& roz, vector<double>& wynik)
{
    int N = (int)roz.size();

    if(N == 0)
        return false;

    wynik.assign(N, 0.0);

    for(int k = 0; k < N; k++)
    {
        int maxRow = k;

        for(int i = k + 1; i < N; i++)
        {
            if(fabs(roz[i][k]) > fabs(roz[maxRow][k]))
            {
                maxRow = i;
            }
        }

        swap(roz[k], roz[maxRow]);

        if(fabs(roz[k][k]) < 1e-12)
        {
            cout << "Brak rozwiazania jednoznacznego\n";
            return false;
        }

        for(int i = k + 1; i < N; i++)
        {
            double m = roz[i][k] / roz[k][k];

            for(int j = k; j <= N; j++)
            {
                roz[i][j] -= m * roz[k][j];

                if(fabs(roz[i][j]) < 1e-12)
                {
                    roz[i][j] = 0.0;
                }
            }
        }
    }

    for(int i = N - 1; i >= 0; i--)
    {
        wynik[i] = roz[i][N];

        for(int j = i + 1; j < N; j++)
        {
            wynik[i] -= roz[i][j] * wynik[j];
        }

        if(fabs(roz[i][i]) < 1e-12)
        {
            cout << "Brak rozwiazania jednoznacznego\n";
            return false;
        }

        wynik[i] /= roz[i][i];
    }

    return true;
}

static double bladPunktu(double (*funkcja)(double), double x, const vector<double>& wsp)
{
    return fabs(funkcja(x) - aproksymacja(x, wsp));
}

double sredniBlad(double (*funkcja)(double), double A, double B, const vector<double>& wsp)
{
    if(A == B)
        return 0.0;

    if(A > B)
        swap(A, B);

    double suma = 0.0;
    int licznik = 0;

    for(double x = A; x <= B + 1e-12; x += 0.05)
    {
        suma += bladPunktu(funkcja, x, wsp);
        licznik++;
    }

    if(licznik == 0)
        return 0.0;

    return suma / licznik;
}

double maksymalnyBlad(double (*funkcja)(double), double A, double B, const vector<double>& wsp)
{
    if(A == B)
        return 0.0;

    if(A > B)
        swap(A, B);

    double maxBlad = 0.0;

    for(double x = A; x <= B + 1e-12; x += 0.05)
    {
        double blad = bladPunktu(funkcja, x, wsp);
        if(blad > maxBlad)
            maxBlad = blad;
    }

    return maxBlad;
}

void zapiszAproksymacjaCSV(
    const string& nazwa,
    double (*funkcja)(double),
    double A,
    double B,
    const vector<double>& wsp)
{
    ofstream plik(nazwa);

    if(!plik.is_open())
    {
        cout << "Nie mozna otworzyc pliku " << nazwa << endl;
        return;
    }

    plik << "x;dokladna;aproksymacja;blad\n";

    if(A > B)
        swap(A, B);

    for(double x = A; x <= B + 1e-12; x += 0.05)
    {
        double dokladna = funkcja(x);
        double apr = aproksymacja(x, wsp);
        double blad = fabs(dokladna - apr);

        plik << liczbaDoCSV(x) << ";"
             << liczbaDoCSV(dokladna) << ";"
             << liczbaDoCSV(apr) << ";"
             << liczbaDoCSV(blad) << "\n";
    }

    plik.close();
}

void zapiszBledyCSV(
    const string& nazwa,
    const vector<double>& xValues,
    const vector<vector<double>>& wszystkieBledy,
    const vector<double>& srednieBledy)
{
    ofstream plik(nazwa);

    if(!plik.is_open())
    {
        cout << "Nie mozna otworzyc pliku " << nazwa << endl;
        return;
    }

    plik << "x";

    for(int stopien = 0; stopien < (int)wszystkieBledy.size(); stopien++)
    {
        plik << ";blad_M" << (stopien + 1);
    }

    plik << "\n";

    int N = (int)xValues.size();

    for(int i = 0; i < N; i++)
    {
        plik << liczbaDoCSV(xValues[i]);

        for(int s = 0; s < (int)wszystkieBledy.size(); s++)
        {
            if(i < (int)wszystkieBledy[s].size())
            {
                plik << ";" << liczbaDoCSV(wszystkieBledy[s][i]);
            }
            else
            {
                plik << ";";
            }
        }

        plik << "\n";
    }

    plik << "Sredni blad";

    for(int i = 0; i < (int)srednieBledy.size(); i++)
    {
        plik << ";" << liczbaDoCSV(srednieBledy[i]);
    }

    plik << "\n";

    plik.close();
}

bool policzAproksymacje(
    double (*funkcja)(double),
    double A,
    double B,
    int stopien,
    vector<vector<double>>& A_macierz,
    vector<double>& b,
    vector<double>& wsp)
{
    if(stopien < 0)
        return false;

    A_macierz.assign(stopien + 1, vector<double>(stopien + 1, 0.0));
    b.assign(stopien + 1, 0.0);
    wsp.assign(stopien + 1, 0.0);

    for(int i = 0; i <= stopien; i++)
    {
        for(int j = 0; j <= stopien; j++)
        {
            A_macierz[i][j] = elementA(i, j, A, B);
        }

        b[i] = elementB(funkcja, i, A, B);
    }

    vector<vector<double>> roz(stopien + 1, vector<double>(stopien + 2, 0.0));

    for(int i = 0; i <= stopien; i++)
    {
        for(int j = 0; j <= stopien; j++)
        {
            roz[i][j] = A_macierz[i][j];
        }

        roz[i][stopien + 1] = b[i];
    }

    return gauss(roz, wsp);
}

} // namespace lab08