#pragma once

#include <Eigen/Dense>

#include "points_io.h"

// Płaszczyzna A*x + B*y + C*z + D = 0
struct Plane {
    Eigen::Vector3d normal;      // (A, B, C), długość = 1
    double d;                    // D
    Eigen::VectorXd deviations;  // odległość każdego punktu od płaszczyzny (ze znakiem)
    double rms;
};

Plane fitPlane(const PointCloud& cloud);
