#include "GlobalVector.h"
#include "../Tasks/DirectTask.h"

void GlobalVector::add_local_vector_values(const LocalElement& local_element, const LocalVector2D& local_vector) {
    for (size_t i(0); i < 4; ++i) _values[local_element.area[i]] += local_vector(i);
}

void GlobalVector::add_local_vector_values(std::array<size_t, 12> local_element, const LocalVector3D& local_vector) {
    //std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
    //                                          (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
    //                                          (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };

    for (uint8_t i(0); i < 12; ++i) _values[local_element[i]] += local_vector(i);
}

void GlobalVector::add_local_vector_values(double_t sigma, std::array<size_t, 12> local_element, const LocalVector3D& local_vector) {
    //std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
    //                                          (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
    //                                          (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };

    for (uint8_t i(0); i < 12; ++i) _values[local_element[i]] += sigma * local_vector(i);
}

GlobalVector::GlobalVector(double* values, int size) {
    for (int i(0); i < size; ++i)
        _values.push_back(values[i]);
}

void GlobalVector::fill(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points, double_t time) {
    for (auto& elem : elements) {
        LocalVector2D local_vector(elem, points, time);
        add_local_vector_values(elem, local_vector);
    }
    
    //for (auto element = elements->begin(); element != elements->end(); element++) {
    //    LocalVector2D local_vector(*element, *points, time);
    //    add_local_vector_values(*element, local_vector);
    //}
}

void GlobalVector::fill(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs, double_t time) {
    for (const auto& elem : elements) {
        LocalVector3D local_vector(elem, ribs, time);
        std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8], elem.area[11],
                                                  elem.area[1], elem.area[2], elem.area[9], elem.area[10],
                                                  elem.area[4], elem.area[5], elem.area[6], elem.area[7] };
        add_local_vector_values(_local_element, local_vector);
    }
    
    /*
    for (auto element = elements->begin(); element != elements->end(); ++element) {
        LocalVector3D local_vector(*element, *ribs, time);
        std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
                                                  (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
                                                  (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
        add_local_vector_values(_local_element, local_vector);
    }*/
}

void GlobalVector::fill(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points, double_t time, 
                        double_t induction_loop_radius, double_t electric_current_density) {
    if (time != 0.0) return;
    Point2D source{ induction_loop_radius, 0.0 };
    for (auto& elem : elements) {
        double_t r0 = points[(elem.area[0])].r; double_t r1 = points[elem.area[3]].r;
        double_t z0 = points[(elem.area[0])].z; double_t z1 = points[elem.area[3]].z;
        if (r0 <= source.r and source.r <= r1 and z0 <= source.z and source.z <= z1) {
            // Just for linear basis!
            _values[elem.area[0]] = (r1 - source.r) / (r1 - r0) * (z1 - source.z) / (z1 - z0) * electric_current_density;
            _values[elem.area[1]] = (source.r - r0) / (r1 - r0) * (z1 - source.z) / (z1 - z0) * electric_current_density;
            _values[elem.area[2]] = (r1 - source.r) / (r1 - r0) * (source.z - z0) / (z1 - z0) * electric_current_density;
            _values[elem.area[3]] = (source.r - r0) / (r1 - r0) * (source.z - z0) / (z1 - z0) * electric_current_density;
            return;
        }
    }

    //for (auto element = elements->begin(); element != elements->end(); element++) {
    //    double_t r0 = points->at(element->area[0]).r; double_t r1 = points->at(element->area[3]).r;
    //    double_t z0 = points->at(element->area[0]).z; double_t z1 = points->at(element->area[3]).z;
    //    if (r0 <= source.r and source.r <= r1 and z0 <= source.z and source.z <= z1) {
    //        // Just for linear basis!
    //        _values[element->area[0]] = (r1 - source.r) / (r1 - r0) * (z1 - source.z) / (z1 - z0) * electric_current_density;
    //        _values[element->area[1]] = (source.r - r0) / (r1 - r0) * (z1 - source.z) / (z1 - z0) * electric_current_density;
    //        _values[element->area[2]] = (r1 - source.r) / (r1 - r0) * (source.z - z0) / (z1 - z0) * electric_current_density;
    //        _values[element->area[3]] = (source.r - r0) / (r1 - r0) * (source.z - z0) / (z1 - z0) * electric_current_density;
    //        return;
    //    }
    //}
}
 
