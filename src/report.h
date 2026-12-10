#pragma once

#include <string>

#include "plane.h"
#include "points_io.h"

void savePlaneReport(const std::string& path, const PointCloud& cloud, const Plane& plane);
