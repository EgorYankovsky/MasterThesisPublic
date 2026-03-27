#include "pch.h"
#include "Include\FiniteMethods\VectorFEM.h"
#include "Include\MeshElements\Hexahedron.h"
#define BENCHMARKING

#ifdef BENCHMARKING
#include <chrono>
#endif

void 
VectorFEM::solve_parabolic() {
    decltype(auto) lgr = std::make_unique<FileLogger>();
    try {
        decltype(auto) current_time = _time_mesh->times().begin();
        auto& local_elements = _mesh->elements_indexes();
        auto& points = _mesh->points();
        auto& edges = _mesh->edges();

        SparseMatrix TempM; TempM.generate_portrait(local_elements, edges.size());
        Vector zeroed(edges.size());
        //Vector b(edges.size());
        //decltype(auto) current_time = _times->begin();
        for (size_t i(0); i < _time_mesh->time_basis(); ++i) {
            _solution.push_back(zeroed);
            current_time++;
        }
        
        //_time_scheme->apply_initial_conditions(_solution,
        //                                        *_initial_conditions,
        //                                        _mesh,
        //                                        current_time);

        auto m_start = std::chrono::high_resolution_clock::now();
        SparseMatrix G; generate_matrix_G(TempM, G);
        auto g_end = std::chrono::high_resolution_clock::now();
        //SparseMatrix G; std::thread t1(&VectorFEM::generate_matrix_G, this, TempM, std::ref(G));
        SparseMatrix M; generate_matrix_M(TempM, M);
        //SparseMatrix M; std::thread t2 (&VectorFEM::generate_matrix_M, this, TempM, std::ref(M));
        //t1.join(); t2.join();
        auto m_end = std::chrono::high_resolution_clock::now();

        auto gen_m_elapsed = std::chrono::duration_cast<std::chrono::seconds>(m_end - m_start).count();
        auto gen_mm_elapsed = std::chrono::duration_cast<std::chrono::seconds>(m_end - g_end).count();
        auto gen_g_elapsed = std::chrono::duration_cast<std::chrono::seconds>(g_end - m_start).count();
        std::cout << "Generation matrices time: **" << gen_m_elapsed << "** s\n";
        std::cout << "Generation M time: **" << gen_mm_elapsed << "** s\n";
        std::cout << "Generation G time: **" << gen_g_elapsed << "** s\n";

        // SparseMatrix G; std::thread t1(&VectorFEM::generate_matrix_G, this, std::ref(TempM), std::ref(G));
        // SparseMatrix M; std::thread t2(&VectorFEM::generate_matrix_M, this, std::ref(TempM), std::ref(M));        
        // t1.join(); t2.join();
        std::cout << "Generated matrices" << std::endl;
        while (current_time != _time_mesh->times().end()) {
            //SparseMatrix A; A = G + M;
            SparseMatrix A; A = G;
            Vector b(edges.size());
            auto v_start = std::chrono::high_resolution_clock::now();
            Vector bi(edges.size()); generate_vector(*current_time, bi);
            //for (size_t ind(0); ind < bi.get_size(); ++ind)
            //    if (isnan(bi(ind)))
            //        std::cout << ind << std::endl;
            auto v_end = std::chrono::high_resolution_clock::now();
            auto gen_v_elapsed = std::chrono::duration_cast<std::chrono::seconds>(v_end - v_start).count();
            std::cout << "Generation vector time: **" << gen_v_elapsed << "** ms\n";
            _time_scheme->apply(A, M, b, bi, _mesh, current_time, _solution.crbegin());
            //commit_boundary_conditions(A, b, *current_time);
            commit_boundary_conditions_hex(A, b, *current_time);

            //for (size_t ind(0); ind < b.get_size(); ++ind)
            //    if (isnan(b(ind)))
            //        std::cout << ind << std::endl;

            auto x = _solver->solve(A, b);

            //for (size_t ind(0); ind < x.get_size(); ++ind)
            //    if (isnan(x(ind)))
            //        std::cout << ind << std::endl;

            _solution.push_back(x);
            std::cout << "Solved at " << *current_time << std::endl;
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
        
#ifdef BENCHMARKING
        decltype(auto) mv_generation_start = std::chrono::high_resolution_clock::now();
#endif
        
#ifdef BENCHMARKING
        decltype(auto) g_generation_start = std::chrono::high_resolution_clock::now();
#endif

        SparseMatrix G; generate_matrix_G(A, G);

#ifdef BENCHMARKING
        decltype(auto) g_generation_end = std::chrono::high_resolution_clock::now();
#endif

#ifdef BENCHMARKING
        decltype(auto) m_generation_start = std::chrono::high_resolution_clock::now();
#endif

        SparseMatrix M; generate_matrix_M(A, M);
        
#ifdef BENCHMARKING
        decltype(auto) m_generation_end = std::chrono::high_resolution_clock::now();
#endif

#ifdef BENCHMARKING
        decltype(auto) b_generation_start = std::chrono::high_resolution_clock::now();
#endif
        Vector b(edges.size()); generate_vector(0.0, b);

#ifdef BENCHMARKING
        decltype(auto) b_generation_end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> gen_g_elapsed = g_generation_end - g_generation_start;
        std::chrono::duration<double, std::milli> gen_m_elapsed = m_generation_end - m_generation_start;
        std::chrono::duration<double, std::milli> gen_b_elapsed = b_generation_end - b_generation_start;
        std::cout << "Generation G time: **" << gen_g_elapsed.count() << "** ms\n";
        std::cout << "Generation M time: **" << gen_m_elapsed.count() << "** ms\n";
        std::cout << "Generation b time: **" << gen_b_elapsed.count() << "** ms\n";

#endif

#ifndef BENCHMARKING
        SparseMatrix G; std::thread t1(&VectorFEM::generate_matrix_G, this, std::ref(A), std::ref(G));
        SparseMatrix M; std::thread t2(&VectorFEM::generate_matrix_M, this, std::ref(A), std::ref(M));
        Vector b(edges.size()); std::thread t3(&VectorFEM::generate_vector, this, 0.0, std::ref(b));
        t1.join(); t2.join(); t3.join();
#endif

#ifdef BENCHMARKING
        decltype(auto) mv_generation_end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> gen_elapsed = mv_generation_end - mv_generation_start;
        std::cout << "Generation time: **" << gen_elapsed.count() << "** ms\n";
#endif

        A = G + M;

        //commit_boundary_conditions(A, b, 0.0);
        commit_boundary_conditions_hex(A, b, 0.0);
#ifdef BENCHMARKING
        decltype(auto) slae_solving_start = std::chrono::high_resolution_clock::now();
#endif

        auto x = _solver->solve(A, b);

#ifdef BENCHMARKING
        decltype(auto) slae_solving_end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> slae_elapsed = slae_solving_end - slae_solving_start;
        std::chrono::duration<double, std::milli> total_elapsed = slae_solving_end - mv_generation_start;
        std::cout << "SLAE solving time: **" << slae_elapsed.count() << "** ms\n";
        std::cout << "Total time: **" << total_elapsed.count() << "** ms\n";
#endif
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
    long long local_elements_size = _mesh->elements_indexes().size();
    generated.copy_portrait(template_matrix);
    /*
    SparseMatrix global_buffer; global_buffer.copy_portrait(template_matrix);
    
#pragma omp parallel 
    {
        SparseMatrix local_buffer; local_buffer.copy_portrait(template_matrix);
#pragma omp for 
        for (long long i(0); i < local_elements_size; ++i) {
            decltype(auto) local_element = _mesh->element_indexes(i);
            std::vector<size_t> local_points_indexes{
                _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
                _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
                _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
                _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
            std::vector<std::shared_ptr<IPoint>> selected_points;
            for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
            decltype(auto) element = _mesh->element(i);
            decltype(auto) mu = element->mu();
            decltype(auto) local_matrix = (1.0 / mu) * element->generate_stiffness_matrix(selected_points);
            std::vector<size_t> converted_local_element = {
                local_element[0], local_element[3], local_element[8],
                local_element[11],local_element[1], local_element[2],
                local_element[9], local_element[10], local_element[4],
                local_element[5], local_element[6], local_element[7] };

            local_buffer << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);

        }
#pragma omp critical
        global_buffer = global_buffer + local_buffer;
    }
    generated.copy(global_buffer);
    */
       
    
//#pragma omp parallel for num_threads(7)
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<size_t> local_points_indexes { 
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index};
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        decltype(auto) element = _mesh->element(i);
        decltype(auto) mu = element->mu();
        decltype(auto) local_matrix = (1.0 / mu) * element->generate_stiffness_matrix(selected_points);
        std::vector<size_t> converted_local_element = { 
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
//#pragma omp critical
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);
        
    }
    
}

void 
VectorFEM::generate_matrix_M(const SparseMatrix& template_matrix
                                , SparseMatrix& generated) {
    
    long long local_elements_size = _mesh->elements_indexes().size();
    
    /*
    generated.copy_portrait(template_matrix);
    SparseMatrix global_buffer; global_buffer.copy_portrait(template_matrix);
#pragma omp parallel
    {
        SparseMatrix local_buffer; local_buffer.copy_portrait(template_matrix);

#pragma omp for
        for (long long i(0); i < local_elements_size; ++i) {

            decltype(auto) local_element = _mesh->element_indexes(i);
            decltype(auto) element = _mesh->element(i);
            std::vector<size_t> local_points_indexes{
                _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
                _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
                _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
                _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
            std::vector<std::shared_ptr<IPoint>> selected_points;
            for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
            double sigma = element->sigma();
            DenseMatrix local_matrix = sigma * element->generate_mass_matrix(selected_points);
            std::vector<size_t> converted_local_element = {
                local_element[0], local_element[3], local_element[8],
                local_element[11],local_element[1], local_element[2],
                local_element[9], local_element[10], local_element[4],
                local_element[5], local_element[6], local_element[7] };

            local_buffer << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);

        }

#pragma omp critical
        global_buffer = global_buffer + local_buffer;
    }

    generated.copy(global_buffer);
    */


    
    generated.copy_portrait(template_matrix);
//#pragma omp parallel for num_thread(7)
    for (size_t i(0); i < local_elements_size; ++i) {
        
        decltype(auto) local_element = _mesh->element_indexes(i);
        decltype(auto) element = _mesh->element(i);
        std::vector<size_t> local_points_indexes{
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        double sigma = element->sigma();
        DenseMatrix local_matrix = sigma * element->generate_mass_matrix(selected_points);
        std::vector<size_t> converted_local_element = {
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
//#pragma omp critical
        generated << std::pair<const DenseMatrix&, const std::vector<size_t>&>(local_matrix, converted_local_element);
    }
    
}


void 
VectorFEM::generate_vector(const double& time
                              , Vector& generated) {
    decltype(auto) local_elements_size = _mesh->elements_indexes().size();
    size_t commited_elems(0);
    for (size_t i(0); i < local_elements_size; ++i) {
       //if (i % 100 == 0) std::cout << i << std::endl;
        decltype(auto) local_element = _mesh->element_indexes(i);
        std::vector<size_t> local_points_indexes{
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        decltype(auto) element = _mesh->element(i);
        decltype(auto) sigma_curr = element->sigma();
        double center_x(0.0); double center_y(0.0); double center_z(0.0);
        for (const auto& pnt : selected_points) {
            decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
            center_x += conv_point->x;
            center_y += conv_point->y;
            center_z += conv_point->z;
        }
        center_x /= 8.0; center_y /= 8.0; center_z /= 8.0;
        decltype(auto) middle_point = std::make_shared<PointXYZ>(center_x, center_y, center_z);
        decltype(auto) sigma_prev = _previous_mesh->get_sigma_at(middle_point);
        if (abs(sigma_curr - sigma_prev) < 1e-16) continue;
        commited_elems++;
        
        //auto lv_start = std::chrono::high_resolution_clock::now();

        //decltype(auto) local_vector = (sigma_curr - sigma_prev) * element->generate_vector(selected_points, time, *_right_side);
        decltype(auto) local_vector = (sigma_curr - sigma_prev) * element->generate_vector(selected_points, time, _right_side_new);
        
        //auto lv_end = std::chrono::high_resolution_clock::now();
        //auto gen_lv_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(lv_end - lv_start).count();
        //std::cout << "generation lv time: **" << gen_lv_elapsed << "** s\n";
        
        std::vector<size_t> converted_local_element = {
            local_element[0], local_element[3], local_element[8],
            local_element[11],local_element[1], local_element[2],
            local_element[9], local_element[10], local_element[4],
            local_element[5], local_element[6], local_element[7] };
        generated << std::pair<const Vector&, const std::vector<size_t>&>(local_vector, converted_local_element);
    }
    std::cout << "Elements commited: " << commited_elems << std::endl;
}


/*
void 
VectorFEM::generate_vector(const double& time
                              , Vector& generated) {
    size_t local_elements_size = _mesh->elements_indexes().size();
    size_t vector_size = generated.get_size();
    std::vector<double> global_buffer(vector_size, 0.0);
    auto max_threads = omp_get_max_threads();
    
#pragma omp parallel 
    {
        std::vector<double> local_buffer(vector_size, 0.0); 
        auto a = omp_get_num_threads();
#pragma omp single
        std::cout << a << std::endl;
#pragma omp for
        for (size_t i(0); i < local_elements_size; ++i) {
            if (omp_get_thread_num() == 0 && i % 100 == 0) std::cout << i << std::endl;
            decltype(auto) local_element = _mesh->element_indexes(i);
            decltype(auto) element = _mesh->element(i);
            decltype(auto) sigma_curr = element->sigma();

            std::array<size_t, 8> local_points_indexes{
                _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
                _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
                _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
                _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
            std::vector<std::shared_ptr<IPoint>> selected_points;
            for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
            double center_x(0.0); double center_y(0.0); double center_z(0.0);
            for (const auto& pnt : selected_points) {
                decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
                center_x += conv_point->x;
                center_y += conv_point->y;
                center_z += conv_point->z;
            } center_x /= 8.0; center_y /= 8.0; center_z /= 8.0;
            decltype(auto) sigma_prev = _previous_mesh->get_sigma_at(center_x, center_y, center_z);
            
            if (abs(sigma_curr - sigma_prev) < 1e-16) continue;
            auto local_vector = (sigma_curr - sigma_prev) * element->generate_vector(selected_points, time, *_right_side);
            std::array<size_t, 12> converted_local_element = {
                local_element[0], local_element[3], local_element[8],
                local_element[11],local_element[1], local_element[2],
                local_element[9], local_element[10], local_element[4],
                local_element[5], local_element[6], local_element[7] };

            for (size_t j(0); j < local_vector.get_size(); ++j)
                local_buffer[converted_local_element[j]] += local_vector(j);
        }
#pragma omp critical
        for (size_t j(0); j < vector_size; ++j)
            global_buffer[j] += local_buffer[j];
    }

    for (size_t i(0); i < generated.get_size(); ++i)
        generated.set_at(i, global_buffer[i]);
}
*/

/*
void 
VectorFEM::generate_vector(const double& time
                              , Vector& generated) {
    size_t local_elements_size = _mesh->elements_indexes().size();
    size_t vector_size = generated.get_size();
    std::vector<double> global_buffer(vector_size, 0.0);
    auto max_threads = omp_get_max_threads();
    
    auto s_start = std::chrono::high_resolution_clock::now();
    // Select all non-null elems.
    std::vector<std::vector<size_t>> non_null_elems_indx{};
    std::vector<std::shared_ptr<MeshElements::IMeshElement>> non_null_elems{};
    for (size_t i(0); i < local_elements_size; ++i) {
        decltype(auto) local_element = _mesh->element_indexes(i);
        decltype(auto) element = _mesh->element(i);
        decltype(auto) sigma_curr = element->sigma();

        std::array<size_t, 8> local_points_indexes{
            _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
            _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
            _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
            _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
        std::vector<std::shared_ptr<IPoint>> selected_points;
        for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
        double center_x(0.0); double center_y(0.0); double center_z(0.0);
        for (const auto& pnt : selected_points) {
            decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
            center_x += conv_point->x;
            center_y += conv_point->y;
            center_z += conv_point->z;
        } center_x /= 8.0; center_y /= 8.0; center_z /= 8.0;
        decltype(auto) sigma_prev = _previous_mesh->get_sigma_at(center_x, center_y, center_z);

        if (abs(sigma_curr - sigma_prev) < 1e-16) continue;
        non_null_elems_indx.push_back(local_element);
        non_null_elems.push_back(element);
    }
    auto s_end = std::chrono::high_resolution_clock::now();
    auto selection_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(s_end - s_start).count();
    std::cout << "declaration time: **" << selection_elapsed << "** s\n";


#pragma omp parallel 
    {
        std::vector<double> local_buffer(vector_size, 0.0); 
        auto a = omp_get_num_threads();
#pragma omp single
        std::cout << a << std::endl;
#pragma omp for
        for (size_t i(0); i < non_null_elems_indx.size(); ++i) {
            //if (omp_get_thread_num() == 0 && i % 100 == 0) std::cout << i << std::endl;
            decltype(auto) local_element = non_null_elems_indx[i];
            decltype(auto) element = non_null_elems[i];
            decltype(auto) sigma_curr = element->sigma();

            std::array<size_t, 8> local_points_indexes{
                _mesh->edge(local_element[0]).p1_index, _mesh->edge(local_element[0]).p2_index,
                _mesh->edge(local_element[3]).p1_index, _mesh->edge(local_element[3]).p2_index,
                _mesh->edge(local_element[8]).p1_index, _mesh->edge(local_element[8]).p2_index,
                _mesh->edge(local_element[11]).p1_index, _mesh->edge(local_element[11]).p2_index };
            std::vector<std::shared_ptr<IPoint>> selected_points;
            for (const auto& v : local_points_indexes) selected_points.push_back(_mesh->point(v));
            double center_x(0.0); double center_y(0.0); double center_z(0.0);
            for (const auto& pnt : selected_points) {
                decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
                center_x += conv_point->x;
                center_y += conv_point->y;
                center_z += conv_point->z;
            } center_x /= 8.0; center_y /= 8.0; center_z /= 8.0;
            decltype(auto) sigma_prev = _previous_mesh->get_sigma_at(center_x, center_y, center_z);
            
            //if (abs(sigma_curr - sigma_prev) < 1e-16) continue;
            auto local_vector = (sigma_curr - sigma_prev) * element->generate_vector(selected_points, time, *_right_side);
            std::array<size_t, 12> converted_local_element = {
                local_element[0], local_element[3], local_element[8],
                local_element[11],local_element[1], local_element[2],
                local_element[9], local_element[10], local_element[4],
                local_element[5], local_element[6], local_element[7] };

            for (size_t j(0); j < local_vector.get_size(); ++j)
                local_buffer[converted_local_element[j]] += local_vector(j);
        }
#pragma omp critical
        for (size_t j(0); j < vector_size; ++j)
            global_buffer[j] += local_buffer[j];
    }

    for (size_t i(0); i < generated.get_size(); ++i)
        generated.set_at(i, global_buffer[i]);
    auto g_end = std::chrono::high_resolution_clock::now();
    auto generation_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(g_end - s_end).count();
    std::cout << "generation time: **" << generation_elapsed << "** s\n";


}
*/

//auto 
//VectorFEM::generate_vector() -> Vector {
//    return Vector();
//}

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
                                    , const double& t) {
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
                if (commited_edges.find(index) != commited_edges.end()) {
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

void
VectorFEM::commit_boundary_conditions_hex(SparseMatrix& M
    , Vector& v
    , const double& t) {

    decltype(auto) borders = _mesh->borders();
    decltype(auto) points = _mesh->points();
    decltype(auto) edges = _mesh->edges();
    decltype(auto) areas = _mesh->elements_indexes();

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
    std::unordered_set<size_t> commited_edges;

    for (const auto& border : borders) {
        decltype(auto) conv_border = std::dynamic_pointer_cast<Border3D>(border);
        decltype(auto) f = _boundary_conditions_I->at(conv_border->formula_num - 1);
        decltype(auto) surface_indexes = conv_border->surface_indexes;

        switch (conv_border->border_type) {
        case 1:
            for (const auto& index : surface_indexes) {
                //std::cout << index << " ";
                if (commited_edges.find(index) == commited_edges.end()) {

                    decltype(auto) boundary_element = areas[conv_border->element_index];
                    /*
                    decltype(auto) p11 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[4]].p1_index]);
                    decltype(auto) p12 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[4]].p2_index]);
                    
                    decltype(auto) p21 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[6]].p1_index]);
                    decltype(auto) p22 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[6]].p2_index]);
                    
                    decltype(auto) p31 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[5]].p1_index]);
                    decltype(auto) p32 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[5]].p2_index]);
                    
                    decltype(auto) p41 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[7]].p1_index]);
                    decltype(auto) p42 = std::dynamic_pointer_cast<PointXYZ>(points[edges[boundary_element[7]].p2_index]);
                    

                    std::array<double, 8> _x { p11->x, p31->x,
                                                 p21->x, p41->x,
                                                 p12->x, p32->x,
                                                 p22->x, p42->x };
                    
                    std::array<double, 8> _y { p11->y, p31->y,
                                                 p21->y, p41->y,
                                                 p12->y, p32->y,
                                                 p22->y, p42->y };
                    
                    std::array<double, 8> _z { p11->z, p31->z,
                                                 p21->z, p41->z,
                                                 p12->z, p32->z,
                                                 p22->z, p42->z };


                    decltype(auto) it = std::find(boundary_element.begin(), boundary_element.end(), index) - (boundary_element.begin());
                    switcher(it);
                    //std::cout << it << std::endl;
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

                    decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(points[edges[index].p1_index]);
                    decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(points[edges[index].p2_index]);

                    decltype(auto) vv = std::array<double, 3>{ p2->x - p1->x,
                                                              p2->y - p1->y,
                                                              p2->z - p1->z };
                    double l = sqrt(vv[0] * vv[0] + vv[1] * vv[1] + vv[2] * vv[2]);

                    decltype(auto) middle_point = std::array<double, 3>{ 0.5 * (p1->x + p2->x),
                                                                         0.5 * (p1->y + p2->y),
                                                                         0.5 * (p1->z + p2->z) };

                    J J(_x, _y, _z);

                    //J::SetValues(_x, _y, _z);
                    std::array<std::array <double, 3>, 3> Jt =
                    {
                        {
                            {
                                J.get_at_transposed(0,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(0,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(0,2)(local_vars[0], local_vars[1], local_vars[2]),
                            },
                            {
                                J.get_at_transposed(1,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(1,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(1,2)(local_vars[0], local_vars[1], local_vars[2]),
                            },
                            {
                                J.get_at_transposed(2,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(2,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_transposed(2,2)(local_vars[0], local_vars[1], local_vars[2]),
                            }
                        }
                    };

                    std::array<std::array <double, 3>, 3> J_1 =
                    {
                        {
                            {
                                J.get_at_inverse(0,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(0,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(0,2)(local_vars[0], local_vars[1], local_vars[2]),
                            },
                            {
                                J.get_at_inverse(1,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(1,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(1,2)(local_vars[0], local_vars[1], local_vars[2]),
                            },
                            {
                                J.get_at_inverse(2,0)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(2,1)(local_vars[0], local_vars[1], local_vars[2]),
                                J.get_at_inverse(2,2)(local_vars[0], local_vars[1], local_vars[2]),
                            }
                        }
                    };

                    vector3D tau{
                        Jt[0][0] * w[0] + Jt[0][1] * w[1] + Jt[0][2] * w[2],
                        Jt[1][0] * w[0] + Jt[1][1] * w[1] + Jt[1][2] * w[2],
                        Jt[2][0] * w[0] + Jt[2][1] * w[1] + Jt[2][2] * w[2]
                    };
                    tau[0] *= 2.0 / l; tau[1] *= 2.0 / l; tau[2] *= 2.0 / l;
                    decltype(auto) A = f(middle_point[0], middle_point[1], middle_point[2], t);
                    double a = A[0] * tau[0] + A[1] * tau[1] + A[2] * tau[2];

                    std::array<double, 3> b1 = {
                        J_1[0][0] * w[0] + J_1[0][1] * w[1] + J_1[0][2] * w[2],
                        J_1[1][0] * w[0] + J_1[1][1] * w[1] + J_1[1][2] * w[2],
                        J_1[2][0] * w[0] + J_1[2][1] * w[1] + J_1[2][2] * w[2]
                    };

                    double b = b1[0] * tau[0] + b1[1] * tau[1] + b1[2] * tau[2];

                    double q = a / b;
                    */
                    commited_edges.insert(index);

                    double q = 0.0;
                    commit_boundary_condition(M, index);
                    commit_boundary_condition(v, q, index);
                    //symm(M, v, index);
                }
                //std::cout << std::endl;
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