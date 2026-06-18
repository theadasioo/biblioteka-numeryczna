#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include "lab_03.h"

using namespace std;

namespace lab03 {



// ================= Wczytywanie danych =================

bool wczytajDane2(const string& nazwaPliku,
                  vector<double>& a,
                  vector<double>& xi)
{
    ifstream plik(nazwaPliku);
    if(!plik.is_open()){
        cout<<"Nie mozna otworzyc "<<nazwaPliku<<endl;
        return false;
    }

    string linia;

    getline(plik,linia);
    getline(plik,linia);

    {
        stringstream ss(linia);
        string tmp;
        while(ss>>tmp){
            size_t pos = tmp.find('=');
            if(pos!=string::npos){
                double val = stod(tmp.substr(pos+1));
                a.push_back(val);
            }
        }
    }

    getline(plik,linia);

    {
        stringstream ss(linia);
        string tmp;
        ss>>tmp;
        double v;
        while(ss>>v)
            xi.push_back(v);
    }

    return true;
}

bool wczytajDane1(const string& nazwaPliku, vector<Punkt>& dane)
{
    ifstream plik(nazwaPliku);
    if(!plik.is_open()){
        cout<<"Nie mozna otworzyc pliku "<<nazwaPliku<<endl;
        return false;
    }

    string linia;
    vector<double> xi, fxi;

    getline(plik,linia);
    getline(plik,linia);

    {
        stringstream ss(linia);
        string tmp; ss>>tmp;
        double v;
        while(ss>>v) xi.push_back(v);
    }

    getline(plik,linia);

    {
        stringstream ss(linia);
        string tmp; ss>>tmp;
        double v;
        while(ss>>v) fxi.push_back(v);
    }

    for(size_t i=0;i<xi.size();i++){
        dane.push_back({xi[i], fxi[i]});
    }

    return true;
}

// ================= Wielomiany =================

double wielomianNaturalny(vector<double>& a, double x, int stopien)
{
    double wynik = 0.0;

    for(int i = 0; i <= stopien; i++){
        double potega = 1.0;
        for(int j = 0; j < i; j++)
            potega *= x;
        wynik += a[i] * potega;
    }

    return wynik;
}

double horner(vector<double>& a, double x, int stopien)
{
    double wynik = a[stopien];

    for(int i = stopien - 1; i >= 0; i--){
        wynik = wynik * x + a[i];
    }

    return wynik;
}

// ================= Newton =================

vector<double> newton(const vector<double>& x, const vector<double>& y)
{
    int n = (int)x.size();
    vector<vector<double>> D(n, vector<double>(n, 0.0));

    for(int i = 0; i < n; i++)
        D[i][0] = y[i];

    for(int j = 1; j < n; j++){
        for(int i = j; i < n; i++){
            D[i][j] = (D[i][j-1] - D[i-1][j-1]) / (x[i] - x[i-j]);
        }
    }

    vector<double> b;
    for(int i = 0; i < n; i++)
        b.push_back(D[i][i]);

    return b;
}

double newtonRozwiazanie(const vector<double>& b,
                  const vector<double>& x,
                  double t){
    double wynik = b[0];
    double iloczyn = 1.0;

    for(int i = 1; i < (int)b.size(); i++){
        iloczyn *= (t - x[i-1]);
        wynik += b[i] * iloczyn;
    }

    return wynik;
}

// ================= CSV =================

bool zapiszNewtonCSV(const string& nazwaPliku,
                     const vector<double>& b,
                     const vector<double>& x,
                     const vector<Punkt>& dane){

    ofstream plik(nazwaPliku);

    if(!plik.is_open()){
        cout<<"blad zapisu "<<nazwaPliku<<endl;
        return false;
    }

    double start = dane.front().x;
    double koniec = dane.back().x;

    for(double t = start; t <= koniec; t += 0.1){
        double wynik = newtonRozwiazanie(b, x, t);
        plik << liczbaDoCSV(t) << ";" << liczbaDoCSV(wynik) << endl;
    }

    plik.close();

    ofstream plik2(nazwaPliku, ios::app);
    plik2 << "\n\n";
    plik2.close();

    ofstream plik3(nazwaPliku, ios::app);

    for(int i = 0; i < (int)dane.size(); i += 5){
        plik3 << liczbaDoCSV(dane[i].x) << ";" << liczbaDoCSV(dane[i].fx) << endl;
    }

    plik3.close();

    return true;
}

} // namespace lab03
