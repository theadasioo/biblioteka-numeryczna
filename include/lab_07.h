#ifndef LAB_07_H
#define LAB_07_H

#include "common.h"

namespace lab07 {

string liczbaDoCSV(double x);

double f1(double x);
double f2(double x);



double gauss_legendre(double (*f)(double), double a, double b, int n);
double gauss_zlozony(double (*f)(double), double A, double B, int N, int n);


double referencja(double (*f)(double), double A, double B);

}

#endif