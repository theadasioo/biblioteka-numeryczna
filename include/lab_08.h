#ifndef LAB_08_H
#define LAB_08_H

#include "common.h"
#include <vector>
#include <string>

using namespace std;

namespace lab08
{

double f(double x);

double potega(double x, int n);

double trapezy(
    double (*funkcja)(double),
    double A,
    double B,
    int N
);

double aproksymacja(
    double x,
    const vector<double>& a
);

double elementA(
    int i,
    int j,
    double A,
    double B
);

double elementB(
    double (*funkcja)(double),
    int i,
    double A,
    double B
);

void printMatrix(
    const vector<vector<double>>& macierz
);

bool gauss(
    vector<vector<double>>& roz,
    vector<double>& wynik
);

bool policzAproksymacje(
    double (*funkcja)(double),
    double A,
    double B,
    int stopien,
    vector<vector<double>>& A_macierz,
    vector<double>& b,
    vector<double>& wsp
);

double sredniBlad(
    double (*funkcja)(double),
    double A,
    double B,
    const vector<double>& wsp
);

double maksymalnyBlad(
    double (*funkcja)(double),
    double A,
    double B,
    const vector<double>& wsp
);

void zapiszAproksymacjaCSV(
    const string& nazwa,
    double (*funkcja)(double),
    double A,
    double B,
    const vector<double>& wsp
);

void zapiszBledyCSV(
    const string& nazwa,
    const vector<double>& xValues,
    const vector<vector<double>>& wszystkieBledy,
    const vector<double>& srednieBledy
);

} // namespace lab08

#endif