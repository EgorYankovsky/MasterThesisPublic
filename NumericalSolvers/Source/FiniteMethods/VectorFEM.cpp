#include "pch.h"
#include "Include\FiniteMethods\VectorFEM.h"

void 
VectorFEM::solve_parabolic() {
    decltype(auto) lgr = std::make_unique<FileLogger>();
    try {
        auto& local_elements = _mesh->elements_indexes();
        auto& points = _mesh->points();
        auto& edges = _mesh->edges();
        SparseMatrix TempM; TempM.generate_portrait(local_elements, edges.size());
        //Vector b(edges.size());
        //decltype(auto) current_time = _times->begin();
        decltype(auto) current_time = _times->times().begin();
        _time_scheme->apply_initial_conditions(_solution,
                                                *_initial_conditions,
                                                _mesh,
                                                current_time);
        SparseMatrix G; generate_matrix_G(TempM, G);
        SparseMatrix M; generate_matrix_M(TempM, M);
        while (current_time != _times->times().end()) {
            SparseMatrix A; A = G + M;
            Vector b(edges.size());
            Vector bi(edges.size()); generate_vector(*current_time, bi);
            _time_scheme->apply(A, M, b, bi, _mesh, current_time, _solution.crbegin());
            commit_boundary_conditions(A, b, *current_time);
            auto x = _solver->solve(A, b);
            _solution.push_back(x);
            current_time++;
        }
    }
    catch (const std::exception& ex) {
        lgr->write_alert_message("Unexpected exception at VectorFEM::solve_parabolic. " + std::string(ex.what()));
    }
}

void 
VectorFEM::solve_elliptical() {
    decltype(auto) lgr = std::make_unique<FileLogger>();
    try {
        auto& local_elements = _mesh->elements_indexes();
        auto& points = _mesh->points();
        auto& edges = _mesh->edges();

        SparseMatrix A; A.generate_portrait(local_elements, edges.size());
        SparseMatrix G; generate_matrix_G(A, G);
        SparseMatrix M; generate_matrix_M(A, M);
        Vector b(edges.size()); generate_vector(0.0, b);
        A = G + M;
        std::cout << std::endl;
        commit_boundary_conditions(A, b, 0.0);
        auto x = _solver->solve(A, b);
        _solution.push_back(x);
    }
    catch (std::runtime_error& rterr) {
        lgr->write_alert_message("Error at VectorFEM::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        lgr->write_alert_message("Unexpected exception at VectorFEM::solve_elliptical. " + std::string(ex.what()));
    }
}

void 
VectorFEM::generate_matrix_G(const SparseMatrix& template_matrix
                                , SparseMatrix& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<size_t> local_points_indexes { 
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index};
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CartesianMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) mu = element->mu();
        decltype(auto) local_matrix = (1.0 / mu) * element->generate_stiffness_matrix(selected_points);
        std::vector<size_t> converted_local_element = { 
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);
    }
}

void 
VectorFEM::generate_matrix_M(const SparseMatrix& template_matrix
                                , SparseMatrix& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<size_t> local_points_indexes{
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CartesianMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) sigma = element->sigma();
        decltype(auto) local_matrix = sigma * element->generate_mass_matrix(selected_points);
        std::vector<size_t> converted_local_element = {
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);
    }
}

void 
VectorFEM::generate_vector(const double_t& time
                              , Vector& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<size_t> local_points_indexes{
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CartesianMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) sigma = element->sigma();
        decltype(auto) local_vector = element->generate_vector(selected_points, time, *_right_side);
        std::vector<size_t> converted_local_element = {
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
        generated << std::pair<const Vector&, const std::vector<size_t>&>(local_vector, converted_local_element);
    }
}

auto 
VectorFEM::generate_vector() -> Vector {
    return Vector();
}

void 
VectorFEM::solve() {
    if (_time_scheme) solve_parabolic();
    else solve_elliptical();
}

auto
VectorFEM::get_solution() const -> const std::vector<Vector>& {
    return _solution;
}

void 
VectorFEM::commit_boundary_conditions(SparseMatrix& M
                                    , Vector& v
                                    , const double_t& t) {
    decltype(auto) borders = _mesh->borders();
    decltype(auto) points = _mesh->points();
    decltype(auto) edges = _mesh->edges();
    std::unordered_set<size_t> commited_edges{};
    for (const auto& border : borders) {
        decltype(auto) conv_border = std::dynamic_pointer_cast<Border3D>(border);
        decltype(auto) surface_indexes = conv_border->surface_indexes;
        decltype(auto) f = _boundary_conditions_I->at(conv_border->formula_num - 1);

        switch (conv_border->border_type) {
        case 1:
            for (const auto& index : surface_indexes) {
                decltype(auto) edge = _mesh->edge(index);
                decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(_mesh->point(edge.p1_index));
                decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(_mesh->point(edge.p2_index));
                decltype(auto) pm = PointXYZ(0.5 * (p2->x + p1->x),
                                             0.5 * (p2->y + p1->y),
                                             0.5 * (p2->z + p1->z));
                decltype(auto) val = f(pm.x, pm.y, pm.z, t);
                decltype(auto) vec_len = p1->distance_to(p2);
                decltype(auto) normal = vector3D{ (p2->x - p1->x) / vec_len,
                                                  (p2->y - p1->y) / vec_len,
                                                  (p2->z - p1->z) / vec_len };
                decltype(auto) q = val[0] * normal[0]
                                 + val[1] * normal[1]
                                 + val[2] * normal[2];

                commit_boundary_condition(M, index);
                commit_boundary_condition(v, q, index);
                symm(M, v, index);
                commited_edges.insert(index);
            }
            break;
        case 2:
        case 3:
            throw std::exception("II and III bc impossible to commit.");
            break;
        default:
            throw std::exception("U seriously?");
            break;
        }
    }
}