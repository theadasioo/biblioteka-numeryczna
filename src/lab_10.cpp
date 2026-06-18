#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <sstream>
#include "lab_10.h"

using namespace std;

namespace lab10 {



double f(double T, double alpha, double beta)
{
    return -alpha * (pow(T, 4.0) - beta);
}

double rozwiazanieDokladne(double x)
{
    return 54010000.0 / pow(472654488603.0 * x + 1000000000000.0, 1.0 / 3.0);
}

Wynik euler(double T0, double alpha, double beta, double czasKoncowy, double h)
{
    Wynik wynik;

    int N = static_cast<int>(czasKoncowy / h);

    double t = 0.0;
    double T = T0;

    wynik.t.push_back(t);
    wynik.T.push_back(T);

    for(int i = 0; i < N; i++)
    {
        T = T + h * f(T, alpha, beta);
        t = t + h;

        if(isinf(T) || isnan(T))
        {
            cout << "Overflow dla h = " << h << "\n";
            break;
        }

        wynik.t.push_back(t);
        wynik.T.push_back(T);
    }

    return wynik;
}

Wynik heun(double T0, double alpha, double beta, double czasKoncowy, double h)
{
    Wynik wynik;

    int N = static_cast<int>(czasKoncowy / h);

    double t = 0.0;
    double T = T0;

    wynik.t.push_back(t);
    wynik.T.push_back(T);

    for(int i = 0; i < N; i++)
    {
        double T_pred = T + h * f(T, alpha, beta);

        double T_next = T + (h / 2.0) * (f(T, alpha, beta) + f(T_pred, alpha, beta));

        T = T_next;
        t = t + h;

        if(isinf(T) || isnan(T))
        {
            cout << "Overflow dla h = "<< h << "\n";
            break;
        }

        wynik.t.push_back(t);
        wynik.T.push_back(T);
    }

    return wynik;
}

Wynik punktSrodkowy(double T0, double alpha, double beta, double czasKoncowy, double h)
{
    Wynik wynik;

    int N = static_cast<int>(czasKoncowy / h);

    double t = 0.0;
    double T = T0;

    wynik.t.push_back(t);
    wynik.T.push_back(T);

    for(int i = 0; i < N; i++)
    {
        double T_srodek = T + (h / 2.0) * f(T, alpha, beta);

        double T_next = T + h * f(T_srodek, alpha, beta);

        T = T_next;
        t = t + h;

        if(isinf(T) || isnan(T)){
            cout << "Overflow dla h = " << h << "\n";
            break;
        }

        wynik.t.push_back(t);
        wynik.T.push_back(T);
    }

    return wynik;
}

Wynik rk4(double T0, double alpha, double beta, double czasKoncowy, double h)
{
    Wynik wynik;

    int N = static_cast<int>(czasKoncowy / h);

    double t = 0.0;
    double T = T0;

    wynik.t.push_back(t);
    wynik.T.push_back(T);

    for(int i = 0; i < N; i++)
    {
        double k1 = h * f(T, alpha, beta);
        double k2 = h * f( T + k1 / 2.0, alpha, beta );
        double k3 = h * f( T + k2 / 2.0, alpha, beta );
        double k4 = h * f( T + k3, alpha, beta );

        double deltaT = (1.0 / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4 );

        T = T + deltaT;
        t = t + h;

        if(isinf(T) || isnan(T))
        {
            cout << "Overflow dla h = " << h << "\n";
            break;
        }

        wynik.t.push_back(t);
        wynik.T.push_back(T);
    }

    return wynik;
}

void zapiszCSV(const string& nazwaPliku, const Wynik& wynik, double& maxBlad, double& sredniBlad, double& czasMaxBledu, const string& metoda)
{
    ofstream plik(nazwaPliku);

    plik << "t;" << metoda << ";Dokladne;Blad\n";

    int coIle = (int)wynik.t.size() / 1000;

    if(coIle < 1){
        coIle = 1;
    }

    maxBlad = 0.0;
    sredniBlad = 0.0;
    czasMaxBledu = 0.0;

    int licznik = 0;

    for(size_t i = 0; i < wynik.t.size(); i += coIle)
    {
        double dokladne = rozwiazanieDokladne(wynik.t[i]);

        double blad = abs(dokladne - wynik.T[i]);

        if(blad > maxBlad)
        {
            maxBlad = blad;
            czasMaxBledu = wynik.t[i];
        }

        sredniBlad += blad;

        licznik++;

        plik << liczbaDoCSV(wynik.t[i]) << ";"
             << liczbaDoCSV(wynik.T[i]) << ";"
             << liczbaDoCSV(dokladne) << ";"
             << liczbaDoCSV(blad) << "\n";
    }

    sredniBlad /= licznik;

    plik.close();
}

void wypiszWyniki(const string& metoda, double h, const Wynik& wynik, double czasKoncowy, double maxBlad, double sredniBlad, double czasMaxBledu)
{
    double T_dokladne = rozwiazanieDokladne(czasKoncowy);
    double bladKoncowy = abs(T_dokladne - wynik.T.back());

    cout << metoda << "\n";
    cout << "h = " << h << "\n";
    cout << "T(" << czasKoncowy << ") = " << wynik.T.back() << " K\n";
    cout << "Dokladne T(" << czasKoncowy << ") = "<< T_dokladne << " K\n";
    cout << "Blad koncowy = " << bladKoncowy << "\n";
    cout << "Sredni blad = " << sredniBlad << "\n";
    cout << "Maksymalny blad = " << maxBlad << "\n";
    cout << "Czas maksymalnego bledu = " << czasMaxBledu << " s\n\n";
}

} // namespace lab10
