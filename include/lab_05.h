#pragma once
#include "common.h"

namespace lab05 {

void swap_rows(vector<vector<double>> &A, vector<double> &b, int r1, int r2);

bool wczytajDane(const string& nazwaPliku,
                 int& N,
                 vector<double>& b,
                 vector<vector<double>>& A);

void printMatrix(const vector<vector<double>>& m);

void LU(vector<vector<double>> &A,
        vector<vector<double>> &L,
        vector<vector<double>> &U,
        vector<double> &b,
        int N);

vector<double> liczZ(const vector<vector<double>> &L,
                     const vector<double> &b,
                     int N);

vector<double> liczX(const vector<vector<double>> &U,
                     const vector<double> &z,
                     int N);

int check_system(const vector<vector<double>> &A,
                 const vector<double> &b,
                 int N);

void sprawdz(const vector<vector<double>> &A,
             const vector<double> &b,
             const vector<double> &x);

void uruchom(const string& nazwaPliku);

}