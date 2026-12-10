#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "plane.h"
#include "points_io.h"
#include "report.h"

// Użycie: estymacja [plik_plaszczyzny] [plik_source] [plik_target]
// Bez argumentów program bierze pliki z folderu data/
int main(int argc, char* argv[])
{
    const std::string planeFile = argc > 1 ? argv[1] : "data/points_on_plane_06.txt";
    const std::string sourceFile = argc > 2 ? argv[2] : "data/source_points_01.txt";
    const std::string targetFile = argc > 3 ? argv[3] : "data/target_points_01.txt";

    try {
        std::filesystem::create_directories("raporty");

        // a) płaszczyzna
        const PointCloud cloud = loadPoints(planeFile);
        const PointCloud source = loadPoints(sourceFile);
        const PointCloud target = loadPoints(targetFile);

        const Plane plane = fitPlane(cloud);
        std::cout << "Plaszczyzna: A=" << plane.normal.x() << " B=" << plane.normal.y()
                  << " C=" << plane.normal.z() << " D=" << plane.d
                  << " RMS=" << plane.rms << "\n";
        savePlaneReport("raporty/plaszczyzna.txt", cloud, plane);

        std::cout << "Raporty zapisane w folderze raporty/\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Blad: " << error.what() << "\n";
        return 1;
    }
}
