Biblioteka Numeryczna
Opis projektu

Biblioteka Numeryczna jest konsolową biblioteką napisaną w języku C++, zawierającą zestaw metod numerycznych wykorzystywanych do rozwiązywania typowych problemów obliczeniowych. Projekt został zorganizowany w sposób modułowy, tak aby każda grupa metod była oddzielona logicznie i mogła być używana niezależnie od pozostałych.

Program działa w postaci menu tekstowego uruchamianego w terminalu. Użytkownik wybiera interesujący go dział biblioteki, a następnie podaje dane wejściowe wymagane przez wybraną metodę. W zależności od modułu dane mogą być wczytywane z plików tekstowych albo wpisywane bezpośrednio z klawiatury.

Biblioteka obejmuje następujące obszary:

- interpolację,
- rozwiązywanie układów równań liniowych,
- całkowanie numeryczne,
- aproksymację,
- rozwiązywanie równań różniczkowych,
- rozwiązywanie równań nieliniowych.

Interfejs programu

Po uruchomieniu programu wyświetlane jest menu główne:

==============================
   BIBLIOTEKA NUMERYCZNA
==============================
1. Interpolacja
2. Uklady liniowe
3. Calkowanie numeryczne
4. Aproksymacja
5. Rownania rozniczkowe
6. Rownania nieliniowe
0. Wyjscie

Użytkownik porusza się po programie przez wpisywanie numerów odpowiadających kolejnym opcjom. W większości przypadków program poprosi następnie o:

- wybór metody obliczeniowej,
- podanie ścieżki do pliku z danymi,
- wprowadzenie wartości parametrów, takich jak przedział - całkowania, liczba podziałów, stopień wielomianu, wartość początkowa iteracji lub dokładność obliczeń.

Wyniki są wypisywane bezpośrednio w terminalu. Część modułów umożliwia również zapis wyników do plików CSV, co ułatwia dalszą analizę lub tworzenie wykresów.

Zaimplementowane moduły
1. Interpolacja

Moduł interpolacji pozwala wyznaczać wartość funkcji na podstawie zbioru punktów interpolacyjnych wczytanych z pliku.

Dostępne metody:

-> interpolacja Lagrange’a,
-> interpolacja Newtona.

Użytkownik podaje plik z punktami, a następnie wartość argumentu, dla której ma zostać obliczona wartość wielomianu interpolacyjnego. Program może również zapisać zestaw wyników do pliku CSV.

2. Układy równań liniowych

Moduł rozwiązywania układów liniowych służy do wyznaczania rozwiązań układów równań zapisanych w pliku.

Dostępne metody:

-> eliminacja Gaussa,
-> rozkład LU.

Program odczytuje współczynniki układu z pliku i wykonuje obliczenia przy użyciu wybranej metody. Wyniki są wypisywane w terminalu, razem ze sprawdzeniem poprawności rozwiązania.

3. Całkowanie numeryczne

Moduł całkowania numerycznego umożliwia obliczanie całek oznaczonych dla różnych funkcji i porównywanie dokładności metod.

Dostępne metody:

-> metoda trapezów,
-> metoda Simpsona,
-> kwadratura Gaussa-Legendre’a,
-> złożona kwadratura Gaussa.

Użytkownik może wybrać jedną z trzech funkcji:

-> wielomian wczytywany z pliku,
-> funkcję testową f1(x)=5x^3-12x^2-x+3,
-> funkcję testową f2(x)=(x-1)e^(cos(x^4)).

Dla funkcji testowych użytkownik podaje przedział całkowania z klawiatury. Dla wielomianu przedział jest wczytywany z pliku razem z współczynnikami wielomianu.

W trybie porównania metod program oblicza wyniki dla wielu wartości N i wypisuje tabelę z błędami dla:

-> trapezów,
-> Simpsona,
-> Gaussa-Legendre’a,
-> złożonej kwadratury Gaussa.

W tym trybie możliwe jest również zapisanie wyników do pliku CSV.

4. Aproksymacja

Moduł aproksymacji realizuje aproksymację funkcji metodą najmniejszych kwadratów.

Użytkownik może wybrać:

- funkcję f(x)=exp(x)sin(5x)-x^3,
- wielomian wczytywany z pliku.

Program pozwala:

