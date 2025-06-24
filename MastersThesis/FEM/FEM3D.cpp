#include "FEM3D.h"

const std::string FEM3D::_output_path = "Data\\Output\\AxisymmetricProblem\\";

std::pair<size_t, size_t> 
get_indexes(const std::vector<double_t>& points, double_t value) {
    std::pair<size_t, size_t> ans;
    if (points.empty()) return std::pair<size_t, size_t> {ULLONG_MAX, ULLONG_MAX};
    if (value == points.front()) return std::pair<size_t, size_t> {0, 1};
    if (value == points.back()) return std::pair<size_t, size_t> {points.size() - 2, points.size() - 1};
    auto index = std::lower_bound(points.begin(), points.end(), value) - points.begin();
    return std::pair<size_t, size_t> {index - 1, index};
}

#pragma region EquationSolving
void
FEM3D::solve_parabolic() {
    FileLogger* fl = new FileLogger();
    try {
        auto& local_elements_r = _mesh3D->get_local_elements_ref();
        auto& points_r = _mesh3D->get_points_ref();
        auto& ribs_r = _mesh3D->get_ribs_ref();
        auto& time_r = _time_mesh->get_time_nodes_ref();

        // Solution of elliptical task at the beginning.
        GlobalVector zeros(ribs_r.size());
        _solutions.push_back(zeros);

        GlobalMatrix G; G.generate_portrait(local_elements_r, ribs_r.size());
        G.fillG(local_elements_r, points_r, ribs_r);
        GlobalMatrix M; M.copy_portrait(G); M.fillM(local_elements_r, points_r, ribs_r);

        for (size_t i(1); i < _time_mesh->get_time_nodes().size(); ++i) {
            std::cout << "Time: " << time_r[i] << ' ' << i << std::endl;
            GlobalMatrix A; A.copy(G);
            GlobalVector b(ribs_r.size()); b.fill(local_elements_r, points_r, ribs_r, time_r[i]);
            //GlobalVector b(ribs_r.size()); b.fill(local_elements, points, ribs, i);
            _time_scheme->apply(A, M, b, _mesh3D, _time_mesh, &_solutions, i);
            commit_boundary_condition(A, b, time_r[i]);
            auto x = _solver->solve(A, b);
            _solutions.push_back(x);
        }
    }
    catch (std::runtime_error& rterr) {
        fl->write_alert_message("Error at FEM3D::solve_parabolic. " + std::string(rterr.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at FEM3D::solve_parabolic. " + std::string(ex.what()));
    }
    delete fl;
}

void
FEM3D::solve() {
    switch (_equation_type) {
    case EquationType::Parabolic:  solve_parabolic();  break;
    case EquationType::Elliptical:
    case EquationType::Hyperbolic: throw std::runtime_error("The solution of such task is unnecessary.");
    default: break;
    }
}
#pragma endregion

void 
FEM3D::commit_boundary_condition(GlobalMatrix& m, GlobalVector& v, double_t time) {
    auto& borders = _mesh3D->get_borders_ref();
    auto& points = _mesh3D->get_points_ref();
    auto& ribs = _mesh3D->get_ribs_ref();
    std::unordered_set<size_t> commited_ribs{};
    for (const auto& border : borders) {
        switch (border.border_type) {
        case 1:
            for (auto& edge : border.edges)
                if (commited_ribs.find(edge) == commited_ribs.end()) {
                    m._di[edge] *= 10e+20;
                    v(edge) = 0.0;
                    commited_ribs.insert(edge); }
            break;
        case 2: case 3: default:
            throw std::runtime_error("Only I-boundary commit is possible.");
        }
    }
}