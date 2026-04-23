#include "pch.h"
#include "Include/SolutionInterpreters/ElectricField.h"

auto ElectricField::get_at_2D(const double& x
                            , const double& y
                            , const double& z
                            , const double& t) const -> vector3D {

    auto time_start = std::chrono::high_resolution_clock::now();
    std::array<size_t, 3> sln_indexes = _time_mesh->get_indexes(t);
    auto time_end = std::chrono::high_resolution_clock::now();
    auto gen_time_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(time_end - time_start).count();
    std::cout << "generation time time: **" << gen_time_elapsed << "** s\n";
    
    
    auto points_start = std::chrono::high_resolution_clock::now();

    decltype(auto) point = std::make_shared<PointRZ>(sqrt(x * x + y * y), z);
    //decltype(auto) points_indexes = _mesh->get_points_indexes(point);
    decltype(auto) points_indexes = _mesh->get_points_indexes(x, y, z);
    auto points_end = std::chrono::high_resolution_clock::now();

    auto gen_points_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(points_end - points_start).count();
    std::cout << "generation points time: **" << gen_points_elapsed << "** s\n";


    auto elem_start = std::chrono::high_resolution_clock::now();
    std::vector<std::shared_ptr<IPoint>> selected_points{};
    for (const auto& indx : points_indexes) selected_points.push_back(_mesh->point(indx));
    decltype(auto) elem = _mesh->get_element_at(point);

    auto elem_end = std::chrono::high_resolution_clock::now();

    auto gen_elem_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(elem_end - elem_start).count();
    std::cout << "generation elem time: **" << gen_elem_elapsed << "** s\n";



    double ans_numeric_j = 0.0;
    double ans_numeric_j_1 = 0.0;
    double ans_numeric_j_2 = 0.0;
    
    double t_j = _time_mesh->times()[sln_indexes[2]];
    double t_j_1 = _time_mesh->times()[sln_indexes[1]];
    double t_j_2 = _time_mesh->times()[sln_indexes[0]];
    
    double dt = t_j - t_j_2;
    double dt1 = t_j - t_j_1;
    double dt2 = t_j_1 - t_j_2;

    double c2 = (2.0 * t - t_j - t_j_1) / (dt2 * dt);
    double c1 = -(2.0 * t - t_j - t_j_2) / (dt2 * dt1);
    double c0 = (2.0 * t - t_j_1 - t_j_2) / (dt * dt1);

    auto qj_start = std::chrono::high_resolution_clock::now();

    std::vector<double> q{};
    // Calculate u^j
    for (const auto& indx : points_indexes) q.push_back(_solution->at(sln_indexes[2])(indx));
    ans_numeric_j = elem->count_scalar(q, selected_points, point);
    auto qj_end = std::chrono::high_resolution_clock::now();
    auto gen_qj_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(qj_end - qj_start).count();
    std::cout << "generation qj time: **" << gen_qj_elapsed << "** s\n";

    
    
    // Calculate u^{j-1}
    q = {};
    for (const auto& indx : points_indexes) q.push_back(_solution->at(sln_indexes[1])(indx));
    ans_numeric_j_1 = elem->count_scalar(q, selected_points, point);
     // Calculate u^{j - 2}
    q = {};
    for (const auto& indx : points_indexes) q.push_back(_solution->at(sln_indexes[0])(indx));
    ans_numeric_j_2 = elem->count_scalar(q, selected_points, point);
     
    double num_sln = -1.0 * (c2 * ans_numeric_j_2 + c1 * ans_numeric_j_1 + c0 * ans_numeric_j);

    double r = sqrt(x * x + y + y);

    std::array<double, 3> num_sln_v
    {
        -1.0 * num_sln * y / r,
               num_sln * x / r,
        0.0,
    };

    auto end = std::chrono::high_resolution_clock::now();
    auto gen_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - time_start).count();
    std::cout << "generation time: **" << gen_elapsed << "** s\n";


    return num_sln_v;
}

