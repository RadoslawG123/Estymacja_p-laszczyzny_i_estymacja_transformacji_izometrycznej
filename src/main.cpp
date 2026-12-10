#include <exception>
#include <iostream>
#include <string>

#include "points_io.h"

// Użycie: estymacja [plik_plaszczyzny] [plik_source] [plik_target]
// Bez argumentów program bierze pliki z folderu data/
int main(int argc, char* argv[])
{
    const std::string planeFile = argc > 1 ? argv[1] : "data/points_on_plane_06.txt";
    const std::string sourceFile = argc > 2 ? argv[2] : "data/source_points_01.txt";
    const std::string targetFile = argc > 3 ? argv[3] : "data/target_points_01.txt";

    try {
        const PointCloud cloud = loadPoints(planeFile);
        const PointCloud source = loadPoints(sourceFile);
        const PointCloud target = loadPoints(targetFile);

        std::cout << "Wczytane punkty: plaszczyzna " << cloud.size()
                  << ", source " << source.size()
                  << ", target " << target.size() << "\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Blad: " << error.what() << "\n";
        return 1;
    }
}
