#include <iostream>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <cstdlib>
#include "lab_07.h"

using namespace std;

namespace lab07 {


// =======================



double f1(double x) {
    return 5*pow(x,3) - 12*pow(x,2) - x + 3;
}

double f2(double x) {
    return (x - 1.0) * exp(cos(pow(x, 4.0)));
}




double gauss_legendre(double (*f)(double), double a, double b, int n) {
    if (n <= 0 || (n != 2 && n != 3 && n != 4))
    {
        cout << "Blad: rzad Gaussa musi byc 2, 3 albo 4. Program zostanie zakonczyony.\n";
        exit(1);
    }
    
    double result = 0.0;

    if(n == 2) {
        double t[2] = { -1.0/sqrt(3.0), 1.0/sqrt(3.0) };
        double w[2] = { 1.0, 1.0 };

        for(int i=0;i<2;i++) {
            double x = (b-a)/2.0 * t[i] + (a+b)/2.0;
            result += w[i] * f(x);
        }
    }

    else if(n == 3) {
        double t[3] = { -sqrt(3.0/5.0), 0.0, sqrt(3.0/5.0) };
        double w[3] = { 5.0/9.0, 8.0/9.0, 5.0/9.0 };

        for(int i=0;i<3;i++) {
            double x = (b-a)/2.0 * t[i] + (a+b)/2.0;
            result += w[i] * f(x);
        }
    }

    else if(n == 4) {
        double t1 = sqrt((3.0/7.0) - (2.0/7.0)*sqrt(6.0/5.0));
        double t2 = sqrt((3.0/7.0) + (2.0/7.0)*sqrt(6.0/5.0));

        double t[4] = { -t2, -t1, t1, t2 };

        double w1 = (18.0 + sqrt(30.0)) / 36.0;
        double w2 = (18.0 - sqrt(30.0)) / 36.0;

        double w[4] = { w2, w1, w1, w2 };

        for(int i=0;i<4;i++) {
            double x = (b-a)/2.0 * t[i] + (a+b)/2.0;
            result += w[i] * f(x);
        }
    }

    

    return (b-a)/2.0 * result;

    
}

double gauss_zlozony(double (*f)(double), double A, double B, int N, int n) {
    if (N <= 0) {
        cout << "Blad: N musi byc > 0. Program zostanie zakonczyony.\n";
        exit(1);
    }

    if (A == B) return 0.0;

    double znak = 1.0;
    if (A > B) {
        swap(A, B);
        znak = -1.0;
    }

    double h = (B - A) / N;
    double suma = 0.0;

    for (int i = 0; i < N; i++) {
        double a = A + i * h;
        double b = a + h;

        suma += gauss_legendre(f, a, b, n);
    }

    return znak * suma;
}

double referencja(double (*f)(double), double A, double B)
{
    return gauss_zlozony(f, A, B, 20000, 4);
}

} // namespace lab07
