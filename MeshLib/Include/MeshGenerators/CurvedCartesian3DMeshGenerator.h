#pragma once
#include "pch.h"
#include "../IMeshGenerator.h"
#include "../Splines/CurveSpline.h"


#include "../MeshElements/Hexahedron.h"

typedef std::vector<std::vector<std::vector<std::shared_ptr<IPoint>>>> area3D;
typedef std::vector<std::vector<std::shared_ptr<IPoint>>> surface2D;
typedef std::vector<std::shared_ptr<IPoint>> line1D;

//template <typename T>
class CurvedCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	CurvedCartesian3DBuffer _buffer;
	//std::shared_ptr<CartesianMesh<T>> _mesh;
	std::shared_ptr<CartesianMesh<Hexahedron>> _mesh;
	
	void generate_points() override {

        decltype(auto) make_t = [](const std::vector<double_t>& t, const std::vector<std::pair<size_t, double_t>>& delims) -> std::vector<double_t> {
            std::vector<double_t> copy_t = {};
            if (t.size() - 1 != delims.size()) throw std::exception("Wrong parameters in inline-function update_t");
            for (size_t i(0); i < t.size() - 1; ++i) {
                decltype(auto) n = delims[i].first;
                decltype(auto) k = delims[i].second;
                decltype(auto) t0_i = t[i];
                decltype(auto) t1_i = t[i + 1];

                double_t delimeter(0.0);
                for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
                decltype(auto) deltT = (t1_i - t0_i) / delimeter;

                double_t sum(0.0);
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
                decltype(auto) spline = CurveSpline::create(current_line, original_t);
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

                decltype(auto) spline = CurveSpline::create(current_line, original_t);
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
                decltype(auto) current_t = make_t(original_t, _buffer.points_y_delimeters());

                for (size_t k(0); k < current_t.size(); ++k)
                    if (std::find(original_t.begin(), original_t.end(), current_t[k]) != original_t.end() &&
                        std::find(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), k) == _mesh->_immutable_z_indexes.end())
                        _mesh->_immutable_z_indexes.push_back(k);


                decltype(auto) spline = CurveSpline::create(current_line, original_t);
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
	}

    void generate_elements() override {

    }

    void generate_edges() override {

    }

	void generate_borders() override { }

public:
	CurvedCartesian3DMeshGenerator() {};

	CurvedCartesian3DMeshGenerator(const CurvedCartesian3DBuffer& buffer) : _buffer(buffer) {
		//_mesh = std::make_shared<CartesianMesh<Hexahedron>>();
		_mesh = std::make_shared<CartesianMesh<Hexahedron>>();
		//_mesh->_mesh_info = std::make_shared<CurvedCartesian3DBuffer>(buffer);
	};
	
	~CurvedCartesian3DMeshGenerator() {};

	auto generate() -> std::shared_ptr<IMesh> override {
        auto lgr = std::make_unique<FileLogger>();
		try {
			decltype(auto) areas = _buffer.areas();
			for (size_t i(0); i < areas.size(); ++i) {
				_mesh->_immutable_elements_indexes.push_back({});
				for (const auto& index : areas[i].points_indexes)
					_mesh->_immutable_elements_indexes[i].push_back(index);
				Hexahedron hexhdr(areas[i].mu, areas[i].sigma, areas[i].gamma);
				_mesh->_immutable_elements.push_back(hexhdr);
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



            return _mesh;
		}
		catch (const std::exception& ex) {
			lgr->write_alert_message(ex.what());
		}
	}
};