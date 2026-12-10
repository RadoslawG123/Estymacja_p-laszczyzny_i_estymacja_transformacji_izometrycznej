#pragma once

#include <string>

#include <Eigen/Dense>

// Chmura punktów: macierz 3 x N, każda kolumna to jeden punkt (x, y, z)
struct PointCloud {
    Eigen::Matrix3Xd points;

    Eigen::Index size() const { return points.cols(); }
};

// Wczytuje plik z liniami "x,y,z". Rzuca wyjątek, gdy coś jest nie tak.
PointCloud loadPoints(const std::string& path);
