#include "Header.h"

int main() {

    // Read input data.
    decltype(auto) inverse_task_vm = IO::read_inverse_task_info();
    decltype(auto) direct_task_vm = IO::read_direct_task_info();
    decltype(auto) synthetic_entire_field_vm = IO::read_entire_field("Data\\Input\\SyntheticParameters\\2DMesh.txt");
    decltype(auto) synthetic_curved_anomaly_vm = IO::read_curved_anomaly_field(_synthetic_curved_anomaly);
    decltype(auto) initial_curved_anomaly_vm = IO::read_curved_anomaly_field(_initial_curved_anomaly);
    decltype(auto) time_mesh_vm = IO::read_time();
    decltype(auto) receivers_vm = IO::read_receivers();
    
    InverseTask inverse_task(inverse_task_vm, receivers_vm);
    inverse_task.generate_synthetic(direct_task_vm
                                  , synthetic_entire_field_vm
                                  , { synthetic_curved_anomaly_vm }
                                  , time_mesh_vm
                                  , receivers_vm);

    decltype(auto) synthetic_measures = inverse_task.entire_field_synthetic_measures();
    decltype(auto) anomaly_synthetic_measures = inverse_task.anomaly_field_synthetic_measures();
    std::thread t1(IO::write_measures, synthetic_measures, "Data\\Output\\TestMeasures\\");
    std::thread t2(IO::write_measures, anomaly_synthetic_measures, "Data\\Output\\TestAnomalyMeasures\\");
    
    t1.join(); t2.join();
    return 0;
}   