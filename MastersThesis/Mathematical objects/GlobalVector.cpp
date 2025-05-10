#include "GlobalVector.h"

void GlobalVector::add_local_vector_values(LocalElement local_element, const LocalVector& local_vector) {
    for (size_t i(0); i < 4; ++i) _values[local_element.area[i]] += local_vector(i);
}

double& GlobalVector::operator()(size_t i) {
    //if (i >= get_size()) 
    return _values[i];
}

void GlobalVector::fill(std::vector<LocalElement>* elements, std::vector<Point2D>* points, double_t time) {
    for (auto element = elements->begin(); element != elements->end(); element++) {
        LocalVector local_vector(*element, *points, time);
        add_local_vector_values(*element, local_vector);
    }
}

void GlobalVector::commit_boundary_conditions(std::vector<std::array<size_t, 6>> borderRibs, std::vector<std::array<double, 3>> points, std::vector<std::pair<size_t, size_t>> generatedRibs) {
    for (const auto& square : borderRibs) {
        size_t r0 = square[2];
        size_t r1 = square[3];
        std::array<double, 3> _x = { points[generatedRibs[r0].first][0], points[generatedRibs[r0].second][0], points[generatedRibs[r1].second][0] };
        std::array<double, 3> _y = { points[generatedRibs[r0].first][1], points[generatedRibs[r0].second][1], points[generatedRibs[r1].second][1] };
        std::array<double, 3> _z = { points[generatedRibs[r0].first][2], points[generatedRibs[r0].second][2], points[generatedRibs[r1].second][2] };

        /*
        auto getNormal = [_x, _y, _z]() -> vector {
            auto v = vector{ (_y[1] - _y[0]) * (_z[2] - _z[0]) - (_z[1] - _z[0]) * (_y[2] - _y[0]),
                     -1.0 * ((_x[1] - _x[0]) * (_z[2] - _z[0]) - (_z[1] - _z[0]) * (_x[2] - _x[0])),
                             (_x[1] - _x[0]) * (_y[2] - _y[0]) - (_y[1] - _y[0]) * (_x[2] - _x[0]) };
            double len = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            return vector{ v[0] / len, v[1] / len, v[2] / len };
            };
            */
        //auto normal = getNormal();
        switch (square[0]) {
        case 2:
        case 3:
            //Logger::ConsoleOutput("Can't commit boundary conditions of 2nd or 3rd type.", NotificationColor::Alert);
            exit(-1);
            break;
        case 1:
            for (size_t ii(2); ii < 6; ++ii) {
                std::array<double, 3> middlePoint{ 0.5 * (points[generatedRibs[square[ii]].first][0] + points[generatedRibs[square[ii]].second][0]),
                                                   0.5 * (points[generatedRibs[square[ii]].first][1] + points[generatedRibs[square[ii]].second][1]), 
                                                   0.5 * (points[generatedRibs[square[ii]].first][2] + points[generatedRibs[square[ii]].second][2]), };
                //auto fVector = Function::TestA(middlePoint[0], middlePoint[1], middlePoint[2], 0.0);
                //auto fValue = fVector[0] * normal[0] + fVector[1] * normal[1] + fVector[2] * normal[2];
                //_values[square[ii]] = fValue;
            }
            break;
        default:
            break;
        }
    }
}

void GlobalVector::commit_boundary_conditions(std::vector<Border2D>* borders, std::vector<Point2D>* points) {
    for (auto border = borders->begin(); border != borders->end(); border++) {
        switch ((*border).border_type) {
        case 1:
            
            _values[(*border).edge_points.first] = 0.0;
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            break;
        }    
    }
}

double GlobalVector::norma() const {
    double sum(0.0);
    for (const auto& value : _values) sum += value * value;
    return sqrt(sum);
}

double operator*(const GlobalVector v1, const GlobalVector v2) {
    if (v1.get_size() != v2.get_size()) exit(-1);// Logger::ConsoleOutput("During vector multiplication vectors have different size", NotificationColor::Alert);
    double sum(0.0);
    for (size_t i(0); i < v1.get_size(); ++i) sum += v1(i) * v2(i);
    return sum;
}

GlobalVector operator*(const double a, const GlobalVector v) {
    GlobalVector result(v.get_size());
    for (size_t i(0); i < v.get_size(); ++i) result(i) = a * v(i);
    return result;
}

GlobalVector operator+(const GlobalVector v1, const GlobalVector v2) {
    if (v1.get_size() != v2.get_size()) exit(-1);// Logger::ConsoleOutput("During vector multiplication vectors have different get_size", NotificationColor::Alert);
    GlobalVector result(v1.get_size());
    for (size_t i(0); i < v1.get_size(); ++i) result(i) = v1(i) + v2(i);
    return result;
}

GlobalVector operator-(const GlobalVector v1, const GlobalVector v2) {
    if (v1.get_size() != v2.get_size()) exit(-1);// Logger::ConsoleOutput("During vector multiplication vectors have different get_size", NotificationColor::Alert);
    GlobalVector result(v1.get_size());
    for (size_t i(0); i < v1.get_size(); ++i) result(i) = v1(i) - v2(i);
    return result;
}