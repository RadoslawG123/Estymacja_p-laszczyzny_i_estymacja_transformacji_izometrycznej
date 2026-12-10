#include "plane.h"

#include <cmath>
#include <stdexcept>

Plane fitPlane(const PointCloud& cloud)
{
    // Przesuwamy punkty do środka układu i skalujemy do rozmiaru ok. 1.
    // Dzięki temu wynik nie zależy od tego, jak daleko leżą punkty i w jakich są jednostkach.
    const Eigen::Vector3d center = cloud.points.rowwise().mean();
    const Eigen::Matrix3Xd centered = cloud.points.colwise() - center;
    const double scale = centered.cwiseAbs().maxCoeff();
    if (scale == 0.0) {
        throw std::runtime_error("wszystkie punkty sa takie same");
    }

    // Dla każdego punktu chcemy A*x + B*y + C*z + D*1 = 0,
    // więc budujemy macierz N x 4: kolumny x, y, z i kolumna jedynek.
    Eigen::MatrixXd M(cloud.size(), 4);
    M.leftCols<3>() = centered.transpose() / scale;
    M.col(3).setOnes();

    // SVD: najlepsze (A, B, C, D) to ostatnia kolumna V
    // (ta od najmniejszej wartości osobliwej)
    const Eigen::JacobiSVD<Eigen::MatrixXd> svd(M, Eigen::ComputeThinV);
    const Eigen::Vector4d solution = svd.matrixV().col(3);

    // Powrót do oryginalnych współrzędnych i normalizacja, żeby |(A, B, C)| = 1
    const Eigen::Vector3d n = solution.head<3>();
    Plane plane;
    plane.normal = n / n.norm();
    plane.d = (solution(3) * scale - n.dot(center)) / n.norm();

    // odchyłka punktu = jego odległość od płaszczyzny
    plane.deviations = (cloud.points.transpose() * plane.normal).array() + plane.d;
    plane.rms = std::sqrt(plane.deviations.squaredNorm() / cloud.size());
    return plane;
}
