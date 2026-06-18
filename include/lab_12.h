#pragma once
#include "common.h"


namespace lab12 {

string liczbaDoCSV(double x);

double f1(double x);
double f2(double x);
double f3(double x);

bool czyJuzZnaleziony(const vector<double>& zera, double x, double tol = 1e-6);
double bisekcja(double (*f)(double), double a, double b, double eps, int maxIter, ofstream& file, int nrZera);
double regula_falsi(double (*f)(double), double a, double b, double eps, int maxIter, ofstream& file, int nrZera);
void znajdzWszystkieZeraBisekcja(double (*f)(double), double poczatek, double koniec, int liczbaPodprzedzialow, double eps, int maxIter, const string& filename);
void znajdzWszystkieZeraFalsi(double (*f)(double), double poczatek, double koniec, int liczbaPodprzedzialow, double eps, int maxIter, const string& filename);

} // namespace lab12
