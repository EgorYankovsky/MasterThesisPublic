#include "pch.h"
#include "Include/Meshes/CylindricalMesh.h"

auto
CylindricalMesh::points_to_write() const -> const std::vector<std::vector<double>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<double>> _formatted_points{};
	try {
		for (const auto& pnt : _points) {
			decltype(auto) converted_point = std::dynamic_pointer_cast<PointRZ>(pnt);
			_formatted_points.push_back({ converted_point->r, converted_point->z });
		}
		return _formatted_points;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CylindricalMesh::points_to_write. Returned empty data.");
		return _formatted_points;
	}
}

auto
CylindricalMesh::elements_to_write() const -> const writable_field {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	lgr->write_warning_message("CylindricalMesh::elements_to_write should be commited.");
	std::vector<std::pair<std::vector<size_t>, std::array<double, 3>>> _formatted_elements{};
	try {
		if (_elements_indexes.size() != _elements.size())
			throw std::exception("Raised exception in CylindricalMesh::elements_to_write, that shouldn't be raised.");

		for (size_t i(0); i < _elements_indexes.size(); ++i) {
			decltype(auto) indexes = _elements_indexes[i];
			std::array<double, 3> values = { _elements[i]->mu(), _elements[i]->gamma(), _elements[i]->sigma() };
			_formatted_elements.push_back(std::pair<std::vector<size_t>, std::array<double, 3>> {indexes, values});
		}
		return _formatted_elements;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CylindricalMesh::elements_to_write. Returned empty data.");
		return _formatted_elements;
	}
}

auto
CylindricalMesh::borders_to_write() const -> const std::vector<std::vector<size_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<size_t>> _formatted_borders{};
	try {
		for (const auto& brdr : _borders) {
			decltype(auto) converted_border = std::dynamic_pointer_cast<Border2D>(brdr);
			_formatted_borders.push_back({ converted_border->border_type, converted_border->formula_num,
										   converted_border->p1_index, converted_border->p2_index });
		}
		return _formatted_borders;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CylindricalMesh::borders_to_write. Returned empty data.");
		lgr->write_warning_message(ex.what());
		return _formatted_borders;
	}
}

auto
CylindricalMesh::edges_to_write() const -> const std::vector<std::vector<size_t>> {
	decltype(auto) lgr = std::make_unique<FileLogger>();
	std::vector<std::vector<size_t>> _formatted_edges{};
	try {
		for (const auto& edg : _edges) _formatted_edges.push_back({ edg.p1_index, edg.p2_index });
		return _formatted_edges;
	}
	catch (const std::exception& ex) {
		lgr->write_warning_message("Unexpected exception in CylindricalMesh::edges_to_write. Returned empty data.");
		lgr->write_warning_message(ex.what());
		return _formatted_edges;
	}
}

auto 
CylindricalMesh::get_points_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t>& {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double r(0.0); double z(0.0);
		decltype(auto) point_as_rz = std::dynamic_pointer_cast<PointRZ>(pnt);
		decltype(auto) point_as_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		if (point_as_rz) { r = point_as_rz->r; z = point_as_rz->z; }
		else if (point_as_xyz) {
			double x = point_as_xyz->x;
			double y = point_as_xyz->y;
			r = sqrt(x * x + y * y);
			z = point_as_xyz->z;
		}
		else throw std::exception("NN point type");
		decltype(auto) r_index = binary_search_interval(r, _r);
		decltype(auto) z_index = binary_search_interval(z, _z);
		decltype(auto) indx = z_index * (_r.size() - 1) + r_index;
		return _elements_indexes[indx];
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}

auto 
CylindricalMesh::get_points_indexes(const double& x, const double& y, const double& z) const -> const std::vector<size_t>&  {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double r(sqrt(x * x + y * y)); double z(0.0);
		decltype(auto) r_index = binary_search_interval(r, _r);
		decltype(auto) z_index = binary_search_interval(z, _z);
		decltype(auto) indx = z_index * (_r.size() - 1) + r_index;
		return _elements_indexes[indx];
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}



auto
CylindricalMesh::get_sigma_at(std::shared_ptr<IPoint> pnt) const -> double {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double r(0.0); double z(0.0);
		decltype(auto) point_as_rz = std::dynamic_pointer_cast<PointRZ>(pnt);
		decltype(auto) point_as_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		if (point_as_rz) { r = point_as_rz->r; z = point_as_rz->z; }
		else if (point_as_xyz) {
			double x = point_as_xyz->x;
			double y = point_as_xyz->y;
			r = sqrt(x * x + y * y);
			z = point_as_xyz->z;
		}

		size_t elem_index(0);
		for (const auto& area : _immutable_elements_indexes) {
			decltype(auto) r0 = _r[_immutable_r_indexes[area[0]]]; decltype(auto) z0 = _z[_immutable_z_indexes[area[2]]];
			decltype(auto) r3 = _r[_immutable_r_indexes[area[1]]]; decltype(auto) z3 = _z[_immutable_z_indexes[area[3]]];

			if (r0 <= r && r <= r3 &&
				z0 <= z && z <= z3)
				//return _immutable_elements[elem_index]->gamma();	// ??
				return _immutable_elements[elem_index]->sigma();	// ??

			elem_index++;
		}
		std::cout << r << " " << z << std::endl;
		throw std::exception("Out of range.");
	}
	catch (const std::exception& ex) {
			flog->write_alert_message(ex.what());
		}
	
}

auto 
CylindricalMesh::get_sigma_at(const double& x, const double& y, const double& z) const -> double {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double r = sqrt(x * x + y * y);
		size_t elem_index(0);
		for (const auto& area : _immutable_elements_indexes) {
			decltype(auto) r0 = _r[_immutable_r_indexes[area[0]]]; decltype(auto) z0 = _z[_immutable_z_indexes[area[2]]];
			decltype(auto) r3 = _r[_immutable_r_indexes[area[1]]]; decltype(auto) z3 = _z[_immutable_z_indexes[area[3]]];

			if (r0 <= r && r <= r3 &&
				z0 <= z && z <= z3)
				//return _immutable_elements[elem_index]->gamma();	// ??
				return _immutable_elements[elem_index]->sigma();	// ??

			elem_index++;
		}
		std::cout << r << " " << z << std::endl;
		throw std::exception("Out of range.");
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}

auto 
CylindricalMesh::get_element_at(std::shared_ptr<IPoint> pnt) const -> std::shared_ptr<MeshElements::IMeshElement> {
	decltype(auto) flog = std::make_shared<FileLogger>();
	try {
		double r(0.0); double z(0.0);
		decltype(auto) point_as_rz = std::dynamic_pointer_cast<PointRZ>(pnt);
		decltype(auto) point_as_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		if (point_as_rz) { r = point_as_rz->r; z = point_as_rz->z; }
		else if (point_as_xyz) {
			double x = point_as_xyz->x;
			double y = point_as_xyz->y;
			r = sqrt(x * x + y * y);
			z = point_as_xyz->z;
		}
		else throw std::exception("NN point type");
		decltype(auto) r_index = binary_search_interval(r, _r);
		decltype(auto) z_index = binary_search_interval(z, _z);
		decltype(auto) indx = z_index * (_r.size() - 1) + r_index;
		return _elements[indx];
	}
	catch (const std::exception& ex) {
		flog->write_alert_message(ex.what());
	}
}