wyznaczyć aproksymację dla jednego stopnia wielomianu,
porównać aproksymacje dla wielu stopni,
wypisać macierz układu normalnego,
wypisać wektor wyrazów wolnych,
wypisać współczynniki wielomianu aproksymującego,
policzyć maksymalny i średni błąd aproksymacji.

W trybie porównania program zapisuje również dane do plików CSV, co pozwala analizować błędy dla kolejnych stopni aproksymacji.

5. Równania różniczkowe

Moduł równań różniczkowych służy do numerycznego rozwiązywania równań różniczkowych zwyczajnych pierwszego rzędu.

Dostępne metody:

-> metoda Eulera,
-> metoda Heuna,
-> metoda punktu środkowego,
-> metoda Rungego-Kutty czwartego rzędu.

Użytkownik podaje parametry początkowe, krok całkowania oraz czas końcowy. Program wyznacza przybliżone rozwiązanie i zapisuje wyniki do pliku CSV.

6. Równania nieliniowe

Moduł równań nieliniowych służy do znajdowania miejsc zerowych funkcji.

Dostępne metody:

-> metoda Newtona,
-> metoda Newtona z pochodną numeryczną,
-> metoda siecznych,
-> metoda bisekcji,
-> metoda regula falsi.

Użytkownik wybiera jedną z trzech funkcji testowych:

- f1,
- f2,
- f3.

Następnie podaje wymagane parametry iteracji, takie jak:

- punkt początkowy,
- drugi punkt startowy,
- przedział poszukiwań,
- dokładność,
- maksymalna liczba iteracji.

Program wypisuje przebieg obliczeń i może zapisać iteracje do pliku CSV.

Format danych wejściowych

Biblioteka korzysta z plików tekstowych jako źródła danych dla niektórych modułów. W zależności od zadania plik może zawierać:

- punkty interpolacyjne,
- układ równań liniowych,
- współczynniki wielomianu oraz przedział całkowania lub aproksymacji.

Dokładny format zależy od wybranego modułu i jest zgodny z wymaganiami poszczególnych funkcji w bibliotece.


==============================
Struktura projektu

include/

common.h
lab_02.h
lab_03.h
lab_04.h
lab_05.h
lab_06.h
lab_07.h
lab_08.h
lab_10.h
lab_11.h
lab_12.h

----------------------

src/

common.cpp
lab_02.cpp     Interpolacja Lagrange'a
lab_03.cpp     Interpolacja Newtona
lab_04.cpp     Metoda Gaussa
lab_05.cpp     Metoda rozkładu LU
lab_06.cpp     Metoda trapezów i Simpsona
lab_07.cpp     Metoda Gauss-Legendre
lab_08.cpp     Aproksymacja
lab_10.cpp     Euler, Heun, punkt środkowy, RK4
lab_11.cpp     Newton, Newton numeryczny, sieczne
lab_12.cpp     Bisekcja, Regula falsi

----------------------

data/

pliki z danymi wejściowymi

----------------------

tests/

pliki testowe i scenariusze uruchomieniowe
Kompilacja i uruchomienie

----------------------

examles/

zawiera gotowe scenariusze uruchomieniowe programu. Są to pliki tekstowe zawierające kolejne odpowiedzi wpisywane przez użytkownika w terminalu.

Pliki te umożliwiają szybkie przetestowanie działania poszczególnych modułów bez konieczności ręcznego wpisywania danych.

Przykładowe uruchomienie scenariusza:
biblioteka_numeryczna.exe < examples/aproksymacja_ok.txt

----------------------

Przykładowa kompilacja przy użyciu g++:

g++ main.cpp src/*.cpp -Iinclude -std=c++17 -o biblioteka_numeryczna.exe

Uruchomienie programu:

./biblioteka_numeryczna

W środowisku Windows komenda uruchomieniowa może mieć postać:

biblioteka_numeryczna.exe

Przykładowe użycie

Po uruchomieniu programu użytkownik:

- wybiera dział biblioteki z menu głównego,
- wybiera metodę obliczeniową,
- podaje dane wejściowe,
- odczytuje wynik w terminalu,
- opcjonalnie zapisuje wyniki do pliku CSV.

Przykładowe zastosowania obejmują:

wyznaczanie wartości funkcji interpolacyjnej,
rozwiązanie układu liniowego metodą Gaussa lub LU,
obliczanie całek oznaczonych i porównywanie metod całkowania,
budowę wielomianu aproksymującego,
rozwiązywanie równań różniczkowych numerycznie,
znajdowanie miejsc zerowych funkcji.
