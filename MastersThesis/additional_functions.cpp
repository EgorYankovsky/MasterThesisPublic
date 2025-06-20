#include "MainHeader.h"

void read_buffers(DirectTaskInfoBuffer& eib, TimeBuffer& tb, AreaBuffer2D& ab, 
                  std::vector<AreaBuffer3D>& anb, std::vector<Receiver>& receivers) {
    DirectTaskInfoReader info_reader; info_reader.read();
    eib = info_reader.get_buffer();
    TimeReader time_reader; time_reader.read();
    tb = time_reader.get_buffer();
    AreaReader2D entire_field_reader; entire_field_reader.read();
    ab = entire_field_reader.get_buffer();
    AreaReader3D anomaly_field_reader; anomaly_field_reader.read_anomalies();
    anb = anomaly_field_reader.get_anomalies_buffers();
    ReceiversReader receivers_reader; receivers_reader.read();
    receivers = receivers_reader.get_buffer();
}

void read_buffer(InverseTaskInfoBuffer& iib) {
    InverseTaskInfoReader inverse_reader; inverse_reader.read();
    iib = inverse_reader.get_buffer();
}

void clean_writable_directories() {
    FolderManager::clear_interim_folder();
    FolderManager::clear_output_folder();
}

void set_pardiso_iparam(MKL_INT* a) {
    //for (MKL_INT i = 0; i < 64; i++) a[i] = 0;
    //a[0] = 1;
    //a[1] = 3;
    //a[4] = 2;
    //a[5] = 0;
    //a[7] = 2;
    //a[9] = 8;
    //a[10] = 1;
    //a[12] = 1;
    //a[23] = 1;
    //a[34] = 1;
    //a[59] = 2;
    
    MKL_INT max_threads = omp_get_max_threads();
    a[0] = 1; for (MKL_INT i = 1; i < 64; ++i) a[i] = 0;
    a[1] = 3;
    a[3] = 62; // ?
    a[4] = 0;
    a[7] = 1;

    
    
    a[9] = 8;
    a[10] = 8;
    a[21] = 1;
    a[24] = 1;
    a[33] = max_threads;
}

void set_pardiso_Artyom_iparam(MKL_INT* a) {
    for (int i = 0; i < 64; ++i) a[i] = 0;
    a[0] = 1;
    a[1] = 3;   // METIS
    a[2] = 3;   // Parallel analysis
    //a[4] = 1;   // Adaptive memory allocation
    //a[23] = 10; // Hybrid factorization
    a[24] = 1;  // Parallel solution
    a[28] = 1;  // 64-bit indexes
}

void set_pardiso_100000_iparam(MKL_INT* a) { a[0] = 1; for (MKL_INT i = 1; i < 64; ++i) a[i] = 0; }