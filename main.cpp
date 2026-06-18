#include <iostream>
#include <sstream>
#include <limits>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <iomanip>

#include "lab_02.h"
#include "lab_03.h"
#include "lab_04.h"
#include "lab_05.h"
#include "lab_06.h"
#include "lab_07.h"
#include "lab_08.h"
#include "lab_10.h"
#include "lab_11.h"
#include "lab_12.h"

using namespace std;

// wyświetla komunikat i pobiera cały tekst wpisany przez użytkownika
static string read_line(const string& prompt)
{
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}


// pobiera od użytkownika liczbę lub inną wartość typu T
// jeżeli użytkownik naciśnie Enter bez wpisywania danych,
// zostanie użyta wartość domyślna
template<typename T>
static T read_value(const string& prompt, T def)
{
    while (true)
    {
        string line = read_line(prompt);
        if (line.empty()) return def;
        stringstream ss(line);
        T value;
        if (ss >> value) return value;
        cout << "Bledna wartosc, sproboj ponownie.\n";
    }
}

// wczytuje z pliku punkty wykorzystywane później
// do interpolacji lub innych obliczeń
static vector<Punkt> load_points(const string& file)
{
    vector<Punkt> dane;
    if (!lab02::wczytajDane(file, dane))
    {
        return {};
    }
    return dane;
}


// funkcja odpowiedzialna za logikę interpolacji
static void interpolation_menu()
{
    // wyświetlenie menu i zapisanie opcji wybranej przez użytkownika
    cout << "\nINTERPOLACJA\n";
    cout << "1. Lagrange\n";
    cout << "2. Newton\n";
    int choice = read_value<int>("Wybor: ", 1);

    string file = read_line("Plik z punktami (Enter = data/interpolation_points.txt): ");
    if (file.empty()) file = "data/interpolation_points.txt";

    vector<Punkt> dane = load_points(file);
    if (dane.empty()) return;

    double x = read_value<double>("Podaj x: ", dane.front().x);

    // wybranie metody interpolacji
    // 1 -> Lagrange
    // 2 -> Newton
    if (choice == 1)
    {
        cout << "Lagrange(" << x << ") = " << lab02::lagrange(x, dane) << "\n";

        // zapis wyników do .csv
        string csv = read_line("Nazwa pliku CSV do zapisu (Enter = pomin): ");
        if (!csv.empty())
        {
            vector<Punkt> wyniki;
            double xmin = dane.front().x;
            double xmax = dane.back().x;
            int N = 200;
            for (int i = 0; i <= N; ++i)
            {
                double xi = xmin + (xmax - xmin) * i / N;
                wyniki.push_back({xi, lab02::lagrange(xi, dane)});
            }
            lab02::zapiszCSV(csv, wyniki);
            cout << "Zapisano do " << csv << "\n";
        }
    }
    else
    {
        vector<double> xs, ys;
        for (const auto& p : dane)
        {
            xs.push_back(p.x);
            ys.push_back(p.fx);
        }

        vector<double> b = lab03::newton(xs, ys);
        cout << "Newton(" << x << ") = " << lab03::newtonRozwiazanie(b, xs, x) << "\n";

        // zapis wyników do .csv
        string csv = read_line("Nazwa pliku CSV do zapisu (Enter = pomin): ");
        if (!csv.empty())
        {
            lab03::zapiszNewtonCSV(csv, b, xs, dane);
            cout << "Zapisano do " << csv << "\n";
        }
    }
}

// funkcja odpowiedzialna za logikę rozwiązywania układów liniowych
static void linear_system_menu()
{
    // wyświetlenie menu
    cout << "\nUKLADY LINIOWE\n";
    cout << "1. Gauss\n";
    cout << "2. LU\n";

    int choice = read_value<int>("Wybor: ", 1);

    // odczyt pliku z układem do rozwiązania
    string file =
        read_line("Plik z ukladem (Enter = data/system.txt): ");

    if(file.empty())
        file = "data/system.txt";


    // uruchomienie odpowiedniej metody
    // 1 -> Gauss
    // 2 -> LU
    if(choice == 1)
    {
        lab04::uruchom(file);
    }
    else
    {
        lab05::uruchom(file);
    }
}

