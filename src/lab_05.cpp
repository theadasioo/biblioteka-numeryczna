#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "lab_05.h"

using namespace std;

namespace lab05 {


void swap_rows(vector<vector<double>> &A, vector<double> &b, int r1, int r2) {
    swap(A[r1], A[r2]);
    swap(b[r1], b[r2]);
}

bool wczytajDane(const string& nazwaPliku,
                 int& N,
                 vector<double>& b,
                 vector<vector<double>>& A)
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

    if ((int)b.size() != N)
    {
        cout << "Zla liczba elementow wektora b" << endl;
        return false;
    }

    getline(plik, linia);

    A.assign(N, vector<double>(N));

    for(int i = 0; i < N; i++)
    {
        getline(plik, linia);

        stringstream ss3(linia);

        for(int j = 0; j < N; j++)
        {
            if(!(ss3 >> A[i][j]))
            {
                cout << "Za malo elementow w macierzy A" << endl;
                return false;
            }
        }
    }

    return true;
}

void printMatrix(const vector<vector<double>>& m)
{
    cout << fixed << setprecision(4);

    for(int i = 0; i < (int)m.size(); i++)
    {
        for(int j = 0; j < (int)m[i].size(); j++)
        {
            cout << setw(12) << m[i][j];
        }

        cout << endl;
    }

    cout << "=============================================================================\n";
}

void LU(vector<vector<double>> &A, vector<vector<double>> &L, vector<vector<double>> &U, vector<double> &b, int N) {
    for (int i = 0; i < N; i++) {
        L[i][i] = 1.0;
    }

    for (int k = 0; k < N; k++) {

        cout << "krok: " << k << endl;

        if (abs(A[k][k]) < 1e-12) {
            int pivot = -1;
            double max_val = 0.0;

            for (int i = k + 1; i < N; i++) {
                if (abs(A[i][k]) > max_val) {
                    max_val = abs(A[i][k]);
                    pivot = i;
                }
            }

            if (pivot == -1 || max_val < 1e-12) {
                cout << "Brak pivota\n";
                return;
            }

            cout << "Zamiana wierszy: " << k << " <-> " << pivot << endl;

            swap_rows(A, b, k, pivot);

            for (int j = 0; j < k; j++) {
                swap(L[k][j], L[pivot][j]);
            }

            cout << "Macierz A po zamianie wierszy:\n";
            printMatrix(A);
        }

        for (int j = k; j < N; j++) {
            double suma = 0.0;
            for (int p = 0; p < k; p++) {
                suma += L[k][p] * U[p][j];
            }
            U[k][j] = A[k][j] - suma;
        }

        if (abs(U[k][k]) < 1e-12) {
            cout << "Zero na przekatnej U\n";
            return;
        }

        for (int i = k + 1; i < N; i++) {
            double suma = 0.0;
            for (int p = 0; p < k; p++) {
                suma += L[i][p] * U[p][k];
            }
            L[i][k] = (A[i][k] - suma) / U[k][k];
        }

        cout << "L:\n";
        printMatrix(L);
        cout << "U:\n";
        printMatrix(U);
    }
}

vector<double> liczZ(const vector<vector<double>> &L, const vector<double> &b, int N) {
    vector<double> z(N);

    for (int i = 0; i < N; i++) {
        double suma = 0.0;
        for (int j = 0; j < i; j++) {
            suma += L[i][j] * z[j];
        }
        z[i] = b[i] - suma;
    }

    return z;
}

vector<double> liczX(const vector<vector<double>> &U, const vector<double> &z, int N) {
    vector<double> x(N);

    for (int i = N - 1; i >= 0; i--) {
        double suma = 0.0;
        for (int j = i + 1; j < N; j++) {
            suma += U[i][j] * x[j];
        }

        if (abs(U[i][i]) < 1e-12) {
            cout << "Dzielenie przez zero\n";
            exit(0);
        }

        x[i] = (z[i] - suma) / U[i][i];
    }

    return x;
}

int check_system(const vector<vector<double>> &A, const vector<double> &b, int N) {
    int zero_rows = 0;

    for (int i = 0; i < N; i++) {
        bool all_zero = true;

        for (int j = 0; j < N; j++) {
            if (abs(A[i][j]) > 1e-12) {
                all_zero = false;
                break;
            }
        }

        if (all_zero) {
            if (abs(b[i]) > 1e-12) {
                return 2;
            } else {
                zero_rows++;
            }
        }
    }

    if (zero_rows > 0) return 1;
    return 0;
}

void sprawdz(const vector<vector<double>> &A, const vector<double> &b, const vector<double> &x) {
    int N = (int)A.size();

    for (int i = 0; i < N; i++) {
        double suma = 0.0;
        for (int j = 0; j < N; j++) {
            suma += A[i][j] * x[j];
        }
        cout << suma << " = " << b[i] << "\n";
    }
}

void uruchom(const string& nazwaPliku)
{
    int N;
    vector<double> b;
    vector<vector<double>> A;

    if (!wczytajDane(nazwaPliku, N, b, A))
    {
        cout << "nie ma pliku";
        return;
    }

    vector<vector<double>> A_copy = A;
    vector<double> b_copy = b;

    vector<vector<double>> L(N, vector<double>(N, 0.0));
    vector<vector<double>> U(N, vector<double>(N, 0.0));

    LU(A, L, U, b, N);

    vector<double> z = liczZ(L, b, N);

    int status = check_system(U, z, N);

    if (status == 2)
    {
        cout << "Uklad sprzeczny\n";
        return;
    }

    if (status == 1)
    {
        cout << "Nieskonczenie wiele rozwiazan\n";
        return;
    }

    cout << "z = [ ";

    for (int i = 0; i < N; i++)
    {
        cout << z[i];

        if (i != N - 1)
            cout << ", ";
    }

    cout << " ]\n";

    vector<double> x = liczX(U, z, N);

    cout << "rozwiazanie:\n";

    for (int i = 0; i < N; i++)
        cout << "x" << i << " = " << x[i] << endl;

    cout << "\n";

    sprawdz(A_copy, b_copy, x);
}

} // namespace lab05
