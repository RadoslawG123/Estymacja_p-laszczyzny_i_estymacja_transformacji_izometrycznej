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

void saveTransformReport(const std::string& path, const Transform& transform)
{
    std::ofstream file = openReport(path);
    const Eigen::Vector3d t = transform.pose.translation();
    const Eigen::Index count = transform.deviations.cols();

    file << "RAPORT: estymacja transformacji izometrycznej (Umeyama)\n\n";
    file << "Liczba par punktów: " << count << "\n\n";
    file << "Parametry (6 stopni swobody), target = R * source + t\n";
    file << "tx = " << t.x() << "\n";
    file << "ty = " << t.y() << "\n";
    file << "tz = " << t.z() << "\n";
    file << "obrót wokół X = " << transform.anglesDeg.x() << " st.\n";
    file << "obrót wokół Y = " << transform.anglesDeg.y() << " st.\n";
    file << "obrót wokół Z = " << transform.anglesDeg.z() << " st.\n\n";
    file << "Macierz 4x4:\n" << transform.pose.matrix() << "\n\n";
    file << "Błąd RMS = " << transform.rms << "\n";
    file << "Największa odchyłka = " << transform.deviations.colwise().norm().maxCoeff() << "\n\n";

    file << "Odchyłki (przekształcony source - target):\n";
    file << "   nr          dx          dy          dz   odleglosc\n";
    for (Eigen::Index i = 0; i < count; ++i) {
        file << std::setw(5) << i + 1;
        for (int axis = 0; axis < 3; ++axis) {
            file << std::setw(12) << transform.deviations(axis, i);
        }
        file << std::setw(12) << transform.deviations.col(i).norm() << "\n";
    }
}
