#pragma once
#include "common.h"


namespace lab02 {

bool wczytajDane(const string& nazwaPliku, vector<Punkt>& dane);
bool zapiszCSV(const string& nazwaPliku, vector<Punkt>& dane, bool dopisz = false);
double lagrange(double x, const vector<Punkt> dane);

} // namespace lab02
