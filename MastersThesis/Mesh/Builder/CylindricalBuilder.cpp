#include "CylindricalBuilder.h"

void CylindricalBuilder::generate_points_above_r(CylindricalMesh& mesh_ptr) {
    for (size_t i(0); i < _ab->_nodes_r.size() - 1; ++i) {
        auto n = _ab->_nodes_r_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_r_partition_information[i].coefficient;
        auto x0_i = _ab->_nodes_r[i]; auto x1_i = _ab->_nodes_r[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltX = (x1_i - x0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr._r.push_back(x0_i + deltX * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr._r.push_back(*(_ab->_nodes_r.rbegin()));
}

void CylindricalBuilder::generate_points_above_z(CylindricalMesh& mesh_ptr) {
    for (size_t i(0); i < _ab->_nodes_z.size() - 1; ++i) {
        auto n = _ab->_nodes_z_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_z_partition_information[i].coefficient;
        auto z0_i = _ab->_nodes_z[i]; auto z1_i = _ab->_nodes_z[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltZ = (z1_i - z0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr._z.push_back(z0_i + deltZ * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr._z.push_back(*(_ab->_nodes_z.rbegin()));
}

void CylindricalBuilder::generate_points(CylindricalMesh& mesh_ptr) {
    mesh_ptr._points = {};
    auto sr = mesh_ptr._r.size();
    for (size_t j(0); j < mesh_ptr._z.size(); ++j)
        for (size_t i(0); i < mesh_ptr._r.size(); ++i) {
            mesh_ptr._points.emplace_back();
            if (mesh_ptr._r.size() > 0) mesh_ptr._points[j * sr + i].r = mesh_ptr._r[i];
            if (mesh_ptr._z.size() > 0) mesh_ptr._points[j * sr + i].z = mesh_ptr._z[j];
        }
}

void CylindricalBuilder::generate_borders(CylindricalMesh& mesh_ptr) {

}

void CylindricalBuilder::generate_local_elements_points(CylindricalMesh& mesh_ptr) {
    auto sr = mesh_ptr._r.size();
    for (size_t j(0); j < mesh_ptr._z.size() - 1; ++j)
        for (size_t i(0); i < mesh_ptr._r.size() - 1; ++i) {
            auto coefs = select_element_parameters(mesh_ptr, mesh_ptr._r[i], mesh_ptr._r[i + 1],
                                                             mesh_ptr._z[j], mesh_ptr._z[j + 1]);
            //mesh_ptr._points_elements.emplace_back(std::array<size_t, 8> {},
            //                                        coefs[0], coefs[1], coefs[2]);
        }
}

std::array<double_t, 3> CylindricalBuilder::select_element_parameters(const CylindricalMesh& mesh_ptr, 
                                                                      const double_t r_min, const double_t r_max,
                                                                      const double_t z_min, const double_t z_max)
{
    for (const auto& area : _ab->_areas)
        if (area.area[0] <= r_min && r_max <= area.area[1] &&
            area.area[2] <= z_min && z_max <= area.area[3])
            return std::array<double_t, 3>  {area.mu, area.gamma, area.sigma};
}

CylindricalMesh CylindricalBuilder::generate() {
    CylindricalMesh mesh;
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Cylindrical mesh generation begins.");
    if (_eib == nullptr_t() || _ab == nullptr_t())
        logger->write_alert_message("One of input buffers wasn't initialized during Cylindrical mesh generation.");
    try {
        if (_ab->_nodes_r.size() - 1 != _ab->_nodes_r_partition_information.size())
            throw std::invalid_argument("Wrong data at area info file above r-axis points. ");
        if (_ab->_nodes_z.size() - 1 != _ab->_nodes_z_partition_information.size())
            throw std::invalid_argument("Wrong data at area info file above z-axis points. ");
        mesh._immutable_areas = _ab->_areas;
        mesh._immutable_borders = _ab->_borders;

        if (_ab->_nodes_r.size() != 0) generate_points_above_r(mesh);
        if (_ab->_nodes_z.size() != 0) generate_points_above_z(mesh);
        generate_points(mesh);
    }
    catch (const std::invalid_argument& ia) {
        logger->write_alert_message("Invalid argument exception at CylindricalBuilder::generate." + std::string(ia.what()));
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Critical error. " + std::string(ex.what()));
    }
    logger->write_default_message("Cylindrical mesh generated.");
    return mesh;
}