// funkcja odpowiedzialna za logikę całowania numerycznego
static void integration_menu()
{
    // wyświetlenie menu i odczyt wyboru użytkownika
    cout << "\nCALKOWANIE NUMERYCZNE\n";
    cout << "1. Wielomian z pliku\n";
    cout << "2. f1(x)=5x^3-12x^2-x+3\n";
    cout << "3. f2(x)=(x-1)e^(cos(x^4))\n";

    int fchoice = read_value<int>("Wybor funkcji: ", 1);

    cout << "\nMETODA\n";
    cout << "1. Trapezy\n";
    cout << "2. Simpson\n";
    cout << "3. Gauss-Legendre\n";
    cout << "4. Gauss zlozony\n";
    cout << "5. Porownaj wszystkie metody\n";

    int mchoice = read_value<int>("Wybor metody: ", 1);

    double (*f)(double) = nullptr;
    double A = 0.0;
    double B = 0.0;
    double exact = NAN;
    bool hasExact = false;

    vector<double> wspol;
    int stopien = 0;

    // wybór metody całkowania numerycznego
    if (fchoice == 1)
    {
        string file = read_line("Plik z wielomianem (Enter = data/dane.txt): ");
        if (file.empty())
            file = "data/dane.txt";

        lab06::wczytaj(file, wspol, stopien, A, B);
        lab06::wsp = wspol;
        f = lab06::f_wielomian;
        exact = lab06::dokladna(wspol, stopien, A, B);
        hasExact = true;
    }
    else if (fchoice == 2)
    {
        f = lab07::f1;
        A = read_value<double>("A: ", -2.0);
        B = read_value<double>("B: ", 3.0);
        exact = lab07::referencja(f, A, B);
        hasExact = true;
    }
    else
    {
        f = lab07::f2;
        A = read_value<double>("A: ", 1.0);
        B = read_value<double>("B: ", 2.1);
        exact = lab07::referencja(f, A, B);
        hasExact = true;
    }

    // w przypadku porównania metod pytamy użytkownika o podanie zakresu podprzedziałów dla których ma być liczone porównanie
    if (mchoice == 5)
    {
        int Nstart = read_value<int>("N poczatkowe: ", 2);
        int Nend = read_value<int>("N koncowe: ", 50);
        int Nstep = read_value<int>("Przyrost N: ", 2);

        if (Nstep <= 0)
        {
            cout << "Blad: przyrost N musi byc dodatni.\n";
            return;
        }

        if (Nend < Nstart)
        {
            cout << "Blad: N koncowe musi byc >= N poczatkowe.\n";
            return;
        }

        cout << fixed << setprecision(15);
        cout << "\nPorownanie metod:\n";

        ofstream csv("porownanie_metod.csv");
        csv << "N;trapezy;simpson;gauss2;gauss3;gauss4\n";

        // główna pętla porównania
        for (int N = Nstart; N <= Nend; N += Nstep)
        {
            double t = lab06::trapezy(f, A, B, N);
            double s = lab06::simpson(f, A, B, N);
            double g2 = lab07::gauss_zlozony(f, A, B, N, 2);
            double g3 = lab07::gauss_zlozony(f, A, B, N, 3);
            double g4 = lab07::gauss_zlozony(f, A, B, N, 4);

            double et = fabs(t - exact);
            double es = fabs(s - exact);
            double e2 = fabs(g2 - exact);
            double e3 = fabs(g3 - exact);
            double e4 = fabs(g4 - exact);


            // wyświetlenie w terminalu informacji o policzonych błędach oraz ich zapis do pliku .csv
            cout << "N = " << N
                 << " | T = " << et
                 << " | S = " << es
                 << " | G2 = " << e2
                 << " | G3 = " << e3
                 << " | G4 = " << e4
                 << endl;

            csv << N << ";"
                << et << ";"
                << es << ";"
                << e2 << ";"
                << e3 << ";"
                << e4 << "\n";
        }

        csv.close();
        return;
    }

    int N = read_value<int>("Liczba podzialow N: ", 100);
    double wynik = 0.0;

    if (mchoice == 1)
    {
        wynik = lab06::trapezy(f, A, B, N);

    }
    else if (mchoice == 2)
    {
        wynik = lab06::simpson(f, A, B, N);
    }
    else if (mchoice == 3)
    {
        int n = read_value<int>("Rzad Gaussa (2,3,4): ", 2);
        wynik = lab07::gauss_legendre(f, A, B, n);
    }
    else
    {
        int n = read_value<int>("Rzad Gaussa (2,3,4): ", 2);
        wynik = lab07::gauss_zlozony(f, A, B, N, n);
    }

    cout << "\nWynik = " << wynik << endl;


    // wyliczenie błędu między wartością dokładną a wynikiem przybliżonym
    if (hasExact)
    {
        cout << "Blad = " << fabs(exact - wynik) << endl;
    }
}

