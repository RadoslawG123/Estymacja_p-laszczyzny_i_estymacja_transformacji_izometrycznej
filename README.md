# Estymacja płaszczyzny i transformacji izometrycznej

Projekt zaliczeniowy z przedmiotu "Nowoczesny język C++" (temat 6).

Program:

- dopasowuje płaszczyznę do chmury punktów 3D (SVD),
- wyznacza obrót i przesunięcie między zbiorami `source` i `target` (metoda Umeyamy),
- liczy odchyłki dla każdego punktu i błąd RMS,
- zapisuje raporty do folderu `raporty/`.

## Budowanie i uruchomienie

Potrzebne: kompilator C++17 i CMake 3.24+. Eigen 3.4.0 pobiera się sam przy pierwszym
uruchomieniu CMake (wymaga internetu).

W głównym folderze projektu (MinGW / g++):

```
cmake -S . -B build -G Ninja
cmake --build build
```

Z Visual Studio pierwsza komenda jest bez `-G Ninja`.

Uruchomienie (też z głównego folderu, bo ścieżki do danych są względne):

```
.\build\estymacja.exe          # MinGW / Ninja
.\build\Debug\estymacja.exe    # Visual Studio
```

Można też podać własne pliki:

```
.\build\estymacja.exe plaszczyzna.txt source.txt target.txt
```

## Format danych

Jeden punkt w linii: `x,y,z`. Linie zaczynające się od `#` lub `x` (nagłówek) są pomijane.
W plikach `source` i `target` punkt z linii N pasuje do punktu z linii N.

## Pliki

| Plik | Co robi |
|---|---|
| `src/main.cpp` | wczytuje dane, woła obliczenia, zapisuje raporty |
| `src/points_io.*` | struktura `PointCloud` i parser plików |
| `src/plane.*` | dopasowanie płaszczyzny |
| `src/transform.*` | transformacja źródło -> cel |
| `src/report.*` | zapis raportów |

## Jak to działa

**Płaszczyzna.** Każdy punkt powinien spełniać `A*x + B*y + C*z + D = 0`. Układamy macierz
N x 4 (x, y, z, 1) i liczymy jej SVD. Szukane `(A, B, C, D)` to kolumna macierzy V
odpowiadająca najmniejszej wartości osobliwej. Przed tym punkty są przesuwane do środka
układu i skalowane, żeby wynik nie zależał od ich położenia i jednostek. Po normalizacji
`(A, B, C)` ma długość 1, więc odchyłka punktu to po prostu `A*x + B*y + C*z + D`.

**Transformacja.** `Eigen::umeyama` (moduł Geometry) znajduje obrót R i przesunięcie t,
dla których suma kwadratów odległości `R * source + t - target` jest najmniejsza.
Skalowanie jest wyłączone, więc to czysta izometria: 3 parametry przesunięcia i 3 kąty
(`R = Rz * Ry * Rx`).

**RMS** = pierwiastek ze średniej kwadratów odchyłek.

Program zakłada, że w danych jest tylko zwykły szum pomiarowy. Nie ma odrzucania punktów
odstających (RANSAC).
