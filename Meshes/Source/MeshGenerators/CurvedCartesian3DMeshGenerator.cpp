#include "pch.h"
#include "Include/MeshGenerators/CurvedCartesian3DMeshGenerator.h"

void 
CurvedCartesian3DMeshGenerator::generate_points() {
    decltype(auto) make_t = [](const std::vector<double>& t, const std::vector<std::pair<size_t, double>>& delims) -> std::vector<double> {
        std::vector<double> copy_t = {};
        if (t.size() - 1 != delims.size()) throw std::exception("Wrong parameters in inline-function update_t");
        for (size_t i(0); i < t.size() - 1; ++i) {
            decltype(auto) n = delims[i].first;
            decltype(auto) k = delims[i].second;
            decltype(auto) t0_i = t[i];
            decltype(auto) t1_i = t[i + 1];

            double delimeter(0.0);
            for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
            decltype(auto) deltT = (t1_i - t0_i) / delimeter;

            double sum(0.0);
            for (size_t ii(0); ii < n; ++ii) {
                copy_t.push_back(t0_i + deltT * sum);
                sum += pow(k, ii);
            }
        }
        copy_t.push_back(t.back());
        return copy_t;
        };

    // Construct 3D area.
    //area3D figure{};
    //figure.resize(_buffer.additional_surfaces_amount_z());
    area3D figure(_buffer.additional_surfaces_amount_z());
    for (auto& square : figure) {
        square.resize(_buffer.additional_surfaces_amount_y());
        for (auto& line : square) line.resize(_buffer.additional_surfaces_amount_x());
    }

    size_t surfaces_x = _buffer.additional_surfaces_amount_x();
    size_t surfaces_y = _buffer.additional_surfaces_amount_y();
    size_t surfaces_z = _buffer.additional_surfaces_amount_z();

    // Fill 3D area.
    decltype(auto) sxy = _buffer.additional_surfaces_amount_x() * _buffer.additional_surfaces_amount_y();
    decltype(auto) lx = _buffer.additional_surfaces_amount_x();
    for (size_t k(0); k < _buffer.additional_surfaces_amount_z(); ++k)
        for (size_t j(0); j < _buffer.additional_surfaces_amount_y(); ++j)
            for (size_t i(0); i < _buffer.additional_surfaces_amount_x(); ++i) {
                decltype(auto) pnt = std::make_shared<PointXYZ>(_buffer.points()[k * sxy + j * lx + i][0],
                    _buffer.points()[k * sxy + j * lx + i][1],
                    _buffer.points()[k * sxy + j * lx + i][2]);
                //_mesh->_points.push_back(pnt);
                figure[k][j][i] = pnt;
            }
    //figure[k][j][i] = _mesh->_immutable_points[k * sxy + j * lx + i];
    //figure[k][j][i] = mesh.immutablePoints_[k * sxy + j * lx + i];

    // Generate above x.
        for (size_t k(0); k < surfaces_z; ++k) {
            for (size_t j(0); j < surfaces_y; ++j) {
                decltype(auto) current_line = figure[k][j];
                decltype(auto) original_t = generate_t(current_line);
                decltype(auto) current_t = make_t(original_t, _buffer.points_x_delimeters());
                for (size_t i(0); i < current_t.size(); ++i)
                    if (std::find(original_t.begin(), original_t.end(), current_t[i]) != original_t.end() &&
                        std::find(_mesh->_immutable_x_indexes.begin(), _mesh->_immutable_x_indexes.end(), i) == _mesh->_immutable_x_indexes.end())
                        _mesh->_immutable_x_indexes.push_back(i);
                //decltype(auto) spline = CurveSpline::create(current_line, original_t);
                decltype(auto) spline = LineSpline::create(current_line, original_t);
                line1D generated_line{};
                for (const auto& ti : current_t) generated_line.push_back(spline.count(ti));
                figure[k][j] = generated_line;
            }
        }
        surfaces_x = figure[0][0].size();
        _mesh->_surfaces_x = surfaces_x;
    
        // Generate above y.
    for (size_t k(0); k < surfaces_z; ++k) {
        decltype(auto) total_x_surfaces(figure[0][0].size());
        size_t added_lines_x = 1;
        for (size_t i(0); i < _buffer.points_y_delimeters().size(); ++i) {
            decltype(auto) points_to_add_amount = _buffer.points_y_delimeters()[i].first - 1;
            line1D empty_line(total_x_surfaces);
            for (size_t ii(0); ii < points_to_add_amount; ++ii) {
                figure[k].emplace(figure[k].begin() + added_lines_x, empty_line);
                added_lines_x++;
            }
            added_lines_x++;
        }
        surfaces_y = figure[0].size();
        _mesh->_surfaces_y = surfaces_y;
    
        for (size_t i(0); i < surfaces_x; ++i) {
            std::vector<std::shared_ptr<IPoint>> current_line{};
            for (size_t j(0); j < surfaces_y; ++j)
                if (figure[k][j][i] != nullptr_t())
                    current_line.push_back(figure[k][j][i]);
            decltype(auto) original_t = generate_t(current_line);
            decltype(auto) current_t = make_t(original_t, _buffer.points_y_delimeters());
    
            for (size_t k(0); k < current_t.size(); ++k)
                if (std::find(original_t.begin(), original_t.end(), current_t[k]) != original_t.end() &&
                    std::find(_mesh->_immutable_y_indexes.begin(), _mesh->_immutable_y_indexes.end(), k) == _mesh->_immutable_y_indexes.end())
                    _mesh->_immutable_y_indexes.push_back(k);
    
            //decltype(auto) spline = CurveSpline::create(current_line, original_t);
            decltype(auto) spline = LineSpline::create(current_line, original_t);
            line1D generated_line{};
            for (const auto& ti : current_t) generated_line.push_back(spline.count(ti));
            for (size_t j(0); j < surfaces_y; ++j) figure[k][j][i] = generated_line[j];
        }
    }
    
    // Generation above z-axis.
    decltype(auto) total_x_surfaces(figure[0][0].size());
    decltype(auto) total_y_surfaces(figure[0].size());
    size_t added_surfaces_xy = 1;
    for (size_t k(0); k < _buffer.points_z_delimeters().size(); ++k) {
        decltype(auto) surfaces_to_add_amount = _buffer.points_z_delimeters()[k].first - 1;
        line1D empty_line(total_x_surfaces);
        surface2D empty_surface(total_y_surfaces, empty_line);
        for (size_t ii(0); ii < surfaces_to_add_amount; ++ii) {
            figure.emplace(figure.begin() + added_surfaces_xy, empty_surface);
            added_surfaces_xy++;
        }
        added_surfaces_xy++;
    }
    surfaces_z = figure.size();
    _mesh->_surfaces_z = surfaces_z;
    for (size_t j(0); j < surfaces_y; ++j) {
        for (size_t i(0); i < surfaces_x; ++i) {
            std::vector<std::shared_ptr<IPoint>> current_line{};
            for (size_t k(0); k < surfaces_z; ++k)
                if (figure[k][j][i] != nullptr_t())
                    current_line.push_back(figure[k][j][i]);
            decltype(auto) original_t = generate_t(current_line);
            decltype(auto) current_t = make_t(original_t, _buffer.points_z_delimeters());
    
            for (size_t k(0); k < current_t.size(); ++k)
                if (std::find(original_t.begin(), original_t.end(), current_t[k]) != original_t.end() &&
                    std::find(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), k) == _mesh->_immutable_z_indexes.end())
                    _mesh->_immutable_z_indexes.push_back(k);
    
    
            //decltype(auto) spline = CurveSpline::create(current_line, original_t);
            decltype(auto) spline = LineSpline::create(current_line, original_t);
            line1D generated_line{};
            for (const auto& ti : current_t) generated_line.push_back(spline.count(ti));
            for (size_t k(0); k < surfaces_z; ++k) figure[k][j][i] = generated_line[k];
        }
    }
    
    // Convert to line-format.
    _mesh->_points.resize(surfaces_x * surfaces_y * surfaces_z);
    sxy = surfaces_x * surfaces_y;
    lx = surfaces_x;
    for (size_t k(0); k < surfaces_z; ++k)
        for (size_t j(0); j < surfaces_y; ++j)
            for (size_t i(0); i < surfaces_x; ++i)
                _mesh->_points[k * sxy + j * lx + i] = figure[k][j][i];
    
    // Convert borders array.
    for (auto& border : _mesh->_immutable_borders_indexes) {
        border[2] = _mesh->_immutable_x_indexes[border[2]];
        border[3] = _mesh->_immutable_x_indexes[border[3]];
        border[4] = _mesh->_immutable_y_indexes[border[4]];
        border[5] = _mesh->_immutable_y_indexes[border[5]];
        border[6] = _mesh->_immutable_z_indexes[border[6]];
        border[7] = _mesh->_immutable_z_indexes[border[7]];
    }

    // Convert areas array.
    for (auto& element_indexes : _mesh->_immutable_elements_indexes) {
        element_indexes[0] = _mesh->_immutable_x_indexes[element_indexes[0]];   // x0
        element_indexes[1] = _mesh->_immutable_x_indexes[element_indexes[1]];   // x1
        element_indexes[2] = _mesh->_immutable_y_indexes[element_indexes[2]];   // y0
        element_indexes[3] = _mesh->_immutable_y_indexes[element_indexes[3]];   // y1
        element_indexes[4] = _mesh->_immutable_z_indexes[element_indexes[4]];   // z0
        element_indexes[5] = _mesh->_immutable_z_indexes[element_indexes[5]];   // z1
    }
}

