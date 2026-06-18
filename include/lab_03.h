#pragma once
#include "common.h"


namespace lab03 {

bool wczytajDane2(const string& nazwaPliku, vector<double>& a, vector<double>& xi);
bool wczytajDane1(const string& nazwaPliku, vector<Punkt>& dane);

double wielomianNaturalny(vector<double>& a, double x, int stopien);
double horner(vector<double>& a, double x, int stopien);

vector<double> newton(const vector<double>& x, const vector<double>& y);
double newtonRozwiazanie(const vector<double>& b, const vector<double>& x, double t);

bool zapiszNewtonCSV(const string& nazwaPliku, const vector<double>& b, const vector<double>& x, const vector<Punkt>& dane);

} // namespace lab03
