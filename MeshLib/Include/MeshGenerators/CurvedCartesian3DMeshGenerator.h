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
	
    /*
    [[deprecated]]
	void generate_points_deprecated() {

        // Construct 3D area.
        area3D figure{};
        figure.resize(mesh.LinesAmountZ);
        for (auto& square : figure) {
            square.resize(mesh.LinesAmountY);
            for (auto& line : square) line.resize(mesh.LinesAmountX);
        }

        // Fill 3D area.
        auto sxy = mesh.LinesAmountX * mesh.LinesAmountY;
        auto lx = mesh.LinesAmountX;
        for (size_t k(0); k < mesh.LinesAmountZ; ++k)
            for (size_t j(0); j < mesh.LinesAmountY; ++j)
                for (size_t i(0); i < mesh.LinesAmountX; ++i)
                    figure[k][j][i] = mesh.immutablePoints_[k * sxy + j * lx + i];


        // Generation above X-axis.
        for (size_t k(0); k < mesh.LinesAmountZ; ++k) {
            for (size_t j(0); j < mesh.LinesAmountY; ++j) {
                line1D lineToBuild{};
                lineToBuild = figure[k][j];
                size_t shift = mesh.LinesAmountX - 1;

                auto iterOnXRefs = mesh.numRefsOfLinesAboveX.begin() + 1;
                for (const auto& info : mesh.delimitersX_) {
                    auto rightBorderIter = lineToBuild.end() - shift;
                    auto amountOfDelimiters = info.first;
                    auto coefficientOfDelimiter = info.second;

                    *iterOnXRefs = *(iterOnXRefs - 1) + amountOfDelimiters;
                    iterOnXRefs++;

                    double denum = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                        denum += pow(coefficientOfDelimiter, ii);

                    double x0 = (*(rightBorderIter - 1)).x;
                    double x1 = (*rightBorderIter).x;

                    double y0 = (*(rightBorderIter - 1)).y;
                    double y1 = (*rightBorderIter).y;

                    double z0 = (*(rightBorderIter - 1)).z;
                    double z1 = (*rightBorderIter).z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);
                        lineToBuild.insert(lineToBuild.end() - shift, pointToInsert);
                    }
                    shift--;
                }
                figure[k][j] = lineToBuild;
            }
        }
        mesh.linesAmountX_ = figure[0][0].size();

        // Generation above Y-axis.
        for (size_t k(0); k < mesh.LinesAmountZ; ++k) {
            square2D squareToBuild{};
            squareToBuild = figure[k];
            size_t shift = mesh.LinesAmountY - 1;

            auto iterOnYRefs = mesh.numRefsOfLinesAboveY.begin() + 1;
            for (const auto& info : mesh.delimitersY_) {
                auto rightBorderIter = squareToBuild.end() - shift;
                auto amountOfDelimiters = info.first;
                auto coefficientOfDelimiter = info.second;

                *iterOnYRefs = *(iterOnYRefs - 1) + amountOfDelimiters;
                iterOnYRefs++;

                line1D v0(mesh.LinesAmountX);
                line1D v1(mesh.LinesAmountX);
                std::copy((*(rightBorderIter - 1)).begin(), (*(rightBorderIter - 1)).end(), v0.begin());
                std::copy((*(rightBorderIter)).begin(), (*(rightBorderIter)).end(), v1.begin());

                square2D subSquareToBuild(amountOfDelimiters - 1);
                for (auto& line : subSquareToBuild) line.resize(mesh.LinesAmountX);

                double denum = 0.0;
                for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                    denum += pow(coefficientOfDelimiter, ii);


                for (size_t i(0); i < mesh.LinesAmountX; ++i) {
                    double x0 = v0[i].x;
                    double x1 = v1[i].x;

                    double y0 = v0[i].y;
                    double y1 = v1[i].y;

                    double z0 = v0[i].z;
                    double z1 = v1[i].z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);

                        subSquareToBuild[ii][i] = pointToInsert;
                    }
                }

                for (auto line : subSquareToBuild)
                    squareToBuild.insert(squareToBuild.end() - shift, line);
                shift--;
            }
            figure[k] = squareToBuild;
        }
        mesh.linesAmountY_ = figure[0].size();

        // Generate above Z-axis.
        area3D areaToBuild{};
        areaToBuild = figure;
        size_t shift = mesh.LinesAmountZ - 1;

        auto iterOnZRefs = mesh.numRefsOfLinesAboveZ.begin() + 1;
        for (const auto& info : mesh.delimitersZ_) {
            auto rightBorderIter = areaToBuild.end() - shift;
            auto amountOfDelimiters = info.first;
            auto coefficientOfDelimiter = info.second;

            *iterOnZRefs = *(iterOnZRefs - 1) + amountOfDelimiters;
            iterOnZRefs++;

            square2D s0(mesh.LinesAmountY); for (auto& line : s0) line.resize(mesh.LinesAmountX);
            square2D s1(mesh.LinesAmountY); for (auto& line : s1) line.resize(mesh.LinesAmountX);
            std::copy((*(rightBorderIter - 1)).begin(), (*(rightBorderIter - 1)).end(), s0.begin());
            std::copy((*(rightBorderIter)).begin(), (*(rightBorderIter)).end(), s1.begin());

            area3D subAreaToBuild(amountOfDelimiters - 1);
            for (auto& square : subAreaToBuild) {
                square.resize(mesh.LinesAmountY);
                for (auto& line : square)
                    line.resize(mesh.LinesAmountX);
            }

            double denum = 0.0;
            for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                denum += pow(coefficientOfDelimiter, ii);

            for (size_t j(0); j < mesh.LinesAmountY; ++j) {
                for (size_t i(0); i < mesh.LinesAmountX; ++i) {
                    double x0 = s0[j][i].x;
                    double x1 = s1[j][i].x;

                    double y0 = s0[j][i].y;
                    double y1 = s1[j][i].y;

                    double z0 = s0[j][i].z;
                    double z1 = s1[j][i].z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);

                        subAreaToBuild[ii][j][i] = pointToInsert;
                    }
                }
            }
            for (auto square : subAreaToBuild)
                areaToBuild.insert(areaToBuild.end() - shift, square);
            shift--;
        }
        figure = areaToBuild;
        mesh.linesAmountZ_ = figure.size();

        // Convert borders array.
        for (auto& border : mesh.borders_) {
            border.refs_[0] = mesh.numRefsOfLinesAboveX[border.refs_[0]];
            border.refs_[1] = mesh.numRefsOfLinesAboveX[border.refs_[1]];
            border.refs_[2] = mesh.numRefsOfLinesAboveY[border.refs_[2]];
            border.refs_[3] = mesh.numRefsOfLinesAboveY[border.refs_[3]];
            border.refs_[4] = mesh.numRefsOfLinesAboveZ[border.refs_[4]];
            border.refs_[5] = mesh.numRefsOfLinesAboveZ[border.refs_[5]];
        }

        // Convert to line-format.
        mesh.linesAmountZ_ = figure.size();
        mesh.points_.resize(mesh.linesAmountX_ * mesh.linesAmountY_ * mesh.linesAmountZ_);
        sxy = mesh.LinesAmountX * mesh.LinesAmountY;
        lx = mesh.LinesAmountX;
        for (size_t k(0); k < mesh.LinesAmountZ; ++k)
            for (size_t j(0); j < mesh.LinesAmountY; ++j)
                for (size_t i(0); i < mesh.LinesAmountX; ++i)
                    mesh.points_[k * sxy + j * lx + i] = figure[k][j][i];
	}
    */

    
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
        area3D figure{};
        //figure.resize(mesh.LinesAmountZ);
        figure.resize(_buffer.additional_surfaces_amount_z());
        for (auto& square : figure) {
            square.resize(_buffer.additional_surfaces_amount_y());
            for (auto& line : square) line.resize(_buffer.additional_surfaces_amount_x());
        }

        size_t surfaces_x = _buffer.additional_surfaces_amount_x();
        size_t surfaces_y = _buffer.additional_surfaces_amount_y();
        size_t surfaces_z = _buffer.additional_surfaces_amount_z();

        // Fill 3D area.
        //decltype(auto) sxy = mesh.LinesAmountX * mesh.LinesAmountY;
        //decltype(auto) lx = mesh.LinesAmountX;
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
                decltype(auto) spline = CurveSpline::create(current_line, original_t);
                line1D generated_line{};
                for (const auto& ti : current_t) generated_line.push_back(spline.count(ti));
                figure[k][j] = generated_line;
            }
        }

        /*
        // Generation above X-axis.
        //for (size_t k(0); k < mesh.LinesAmountZ; ++k) {
        //    for (size_t j(0); j < mesh.LinesAmountY; ++j) {
        for (size_t k(0); k < _buffer.additional_surfaces_amount_z(); ++k) {
            for (size_t j(0); j < _buffer.additional_surfaces_amount_y(); ++j) {
                line1D lineToBuild{};
                lineToBuild = figure[k][j];
                size_t shift = _buffer.additional_surfaces_amount_x() - 1;

                auto iterOnXRefs = mesh.numRefsOfLinesAboveX.begin() + 1;
                for (const auto& info : mesh.delimitersX_) {
                    auto rightBorderIter = lineToBuild.end() - shift;
                    auto amountOfDelimiters = info.first;
                    auto coefficientOfDelimiter = info.second;

                    *iterOnXRefs = *(iterOnXRefs - 1) + amountOfDelimiters;
                    iterOnXRefs++;

                    double denum = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                        denum += pow(coefficientOfDelimiter, ii);

                    double x0 = (*(rightBorderIter - 1)).x;
                    double x1 = (*rightBorderIter).x;

                    double y0 = (*(rightBorderIter - 1)).y;
                    double y1 = (*rightBorderIter).y;

                    double z0 = (*(rightBorderIter - 1)).z;
                    double z1 = (*rightBorderIter).z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);
                        lineToBuild.insert(lineToBuild.end() - shift, pointToInsert);
                    }
                    shift--;
                }
                figure[k][j] = lineToBuild;
            }
        }
        mesh.linesAmountX_ = figure[0][0].size();

        // Generation above Y-axis.
        for (size_t k(0); k < mesh.LinesAmountZ; ++k) {
            square2D squareToBuild{};
            squareToBuild = figure[k];
            size_t shift = mesh.LinesAmountY - 1;

            auto iterOnYRefs = mesh.numRefsOfLinesAboveY.begin() + 1;
            for (const auto& info : mesh.delimitersY_) {
                auto rightBorderIter = squareToBuild.end() - shift;
                auto amountOfDelimiters = info.first;
                auto coefficientOfDelimiter = info.second;

                *iterOnYRefs = *(iterOnYRefs - 1) + amountOfDelimiters;
                iterOnYRefs++;

                line1D v0(mesh.LinesAmountX);
                line1D v1(mesh.LinesAmountX);
                std::copy((*(rightBorderIter - 1)).begin(), (*(rightBorderIter - 1)).end(), v0.begin());
                std::copy((*(rightBorderIter)).begin(), (*(rightBorderIter)).end(), v1.begin());

                square2D subSquareToBuild(amountOfDelimiters - 1);
                for (auto& line : subSquareToBuild) line.resize(mesh.LinesAmountX);

                double denum = 0.0;
                for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                    denum += pow(coefficientOfDelimiter, ii);


                for (size_t i(0); i < mesh.LinesAmountX; ++i) {
                    double x0 = v0[i].x;
                    double x1 = v1[i].x;

                    double y0 = v0[i].y;
                    double y1 = v1[i].y;

                    double z0 = v0[i].z;
                    double z1 = v1[i].z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);

                        subSquareToBuild[ii][i] = pointToInsert;
                    }
                }

                for (auto line : subSquareToBuild)
                    squareToBuild.insert(squareToBuild.end() - shift, line);
                shift--;
            }
            figure[k] = squareToBuild;
        }
        mesh.linesAmountY_ = figure[0].size();

        // Generate above Z-axis.
        area3D areaToBuild{};
        areaToBuild = figure;
        size_t shift = mesh.LinesAmountZ - 1;

        auto iterOnZRefs = mesh.numRefsOfLinesAboveZ.begin() + 1;
        for (const auto& info : mesh.delimitersZ_) {
            auto rightBorderIter = areaToBuild.end() - shift;
            auto amountOfDelimiters = info.first;
            auto coefficientOfDelimiter = info.second;

            *iterOnZRefs = *(iterOnZRefs - 1) + amountOfDelimiters;
            iterOnZRefs++;

            square2D s0(mesh.LinesAmountY); for (auto& line : s0) line.resize(mesh.LinesAmountX);
            square2D s1(mesh.LinesAmountY); for (auto& line : s1) line.resize(mesh.LinesAmountX);
            std::copy((*(rightBorderIter - 1)).begin(), (*(rightBorderIter - 1)).end(), s0.begin());
            std::copy((*(rightBorderIter)).begin(), (*(rightBorderIter)).end(), s1.begin());

            area3D subAreaToBuild(amountOfDelimiters - 1);
            for (auto& square : subAreaToBuild) {
                square.resize(mesh.LinesAmountY);
                for (auto& line : square)
                    line.resize(mesh.LinesAmountX);
            }

            double denum = 0.0;
            for (size_t ii(0); ii < amountOfDelimiters; ++ii)
                denum += pow(coefficientOfDelimiter, ii);

            for (size_t j(0); j < mesh.LinesAmountY; ++j) {
                for (size_t i(0); i < mesh.LinesAmountX; ++i) {
                    double x0 = s0[j][i].x;
                    double x1 = s1[j][i].x;

                    double y0 = s0[j][i].y;
                    double y1 = s1[j][i].y;

                    double z0 = s0[j][i].z;
                    double z1 = s1[j][i].z;

                    double deltX = x1 - x0;
                    double deltY = y1 - y0;
                    double deltZ = z1 - z0;

                    double xh = deltX / denum;
                    double yh = deltY / denum;
                    double zh = deltZ / denum;

                    double multiplier = 0.0;
                    for (size_t ii(0); ii < amountOfDelimiters - 1; ++ii) {
                        multiplier += pow(coefficientOfDelimiter, ii);
                        auto pointToInsert = Point(x0 + xh * multiplier,
                            y0 + yh * multiplier,
                            z0 + zh * multiplier);

                        subAreaToBuild[ii][j][i] = pointToInsert;
                    }
                }
            }
            for (auto square : subAreaToBuild)
                areaToBuild.insert(areaToBuild.end() - shift, square);
            shift--;
        }
        figure = areaToBuild;
        mesh.linesAmountZ_ = figure.size();

        // Convert borders array.
        for (auto& border : mesh.borders_) {
            border.refs_[0] = mesh.numRefsOfLinesAboveX[border.refs_[0]];
            border.refs_[1] = mesh.numRefsOfLinesAboveX[border.refs_[1]];
            border.refs_[2] = mesh.numRefsOfLinesAboveY[border.refs_[2]];
            border.refs_[3] = mesh.numRefsOfLinesAboveY[border.refs_[3]];
            border.refs_[4] = mesh.numRefsOfLinesAboveZ[border.refs_[4]];
            border.refs_[5] = mesh.numRefsOfLinesAboveZ[border.refs_[5]];
        }

        // Convert to line-format.
        mesh.linesAmountZ_ = figure.size();
        mesh.points_.resize(mesh.linesAmountX_ * mesh.linesAmountY_ * mesh.linesAmountZ_);
        sxy = mesh.LinesAmountX * mesh.LinesAmountY;
        lx = mesh.LinesAmountX;
        for (size_t k(0); k < mesh.LinesAmountZ; ++k)
            for (size_t j(0); j < mesh.LinesAmountY; ++j)
                for (size_t i(0); i < mesh.LinesAmountX; ++i)
                    mesh.points_[k * sxy + j * lx + i] = figure[k][j][i];
                    */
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

			_mesh->_immutable_x.resize(_buffer.additional_surfaces_amount_x());
			_mesh->_immutable_x_indexes.resize(_buffer.additional_surfaces_amount_x());
			std::iota(_mesh->_immutable_x_indexes.begin(), _mesh->_immutable_x_indexes.end(), 0);

			_mesh->_immutable_y.resize(_buffer.additional_surfaces_amount_y());
			_mesh->_immutable_y_indexes.resize(_buffer.additional_surfaces_amount_y());
			std::iota(_mesh->_immutable_y_indexes.begin(), _mesh->_immutable_y_indexes.end(), 0);

			_mesh->_immutable_z.resize(_buffer.additional_surfaces_amount_z());
			_mesh->_immutable_z_indexes.resize(_buffer.additional_surfaces_amount_z());
			std::iota(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), 0);

            generate_points();



            return _mesh;
		}
		catch (const std::exception& ex) {
			lgr->write_alert_message(ex.what());
		}
	}
};