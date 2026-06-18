//plik nagłówkowy ma zostać dołączony tylko jeden raz
#pragma once

#include <fstream>
#include <string>
#include <vector>

using namespace std;


//Struktury punktów i wyników
struct Punkt
{
    double x;
    double fx;
};

struct Wynik
{
    vector<double> t;
    vector<double> T;
};

string liczbaDoCSV(double x);
