#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <algorithm>
#include "lab_02.h"

using namespace std;

namespace lab02 {


//===============================================
// FUNKCJE

bool wczytajDane(const string& nazwaPliku, vector<Punkt>& dane)
{
    ifstream plik(nazwaPliku);

    if(!plik.is_open()){
        cout<<"Nie mozna otworzyc pliku "<<nazwaPliku<<endl;
        return false;
    }

    string linia;
    vector<double> xi;
    vector<double> fxi;

    getline(plik,linia); // pomijamy l.p.

    getline(plik,linia); // xi
    {
        stringstream ss(linia);
        string tmp;
        ss>>tmp;

        double v;
        while(ss>>v)
            xi.push_back(v);
    }

    getline(plik,linia); // f(xi)
    {
        stringstream ss(linia);
        string tmp;
        ss>>tmp;

        double v;
        while(ss>>v)
            fxi.push_back(v);
    }

    if(xi.size() == 0){
        cout << "brak danych w pliku" << endl;
        return false;
    }

    if(xi.size()!=fxi.size()){
        cout<<"Rozna liczba xi i f(xi)"<<endl;
        return false;
    }

    for(size_t i=0; i < xi.size(); i++){
        Punkt p;
        p.x=xi[i];
        p.fx=fxi[i];
        dane.push_back(p);
    }

    return true;
}

bool zapiszCSV(const string& nazwaPliku, vector<Punkt>& dane, bool dopisz)
{
    ofstream plik;

    if(dopisz)
        plik.open(nazwaPliku, ios::app);
    else
        plik.open(nazwaPliku);

    if(!plik.is_open()){
        cout<<"Nie mozna zapisac pliku "<<nazwaPliku<<endl;
        return false;
    }

    for(size_t i=0;i<dane.size();i++){
        plik<<liczbaDoCSV(dane[i].x)<<";"<<liczbaDoCSV(dane[i].fx)<<endl;
    }

    return true;
}

double lagrange(double x, const vector<Punkt> dane)
{
    int n = (int)dane.size();

    double L = 0.0;

    for(int i=0; i < n; i++){
        double l = 1.0;

        for(int j=0; j<n; j++){
            if(i != j){
                l *= (x - dane[j].x) / (dane[i].x - dane[j].x);
            }
        }
        L += dane[i].fx * l;
    }
    return L;
}

} // namespace lab02
