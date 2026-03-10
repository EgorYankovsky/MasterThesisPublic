#include "pch.h"
#include "Include/Meshes/CartesianMesh.h"

auto
CartesianMesh::points_to_write() const -> const std::vector<std::vector<double>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<double>> _formatted_points{};
	try {
		for (const auto& pnt : _points) {
			decltype(auto) converted_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
			_formatted_points.push_back({ converted_point->x, converted_point->y, converted_point->z });
		}
		return _formatted_points;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianMesh::points_to_write. Returned empty data.");
		return _formatted_points;
	}
}

auto 
CartesianMesh::elements_to_write() const -> const writable_field {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	lgr->write_warning_message("CartesianMesh::elements_to_write should be commited.");
	std::vector<std::pair<std::vector<size_t>, std::array<double, 3>>> _formatted_elements{};
	try {
		if (_elements_indexes.size() != _elements.size())
			throw std::exception("Raised exception in CartesianMesh::elements_to_write, that shouldn't be raised.");

		for (size_t i(0); i < _elements_indexes.size(); ++i) {
			decltype(auto) indexes = _elements_indexes[i];
			std::array<double, 3> values = { 1.0, 1.0, 1.0 };
			_formatted_elements.push_back(std::pair<std::vector<size_t>, std::array<double, 3>> {indexes, values});
		}
		return _formatted_elements;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianMesh::elements_to_write. Returned empty data.");
		return _formatted_elements;
	}
}

auto 
CartesianMesh::borders_to_write() const -> const std::vector<std::vector<size_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<size_t>> _formatted_borders{};
	try {
		for (const auto& brdr : _borders) {
			decltype(auto) converted_border = std::dynamic_pointer_cast<Border3D>(brdr);
			std::vector<size_t> data{ converted_border->border_type, converted_border->formula_num };
			for (const auto& indx : converted_border->surface_indexes) data.push_back(indx);
			_formatted_borders.push_back(data);
		}
		return _formatted_borders;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianMesh::borders_to_write. Returned empty data.");
		return _formatted_borders;
	}
}

auto 
CartesianMesh::edges_to_write() const -> const std::vector<std::vector<size_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<size_t>> _formatted_edges{};
	try {
		for (const auto& edg : _edges) _formatted_edges.push_back({ edg.p1_index, edg.p2_index });
		return _formatted_edges;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianMesh::edges_to_write. Returned empty data.");
		return _formatted_edges;
	}
}

auto 
CartesianMesh::get_points_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t> & {
	throw std::exception("Not implemented");
}

auto
CartesianMesh::get_edges_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t>& {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double x(0.0); double y(0.0); double z(0.0);
		decltype(auto) point_as_rz = std::dynamic_pointer_cast<PointRZ>(pnt);
		decltype(auto) point_as_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		if (point_as_rz) { throw std::exception("Failed to convert point at CartesianMesh::get_edges_indexes."); }
		else if (point_as_xyz) {
			x = point_as_xyz->x;
			y = point_as_xyz->y;
			z = point_as_xyz->z;
		}
		else throw std::exception("NN point type");
		decltype(auto) x_index = binary_search_interval(x, _x);
		decltype(auto) y_index = binary_search_interval(y, _y);
		decltype(auto) z_index = binary_search_interval(z, _z);

		decltype(auto) nx = (_x.size() - 1);
		decltype(auto) nxy = nx * (_y.size() - 1);

		auto element_index = x_index + y_index * (_x.size() - 1) + z_index * nxy;

		return _elements_indexes[element_index];
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}

auto 
CartesianMesh::get_sigma_at(std::shared_ptr<IPoint> pnt) const -> double {
	throw std::exception("Not implemented");
}

auto 
CartesianMesh::get_element_at(std::shared_ptr<IPoint> pnt) const -> std::shared_ptr<MeshElements::IMeshElement> {

	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double x(0.0); double y(0.0); double z(0.0);
		decltype(auto) point_as_rz = std::dynamic_pointer_cast<PointRZ>(pnt);
		decltype(auto) point_as_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		if (point_as_rz) { throw std::exception("Failed to convert point at CartesianMesh::get_edges_indexes."); }
		else if (point_as_xyz) {
			x = point_as_xyz->x;
			y = point_as_xyz->y;
			z = point_as_xyz->z;
		}
		else throw std::exception("NN point type");
		decltype(auto) x_index = binary_search_interval(x, _x);
		decltype(auto) y_index = binary_search_interval(y, _y);
		decltype(auto) z_index = binary_search_interval(z, _z);

		decltype(auto) nx = (_x.size() - 1);
		decltype(auto) nxy = nx * (_y.size() - 1);

		auto element_index = x_index + y_index * (_x.size() - 1) + z_index * nxy;

		return _elements[element_index];
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}
