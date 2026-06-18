#pragma once
#include "common.h"


namespace lab11 {

string liczbaDoCSV(double x);

double f1(double x);
double df1(double x);
double f2(double x);
double df2(double x);
double f3(double x);
double df3(double x);

double newton(double (*f)(double), double (*df)(double), double x0, string filename, double eps = 1e-10, int maxIter = 100);
double df_num(double (*f)(double), double x);
double newton_numeryczny(double (*f)(double), double x0, string filename, double eps = 1e-10, int maxIter = 100);
double sieczne(double (*f)(double), double x0, double x1, string filename, double eps = 1e-10, int maxIter = 100);

} // namespace lab11
