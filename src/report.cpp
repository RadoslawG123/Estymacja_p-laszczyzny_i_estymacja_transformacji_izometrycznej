#include "report.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

// otwiera plik raportu i ustawia 6 miejsc po przecinku
static std::ofstream openReport(const std::string& path)
{
    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("nie mozna zapisac pliku " + path);
    }
    file << std::fixed << std::setprecision(6);
    return file;
}

void savePlaneReport(const std::string& path, const PointCloud& cloud, const Plane& plane)
{
    std::ofstream file = openReport(path);

    file << "RAPORT: estymacja płaszczyzny (SVD)\n\n";
    file << "Liczba punktów: " << cloud.size() << "\n\n";
    file << "Płaszczyzna A*x + B*y + C*z + D = 0\n";
    file << "A = " << plane.normal.x() << "\n";
    file << "B = " << plane.normal.y() << "\n";
    file << "C = " << plane.normal.z() << "\n";
    file << "D = " << plane.d << "\n\n";
    file << "Błąd RMS = " << plane.rms << "\n";
    file << "Największa odchyłka = " << plane.deviations.cwiseAbs().maxCoeff() << "\n\n";

    file << "Odchyłki punktów od płaszczyzny:\n";
    file << "   nr           x           y           z    odchylka\n";
    for (Eigen::Index i = 0; i < cloud.size(); ++i) {
        file << std::setw(5) << i + 1;
        for (int axis = 0; axis < 3; ++axis) {
            file << std::setw(12) << cloud.points(axis, i);
        }
        file << std::setw(12) << plane.deviations(i) << "\n";
    }
}
