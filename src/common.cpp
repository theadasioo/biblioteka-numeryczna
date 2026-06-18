#include "common.h"

#include <cmath>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

string liczbaDoCSV(double x)
{
    if (isnan(x)) return "nan";

    stringstream ss;
    ss << fixed << setprecision(15) << x;

    string s = ss.str();
    replace(s.begin(), s.end(), '.', ',');

    return s;
}


namespace lab06 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab07 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab08 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab09 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab10 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab11 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
namespace lab12 { string liczbaDoCSV(double x) { return ::liczbaDoCSV(x); } }
