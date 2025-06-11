#include "CartesianBuilder.h"

void CartesianBuilder::generate_points_above_x(CartesianMesh& mesh) {
    for (size_t i(0); i < _ab->_nodes_x.size() - 1; ++i) {
        auto n = _ab->_nodes_x_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_x_partition_information[i].coefficient;
        auto x0_i = _ab->_nodes_x[i]; auto x1_i = _ab->_nodes_x[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltX = (x1_i - x0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh._x.push_back(x0_i + deltX * sum);
            sum += pow(k, ii);
        }
        mesh._immutable_x_indexes[i + 1] = mesh._x.size();
    }
    mesh._x.push_back(*(_ab->_nodes_x.rbegin()));
}

void CartesianBuilder::generate_points_above_y(CartesianMesh& mesh) {
    for (size_t i(0); i < _ab->_nodes_y.size() - 1; ++i) {
        auto n = _ab->_nodes_y_partition_information[i].delimiters_amount;
        auto k = _ab->_nodes_y_partition_information[i].coefficient;
        auto y0_i = _ab->_nodes_y[i]; auto y1_i = _ab->_nodes_y[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltY = (y1_i - y0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh._y.push_back(y0_i + deltY * sum);
            sum += pow(k, ii);
        }
        mesh._immutable_y_indexes[i + 1] = mesh._y.size();
    }
    mesh._y.push_back(*(_ab->_nodes_y.rbegin()));
}

void CartesianBuilder::generate_points_above_z(CartesianMesh& mesh) {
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



void CartesianBuilder::generate_ribs(CartesianMesh& mesh) {
    auto nx = mesh._x.size(); auto ny = mesh._y.size(); auto nz = mesh._z.size();
    auto nxy = nx * ny;
    for (size_t k(0); k < nz; ++k) {
        for (size_t j(0); j < ny; ++j) {
            for (size_t i(0); i < nx - 1; ++i)
                mesh._ribs.push_back(Rib(k * nxy + nx * j + i, k * nxy + nx * j + i + 1));
            if (j != ny - 1)
                for (size_t i(0); i < nx; ++i)
                    mesh._ribs.push_back(Rib(k * nxy + nx * j + i, k * nxy + nx * (j + 1) + i));
        }
        if (k != nz - 1)
            for (size_t j(0); j < ny; ++j)
                for (size_t i(0); i < nx; ++i)
                    mesh._ribs.push_back(Rib(k * nxy + nx * j + i, (k + 1) * nxy + nx * j + i));
    }
}

void CartesianBuilder::generate_points(CartesianMesh& mesh) {
    mesh._points = {};
    auto sx = mesh._x.size();
    auto sxy = mesh._x.size() * mesh._y.size();
    for (size_t k(0); k < mesh._z.size(); ++k)
        for (size_t j(0); j < mesh._y.size(); ++j)
            for (size_t i(0); i < mesh._x.size(); ++i) {
                mesh._points.emplace_back();
                if (mesh._x.size() > 0) mesh._points[k * sxy + j * sx + i].x = mesh._x[i];
                if (mesh._y.size() > 0) mesh._points[k * sxy + j * sx + i].y = mesh._y[j];
                if (mesh._z.size() > 0) mesh._points[k * sxy + j * sx + i].z = mesh._z[k];
            }
}

void CartesianBuilder::generate_borders(CartesianMesh& mesh) {
    for (auto& border : mesh._immutable_borders) {
        border.edges[0] = mesh._immutable_x_indexes[border.edges[0]];
        border.edges[1] = mesh._immutable_x_indexes[border.edges[1]];
        border.edges[2] = mesh._immutable_y_indexes[border.edges[2]];
        border.edges[3] = mesh._immutable_y_indexes[border.edges[3]];
        border.edges[4] = mesh._immutable_z_indexes[border.edges[4]];
        border.edges[5] = mesh._immutable_z_indexes[border.edges[5]];
    }
    
    
    
    auto nx = mesh._x.size();
    auto ny = mesh._y.size();
    auto nz = mesh._z.size();
    auto nxny = nx * ny;
    auto rxy = (nx - 1) * ny + (ny - 1) * nx;


    
    // XY0
    for (size_t i(0); i < ny - 1; ++i)
        for (size_t j(0); j < nx - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {i* (2 * nx - 1) + j,
                i* (2 * nx - 1) + j + nx - 1,
                i* (2 * nx - 1) + j + nx,
                i* (2 * nx - 1) + j + nx + nx - 1});
    
    // X0Z
    for (size_t i(0); i < nz - 1; ++i)
        for (size_t j(0); j < nx - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {i* (rxy + nxny) + j,
                i* (rxy + nxny) + j + rxy,
                i* (rxy + nxny) + j + rxy + 1,
                i* (rxy + nxny) + j + rxy + nxny});

    // 0YZ
    for (size_t i(0); i < nz - 1; ++i)
        for (size_t j(0); j < ny - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1),
                rxy + i * (rxy + nxny) + j * nx,
                rxy + nx + i * (rxy + nxny) + j * nx,
                rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1)});

    // XY1
    for (size_t i(0); i < ny - 1; ++i)
        for (size_t j = 0; j < nx - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {(nz - 1)* (rxy + nxny) + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx - 1 + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx + nx - 1 + j + i * (2 * nx - 1)});

    // X1Z
    for (size_t i(0); i < nz - 1; ++i)
        for (size_t j(0); j < nx - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {(ny - 1)* nx + (ny - 1) * (nx - 1) + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny - 1 + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + rxy + i * (rxy + nxny)});
    
    // 1YZ
    for (size_t i(0); i < nz - 1; ++i)
        for (size_t j(0); j < ny - 1; ++j)
            mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1,
                rxy + i * (rxy + nxny) + j * nx + nx - 1,
                rxy + nx + i * (rxy + nxny) + j * nx + nx - 1,
                rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1});

}

