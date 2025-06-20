#include "DirectTask.h"

#include <math.h>

double_t DirectTask::electric_current_density = 0.0;
double_t DirectTask::induction_loop_radius = 0.0;

FEM2D* DirectTask::fem2d_instance = nullptr_t();
std::vector<FEM3D>* DirectTask::fems3d_instances = nullptr_t();

std::variant<double_t, vector3D> DirectTask::get_A_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    double_t r = sqrt(x * x + y * y);
    auto value = FEM2D::instance->get_A_at(r, z, t);
    double_t Ax = -value * y / r;
    double_t Ay =  value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return value;
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_A_at(x, y, z, t);
        Ax += vector_i[0];
        Ay += vector_i[1];
        return vector3D{ Ax, Ay, 0.0 };
    }
}

std::variant<double_t, vector3D> DirectTask::get_E_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, t);
    double_t Ex = -value * y / r; double_t Ey =  value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) {
        if (return_as_vector) return vector3D{ Ex, Ey, 0.0 };
        else return value;
    }
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_E_at(x, y, z, t);
        Ex += vector_i[0];
        Ey += vector_i[1];
        return vector3D{ Ex, Ey, 0.0 };
    }
}

vector3D DirectTask::get_A_at_vec(double_t x, double_t y, double_t z, double_t t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_A_at(r, z, t);
    double_t Ax = -value * y / r; double_t Ay = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (fems3D_ptr and fems3D_ptr->size() != 0)
        for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
            auto vector_i = fem3D->get_A_at(x, y, z, t);
            Ax += vector_i[0];
            Ay += vector_i[1];
        }
    return vector3D{ Ax, Ay, 0.0 };
}

vector3D DirectTask::get_E_at_vec(double_t x, double_t y, double_t z, double_t t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, t);
    double_t Ex = -value * y / r; double_t Ey = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return vector3D{ Ex, Ey, 0.0 };
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
            auto vector_i = fem3D->get_E_at(x, y, z, t);
            Ex += vector_i[0];
            Ey += vector_i[1];
        }
    return vector3D{ Ex, Ey, 0.0 };
}

vector3D DirectTask::get_E_at_vec(double_t x, double_t y, double_t z, size_t index_t) {
    double_t r = sqrt(x * x + y * y);
    auto value = DirectTask::fem2d_instance->get_E_at(r, z, index_t);
    double_t Ex = -value * y / r; double_t Ey = value * x / r;
    auto fems3D_ptr = DirectTask::fems3d_instances;
    if (!fems3D_ptr or fems3D_ptr->size() == 0) return vector3D{ Ex, Ey, 0.0 };
    else for (auto fem3D = fems3D_ptr->begin(); fem3D != fems3D_ptr->end(); fem3D++) {
        auto vector_i = fem3D->get_E_at(x, y, z, index_t); // ACHTUNG!!!!
        Ex += vector_i[0];
        Ey += vector_i[1];
    }
    return vector3D{ Ex, Ey, 0.0 };
}

std::pair<double_t, bool> DirectTask::select_previous_sigma_at(double_t x, double_t y, double_t z) {
    const double_t r = sqrt(x * x + y * y);
    const double_t current_sigma = fem2d_instance->get_sigma_at(r, z);
    
    if (!fems3d_instances || fems3d_instances->empty()) return {current_sigma, false};
    
    for (auto& fem3d : *fems3d_instances) {
        if (fem3d.get_sigma_at(x, y, z) != current_sigma) {
            return {current_sigma, true};
        }
    }
    
    return {current_sigma, false};
}

