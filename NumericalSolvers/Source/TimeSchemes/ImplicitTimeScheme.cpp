#include "pch.h"
#include "Include/TimeSchemes/ImplicitTimeScheme.h"

void ImplicitTimeScheme::basis_1(SparseMatrix& A
								, const SparseMatrix& M
								, Vector& b
								, const Vector& bi
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double>::const_iterator current_time
								, const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	throw std::exception("Not implemented");
}

void ImplicitTimeScheme::basis_2(SparseMatrix& A
								, const SparseMatrix& M
								, Vector& b
								, const Vector& bi
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double>::const_iterator current_time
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
								, std::vector<double>::const_iterator current_time
								, const std::vector<Vector>::const_reverse_iterator& last_sltn) {
	throw std::exception("Not implemented");
}

void ImplicitTimeScheme::apply(SparseMatrix& A
							  , const SparseMatrix& M
							  , Vector& b
							  , const Vector& bi
							  , std::shared_ptr<ISpaceMesh> mesh
							  , std::vector<double>::const_iterator current_time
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
												, std::vector<double>::iterator& time) {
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
										   , std::vector<double>::const_iterator& time) {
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
												, std::vector<double>::iterator& time) {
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
			double mid_x = pnt1->x + (pnt2->x - pnt1->x);
			double mid_y = pnt1->y + (pnt2->y - pnt1->y);
			double mid_z = pnt1->z + (pnt2->z - pnt1->z);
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
												, std::vector<double>::const_iterator& time) {

	decltype(auto) simple_mesh = std::dynamic_pointer_cast<CartesianMesh>(mesh);
	decltype(auto) curved_mesh = std::dynamic_pointer_cast<CartesianHexahedronMesh>(mesh);

	if (simple_mesh) {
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
				double mid_x = pnt1->x + 0.5 * (pnt2->x - pnt1->x);
				double mid_y = pnt1->y + 0.5 * (pnt2->y - pnt1->y);
				double mid_z = pnt1->z + 0.5 * (pnt2->z - pnt1->z);
				decltype(auto) ans = init_cond(mid_x, mid_y, mid_z, *time);
				v(i) = ans[0] * normal[0] + ans[1] * normal[1] + ans[2] * normal[2];
			}
			sltns.push_back(v);
			time++;
		}
	}
	else if (curved_mesh) {

		auto switcher = [](ptrdiff_t& num) {
			//std::cout << num << std::endl;
			if (num == 0) num = num;
			else if (num == 1) num = 4;
			else if (num == 2) num = 5;
			else if (num == 3) num = 1;
			else if (num == 4) num = 8;
			else if (num == 5) num = 9;
			else if (num == 6) num = 10;
			else if (num == 7) num = 11;
			else if (num == 8) num = 2;
			else if (num == 9) num = 6;
			else if (num == 10) num = 7;
			else if (num == 11) num = 3;
			else throw std::exception("Conversation error.");
			};


		for (size_t itr(0); itr < _basis_num; ++itr) {
			std::set<size_t> commited_edges{};
			decltype(auto) edges = mesh->edges();
			decltype(auto) points = mesh->points();
			decltype(auto) elements_indexes = mesh->elements_indexes();
			Vector v(edges.size());
			for (const auto& indxs : elements_indexes) {
				for (const auto& indx : indxs) {
					if (commited_edges.find(indx) == commited_edges.end()) {

						decltype(auto) p11 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[4]].p1_index]);
						decltype(auto) p12 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[4]].p2_index]);

						decltype(auto) p21 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[6]].p1_index]);
						decltype(auto) p22 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[6]].p2_index]);

						decltype(auto) p31 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[5]].p1_index]);
						decltype(auto) p32 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[5]].p2_index]);

						decltype(auto) p41 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[7]].p1_index]);
						decltype(auto) p42 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indxs[7]].p2_index]);

						std::array<double, 8> _x{ p11->x, p31->x, p21->x, p41->x,
												  p12->x, p32->x, p22->x, p42->x };

						std::array<double, 8> _y{ p11->y, p31->y, p21->y, p41->y,
												  p12->y, p32->y, p22->y, p42->y };

						std::array<double, 8> _z{ p11->z, p31->z, p21->z, p41->z,
												  p12->z, p32->z, p22->z, p42->z };

						decltype(auto) it = std::find(indxs.begin(), indxs.end(), indx) - (indxs.begin());
						switcher(it);

						vector3D w;
						vector3D local_vars;
						switch (it) {
						case 0: local_vars = { 0.0, -1.0, -1.0 }; w = { 1.0, 0.0, 0.0 }; break;
						case 1: local_vars = { 0.0,  1.0, -1.0 }; w = { 1.0, 0.0, 0.0 }; break;
						case 2: local_vars = { 0.0, -1.0,  1.0 }; w = { 1.0, 0.0, 0.0 }; break;
						case 3: local_vars = { 0.0,  1.0,  1.0 }; w = { 1.0, 0.0, 0.0 }; break;

						case 4: local_vars = { -1.0, 0.0, -1.0 }; w = { 0.0, 1.0, 0.0 }; break;
						case 5: local_vars = {  1.0, 0.0, -1.0 }; w = { 0.0, 1.0, 0.0 }; break;
						case 6: local_vars = { -1.0, 0.0,  1.0 }; w = { 0.0, 1.0, 0.0 }; break;
						case 7: local_vars = {  1.0, 0.0,  1.0 }; w = { 0.0, 1.0, 0.0 }; break;

						case 8:  local_vars = { -1.0, -1.0, 0.0 }; w = { 0.0, 0.0, 1.0 }; break;
						case 9:  local_vars = {  1.0, -1.0, 0.0 }; w = { 0.0, 0.0, 1.0 }; break;
						case 10: local_vars = { -1.0,  1.0, 0.0 }; w = { 0.0, 0.0, 1.0 }; break;
						case 11: local_vars = {  1.0,  1.0, 0.0 }; w = { 0.0, 0.0, 1.0 }; break;
						default: throw new std::exception("You've lost.");
						}

						decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indx].p1_index]);
						decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(points[edges[indx].p2_index]);

						decltype(auto) vv = std::array<double, 3>{ p2->x - p1->x, p2->y - p1->y, p2->z - p1->z };
						double l = sqrt(vv[0] * vv[0] + vv[1] * vv[1] + vv[2] * vv[2]);

						decltype(auto) middle_point = std::array<double, 3>{ 0.5 * (p1->x + p2->x),
																			 0.5 * (p1->y + p2->y),
																			 0.5 * (p1->z + p2->z) };

						J::SetValues(_x, _y, _z);
						std::array<std::array <double, 3>, 3> Jt =
						{
							{
								{
									J::GetValueAtTransposed(0,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(0,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(0,2)(local_vars[0], local_vars[1], local_vars[2]),
								},
								{
									J::GetValueAtTransposed(1,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(1,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(1,2)(local_vars[0], local_vars[1], local_vars[2]),
								},
								{
									J::GetValueAtTransposed(2,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(2,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtTransposed(2,2)(local_vars[0], local_vars[1], local_vars[2]),
								}
							}
						};

						std::array<std::array <double, 3>, 3> J_1 =
						{
							{
								{
									J::GetValueAtInverse(0,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(0,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(0,2)(local_vars[0], local_vars[1], local_vars[2]),
								},
								{
									J::GetValueAtInverse(1,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(1,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(1,2)(local_vars[0], local_vars[1], local_vars[2]),
								},
								{
									J::GetValueAtInverse(2,0)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(2,1)(local_vars[0], local_vars[1], local_vars[2]),
									J::GetValueAtInverse(2,2)(local_vars[0], local_vars[1], local_vars[2]),
								}
							}
						};

						vector3D tau{
						Jt[0][0] * w[0] + Jt[0][1] * w[1] + Jt[0][2] * w[2],
						Jt[1][0] * w[0] + Jt[1][1] * w[1] + Jt[1][2] * w[2],
						Jt[2][0] * w[0] + Jt[2][1] * w[1] + Jt[2][2] * w[2]
						};

						tau[0] *= 2.0 / l; tau[1] *= 2.0 / l; tau[2] *= 2.0 / l;
						decltype(auto) A = init_cond(middle_point[0], middle_point[1], middle_point[2], *time);
						double a = A[0] * tau[0] + A[1] * tau[1] + A[2] * tau[2];
						std::array<double, 3> b1 = {
							J_1[0][0] * w[0] + J_1[0][1] * w[1] + J_1[0][2] * w[2],
							J_1[1][0] * w[0] + J_1[1][1] * w[1] + J_1[1][2] * w[2],
							J_1[2][0] * w[0] + J_1[2][1] * w[1] + J_1[2][2] * w[2]
						};

						double b = b1[0] * tau[0] + b1[1] * tau[1] + b1[2] * tau[2];

						v(indx) = a / b;
						commited_edges.insert(indx);
					}
				}
			}
			sltns.push_back(v);
			time++;
		}
	}
	else {
		throw std::exception("Unexpected mesh type.");
	}
}