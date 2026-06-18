#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "lab_04.h"

using namespace std;

namespace lab04 {


// FUNKCJA WCZYTUJĄCA DANE
bool wczytajDane(const string& nazwaPliku, int& N,
                 vector<double>& b, vector<vector<double>>& A)
{
    ifstream plik(nazwaPliku);

    if(!plik.is_open()){
        cout << "Nie mozna otworzyc " << nazwaPliku << endl;
        return false;
    }

    string linia;

    getline(plik, linia);
    getline(plik, linia);

    string tmp;
    stringstream ss1(linia);
    ss1 >> tmp >> tmp >> N;

    getline(plik, linia);
    getline(plik, linia);

    stringstream ss2(linia);
    double v;
    while(ss2 >> v)
        b.push_back(v);

    if (b.size() != N) {
        cout << "Zla liczba elementow wektora b" << endl;
        return false;
    }

    getline(plik, linia);

    A.assign(N, vector<double>(N));

    for(int i = 0; i < N; i++){
        getline(plik, linia);
        stringstream ss3(linia);

        for(int j = 0; j < N; j++){
            if(!(ss3 >> A[i][j])){
                cout << "Za malo elementow w macierzy A" << endl;
                return false;
            }
        }
    }

    return true;
}

void printMatrix(const vector<vector<double>>& m)
{
    int N = m.size();

    cout << fixed << setprecision(4);

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < m[i].size(); j++)
        {
            if(j == N)
                cout << " | ";

            cout << setw(12) << m[i][j];
        }

        cout << endl;
    }

    cout << "====================================================================================================\n";
}
bool wierszZero(vector<vector<double>>& roz, int i){
    for (int j = 0; j < (int)roz[i].size() - 1; j++) {
        if (fabs(roz[i][j]) > 1e-10)
            return false;
    }
    return true;
}

void sprawdz(vector<vector<double>>& A, vector<double>& b, vector<double>& x){
    bool ok = true;

    for(int i = 0; i < (int)A.size(); i++){
        double suma = 0.0;

        for(int j = 0; j < (int)x.size(); j++){
            suma += A[i][j] * x[j];
        }

        cout << suma << " = " << b[i] << endl;

        if(fabs(suma - b[i]) > 1e-10){
            ok = false;
        }
    }

    if (ok){
        cout << "Wynik jest poprawny";
    }else{
        cout << "Wynik NIE jest poprawny";
    }
}

void uruchom(const string& nazwaPliku)
{
    vector<vector<double>> A;
    vector<double> b;
    int N;

    if(!wczytajDane(nazwaPliku, N, b, A))
        return;

    vector<vector<double>> roz(N, vector<double>(N + 1));

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
            roz[i][j] = A[i][j];

        roz[i][N] = b[i];
    }

    cout << "Macierz poczatkowa:\n";
    printMatrix(roz);

    int krok = 1;
    bool pom = false;

    for(int k = 0; k < N; k++)
    {
        if(fabs(roz[k][k]) < 1e-10)
        {
            int najlepszyIdx = -1;
            double najlepszaWartosc = 0.0;

            for(int i = k + 1; i < N; i++)
            {
                if(fabs(roz[i][k]) > najlepszaWartosc)
                {
                    najlepszaWartosc = fabs(roz[i][k]);
                    najlepszyIdx = i;
                }
            }

            if(najlepszyIdx != -1 &&
               fabs(roz[najlepszyIdx][k]) > 1e-10)
            {
                swap(roz[k], roz[najlepszyIdx]);

                cout << "krok "
                     << krok++
                     << ":\n";

                printMatrix(roz);
            }
            else
            {
                pom = true;
                break;
            }
        }

        for(int i = k + 1; i < N; i++)
        {
            double m = roz[i][k] / roz[k][k];

            for(int j = k; j <= N; j++)
            {
                roz[i][j] -= m * roz[k][j];

                if(fabs(roz[i][j]) < 1e-10)
                    roz[i][j] = 0;
            }
        }

        cout << "krok "
             << krok++
             << ":\n";

        printMatrix(roz);
    }

    if(pom)
    {
        bool zeroRow = false;
        bool bad = false;

        for(int i = 0; i < N; i++)
        {
            if(wierszZero(roz, i))
            {
                zeroRow = true;

                if(fabs(roz[i][N]) > 1e-10)
                    bad = true;
            }
        }

        if(bad)
            cout << "Uklad sprzeczny\n";
        else if(zeroRow)
            cout << "Nieskonczenie wiele rozwiazan\n";
        else
            cout << "Brak rozwiazania jednoznacznego\n";

        return;
    }

    vector<double> x(N);

    for(int i = N - 1; i >= 0; i--)
    {
        double sum = 0.0;

        for(int j = i + 1; j < N; j++)
            sum += roz[i][j] * x[j];

        x[i] = (roz[i][N] - sum) / roz[i][i];
    }

    cout << "rozwiazanie:\n";

    for(int i = 0; i < N; i++)
        cout << "x" << i << " = " << x[i] << endl;

    cout << "Sprawdzenie poprawnosci wynikow:\n";

    sprawdz(A, b, x);
}

} // namespace lab04
