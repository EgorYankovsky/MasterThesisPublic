#include "CylindricalMesh.h"

double_t 
CylindricalMesh::get_sigma_at(double_t x, double_t y, double_t z) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    double_t r = sqrt(x * x + y * y);
    try {
        if (r <= _points.front().r or _points.back().r <= r or
            z <= _points.front().z or _points.back().z <= z)
            throw new std::runtime_error("Point out of space area.");
        auto indexes_r = get_indexes(_r, r);
        auto indexes_z = get_indexes(_z, z);
        auto nr = _r.size() - 1;
        auto element_index = indexes_r.first + indexes_z.first * nr;
        ans = _points_elements[element_index].sigma;
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at CylindricalMesh::get_sigma_at. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at CylindricalMesh::get_sigma_at. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}