void 
CurvedCartesian3DMeshGenerator::generate_elements() {

    auto select_element_parameters = [this](const size_t& _i, const size_t& _j, const size_t& _k) -> std::array<double, 3> {
        size_t index(0);
        for (const auto& area : _mesh->_immutable_elements_indexes) {
            if (area[0] <= _i && _i + 1 <= area[1] &&
                area[2] <= _j && _j + 1 <= area[3] &&
                area[4] <= _k && _k + 1 <= area[5])
                return std::array<double, 3> { _mesh->_immutable_elements[index]->mu(), 
                                                 _mesh->_immutable_elements[index]->gamma(),
                                                 _mesh->_immutable_elements[index]->sigma()};
            ++index;
        }
        throw std::exception("Out of palce, where you shouldn't out.");
        };
    
    decltype(auto) rx = _mesh->_surfaces_x - 1; decltype(auto) ry = _mesh->_surfaces_y - 1;
    decltype(auto) nx = _mesh->_surfaces_x;	    decltype(auto) ny = _mesh->_surfaces_y;
    decltype(auto) nz = _mesh->_surfaces_z;
    decltype(auto) rxy = rx * ny + ry * nx;
    decltype(auto) nxy = nx * ny;

    for (size_t k(0); k < _mesh->_surfaces_z - 1; ++k) {
        for (size_t j(0); j < _mesh->_surfaces_y - 1; ++j) {
            for (size_t i(0); i < _mesh->_surfaces_x - 1; ++i) {
                decltype(auto) curr = i + j * (nx + rx) + k * (rxy + nxy);
                std::vector<size_t> arr_i = {
                                   curr,               curr + rx,             curr + rx + 1,               curr + rx + nx,
                    curr + rxy - j * rx, curr + rxy + 1 - j * rx,  curr + rxy + nx - j * rx, curr + rxy + nx + 1 - j * rx,
                       curr + rxy + nxy,   curr + rxy + nxy + rx, curr + rxy + nxy + rx + 1,   curr + rxy + nxy + rx + nx };

                std::array<std::shared_ptr<PointXYZ>, 8> points{
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[4]).p1_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[5]).p1_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[6]).p1_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[7]).p1_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[4]).p2_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[5]).p2_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[6]).p2_index)),
                    std::dynamic_pointer_cast<PointXYZ>(_mesh->point(_mesh->edge(arr_i[7]).p2_index))
                };
                decltype(auto) parameters = select_element_parameters(i, j, k);      // returns in order: mu, gamma, sigma
                _mesh->_elements_indexes.push_back(arr_i);
                _mesh->_elements.push_back(std::make_shared<MeshElements::Hexahedron>(parameters[0], parameters[1], parameters[2]));
            }
        }
    }
}

