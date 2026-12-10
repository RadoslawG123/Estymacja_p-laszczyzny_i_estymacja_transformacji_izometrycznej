#include "points_io.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

PointCloud loadPoints(const std::string& path)
{
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("nie mozna otworzyc pliku " + path);
    }

    std::vector<Eigen::Vector3d> list;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        // pomijamy puste linie i nagłówek ("x,y,z" albo "# x,y,z")
        if (line.empty() || line[0] == '\r' || line[0] == '#' || line[0] == 'x') {
            continue;
        }

        std::istringstream stream(line);
        Eigen::Vector3d p;
        char comma1 = 0;
        char comma2 = 0;
        stream >> p.x() >> comma1 >> p.y() >> comma2 >> p.z();

        if (!stream || comma1 != ',' || comma2 != ',') {
            throw std::runtime_error("bledna linia " + std::to_string(lineNumber) + " w pliku " + path);
        }
        list.push_back(p);
    }

    if (list.size() < 3) {
        throw std::runtime_error("za malo punktow (minimum 3) w pliku " + path);
    }

    // przepisanie z wektora do macierzy Eigena
    PointCloud cloud;
    cloud.points.resize(3, list.size());
    for (std::size_t i = 0; i < list.size(); ++i) {
        cloud.points.col(i) = list[i];
    }
    return cloud;
}
