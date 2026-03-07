#include "pch.h"
#include "Include/Meshes/CartesianHexahedronMesh.h"

auto 
CartesianHexahedronMesh::points_to_write() const -> const std::vector<std::vector<double_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<double_t>> _formatted_points{};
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
	std::vector<std::pair<std::vector<size_t>, std::array<double_t, 3>>> _formatted_elements{};
	try {
		if (_elements_indexes.size() != _elements.size())
			throw std::exception("Raised exception in CartesianHexahedronMesh::elements_to_write, that shouldn't be raised.");

		for (size_t i(0); i < _elements_indexes.size(); ++i) {
			decltype(auto) indexes = _elements_indexes[i];
			std::array<double_t, 3> values = { _elements[i]->mu(), 
											   _elements[i]->gamma(), 
											   _elements[i]->sigma() };
			_formatted_elements.push_back(std::pair<std::vector<size_t>, std::array<double_t, 3>> {indexes, values});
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
