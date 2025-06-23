#include "CartesianMesh.h"

double_t 
CartesianMesh::get_sigma_at(double_t x, double_t y, double_t z) {
    FileLogger* fl = new FileLogger();
    double_t ans(0.0);
    try {
        if (x < _x.front() or _x.back() < x or
            y < _y.front() or _y.back() < y or
            z < _z.front() or _z.back() < z)
            throw new std::runtime_error("Point out of space area.");

        auto indexes_x = get_indexes(_x, x);
        auto indexes_y = get_indexes(_y, y);
        auto indexes_z = get_indexes(_z, z);
        auto nx = _x.size() - 1;
        auto nxy = nx * (_y.size() - 1);
        auto element_index = indexes_x.first + indexes_y.first * nx + indexes_z.first * nxy;
        ans = _ribs_elements[element_index].sigma;    // ???
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at CartesianMesh::get_sigma_at. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at CartesianMesh::get_sigma_at. " + std::string(ex.what()));
    }
    delete fl;
    return ans;
}