auto ElectricField::get_at_3D(const double& x
                            , const double& y
                            , const double& z
                            , const double& t) const -> vector3D {
    if (sqrt(x * x + y * y) < 0.01)
        return vector3D{ 0.0, 0.0, 0.0 };


    std::array<size_t, 3> sln_indexes = _time_mesh->get_indexes(t);
    decltype(auto) point = std::make_shared<PointXYZ>(x, y, z);
    decltype(auto) elem = _mesh->get_element_at(point);             // ! Linear search.
    decltype(auto) e_indexes = _mesh->get_edges_indexes(point);     // ! Linear search.
    std::vector<Edge> selected_edges{};
    for (const auto& indx : e_indexes) selected_edges.push_back(_mesh->edge(indx));
    std::vector<std::shared_ptr<IPoint>> selected_points
    {
         _mesh->point(selected_edges[0].p1_index),  _mesh->point(selected_edges[0].p2_index),
         _mesh->point(selected_edges[3].p1_index),  _mesh->point(selected_edges[3].p2_index),
         _mesh->point(selected_edges[8].p1_index),  _mesh->point(selected_edges[8].p2_index),
         _mesh->point(selected_edges[11].p1_index), _mesh->point(selected_edges[11].p2_index),
    };

    // u^j
    std::vector<double> q{};
    for (const auto& indx : e_indexes) q.push_back(_solution->at(sln_indexes[2])(indx));
    double t_j = _time_mesh->times()[sln_indexes[2]];
    decltype(auto) ans_j = elem->count_vector(q, selected_points, point);   // Too much time ?

    // u^{j-1}
    q = {};
    sln_indexes = _time_mesh->get_indexes(t);
    for (const auto& indx : e_indexes) q.push_back(_solution->at(sln_indexes[1])(indx));
    double t_j_1 = _time_mesh->times()[sln_indexes[1]];
    decltype(auto) ans_j_1 = elem->count_vector(q, selected_points, point);   // Too much time;

    // u^{j-2}
    q = {};
    sln_indexes = _time_mesh->get_indexes(t);
    for (const auto& indx : e_indexes) q.push_back(_solution->at(sln_indexes[0])(indx));
    double t_j_2 = _time_mesh->times()[sln_indexes[0]];
    decltype(auto) ans_j_2 = elem->count_vector(q, selected_points, point);   // Too much time;

    // Coeffs.
    double c2 = (2.0 * t - t_j - t_j_1) / ((t_j_1 - t_j_2) * (t_j - t_j_2));
    double c1 = -(2.0 * t - t_j - t_j_2) / ((t_j_1 - t_j_2) * (t_j - t_j_1));
    double c0 = (2.0 * t - t_j_1 - t_j_2) / ((t_j - t_j_2) * (t_j - t_j_1));
    
    std::array<double, 3> num_sln
    {
        -1.0 * (c2 * ans_j_2[0] + c1 * ans_j_1[0] + c0 * ans_j[0]),
        -1.0 * (c2 * ans_j_2[1] + c1 * ans_j_1[1] + c0 * ans_j[1]),
        -1.0 * (c2 * ans_j_2[2] + c1 * ans_j_1[2] + c0 * ans_j[2]),
    };
    return num_sln;
}

auto
ElectricField::get_at(const double& x
					, const double& y
					, const double& z
					, const double& t) const -> vector3D {

    decltype(auto) log = std::make_unique<ConsoleLogger>();
    vector3D sln{};
    try {
        decltype(auto) mesh_as_2D = std::dynamic_pointer_cast<CylindricalMesh>(_mesh);
        //decltype(auto) mesh_as_3D = std::dynamic_pointer_cast<CartesianMesh>(_mesh);
        decltype(auto) mesh_as_3D = std::dynamic_pointer_cast<CartesianHexahedronMesh>(_mesh);
        if (mesh_as_2D) return get_at_2D(x, y, z, t);
        else if (mesh_as_3D) return get_at_3D(x, y, z, t);
        else throw std::exception("No such mesh, dude");
    }
    catch (const std::exception& ex) {
        log->write_alert_message(ex.what());
        exit(-1);
    }
    return sln;
}
