#include "CartesianBuilder.h"

void CartesianBuilder::generate_points_above_first_axis(std::shared_ptr<CartesianMesh> mesh_ptr) {
    for (size_t i(0); i < _ab->_nodes_first_axis.size() - 1; ++i) {
        auto n = _ab->_nodes_first_axis_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_first_axis_partition_information[i].coefficient;
        auto x0_i = _ab->_nodes_first_axis[i]; auto x1_i = _ab->_nodes_first_axis[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltX = (x1_i - x0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr->_x.push_back(x0_i + deltX * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr->_x.push_back(*(_ab->_nodes_first_axis.rbegin()));
}

void CartesianBuilder::generate_points_above_second_axis(std::shared_ptr<CartesianMesh> mesh_ptr) {
    for (size_t i(0); i < _ab->_nodes_second_axis.size() - 1; ++i) {
        auto n = _ab->_nodes_second_axis_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_second_axis_partition_information[i].coefficient;
        auto y0_i = _ab->_nodes_second_axis[i]; auto y1_i = _ab->_nodes_second_axis[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltY = (y1_i - y0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr->_y.push_back(y0_i + deltY * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr->_y.push_back(*(_ab->_nodes_second_axis.rbegin()));
}

void CartesianBuilder::generate_points_above_third_axis(std::shared_ptr<CartesianMesh> mesh_ptr) {
    for (size_t i(0); i < _ab->_nodes_third_axis.size() - 1; ++i) {
        auto n = _ab->_nodes_third_axis_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_third_axis_partition_information[i].coefficient;
        auto z0_i = _ab->_nodes_third_axis[i]; auto z1_i = _ab->_nodes_third_axis[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltZ = (z1_i - z0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr->_z.push_back(z0_i + deltZ * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr->_z.push_back(*(_ab->_nodes_third_axis.rbegin()));
}

void CartesianBuilder::generate_ribs(std::shared_ptr<CartesianMesh> mesh_ptr) {

}

void CartesianBuilder::generate_points(std::shared_ptr<CartesianMesh> mesh_ptr) {
    mesh_ptr->_points = {};
    auto sx = mesh_ptr->_x.size();
    auto sxy = mesh_ptr->_x.size() * mesh_ptr->_y.size();
    for (size_t k(0); k < mesh_ptr->_z.size(); ++k)
        for (size_t j(0); j < mesh_ptr->_y.size(); ++j)
            for (size_t i(0); i < mesh_ptr->_x.size(); ++i) {
                mesh_ptr->_points.emplace_back();
                if (mesh_ptr->_x.size() > 0) mesh_ptr->_points[k * sxy + j * sx + i].x = mesh_ptr->_x[i];
                if (mesh_ptr->_y.size() > 0) mesh_ptr->_points[k * sxy + j * sx + i].y = mesh_ptr->_y[j];
                if (mesh_ptr->_z.size() > 0) mesh_ptr->_points[k * sxy + j * sx + i].z = mesh_ptr->_z[k];
            }
}

void CartesianBuilder::generate_borders(std::shared_ptr<CartesianMesh> mesh_ptr) {
}

void CartesianBuilder::generate_local_elements_points(std::shared_ptr<CartesianMesh> mesh_ptr) {
    auto sx = mesh_ptr->_x.size();
    auto sxy = mesh_ptr->_x.size() * mesh_ptr->_y.size();
    for (size_t k(0); k < mesh_ptr->_z.size() - 1; ++k)
        for (size_t j(0); j < mesh_ptr->_y.size() - 1; ++j)
            for (size_t i(0); i < mesh_ptr->_x.size() - 1; ++i) {
                auto coefs = select_element_parameters(mesh_ptr, mesh_ptr->_x[i], mesh_ptr->_x[i + 1],
                                                                 mesh_ptr->_y[j], mesh_ptr->_y[j + 1],
                                                                 mesh_ptr->_z[k], mesh_ptr->_z[k + 1]);
                //mesh_ptr->_points_elements.push_back(LocalElement(std::array<size_t, 8> {}, 
                //                                                    coefs[0], coefs[1], coefs[2]));
                mesh_ptr->_points_elements.emplace_back(std::array<size_t, 8> {},
                                                        coefs[0], coefs[1], coefs[2]);
            }
}

void CartesianBuilder::generate_local_elements_vectors(std::shared_ptr<CartesianMesh> mesh_ptr) {
}

std::array<double_t, 3> CartesianBuilder::select_element_parameters(const std::shared_ptr<CartesianMesh> mesh_ptr,
                                                                    const double_t first_min, const double_t first_max,
                                                                    const double_t second_min, const double_t second_max,
                                                                    const double_t third_min, const double_t third_max) {
    for (const auto& area : _ab->_areas)
        if (area.area[0] <= first_min && first_max <= area.area[1] &&
            area.area[2] <= second_min && second_max <= area.area[3] &&
            area.area[4] <= third_min && third_max <= area.area[5])
            return std::array<double_t, 3>  {area.mu, area.gamma, area.sigma};
}

std::shared_ptr<CartesianMesh> CartesianBuilder::generate() {
    std::shared_ptr<CartesianMesh> mesh_ptr = std::make_shared<CartesianMesh>();
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message(std::make_unique<DefaultMessage>("Cartesian mesh generation begins."));
    if (_eib == nullptr_t() || _ab == nullptr_t())
        logger->write_alert_message(std::make_unique<AlertMessage>("One of input buffers wasn't initialized during Cartesian mesh generation."));
    try {
        if (_ab->_nodes_first_axis.size() - 1 != _ab->_nodes_first_axis_partition_information.size())
            throw std::exception("Wrong data at area info file above x-axis points. ");
        if (_ab->_nodes_second_axis.size() - 1 != _ab->_nodes_second_axis_partition_information.size())
            throw std::exception("Wrong data at area info file above y-axis points. ");
        if (_ab->_nodes_third_axis.size() - 1 != _ab->_nodes_third_axis_partition_information.size())
            throw std::exception("Wrong data at area info file above z-axis points. ");
        mesh_ptr->_immutable_areas = _ab->_areas;
        mesh_ptr->_immutable_borders = _ab->_borders;

        if (_ab->_nodes_first_axis.size() != 0) generate_points_above_first_axis(mesh_ptr);
        if (_ab->_nodes_second_axis.size() != 0) generate_points_above_second_axis(mesh_ptr);
        if (_ab->_nodes_third_axis.size() != 0) generate_points_above_third_axis(mesh_ptr);
        generate_points(mesh_ptr);


    }
    catch (const std::exception& ex) {
        logger->write_alert_message(std::make_unique<AlertMessage>("Critical error. " + std::string(ex.what())));
    }
    logger->write_default_message(std::make_unique<DefaultMessage>("Cartesian mesh generated."));
    return mesh_ptr;
}
