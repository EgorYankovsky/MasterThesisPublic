#include "FEM2D.h"

const std::string FEM2D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

#pragma region EquationSolvers2D
void
FEM2D::solve_parabolic(double_t induction_loop_radius, double_t electric_current_density) {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements = _mesh2D->get_local_elements_ref();
        auto& points = _mesh2D->get_points_ref();
        auto& time = _time_mesh->get_time_nodes_ref();
        solve_elliptical(induction_loop_radius, electric_current_density, 0.0);
        GlobalMatrix G; G.generate_portrait(local_elements, points.size()); G.fillG(local_elements, points);
        GlobalMatrix Mrr; Mrr.copy_portrait(G); Mrr.fillMrr(local_elements, points);
        // Matrix of mass for time partition.
        GlobalMatrix M; M.copy_portrait(G); M.fillM(local_elements, points);
        for (size_t i(1); i < time.size(); ++i) {
            GlobalMatrix A; A = G + Mrr;
            GlobalVector b(points.size());
            _time_scheme->apply(A, M, b, _mesh2D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, time[i]);
            std::cout << double(i + 1) / time.size() * 100.0 << "% ";
            auto x = _solver->solve(A, b);
            _solutions.push_back(x);
        }
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_parabolic. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_parabolic. " + std::string(ex.what()));
    }
    delete fl;
}

void
FEM2D::solve_elliptical(double_t induction_loop_radius, double_t electric_current_density, double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements = _mesh2D->get_local_elements_ref();
        auto& points = _mesh2D->get_points_ref();
        GlobalMatrix A; A.generate_portrait(local_elements, points.size());
        GlobalVector b(points.size());
        GlobalMatrix G; G.copy_portrait(A); G.fillG(local_elements, points);
        GlobalMatrix Mrr; Mrr.copy_portrait(A); Mrr.fillMrr(local_elements, points);
        A = G + Mrr;
        b.fill(local_elements, points, time, induction_loop_radius, electric_current_density);
        commit_boundary_condition(A, b, time);
        if (_solver == nullptr_t()) throw new std::runtime_error("Solver set as null pointer.");
        auto x = _solver->solve(A, b);
        _solutions.push_back(x);
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM2D::solve_elliptical. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::solve_elliptical. " + std::string(ex.what()));
    }
    delete fl;
}

void
FEM2D::solve(double_t induction_loop_radius, double_t electric_current_density) {
    switch (_equation_type) {
    case EquationType::Elliptical: solve_elliptical(induction_loop_radius, electric_current_density); break;
    case EquationType::Parabolic:  solve_parabolic(induction_loop_radius, electric_current_density);  break;
    case EquationType::Hyperbolic: throw std::runtime_error("The solution of hyperbolic task is unnecessary.");
    default: break;
    }
}
#pragma endregion

void 
FEM2D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    FileLogger* fl = new FileLogger();
    try {
        auto& borders = _mesh2D->get_borders_ref();
        auto& points = _mesh2D->get_points_ref();
        for (const auto& border : borders) {
            switch (border.border_type) {
            case 1:
                m._di[border.edge_points.first] *= 10e+20;
                v._values[border.edge_points.first] += Functions::BoundaryI(points[border.edge_points.first].r,
                    points[border.edge_points.first].z,
                    time) * 10e+20;
                m._di[border.edge_points.second] *= 10e+20;
                v._values[border.edge_points.second] += Functions::BoundaryI(points[border.edge_points.first].r,
                    points[border.edge_points.second].z,
                    time) * 10e+20;
                break;
            case 2: case 3: default:
                throw std::runtime_error("Only I-boundary commit is possible.");
            }
        }
    }
    catch (std::runtime_error& rt) {
        fl->write_alert_message("Runtime error at FEM2D::commit_boundary_condition: " + std::string(rt.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM2D::commit_boundary_condition: " + std::string(ex.what()));
    }
    delete fl;
}