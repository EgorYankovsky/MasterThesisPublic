#include "pch.h"
#include "Include/Meshes/CartesianHexahedronMesh.h"

#include "Include/CoordinatesConverter.h"

auto 
CartesianHexahedronMesh::points_to_write() const -> const std::vector<std::vector<double>> {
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
		lgr->write_warning_message("Unexpected exception in CartesianHexahedronMesh::points_to_write. Returned empty data.");
		return _formatted_points;
	}
}

auto 
CartesianHexahedronMesh::elements_to_write() const -> const writable_field {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	lgr->write_warning_message("CartesianHexahedronMesh::elements_to_write should be commited.");
	std::vector<std::pair<std::vector<size_t>, std::array<double, 3>>> _formatted_elements{};
	try {
		if (_elements_indexes.size() != _elements.size())
			throw std::exception("Raised exception in CartesianHexahedronMesh::elements_to_write, that shouldn't be raised.");

		for (size_t i(0); i < _elements_indexes.size(); ++i) {
			decltype(auto) indexes = _elements_indexes[i];
			std::array<double, 3> values = { _elements[i]->mu(), 
											   _elements[i]->gamma(), 
											   _elements[i]->sigma() };
			_formatted_elements.push_back(std::pair<std::vector<size_t>, std::array<double, 3>> {indexes, values});
		}
		return _formatted_elements;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianHexahedronMesh::elements_to_write. Returned empty data.");
		return _formatted_elements;
	}
}

auto 
CartesianHexahedronMesh::borders_to_write() const -> const std::vector<std::vector<size_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<size_t>> _formatted_borders{};
	try {
		for (const auto& brdr : _borders) {
			decltype(auto) converted_border = std::dynamic_pointer_cast<Border3D>(brdr);
			std::vector<size_t> data{ converted_border->border_type, converted_border->formula_num, converted_border->element_index };
			for (const auto& indx : converted_border->surface_indexes) data.push_back(indx);
			_formatted_borders.push_back(data);
		}
		return _formatted_borders;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CartesianHexahedronMesh::borders_to_write. Returned empty data.");
		return _formatted_borders;
	}
}

auto 
CartesianHexahedronMesh::edges_to_write() const -> const std::vector<std::vector<size_t>> {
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
CartesianHexahedronMesh::get_edges_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t>& {
	decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
	for (const auto& el : _elements_indexes) {
		std::array<double, 8> _x = {
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p1_index])->x, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p1_index])->x,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p1_index])->x, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p1_index])->x,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p2_index])->x, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p2_index])->x,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p2_index])->x, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p2_index])->x
		};
		std::array<double, 8> _y = {
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p1_index])->y, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p1_index])->y,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p1_index])->y, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p1_index])->y,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p2_index])->y, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p2_index])->y,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p2_index])->y, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p2_index])->y
		};
		std::array<double, 8> _z = {
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p1_index])->z, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p1_index])->z,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p1_index])->z, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p1_index])->z,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[4]].p2_index])->z, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[5]].p2_index])->z,
			std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[6]].p2_index])->z, std::dynamic_pointer_cast<PointXYZ>(_points[_edges[el[7]].p2_index])->z
		};

		decltype(auto) local_coordinates = coordinates_converter::convert_from_xyz(conv_point->x,
			conv_point->y, conv_point->z, _x, _y, _z);

		if (abs(local_coordinates[0]) <= 1.0 &&
			abs(local_coordinates[1]) <= 1.0 &&
			abs(local_coordinates[2]) <= 1.0)
			return el;
	}
	throw std::exception("Out of elements range");
}