void GlobalVector::fill(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, 
                        const std::vector<Rib>& ribs, double_t time) {
    int i(0);
    int amount_of_non_zeros(0);

    double_t x_min(10000000.0);
    double_t x_max(-10000000.0);

    double_t y_min(10000000.0);
    double_t y_max(-10000000.0);

    double_t z_min(10000000.0);
    double_t z_max(-10000000.0);

    for (auto& elem : elements) {
        const auto& p1 = points[ribs[elem.area[0]].p1_index];
        const auto& p2 = points[ribs[elem.area[11]].p2_index];
        double_t xm = 0.5 * (p1.x + p2.x);
        double_t ym = 0.5 * (p1.y + p2.y);
        double_t zm = 0.5 * (p1.z + p2.z);
        double_t current_sigma = elem.sigma;
        auto prev_sigma = DirectTask::select_previous_sigma_at(xm, ym, zm);
        auto to_run_sigma = prev_sigma.second == true ? 0.0 : current_sigma - prev_sigma.first;
        if (to_run_sigma != 0.0) {
            amount_of_non_zeros++;
            if (p1.x <= x_min) x_min = p1.x;
            if (p2.x >= x_min) x_max = p2.x;
            
            if (p1.y <= y_min) y_min = p1.y;
            if (p2.y >= y_min) y_max = p2.y;
            
            if (p1.z <= z_min) z_min = p1.z;
            if (p2.z >= z_min) z_max = p2.z;
            LocalVector3D local_vector(elem, points, ribs, time);
            std::array<size_t, 12> _local_element = { elem.area[0], elem.area[3], elem.area[8], elem.area[11],
                                                      elem.area[1], elem.area[2], elem.area[9], elem.area[10],
                                                      elem.area[4], elem.area[5], elem.area[6], elem.area[7] };
            add_local_vector_values(to_run_sigma, _local_element, local_vector);
        }
        i++;
    }
    std::cout << "Amount of non zeros: " << amount_of_non_zeros << std::endl;
    std::cout << x_min << " " << x_max << std::endl;
    std::cout << y_min << " " << y_max << std::endl;
    std::cout << z_min << " " << z_max << std::endl;


    //for (auto element = elements.begin(); element != elements.end(); ++element) {
    //    //if (i % 100 == 0) std::cout << i << std::endl;
    //    const auto& p1 = points[ribs[element->area[0]].p1_index];
    //    const auto& p2 = points[ribs[element->area[11]].p2_index];
    //    double_t xm = 0.5 * (p1.x + p2.x);
    //    double_t ym = 0.5 * (p1.y + p2.y);
    //    double_t zm = 0.5 * (p1.z + p2.z);
    //    double_t current_sigma = element->sigma;
    //    auto prev_sigma = DirectTask::select_previous_sigma_at(xm, ym, zm);
    //    auto to_run_sigma = prev_sigma.second == true ? 0.0 : current_sigma - prev_sigma.first;
    //    if (to_run_sigma != 0.0) {
    //        if (i % 100 == 0) std::cout << i << std::endl;
    //        LocalVector3D local_vector(*element, points, ribs, time);
    //        std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
    //                                                  (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
    //                                                  (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
    //        add_local_vector_values(current_sigma, _local_element, local_vector);
    //    }
    //    i++;
    //}
}

void GlobalVector::fill(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, size_t time) {
    int i(0);
    for (auto element = elements.begin(); element != elements.end(); ++element) {
        const auto& p1 = points[ribs[element->area[0]].p1_index];
        const auto& p2 = points[ribs[element->area[11]].p2_index];
        double_t xm = 0.5 * (p1.x + p2.x);
        double_t ym = 0.5 * (p1.y + p2.y);
        double_t zm = 0.5 * (p1.z + p2.z);
        double_t current_sigma = element->sigma;
        auto prev_sigma = DirectTask::select_previous_sigma_at(xm, ym, zm);
        auto to_run_sigma = prev_sigma.second == true ? 0.0 : current_sigma - prev_sigma.first;
        if (to_run_sigma != 0.0) {
            if (i % 100 == 0) std::cout << i << std::endl;
            LocalVector3D local_vector(*element, points, ribs, time);
            std::array<size_t, 12> _local_element = { (*element).area[0], (*element).area[3], (*element).area[8], (*element).area[11],
                                                      (*element).area[1], (*element).area[2], (*element).area[9], (*element).area[10],
                                                      (*element).area[4], (*element).area[5], (*element).area[6], (*element).area[7] };
            add_local_vector_values(current_sigma, _local_element, local_vector);
        }
        i++;
    }
}


/*
void GlobalVector::commit_boundary_conditions(std::vector<Border2D>* borders, std::vector<Point2D>* points, double_t time) {
    for (auto border = borders->begin(); border != borders->end(); border++) {
        switch ((*border).border_type) {
        case 1:            
            _values[(*border).edge_points.first] = Functions::BoundaryI((*points)[(*border).edge_points.first].r, 
                                                                        (*points)[(*border).edge_points.first].z, 
                                                                         time);
            _values[(*border).edge_points.second] = Functions::BoundaryI((*points)[(*border).edge_points.second].r,
                                                                         (*points)[(*border).edge_points.second].z,
                                                                          time);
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
*/

double_t GlobalVector::norma() const {
    double_t sum(0.0);
    for (const auto& value : _values) sum += value * value;
    return sqrt(sum);
}

double_t operator*(const GlobalVector v1, const GlobalVector v2) {
    if (v1.get_size() != v2.get_size()) exit(-1);// Logger::ConsoleOutput("During vector multiplication vectors have different size", NotificationColor::Alert);
    double_t sum(0.0);
    for (size_t i(0); i < v1.get_size(); ++i) sum += v1(i) * v2(i);
    return sum;
}

GlobalVector operator*(const double_t a, const GlobalVector v) {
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
