#ifndef LAB_06_H
#define LAB_06_H

#include "common.h"

namespace lab06 {

extern vector<double> wsp;

void wczytaj(const string& nazwaPliku, vector<double>& a, int& n, double& A, double& B);

double horner(const vector<double>& a, int n, double x);

double f_wielomian(double x);
double f_cos(double x);

double trapezy(double (*f)(double), double A, double B, int N);
double simpson(double (*f)(double), double A, double B, int N);
double dokladna(const vector<double>& a, int n, double A, double B);


} // namespace lab06

#endif