#include "CylindricalBuilder.h"

void CylindricalBuilder::generate_points_above_r(CylindricalMesh& mesh) {
    for (size_t i(0); i < _ab->_nodes_r.size() - 1; ++i) {
        auto n = _ab->_nodes_r_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_r_partition_information[i].coefficient;
        auto r0_i = _ab->_nodes_r[i]; auto r1_i = _ab->_nodes_r[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltX = (r1_i - r0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh._r.push_back(r0_i + deltX * sum);
            sum += pow(k, ii);
        }
        mesh._immutable_r_indexes[i + 1] = mesh._r.size();
    }
    mesh._r.push_back(*(_ab->_nodes_r.rbegin()));
}

void CylindricalBuilder::generate_points_above_z(CylindricalMesh& mesh) {
    for (size_t i(0); i < _ab->_nodes_z.size() - 1; ++i) {
        auto n = _ab->_nodes_z_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_z_partition_information[i].coefficient;
        auto z0_i = _ab->_nodes_z[i]; auto z1_i = _ab->_nodes_z[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltZ = (z1_i - z0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh._z.push_back(z0_i + deltZ * sum);
            sum += pow(k, ii);
        }
        mesh._immutable_z_indexes[i + 1] = mesh._z.size();
    }
    mesh._z.push_back(*(_ab->_nodes_z.rbegin()));
}

void CylindricalBuilder::generate_points(CylindricalMesh& mesh) {
    mesh._points = {};
    auto sr = mesh._r.size();
    for (size_t j(0); j < mesh._z.size(); ++j)
        for (size_t i(0); i < mesh._r.size(); ++i) {
            mesh._points.emplace_back();
            if (mesh._r.size() > 0) mesh._points[j * sr + i].r = mesh._r[i];
            if (mesh._z.size() > 0) mesh._points[j * sr + i].z = mesh._z[j];
        }
}

void CylindricalBuilder::generate_borders(CylindricalMesh& mesh) {
    for (auto& border : mesh._immutable_borders) {
        border.edges[0] = mesh._immutable_r_indexes[border.edges[0]];
        border.edges[1] = mesh._immutable_r_indexes[border.edges[1]];
        border.edges[2] = mesh._immutable_z_indexes[border.edges[2]];
        border.edges[3] = mesh._immutable_z_indexes[border.edges[3]];
    }
    
    auto sr = mesh._r.size();    
    auto sz = mesh._z.size();
    for (const auto& border : mesh._immutable_borders) {
        if (border.edges[0] == border.edges[1] && border.edges[2] == border.edges[3])
            throw new std::runtime_error("Unexpected point border. Possible error in InputArea.txt. Check file and run again.");
        if (border.edges[0] == border.edges[1]) {   // border || oz
            for (size_t i(border.edges[0]); i < sr * sz - sr; i += sr) {
                mesh._borders.emplace_back(border.border_type, border.formula_num,
                                           std::pair<size_t, size_t> {i, i + sr});
            }
        }
        else if (border.edges[2] == border.edges[3]) {    // border || or
            for (size_t i(border.edges[0]); i < border.edges[1]; ++i) {
                mesh._borders.emplace_back(border.border_type, border.formula_num,
                                           std::pair<size_t, size_t> {border.edges[2] * sr + i, 
                                                                      border.edges[2] * sr + i + 1});
            }
        }
        else throw new std::runtime_error("Unexpected diagonal border. Possible error in InputArea.txt. Check file and run again.");

    }
}

void CylindricalBuilder::generate_local_elements_points(CylindricalMesh& mesh) {
    auto sr = mesh._r.size();
    for (size_t j(0); j < mesh._z.size() - 1; ++j)
        for (size_t i(0); i < mesh._r.size() - 1; ++i) {
            auto coefs = select_element_parameters(mesh, mesh._r[i], mesh._r[i + 1],
                                                         mesh._z[j], mesh._z[j + 1]);
            mesh._points_elements.emplace_back(std::array<size_t, 4> {      j * sr + i,       j * sr + i + 1,
                                                                      (j + 1) * sr + i, (j + 1) * sr + i + 1},
                                               coefs[0], coefs[1], coefs[2]);
        }
}

std::array<double_t, 3> CylindricalBuilder::select_element_parameters(const CylindricalMesh& mesh, 
                                                                      const double_t r_min, const double_t r_max,
                                                                      const double_t z_min, const double_t z_max)
{
    for (const auto& area : _ab->_areas)
        if (_ab->_nodes_r[area.area[0]] <= r_min && r_max <= _ab->_nodes_r[area.area[1]] &&
            _ab->_nodes_z[area.area[2]] <= z_min && z_max <= _ab->_nodes_z[area.area[3]])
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
        mesh._immutable_r_indexes.resize(_ab->_nodes_r.size()); 
        std::iota(mesh._immutable_r_indexes.begin(), mesh._immutable_r_indexes.end(), 0);
        mesh._immutable_z_indexes.resize(_ab->_nodes_z.size());
        std::iota(mesh._immutable_z_indexes.begin(), mesh._immutable_z_indexes.end(), 0);

        if (_ab->_nodes_r.size() != 0) generate_points_above_r(mesh);
        if (_ab->_nodes_z.size() != 0) generate_points_above_z(mesh);
        generate_points(mesh);
        generate_local_elements_points(mesh);
        generate_borders(mesh);
    }
    catch (const std::invalid_argument& ia) {
        logger->write_alert_message("Invalid argument exception at CylindricalBuilder::generate." + std::string(ia.what()));
    }
    catch (const std::runtime_error& rt) {
        logger->write_alert_message("Runtime error at CylindricalBuilder::generate." + std::string(rt.what()));
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Critical error. " + std::string(ex.what()));
    }
    logger->write_default_message("Cylindrical mesh generated.");
    return mesh;
}