// funkcja odpowiedzialna za logikę aproksymacji
static void approximation_menu()
{

    // wyświetlenie menu i wybór opcji przez użytkownika
    cout << "\nAPROKSYMACJA\n";
    cout << "1. Funkcja f(x)=exp(x)sin(5x)-x^3\n";
    cout << "2. Wielomian z pliku\n";

    int fchoice = read_value<int>("Wybor funkcji: ", 1);

    double (*funkcja)(double) = nullptr;

    double A;
    double B;


    // w przypadku wybrania przygotowanej funkcji pozwalamy użytkownikowi wybrać przedziały
    if(fchoice == 1)
    {
        funkcja = lab08::f;

        A = read_value<double>("A: ", 8.0);
        B = read_value<double>("B: ", 10.0);
    }
    // w przypadku wyboru wielomianu prosimy użytkownika o podanie ścieżki do pliku z danymi wielomianu
    else 
    {
        string file = read_line("Plik z wielomianem (Enter = data/dane.txt): ");

        if(file.empty())
            file = "data/dane.txt";

        vector<double> wspol;
        int stopienWielomianu;

        lab06::wczytaj( file, wspol, stopienWielomianu, A, B);

        lab06::wsp = wspol;

        funkcja = lab06::f_wielomian;
    }

    // 2 możliwości - obliczenie dla wybranego stopnia lub porównanie kilku
    cout << "\n";
    cout << "1. Aproksymacja dla wybranego stopnia\n";
    cout << "2. Porownanie stopni aproksymacji\n";

    int mode = read_value<int>("Wybor: ", 1);

    if(mode == 1)
    {
        int stopien = read_value<int>("Stopien aproksymacji: ", 3);

        vector<vector<double>> A_macierz;
        vector<double> b;
        vector<double> wsp;

        bool ok = lab08::policzAproksymacje(funkcja, A, B, stopien, A_macierz, b, wsp);

        if(!ok)
        {
            cout << "Nie udalo sie policzyc aproksymacji.\n";
            return;
        }

        cout << "\n====================================\n";
        cout << "STOPIEN = "
             << stopien
             << endl;
        cout << "====================================\n";

        cout << "\nMACIERZ A:\n\n";

        lab08::printMatrix(A_macierz);

        cout << "WEKTOR b:\n\n";

        for(int i = 0; i < (int)b.size(); i++)
        {
            cout << setw(18) << b[i] << endl;
        }

        cout << "\nWSPOLCZYNNIKI:\n\n";

        for(int i = 0; i < (int)wsp.size(); i++)
        {
            cout << "a[" << i << "] = " << wsp[i] << endl;
        }

        cout << "\nSTATYSTYKI BLEDU:\n\n";

        cout << "Maksymalny blad = " << lab08::maksymalnyBlad( funkcja, A, B, wsp) << endl;

        cout << "Sredni blad = " << lab08::sredniBlad( funkcja, A, B, wsp ) << endl;

        string zapis = read_line( "\nZapisac aproksymacja.csv? (t/n): " );

        if(!zapis.empty() &&(zapis[0] == 't' || zapis[0] == 'T'))
        {
            lab08::zapiszAproksymacjaCSV("aproksymacja.csv", funkcja, A, B, wsp);

            cout << "Zapisano aproksymacja.csv\n";
        }
    }
    // pytamy o maksymalny stopień aproksymacji dla którego ma być wykonane porównanie
    else
    {
        int maxStopien = read_value<int>( "Maksymalny stopien aproksymacji: ", 6);

        vector<vector<double>> wszystkieBledy;
        vector<double> srednieBledy;
        vector<double> xValues;

        for(int stopien = 1; stopien <= maxStopien; stopien++)
        {
            vector<vector<double>> A_macierz;
            vector<double> b;
            vector<double> wsp;

            bool ok = lab08::policzAproksymacje( funkcja, A, B, stopien, A_macierz, b, wsp );

            if(!ok)
                continue;

            cout << "\n====================================\n";
            cout << "STOPIEN = "
                 << stopien
                 << endl;
            cout << "====================================\n";

            cout << "\nMACIERZ A:\n\n";

            lab08::printMatrix( A_macierz);

            cout << "WEKTOR b:\n\n";

            for(int i = 0; i < (int)b.size(); i++)
            {
                cout << setw(18) << b[i] << endl;
            }

            cout << "\nWSPOLCZYNNIKI:\n\n";

            for(int i = 0; i < (int)wsp.size(); i++)
            {
                cout << "a[" << i << "] = " << wsp[i] << endl;
            }

            vector<double> bledyDlaStopnia;

            double maxBlad = 0.0;
            double sumaBlad = 0.0;
            int licznik = 0;

            for(double x = A; x <= B + 1e-12; x += 0.05)
            {
                double blad = fabs( funkcja(x) - lab08::aproksymacja(x, wsp));

                bledyDlaStopnia.push_back( blad);

                if(blad > maxBlad)
                {
                    maxBlad = blad;
                }

                sumaBlad += blad;

                licznik++;

                if(stopien == 1)
                {
                    xValues.push_back(x);
                }
            }

            wszystkieBledy.push_back(bledyDlaStopnia);

            srednieBledy.push_back(sumaBlad / licznik);

            //wyświetlenie danych o błędach
            cout << "\nSTATYSTYKI BLEDU:\n\n";

            cout << "Maksymalny blad = " << maxBlad << endl;

            cout << "Sredni blad = " << sumaBlad / licznik << endl;
        }

        // pozostawiamy użytkownikowi możliwość wybory czy zapisać porównanie do pliku .csv
        string zapis = read_line( "\nZapisac wyniki do CSV? (t/n): ");

        if(!zapis.empty() && (zapis[0] == 't' || zapis[0] == 'T'))
        {
            lab08::zapiszBledyCSV("bledy.csv", xValues, wszystkieBledy, srednieBledy );

            if(maxStopien >= 1)
            {
                vector<vector<double>> A_macierz;
                vector<double> b;
                vector<double> wsp;

                if(lab08::policzAproksymacje( funkcja, A, B, maxStopien, A_macierz, b, wsp ))
                {
                    lab08::zapiszAproksymacjaCSV( "aproksymacja.csv", funkcja, A, B, wsp);
                }
            }

            cout << "Zapisano bledy.csv\n";
            cout << "Zapisano aproksymacja.csv\n";
        }
    }
}

