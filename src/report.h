#pragma once

#include <string>

#include "plane.h"
#include "points_io.h"
#include "transform.h"

void savePlaneReport(const std::string& path, const PointCloud& cloud, const Plane& plane);
void saveTransformReport(const std::string& path, const Transform& transform);
