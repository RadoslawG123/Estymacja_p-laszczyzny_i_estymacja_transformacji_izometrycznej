#include "transform.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Transform estimateTransform(const PointCloud& source, const PointCloud& target)
{
    if (source.size() != target.size()) {
        throw std::runtime_error("source i target maja rozna liczbe punktow");
    }

    // Metoda Umeyamy z Eigena. Zwraca macierz 4x4.
    // false = bez skalowania, czyli sam obrót i przesunięcie
    Transform result;
    result.pose.matrix() = Eigen::umeyama(source.points, target.points, false);

    // Rozbicie macierzy obrotu na trzy kąty (R = Rz * Ry * Rx)
    const Eigen::Matrix3d R = result.pose.rotation();
    const double x = std::atan2(R(2, 1), R(2, 2));
    const double y = std::asin(std::clamp(-R(2, 0), -1.0, 1.0));
    const double z = std::atan2(R(1, 0), R(0, 0));
    const double toDegrees = 180.0 / std::acos(-1.0);
    result.anglesDeg = Eigen::Vector3d(x, y, z) * toDegrees;

    // odchyłki: gdzie trafił punkt source po transformacji, a gdzie powinien
    result.deviations.resize(3, source.size());
    for (Eigen::Index i = 0; i < source.size(); ++i) {
        result.deviations.col(i) = result.pose * source.points.col(i) - target.points.col(i);
    }
    result.rms = std::sqrt(result.deviations.squaredNorm() / source.size());
    return result;
}