// funkcja odpowiedzialna za logikę obliczania równań różniczkowych
static void ode_menu()
{
    // wyświetlenie menu
    cout << "\nROWNANIA ROZNICZKOWE\n";
    cout << "1. Euler\n";
    cout << "2. Heun\n";
    cout << "3. Punkt srodkowy\n";
    cout << "4. RK4\n";
    int choice = read_value<int>("Wybor: ", 1);
    
    // parametry przekazywane przez użytkownika
    double T0 = read_value<double>("T0: ", 5401.0);
    double alpha = read_value<double>("alpha: ", 1e-12);
    double beta = read_value<double>("beta: ", 0.0);
    double t_end = read_value<double>("Czas koncowy: ", 5401.0);
    double h = read_value<double>("Krok h: ", 1.0);
    string csv = read_line("Nazwa pliku CSV (Enter = wynik_ode.csv): ");
    if (csv.empty()) csv = "wynik_ode.csv";

    Wynik wynik;
    string metoda;
    
    // wybór odpowiedniej metody w zależności od wyboru użytkownika
    if (choice == 1) { wynik = lab10::euler(T0, alpha, beta, t_end, h); metoda = "Euler"; }
    else if (choice == 2) { wynik = lab10::heun(T0, alpha, beta, t_end, h); metoda = "Heun"; }
    else if (choice == 3) { wynik = lab10::punktSrodkowy(T0, alpha, beta, t_end, h); metoda = "Punkt srodkowy"; }
    else { wynik = lab10::rk4(T0, alpha, beta, t_end, h); metoda = "RK4"; }

    double maxBlad = 0.0, sredniBlad = 0.0, czasMaxBledu = 0.0;

    // zapis wyników do plików .csv
    lab10::zapiszCSV(csv, wynik, maxBlad, sredniBlad, czasMaxBledu, metoda);
    lab10::wypiszWyniki(metoda, h, wynik, t_end, maxBlad, sredniBlad, czasMaxBledu);
}