void CartesianBuilder::generate_local_elements_points(CartesianMesh& mesh) {
    auto sx = mesh._x.size();
    auto sxy = mesh._x.size() * mesh._y.size();
    for (size_t k(0); k < mesh._z.size() - 1; ++k)
        for (size_t j(0); j < mesh._y.size() - 1; ++j)
            for (size_t i(0); i < mesh._x.size() - 1; ++i) {
                auto coefs = select_element_parameters(mesh, mesh._x[i], mesh._x[i + 1],
                                                                 mesh._y[j], mesh._y[j + 1],
                                                                 mesh._z[k], mesh._z[k + 1]);
                // Change to vector elements
                //mesh._points_elements.emplace_back(std::array<size_t, 8> {},
                //                                        coefs[0], coefs[1], coefs[2]);
            }
}

void CartesianBuilder::generate_local_elements_vectors(CartesianMesh& mesh) {
    auto rx = mesh._x.size() - 1;
    auto ry = mesh._y.size() - 1;
    auto nx = mesh._x.size();
    auto ny = mesh._y.size();
    auto nz = mesh._z.size();
    auto rxy = rx * ny + ry * nx;
    auto nxy = nx * ny;
    for (size_t k(0); k < nz - 1; ++k)
        for (size_t j(0); j < ny - 1; ++j)
            for (size_t i(0); i < nx - 1; ++i) {
                auto curr = i + j * (nx + rx) + k * (rxy + nxy);
                double_t mui = 0.0;
                double_t gamma_i = 0.0;
                double_t sigmai = 0.0;

                auto parameters = select_element_parameters(mesh,
                    mesh._points[mesh._ribs[curr].p1_index].x, mesh._points[mesh._ribs[curr].p1_index].x,
                    mesh._points[mesh._ribs[curr + rx].p1_index].y, mesh._points[mesh._ribs[curr + rx].p2_index].y,
                    mesh._points[mesh._ribs[curr + rxy - j * rx].p1_index].z, mesh._points[mesh._ribs[curr + rxy - j * rx].p2_index].z);

                std::array<size_t, 12> arr_i = { curr, curr + rx, curr + rx + 1, curr + rx + nx,
                    curr + rxy - j * rx, curr + rxy + 1 - j * rx, curr + rxy + nx - j * rx, curr + rxy + nx + 1 - j * rx,
                    curr + rxy + nxy, curr + rxy + nxy + rx, curr + rxy + nxy + rx + 1, curr + rxy + nxy + rx + nx };
                mesh._ribs_elements.push_back(LocalElementVector(arr_i, parameters[0], parameters[1], parameters[2]));
            }
}

std::array<double_t, 3> CartesianBuilder::select_element_parameters(const CartesianMesh& mesh,
                                                                    const double_t x_min, const double_t x_max,
                                                                    const double_t y_min, const double_t y_max,
                                                                    const double_t z_min, const double_t z_max) {
    for (const auto& area : _ab->_areas)
        if (_ab->_nodes_x[area.area[0]] <= x_min && x_max <= _ab->_nodes_x[area.area[1]] &&
            _ab->_nodes_y[area.area[2]] <= y_min && y_max <= _ab->_nodes_y[area.area[3]] &&
            _ab->_nodes_z[area.area[4]] <= z_min && z_max <= _ab->_nodes_z[area.area[5]])
            return std::array<double_t, 3>  {area.mu, area.gamma, area.sigma};
}

CartesianMesh CartesianBuilder::generate() {
    CartesianMesh mesh;
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Cartesian mesh generation begins.");
    if (_eib == nullptr_t() || _ab == nullptr_t())
        logger->write_alert_message("One of input buffers wasn't initialized during Cartesian mesh generation.");
    try {
        if (_ab->_nodes_x.size() - 1 != _ab->_nodes_x_partition_information.size())
            throw std::invalid_argument("Wrong data at area info file above x-axis points. ");
        if (_ab->_nodes_y.size() - 1 != _ab->_nodes_y_partition_information.size())
            throw std::invalid_argument("Wrong data at area info file above y-axis points. ");
        if (_ab->_nodes_z.size() - 1 != _ab->_nodes_z_partition_information.size())
            throw std::invalid_argument("Wrong data at area info file above z-axis points. ");
        mesh._immutable_areas = _ab->_areas;
        mesh._immutable_borders = _ab->_borders;
        mesh._immutable_x_indexes.resize(_ab->_nodes_x.size());
        std::iota(mesh._immutable_x_indexes.begin(), mesh._immutable_x_indexes.end(), 0);
        mesh._immutable_y_indexes.resize(_ab->_nodes_y.size());
        std::iota(mesh._immutable_y_indexes.begin(), mesh._immutable_y_indexes.end(), 0);
        mesh._immutable_z_indexes.resize(_ab->_nodes_z.size());
        std::iota(mesh._immutable_z_indexes.begin(), mesh._immutable_z_indexes.end(), 0);

        if (_ab->_nodes_x.size() != 0) generate_points_above_x(mesh);
        if (_ab->_nodes_y.size() != 0) generate_points_above_y(mesh);
        if (_ab->_nodes_z.size() != 0) generate_points_above_z(mesh);
        generate_points(mesh);
        generate_ribs(mesh);
        generate_local_elements_vectors(mesh);
        generate_borders(mesh);
    }
    catch (const std::invalid_argument& ia) {
        logger->write_alert_message("Invalid argument exception at CartesianBuilder::generate." + std::string(ia.what()));
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Critical error. " + std::string(ex.what()));
    }
    logger->write_default_message("Cartesian mesh generated.");
    return mesh;
}
