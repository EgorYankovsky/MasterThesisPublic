#include "MainHeader.h"

#include "Mesh/Builder/TimeBuilder.h"


static void sym_test(GlobalMatrix &m, GlobalVector &v, const std::vector<int> syms) {
    for (const auto& row : syms) {
        for (size_t i(0); i < m._ig.size() - 1; ++i) {
            for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
                //std::cout << row << " " << i << " " << m._jg[m._ig[i] + j] << std::endl;
                if (row == m._jg[m._ig[i] + j] and m._al[m._ig[i] + j] != 0) {
                    auto k = -v(row) * m._al[m._ig[i] + j];
                    v(i) += k;
                    m._al[m._ig[i] + j] = 0;
                }
                if (row == i and m._au[m._ig[i] + j] != 0) {
                    auto k = -v(row) * m._au[m._ig[i] + j];
                    v(m._jg[m._ig[i] + j]) += k;
                    m._au[m._ig[i] + j] = 0;
                }
            }
        }

        //for (size_t i(0); i < m._ig.size() - 1; ++i) {
        //    for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
        //        //std::cout << row << " " << i << " " << m._jg[m._ig[i] + j] << std::endl;
        //        if (row == i and m._au[m._ig[i] + j] != 0) {
        //            auto k = -v(row) * m._au[m._ig[i] + j];
        //            v(m._jg[m._ig[i] + j]) += k;
        //            m._au[m._ig[i] + j] = 0;
        //        }
        //    }
        //}
        //
    }
}

static void read_buffers(EquationInfoBuffer& eib, TimeBuffer& tb, AreaBuffer2D& ab, std::vector<AreaBuffer3D>& anb) {
    EquationInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader2D entire_field_reader; entire_field_reader.read();
    ab = entire_field_reader.get_buffer();
    AreaReader3D anomaly_field; anomaly_field.read();
    anb = anomaly_field.get_buffers();
}

int main() {
    /*
    std::vector<size_t> ig = { 0,0,1,2,3,5,9,13,16,18,22,26,29,31,35,39,42 };
    std::vector<size_t> jg = { 
        0,
        1,
        2,
        0,1,
        0,1,2,4,
        1,2,3,5,
        2,3,6,
        4,5,
        4,5,6,8,
        5,6,7,9,
        6,7,10,
        8,9,
        8,9,10,12,
        9,10,11,13,
        10,11,14 };
    std::vector<double> di = { 1,1,1,1,1,10,10,1,1,10,10,1,1,1,1,1 };
    std::vector<double> al = { 
        0,
        0,
        0,
        0,0,
        1,2,3,4,
        1,2,3,4,
        0,0,0,
        0,0,
        1,2,3,4,
        1,2,3,4,
        0,0,0,
        0,0,
        0,0,0,0,
        0,0,0,0,
        0,0,0 };
    
    std::vector<double> au = { 
        0,
        0,
        0,
        0,0,
        0,0,0,0,
        0,0,0,4,
        0,0,4,
        0,3,
        0,2,3,0,
        1,2,0,4,
        1,0,4,
        0,3,
        0,2,3,0,
        1,2,0,0,
        1,0,0 };

    std::vector<double> val = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    std::vector<int> syms = { 0, 1, 2, 3, 4, 7, 8, 11, 12, 13, 14, 15 };
    GlobalMatrix gm(al, au, di, ig, jg);
    GlobalVector gv(val);
    
    for (size_t i(0); i < gm.get_size(); ++i) {
        for (size_t j(0); j < gm.get_size(); ++j) {
            if (gm(i, j) == 0) std::cout << "     ";
            else std::cout << std::fixed << std::setprecision(2) << abs(gm(i, j)) << " ";
        }
        std::cout << "\t\t\t" << gv(i) << std::endl;
    }
    
    sym_test(gm, gv, syms);
    std::cout << std::endl;
    for (size_t i(0); i < gm.get_size(); ++i) {
        for (size_t j(0); j < gm.get_size(); ++j) {
            if (gm(i, j) == 0) std::cout << "     ";
            else std::cout << std::fixed << std::setprecision(2) << abs(gm(i, j)) << " ";
        }
        std::cout << "\t\t\t" << gv(i) << std::endl;
    }

    return 0;*/
    ConsoleLogger main_logger;
    main_logger.write_default_message("Program started working.");

    EquationInfoBuffer info_buff;
    TimeBuffer time_buff; AreaBuffer2D entire_field_buff;
    std::vector<AreaBuffer3D> anomalies{};
    read_buffers(info_buff, time_buff, entire_field_buff, anomalies);
    
    main_logger.write_pass_message("All buffers read.");
    
    CylindricalBuilder mesh_builder_2D(entire_field_buff, info_buff); auto mesh_2D = mesh_builder_2D.generate();
    main_logger.write_pass_message("2D mesh built."); MeshWriter::write_2D_mesh(&mesh_2D);
    
    TimeBuilder time_builder; auto time_mesh = time_builder.generate(time_buff, info_buff);
    main_logger.write_pass_message("Time mesh built."); MeshWriter::write_time_mesh(&time_mesh);

    main_logger.write_default_message("2D task solving started.");
    FEM2D fem2D(&mesh_2D, &time_mesh, info_buff.get_equation_type());
    fem2D.set_solver(new LULOS());
    fem2D.solve();
    fem2D.write_answer();
    main_logger.write_pass_message("2D task solved.");

    main_logger.write_pass_message("Program finished working successfully.");
    return 0;
}