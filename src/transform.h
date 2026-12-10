#pragma once

#include <Eigen/Dense>
#include <Eigen/Geometry>

#include "points_io.h"

// Transformacja izometryczna (6DOF): target = R * source + t
struct Transform {
    Eigen::Isometry3d pose;       // obrót R i przesunięcie t
    Eigen::Vector3d anglesDeg;    // kąty obrotu wokół osi X, Y, Z w stopniach
    Eigen::Matrix3Xd deviations;  // (R * source + t) - target, dla każdego punktu
    double rms;
};

Transform estimateTransform(const PointCloud& source, const PointCloud& target);