void 
CurvedCartesian3DMeshGenerator::generate_edges() {
    decltype(auto) nx = _mesh->_surfaces_x; decltype(auto) ny = _mesh->_surfaces_y; decltype(auto) nz = _mesh->_surfaces_z;
    decltype(auto) nxy = nx * ny;
    for (size_t k(0); k < nz; ++k) {
        for (size_t j(0); j < ny; ++j) {
            for (size_t i(0); i < nx - 1; ++i)
                _mesh->_edges.push_back(Edge(k * nxy + nx * j + i, k * nxy + nx * j + i + 1));
            if (j != ny - 1)
                for (size_t i(0); i < nx; ++i)
                    _mesh->_edges.push_back(Edge(k * nxy + nx * j + i, k * nxy + nx * (j + 1) + i));
        }
        if (k != nz - 1)
            for (size_t j(0); j < ny; ++j)
                for (size_t i(0); i < nx; ++i)
                    _mesh->_edges.push_back(Edge(k * nxy + nx * j + i, (k + 1) * nxy + nx * j + i));
    }
}

void 
CurvedCartesian3DMeshGenerator::generate_borders() {
    decltype(auto) nx = _mesh->_surfaces_x;
    decltype(auto) ny = _mesh->_surfaces_y;
    decltype(auto) nz = _mesh->_surfaces_z;
    decltype(auto) nxny = nx * ny;
    decltype(auto) rxy = (nx - 1) * ny + (ny - 1) * nx;
    size_t area_num(0);

    // XY0
    for (size_t i(0); i < ny - 1; ++i)
        for (size_t j(0); j < nx - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num++,
                std::array<size_t, 4> {
                i* (2 * nx - 1) + j,
                i* (2 * nx - 1) + j + nx - 1,
                i* (2 * nx - 1) + j + nx,
                i* (2 * nx - 1) + j + nx + nx - 1});
            _mesh->_borders.push_back(brdr);
        }
    area_num = 0;
    // X0Z
    for (size_t i(0); i < nz - 1; ++i) {
        area_num = (nx - 1) * (ny - 1) * i;
        for (size_t j(0); j < nx - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num++,
                std::array<size_t, 4> {
                i* (rxy + nxny) + j,
                i* (rxy + nxny) + j + rxy,
                i* (rxy + nxny) + j + rxy + 1,
                i* (rxy + nxny) + j + rxy + nxny});
            _mesh->_borders.push_back(brdr);
        }
    }
    area_num = 0;
    // 0YZ
    for (size_t i(0); i < nz - 1; ++i) {
        area_num = (nx - 1) * (ny - 1) * i;
        for (size_t j(0); j < ny - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num,
                std::array<size_t, 4> {
                nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1),
                rxy + i * (rxy + nxny) + j * nx,
                rxy + nx + i * (rxy + nxny) + j * nx,
                rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1)});
            area_num += nx - 1;
            _mesh->_borders.push_back(brdr);
        }
    }
    area_num = (nx - 1) * (ny - 1) * (nz - 2);
    // XY1
    for (size_t i(0); i < ny - 1; ++i)
        for (size_t j = 0; j < nx - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num++,
                std::array<size_t, 4> {
                (nz - 1)* (rxy + nxny) + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx - 1 + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx + j + i * (2 * nx - 1),
                (nz - 1)* (rxy + nxny) + nx + nx - 1 + j + i * (2 * nx - 1)});
            _mesh->_borders.push_back(brdr);
        }

    area_num = (nx - 1) * (ny - 2) + 1;
    // X1Z
    for (size_t i(0); i < nz - 1; ++i) {
        area_num = i * (nx - 1) * (ny - 1) + (nx - 1) * (ny - 2);
        for (size_t j(0); j < nx - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num++,
                std::array<size_t, 4> {
                (ny - 1)* nx + (ny - 1) * (nx - 1) + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny - 1 + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + i * (rxy + nxny),
                (ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + rxy + i * (rxy + nxny)});
            //std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1,
            //rxy + i * (rxy + nxny) + j * nx + nx - 1,
            //rxy + nx + i * (rxy + nxny) + j * nx + nx - 1,
            //rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1});
            _mesh->_borders.push_back(brdr);
        }
    }

    area_num = nx - 1;
    // 1YZ
    for (size_t i(0); i < nz - 1; ++i) {
        area_num = i * (nx - 1) * (ny - 1) + nx - 2;
        for (size_t j(0); j < ny - 1; ++j) {
            decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
                area_num,
                std::array<size_t, 4> {
                nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1,
                rxy + i * (rxy + nxny) + j * nx + nx - 1,
                rxy + nx + i * (rxy + nxny) + j * nx + nx - 1,
                rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1});
            area_num += nx - 1;

            //std::array<size_t, 4> {(ny - 1)* nx + (ny - 1) * (nx - 1) + j + i * (rxy + nxny),
            //(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny - 1 + j + i * (rxy + nxny),
            //(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + i * (rxy + nxny),
            //(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + rxy + i * (rxy + nxny)});
            _mesh->_borders.push_back(brdr);
        }
    }
}

