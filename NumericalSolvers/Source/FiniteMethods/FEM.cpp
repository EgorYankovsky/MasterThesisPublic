#include "pch.h"
#include "Include\FiniteMethods\FEM.h"

void FEM::solve_parabolic() {
    decltype(auto) lgr = std::make_unique<FileLogger>();
    try {
        auto& local_elements = _mesh->elements_indexes();
        auto& points = _mesh->points();
        decltype(auto) current_time = _time_mesh->times().begin();
        SparseMatrix TempM; TempM.generate_portrait(local_elements, points.size());
        SparseMatrix G; generate_matrix_G(TempM, G);
        SparseMatrix Mrr; generate_matrix_Mrr(TempM, Mrr);

        // Apply initial conditions.
        {
            SparseMatrix A_init; A_init = G + Mrr;
            Vector b_init(points.size()); generate_vector(b_init);
            commit_boundary_conditions(A_init, b_init, *current_time);
            decltype(auto) init_sln = _solver->solve(A_init, b_init);
            for (size_t i(0); i < _time_mesh->time_basis(); ++i) {
                _solution.push_back(init_sln);
                current_time++;
            }
        }
        //Vector b(points.size());
        //decltype(auto) current_time = _times->begin();
        //_time_scheme->apply_initial_conditions(_solution,
        //                                       *_initial_conditions,
        //                                       _mesh,
        //                                       current_time);

        SparseMatrix M; generate_matrix_M(TempM, M);
        while (current_time != _time_mesh->times().end()) {
            SparseMatrix A; A = G + Mrr;
            Vector b(points.size());
            Vector bi(points.size()); //generate_vector(*current_time, bi);
            _time_scheme->apply(A, M, b, bi, _mesh, current_time, _solution.crbegin());
            commit_boundary_conditions(A, b, *current_time);
            auto x = _solver->solve(A, b);
            _solution.push_back(x);
            current_time++;
        }
    }
    catch (const std::exception& ex) {
        lgr->write_alert_message("Unexpected exception at FEM::solve_parabolic. " + std::string(ex.what()));
    }
}

void FEM::solve_elliptical() {
    decltype(auto) lgr = std::make_unique<FileLogger>();
    try {
        auto& local_elements = _mesh->elements_indexes();
        auto& points = _mesh->points();

        SparseMatrix A; A.generate_portrait(local_elements, points.size());
        Vector b(points.size()); generate_vector(0.0, b);
        SparseMatrix G; generate_matrix_G(A, G);
        SparseMatrix Mrr; generate_matrix_Mrr(A, Mrr);
        A = G + Mrr;
        //std::cout << std::endl;
        commit_boundary_conditions(A, b, 0.0);
        auto x = _solver->solve(A, b);
        _solution.push_back(x);
    }
    catch (std::runtime_error& rterr) {
        lgr->write_alert_message("Error at FEM::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        lgr->write_alert_message("Unexpected exception at FEM::solve_elliptical. " + std::string(ex.what()));
    }
}

void FEM::generate_matrix_G(const SparseMatrix& template_matrix, SparseMatrix& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_element) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CylindricalMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) mu = element->mu();
        decltype(auto) local_matrix = (1.0 / mu) * element->generate_stiffness_matrix(selected_points);
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, local_element);
    }
}

void FEM::generate_matrix_M(const SparseMatrix& template_matrix, SparseMatrix& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_element) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CylindricalMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) local_matrix = element->gamma() * element->generate_mass_matrix(selected_points);
        //decltype(auto) local_matrix = element->sigma() * element->generate_mass_matrix(selected_points);
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, local_element);
    }
}

void FEM::generate_matrix_Mrr(const SparseMatrix& template_matrix, SparseMatrix& generated){
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_element) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CylindricalMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];        
        decltype(auto) mu = element->mu();
        decltype(auto) local_matrix = (1.0 / mu) * element->generate_potential_matrix(selected_points);
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, local_element);
    }
}

void FEM::generate_vector(const double& t, Vector& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_element) selected_points.push_back(_mesh->point(v));
        decltype(auto) elements_kek = std::dynamic_pointer_cast<CylindricalMesh>(_mesh)->elements();
        decltype(auto) element = elements_kek[i];
        decltype(auto) local_vector = element->generate_vector(selected_points, t, *_right_side);
        generated << std::pair<const Vector&, const std::vector<size_t>&>(local_vector, local_element);
    }
}

void 
FEM::generate_vector(Vector& b) {
    decltype(auto) indexes = _mesh->get_points_indexes(std::make_shared<PointRZ>(_radius, 0.0));
    
    decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(_mesh->point(indexes[0]));
    decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(_mesh->point(indexes[3]));
    
    double r0 = p0->r; double z0 = p0->z;
    double r1 = p3->r; double z1 = p3->z;
    double dr = r1 - r0; double dz = z1 - z0;

    b(indexes[0]) = _J * (r1 - _radius) / (dr) * (z1) / (dz);
    b(indexes[1]) = _J * (_radius - r0) / (dr) * (z1) / (dz);
    b(indexes[2]) = _J * (r1 - _radius) / (dr) * (-z0) / (dz);
    b(indexes[3]) = _J * (_radius - r0) / (dr) * (-z0) / (dz);
}

void FEM::solve() {
    if (_time_scheme) solve_parabolic();
    else solve_elliptical();
}

void FEM::commit_boundary_conditions(SparseMatrix& M, Vector& v, const double& t) {
    decltype(auto) borders = _mesh->borders();
    decltype(auto) points = _mesh->points();
    for (const auto& border : borders) {
        decltype(auto) conv_border = std::dynamic_pointer_cast<Border2D>(border);
        decltype(auto) p1 = std::dynamic_pointer_cast<PointRZ>(points[conv_border->p1_index]);
        decltype(auto) p2 = std::dynamic_pointer_cast<PointRZ>(points[conv_border->p2_index]);
        decltype(auto) f = _boundary_conditions_I->at(conv_border->formula_num - 1);// (p1->r, p1->z, t);
        decltype(auto) f1v = f(p1->r, p1->z, t);
        decltype(auto) f2v = f(p2->r, p2->z, t);
        switch (conv_border->border_type) {
        case 1:
            commit_boundary_condition(M, conv_border->p1_index);
            commit_boundary_condition(M, conv_border->p2_index);

            commit_boundary_condition(v, f1v, conv_border->p1_index);
            commit_boundary_condition(v, f2v, conv_border->p2_index);
            //symm(M, v, conv_border->p1_index);
            //symm(M, v, conv_border->p2_index);
            //M._di[border.edge_points.first] *= 10e+20;
            //v._values[border.edge_points.first] += Functions::BoundaryI(points[border.edge_points.first].r,
            //    points[border.edge_points.first].z,
            //    time) * 10e+20;
            //m._di[border.edge_points.second] *= 10e+20;
            //v._values[border.edge_points.second] += Functions::BoundaryI(points[border.edge_points.first].r,
            //    points[border.edge_points.second].z,
            //    time) * 10e+20;
            break;
        case 2: case 3:
            throw std::runtime_error("Only I-boundary commit is possible.");
        }
    }
}

auto 
FEM::get_solution() const -> const std::vector<Vector>& {
    return _solution;
}