#pragma once

#include "common.h"

namespace lab04 {

bool wczytajDane(const string& nazwaPliku,
                 int& N,
                 vector<double>& b,
                 vector<vector<double>>& A);

void printMatrix(const vector<vector<double>>& m);

bool wierszZero(vector<vector<double>>& roz, int i);

void sprawdz(vector<vector<double>>& A,
             vector<double>& b,
             vector<double>& x);

void uruchom(const string& nazwaPliku);

}