auto 
CurvedCartesian3DMeshGenerator::generate() -> std::shared_ptr<ISpaceMesh> {
    auto lgr = std::make_unique<FileLogger>();
    try {
        decltype(auto) areas = _buffer.areas();
        for (size_t i(0); i < areas.size(); ++i) {
            _mesh->_immutable_elements_indexes.push_back({});
            for (const auto& index : areas[i].first) _mesh->_immutable_elements_indexes[i].push_back(index);
            //T hexhdr(areas[i].second[0], areas[i].second[1], areas[i].second[2]);
            _mesh->_immutable_elements.push_back(std::make_shared<MeshElements::Hexahedron>(areas[i].second[0], areas[i].second[1], areas[i].second[2]));
        }
        _mesh->_immutable_borders_indexes = _buffer.borders_indexes();

        //_mesh->_immutable_x.resize(_buffer.additional_surfaces_amount_x());
        //_mesh->_immutable_x_indexes.resize(_buffer.additional_surfaces_amount_x());
        //std::iota(_mesh->_immutable_x_indexes.begin(), _mesh->_immutable_x_indexes.end(), 0);

        //_mesh->_immutable_y.resize(_buffer.additional_surfaces_amount_y());
        //_mesh->_immutable_y_indexes.resize(_buffer.additional_surfaces_amount_y());
        //std::iota(_mesh->_immutable_y_indexes.begin(), _mesh->_immutable_y_indexes.end(), 0);

        //_mesh->_immutable_z.resize(_buffer.additional_surfaces_amount_z());
        //_mesh->_immutable_z_indexes.resize(_buffer.additional_surfaces_amount_z());
        //std::iota(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), 0);

        generate_points();
        generate_edges();
        lgr->write_warning_message("Check CurvedCartesian3DMeshGenerator::generate_elements.");
        generate_elements();
        generate_borders();

        return _mesh;
    }
    catch (const std::exception& ex) {
        lgr->write_alert_message(ex.what());
    }
}