// funkcja odpowiedzialna za logikę równań nieliniowych
static void nonlinear_menu()
{
    // wyświetlenie menu
    cout << "\nROWNANIA NIELINIOWE\n";
    cout << "1. Newton\n";
    cout << "2. Newton numeryczny\n";
    cout << "3. Sieczne\n";
    cout << "4. Bisekcja - wszystkie zera\n";
    cout << "5. Regula falsi - wszystkie zera\n";
    int choice = read_value<int>("Wybor: ", 1);

    // dostepne funkcje dla użytkownika, zapisane sztywno w kodzie
    cout << "1. f1\n";
    cout << "2. f2\n";
    cout << "3. f3\n";
    int fchoice = read_value<int>("Wybor funkcji: ", 1);

    double (*f)(double) = nullptr;
    double (*df)(double) = nullptr;

    // przypisanie do wskaźników f i df funkcji i jej pochodnej
    if (fchoice == 1) { f = lab11::f1; df = lab11::df1; }
    else if (fchoice == 2) { f = lab11::f2; df = lab11::df2; }
    else { f = lab11::f3; df = lab11::df3; }

    double eps = read_value<double>("EPS (np. 1e-10): ", 1e-10);
    int maxIter = read_value<int>("MAX_ITER: ", 100);

    string csv = read_line("Nazwa pliku CSV (Enter = wynik_root.csv): ");
    if (csv.empty()) csv = "wynik_root.csv";

    //wywołanie odpowiednich metod w zależności od funkcji wybranej przez uzytkownika
    if (choice == 1)
    {
        double x0 = read_value<double>("x0: ", 1.0);
        double root = lab11::newton(f, df, x0, csv, eps, maxIter);
        cout << "Root = " << root << '\n';
    }
    else if (choice == 2)
    {
        double x0 = read_value<double>("x0: ", 1.0);
        double root = lab11::newton_numeryczny(f, x0, csv, eps, maxIter);
        cout << "Root = " << root << '\n';
    }
    else if (choice == 3)
    {
        double x0 = read_value<double>("x0: ", 1.0);
        double x1 = read_value<double>("x1: ", 2.0);
        double root = lab11::sieczne(f, x0, x1, csv, eps, maxIter);
        cout << "Root = " << root << '\n';
    }
    else if (choice == 4)
    {
        double a = read_value<double>("Poczatek przedzialu: ", -10.0);
        double b = read_value<double>("Koniec przedzialu: ", 10.0);
        int sub = read_value<int>("Liczba podprzedzialow: ", 100);
        lab12::znajdzWszystkieZeraBisekcja(f, a, b, sub, eps, maxIter, csv);
        cout << "Zapisano wyniki do " << csv << '\n';
    }
    else
    {
        double a = read_value<double>("Poczatek przedzialu: ", -10.0);
        double b = read_value<double>("Koniec przedzialu: ", 10.0);
        int sub = read_value<int>("Liczba podprzedzialow: ", 100);
        lab12::znajdzWszystkieZeraFalsi(f, a, b, sub, eps, maxIter, csv);
        cout << "Zapisano wyniki do " << csv << '\n';
    }
}


// GŁÓWNA FUNKCJA Z MENU
// wyświetla menu główne zagnieżdżone w pętli
// wywołuje odpowiednie funkcje w zależności od opcji wybranej z menu biblioteki numerycznej
int main()
{
    cout << fixed << setprecision(15);

    while (true)
    {
        cout << "\n==============================\n";
        cout << "   BIBLIOTEKA NUMERYCZNA\n";
        cout << "==============================\n";
        cout << "1. Interpolacja\n";
        cout << "2. Uklady liniowe\n";
        cout << "3. Calkowanie numeryczne\n";
        cout << "4. Aproksymacja\n";
        cout << "5. Rownania rozniczkowe\n";
        cout << "6. Rownania nieliniowe\n";
        cout << "0. Wyjscie\n";

        int choice = read_value<int>("Wybor: ", 0);
        if (choice == 0) break;
        if (choice == 1) interpolation_menu();
        else if (choice == 2) linear_system_menu();
        else if (choice == 3) integration_menu();
        else if (choice == 4) approximation_menu();
        else if (choice == 5) ode_menu();
        else if (choice == 6) nonlinear_menu();
        else cout << "Nieznana opcja.\n";
    }

    return 0;
}
