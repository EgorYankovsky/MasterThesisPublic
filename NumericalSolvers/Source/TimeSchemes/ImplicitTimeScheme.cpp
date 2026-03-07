#include "pch.h"
#include "Include/TimeSchemes/ImplicitTimeScheme.h"

void ImplicitTimeScheme::basis_1(SparseMatrix& A
								, const SparseMatrix& M
								, Vector& b
								, const Vector& bi
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::const_iterator current_time
								, const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	throw std::exception("Not implemented");
}

void ImplicitTimeScheme::basis_2(SparseMatrix& A
								, const SparseMatrix& M
								, Vector& b
								, const Vector& bi
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::const_iterator current_time
								, const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	decltype(auto) q_1 = *last_sltn;
	decltype(auto) q_2 = *(last_sltn + 1);

	decltype(auto) t_i = *current_time;
	decltype(auto) t_i_1 = *(current_time - 1);
	decltype(auto) t_i_2 = *(current_time - 2);

	decltype(auto) deltT = t_i - t_i_2;
	decltype(auto) deltT0 = t_i - t_i_1;
	decltype(auto) deltT1 = t_i_1 - t_i_2;

	SparseMatrix A1; A1.copy(A);
	A = (deltT + deltT0) / (deltT * deltT0) * M + A1;
	b = bi - deltT0 / (deltT * deltT1) * M * q_2 + deltT / (deltT1 * deltT0) * M * q_1;
}

void ImplicitTimeScheme::basis_3(SparseMatrix& A
								, const SparseMatrix& M
								, Vector& b
								, const Vector& bi
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::const_iterator current_time
								, const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	throw std::exception("Not implemented");
}

void ImplicitTimeScheme::apply(SparseMatrix& A
							  , const SparseMatrix& M
							  , Vector& b
							  , const Vector& bi
							  , std::shared_ptr<ISpaceMesh> mesh
							  , std::vector<double_t>::const_iterator current_time
							  , const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	switch (_basis_num) {
	case 1: {
		basis_1(A, M, b, bi, mesh, current_time, last_sltn);
		break;
	}
	case 2: {
		basis_2(A, M, b, bi, mesh, current_time, last_sltn);
		break;
	}
	case 3: {
		basis_3(A, M, b, bi, mesh, current_time, last_sltn);
		break;
	}
	default: throw std::exception("Kekus))");
	}
}

void ImplicitTimeScheme::apply_initial_conditions(std::vector<Vector>& sltns
												, const function2D& init_cond
												, std::shared_ptr<ISpaceMesh> mesh
												, std::vector<double_t>::iterator& time) {
	for (size_t itr(0); itr < _basis_num; ++itr) {
		decltype(auto) points = mesh->points();
		Vector v(points.size());
		for (size_t i(0); i < v.get_size(); ++i) {
			decltype(auto) pnt = std::dynamic_pointer_cast<PointRZ>(points[i]);
			v(i) = init_cond(pnt->r, pnt->z, *time);
		}
		sltns.push_back(v);
		time++;
	}
}

void 
ImplicitTimeScheme::apply_initial_conditions(std::vector<Vector>& sltns
										   , const function2D& init_cond
										   , std::shared_ptr<ISpaceMesh> mesh
										   , std::vector<double_t>::const_iterator& time) {
	for (size_t itr(0); itr < _basis_num; ++itr) {
		decltype(auto) points = mesh->points();
		Vector v(points.size());
		for (size_t i(0); i < v.get_size(); ++i) {
			decltype(auto) pnt = std::dynamic_pointer_cast<PointRZ>(points[i]);
			v(i) = init_cond(pnt->r, pnt->z, *time);
		}
		sltns.push_back(v);
		time++;
	}
}

void ImplicitTimeScheme::apply_initial_conditions(std::vector<Vector>& sltns
												, const function3D& init_cond
												, std::shared_ptr<ISpaceMesh> mesh
												, std::vector<double_t>::iterator& time) {
	for (size_t itr(0); itr < _basis_num; ++itr) {
		decltype(auto) edges = mesh->edges();
		decltype(auto) points = mesh->points();
		Vector v(edges.size());
		for (size_t i(0); i < v.get_size(); ++i) {
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[edges[i].p1_index]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[edges[i].p1_index]);
			decltype(auto) len = pnt2->distance_to(pnt1);
			vector3D normal
			{
				(pnt2->x - pnt1->x) / len,
				(pnt2->y - pnt1->y) / len,
				(pnt2->z - pnt1->z) / len,
			};
			double_t mid_x = pnt1->x + (pnt2->x - pnt1->x);
			double_t mid_y = pnt1->y + (pnt2->y - pnt1->y);
			double_t mid_z = pnt1->z + (pnt2->z - pnt1->z);
			decltype(auto) ans = init_cond(mid_x, mid_y, mid_z, *time);
			v(i) = ans[0] * normal[0] + ans[1] * normal[1] + ans[2] * normal[2];
		}
		sltns.push_back(v);
		time++;
	}
}

void ImplicitTimeScheme::apply_initial_conditions(std::vector<Vector>& sltns
												, const function3D& init_cond
												, std::shared_ptr<ISpaceMesh> mesh
												, std::vector<double_t>::const_iterator& time) {
	for (size_t itr(0); itr < _basis_num; ++itr) {
		decltype(auto) edges = mesh->edges();
		decltype(auto) points = mesh->points();
		Vector v(edges.size());
		for (size_t i(0); i < v.get_size(); ++i) {
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[edges[i].p1_index]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[edges[i].p2_index]);
			decltype(auto) len = pnt2->distance_to(pnt1);
			vector3D normal
			{
				(pnt2->x - pnt1->x) / len,
				(pnt2->y - pnt1->y) / len,
				(pnt2->z - pnt1->z) / len,
			};
			double_t mid_x = pnt1->x + 0.5 * (pnt2->x - pnt1->x);
			double_t mid_y = pnt1->y + 0.5 * (pnt2->y - pnt1->y);
			double_t mid_z = pnt1->z + 0.5 * (pnt2->z - pnt1->z);
			decltype(auto) ans = init_cond(mid_x, mid_y, mid_z, *time);
			v(i) = ans[0] * normal[0] + ans[1] * normal[1] + ans[2] * normal[2];
		}
		sltns.push_back(v);
		time++;
	}
}
