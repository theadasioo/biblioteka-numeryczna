#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <cstdlib>

#include "lab_06.h"

using namespace std;

namespace lab06 {

vector<double> wsp;



void wczytaj(const string& nazwaPliku, vector<double>& a, int& n, double& A, double& B)
{
    ifstream plik(nazwaPliku);
    if (!plik) {
        cout << "Blad pliku\n";
        exit(1);
    }

    string tmp;
    plik >> tmp >> tmp;
    plik >> tmp >> tmp >> n;

    if (n <= 0)
    {
        cout << "Blad: stopien wielomianu musi byc > 0. Program zostanie zakonczyony.\n";
        exit(1);
    }

    a.resize(n + 1);

    plik >> tmp;
    for (int i = 0; i <= n; i++) {
        if (!(plik >> a[i]))
        {
            cout << "Blad: za malo wspolczynnikow dla wielomianu stopnia " << n << "\n";
            exit(1);
        }
    }

    plik >> tmp >> A >> B;
    plik.close();
}

double horner(const vector<double>& a, int n, double x)
{
    double wynik = a[0];
    for (int i = 1; i <= n; i++)
        wynik = wynik * x + a[i];
    return wynik;
}

double f_wielomian(double x)
{
    return horner(wsp, (int)wsp.size() - 1, x);
}

double f_cos(double x)
{
    return pow(x, 2) * pow(cos(x), 3);
}

double trapezy(double (*f)(double), double A, double B, int N)
{
    if (N <= 0) {
        cout << "Blad: N musi byc > 0. Program zostanie zakonczyony.\n";
        exit(1);
    }

    if (A == B) {
        return 0.0;
    }

    double znak = 1.0;
    if (A > B) {
        swap(A, B);
        znak = -1.0;
    }

    double h = (B - A) / N;
    double suma = f(A) + f(B);

    for (int i = 1; i < N; i++) {
        double x = A + i * h;
        suma += 2 * f(x);
    }

    return znak * suma * h / 2.0;
}

double simpson(double (*f)(double), double A, double B, int N)
{
    if (N <= 0) {
        cout << "Blad: N musi byc > 0. Program zostanie zakonczyony.\n";
        exit(1);
    }

    if (A == B) {
        return 0.0;
    }

    double znak = 1.0;
    if (A > B) {
        swap(A, B);
        znak = -1.0;
    }

    if (N % 2 != 0) {
        N++;
    }

    double h = (B - A) / N;
    double suma = f(A) + f(B);

    for (int i = 1; i < N; i++) {
        double x = A + i * h;

        if (i % 2 == 0)
            suma += 2 * f(x);
        else
            suma += 4 * f(x);
    }

    return znak * suma * h / 3.0;
}

double dokladna(const vector<double>& a, int n, double A, double B)
{
    if (A == B) return 0.0;

    double znak = 1.0;
    if (A > B) {
        swap(A, B);
        znak = -1.0;
    }

    double wynik = 0.0;

    for (int i = 0; i <= n; i++) {
        int potega = n - i + 1;
        double wspol = a[i] / potega;

        double valB = pow(B, potega);
        double valA = pow(A, potega);

        wynik += wspol * (valB - valA);
    }

    return znak * wynik;
}



} // namespace lab06