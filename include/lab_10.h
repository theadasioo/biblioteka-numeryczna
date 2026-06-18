#pragma once
#include "common.h"


namespace lab10 {

string liczbaDoCSV(double x);
double f(double T, double alpha, double beta);
double rozwiazanieDokladne(double x);
Wynik euler(double T0, double alpha, double beta, double czasKoncowy, double h);
Wynik heun(double T0, double alpha, double beta, double czasKoncowy, double h);
Wynik punktSrodkowy(double T0, double alpha, double beta, double czasKoncowy, double h);
Wynik rk4(double T0, double alpha, double beta, double czasKoncowy, double h);
void zapiszCSV(const string& nazwaPliku, const Wynik& wynik, double& maxBlad, double& sredniBlad, double& czasMaxBledu, const string& metoda);
void wypiszWyniki(const string& metoda, double h, const Wynik& wynik, double czasKoncowy, double maxBlad, double sredniBlad, double czasMaxBledu);

} // namespace lab10