void DirectTask::build_axisymmetric_mesh(const AreaBuffer2D& area_buffer, const DirectTaskInfoBuffer& info_buffer) {
    CylindricalBuilder mesh_builder_2D(area_buffer, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

[[DEPRECATED]]
void DirectTask::build_axisymmetric_mesh(const AreaBuffer3D& area_buffer, const DirectTaskInfoBuffer& info_buffer) {
    auto a = area_buffer.get_converted_to_2D();
    CylindricalBuilder mesh_builder_2D(a, info_buffer);
    _mesh2D = mesh_builder_2D.generate();
    MeshWriter::write_2D_mesh(&_mesh2D);
}

void DirectTask::build_anomalous_mesh(const AreaBuffer3D& anomaly, const DirectTaskInfoBuffer& info_buff, size_t anomaly_num) {
    CartesianBuilder mesh_builder_3D(anomaly, info_buff); auto mesh_3D = mesh_builder_3D.generate();
    _mesh3D.push_back(mesh_3D);
    auto elems = _mesh3D[0].get_local_elements();
    //std::vector<double_t> unique_sigmas{};
    //for (auto& elem : elems) {
    //    if (std::find(unique_sigmas.begin(), unique_sigmas.end(), elem.sigma) == unique_sigmas.end())
    //        unique_sigmas.push_back(elem.sigma);
    //}
    //for (auto& sigma : unique_sigmas) std::cout << sigma << std::endl;
    //MeshWriter::write_3D_mesh(&mesh_3D, anomaly_num);
}

void DirectTask::build_time_mesh(const TimeBuffer& time_buff, const DirectTaskInfoBuffer& info_buffer) {
    TimeBuilder time_builder; 
    _time_mesh = time_builder.generate(time_buff, info_buffer);
    MeshWriter::write_time_mesh(&_time_mesh);
}

void DirectTask::calculate_axisymmetric_field(ISolver* solver) {
    FileLogger* fl = new FileLogger();
    try {
        fl->write_default_message("DirectTask: calculating axisymmetric field begun.");
        _fem2D = new FEM2D(&_mesh2D, &_time_mesh, _equation_type, _time_scheme, _time_basis);
        _fem2D->set_solver(solver);
        _fem2D->solve(induction_loop_radius, electric_current_density);
        _fem2D->calculate_intensity_of_electromagnetic_field();
        _fem2D->write_answer(); // ! Parallel
        DirectTask::fem2d_instance = _fem2D;
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::calculate_axisymmetric_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::calculate_axisymmetric_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Axisymmetric field calculated");
    delete fl;
}

void DirectTask::calculate_anomalous_field(ISolver* solver, size_t task_number) {
    FileLogger* fl = new FileLogger();
    try {
        if (!_fem3D) _fem3D = new std::vector <FEM3D>();
        fl->write_default_message("DirectTask: calculating anomaly field begun.");
        FEM3D* fem3D = new FEM3D(&_mesh3D[task_number], &_time_mesh, _equation_type, _time_scheme, _time_basis);
        fem3D->set_solver(solver);
        fem3D->solve();
        fem3D->calculate_intensity_of_electromagnetic_field();
        fem3D->write_answer();
        fem3D->measure_intensity_of_anomalious_field(*_receivers, &_time_mesh);
        _fem3D->push_back(*fem3D);
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::calculate_axisymmetric_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::calculate_axisymmetric_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Axisymmetric field calculated");
    delete fl;
}

void DirectTask::measure_intensity_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto& receiver_i = _receivers->at(i);
                auto value = get_E_at_vec(receiver_i.x, receiver_i.y, receiver_i.z, time_sec);
                auto scalar = sqrt(value[0] * value[0] + value[1] * value[1]);
                values.push_back(scalar);
            }
            _indications_of_intensity_of_electromagnetic_field.push_back(values);
        }
        MeasureWriter::write_E(&_indications_of_intensity_of_electromagnetic_field);
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::measure_electromagnetic_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::measure_electromagnetic_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Electromagnetic field measured.");
    delete fl;
}

void DirectTask::measure_EMF_of_electromagnetic_field() {
    FileLogger* fl = new FileLogger();
    try {
        auto _time = _time_mesh.get_time_nodes();
        for (const auto& time_sec : _time) {
            std::vector<double_t> values{}; values.push_back(time_sec);
            for (size_t i(0); i < _receivers->size(); ++i) {
                auto r_i = sqrt(_receivers->at(i).x * _receivers->at(i).x + _receivers->at(i).y * _receivers->at(i).y);
                auto z_i = _receivers->at(i).z;
                values.push_back(_fem2D->get_E_at(r_i, z_i, time_sec));
            }
            for (size_t i(1); i < values.size(); ++i) values[i] *= 2.0 * _pi * induction_loop_radius;
            _indications_of_EMF_of_electromagnetic_field.push_back(values);
        }
        MeasureWriter::write_EMF(&_indications_of_EMF_of_electromagnetic_field);
    }
    catch (std::runtime_error& rt_err) {
        fl->write_alert_message("Runtime error occurred in DirectTask::measure_electromagnetic_field: " + std::string(rt_err.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Exception occurred in DirectTask::measure_electromagnetic_field: " + std::string(ex.what()));
    }
    fl->write_pass_message("Electromagnetic field measured.");
    delete fl;
}

void DirectTask::convert_2D_task_to_3D_answer() {
    auto ribs = _mesh3D[0].get_ribs();
    auto time = _time_mesh.get_time_nodes();
    auto points = _mesh3D[0].get_points();
    
    // Pre-allocate memory for FEM3D vector
    _fem3D = new std::vector<FEM3D>();
    _fem3D->reserve(1);
    _fem3D->push_back(FEM3D(&_mesh3D[0], &_time_mesh, _equation_type, _time_scheme, _time_basis));

    // Process each time step
    for (size_t i = 0; i < time.size(); ++i) {
        GlobalVector current_solution(ribs.size());
        for (int iii(0); iii < 65; ++iii) std::cout << "-";
        std::cout << std::endl;
        // Parallelize the loop over ribs
        #pragma omp parallel for
        for (size_t j = 0; j < ribs.size(); ++j) {
            if (j % 1000 == 0) {
                #pragma omp critical  
                {
                    std::cout << j << std::endl;
                }
            }

            // Get rib endpoints
            const auto& p1 = points[ribs[j].p1_index];
            const auto& p2 = points[ribs[j].p2_index];
            
            // Calculate midpoint coordinates
            const double X = 0.5 * (p1.x + p2.x);
            const double Y = 0.5 * (p1.y + p2.y);
            const double Z = 0.5 * (p1.z + p2.z);

            // Calculate rib length once
            const double rib_length = ribs[j].get_length(&points);
            
            // Calculate antinormal vector
            const vector3D antinormal = {
                (p2.x - p1.x) / rib_length,
                (p2.y - p1.y) / rib_length,
                (p2.z - p1.z) / rib_length
            };

            // Calculate radial distance
            const double r = sqrt(X * X + Y * Y);
            
            // Get A value from 2D solution
            const double A = _fem2D->get_A_at(r, Z, time[i]);
            
            // Calculate Ax and Ay components
            double Ax = 0.0, Ay = 0.0;
            const double r_inv = r == 0 ? 0.0 : 1.0 / r;
            Ax = -Y * r_inv * A;
            Ay = X * r_inv * A;

            // Calculate final solution component
            current_solution(j) = Ax * antinormal[0] + Ay * antinormal[1];
        }
        _fem3D->at(0).add_solution(current_solution);
    }
}

[[DEPRECATED]]
void DirectTask::MEGA_TEST_METOD(std::vector<Receiver>& receivers) {
    std::ofstream fout("Data\\Output\\Measures\\A3D.txt");
    auto times = _time_mesh.get_time_nodes();
    for (const auto& time : times) {
        for (const auto& receiver : receivers) {
            auto s1 = _fem3D->at(0).get_soluton_at(receiver.x, receiver.y, receiver.z, time);
            auto s11 = sqrt(s1[0] * s1[0] + s1[1] * s1[1] + s1[2] * s1[2]);
            fout << std::scientific << std::setprecision(15) << s11 << " ";
        }
        fout << std::endl;
    }
    fout.close();
}

[[DEPRECATED]]
void DirectTask::MEGA_OUTPUT() {
    std::ofstream fout;
    auto times = _time_mesh.get_time_nodes();
    for (size_t i(0); i < times.size(); ++i) {
        auto& curr_sol = _fem3D->at(0)._solutions[i];
        fout.open("Data\\Output\\Entire-field-3D\\Solution" + std::to_string(i) + ".txt");
        for (size_t j(0); j < curr_sol.get_size(); ++j) {
            fout << std::scientific << std::setprecision(15) << curr_sol(j) << std::endl;
        }
        fout.close();
    }
}
