#include "Header.h"

int main() {
    // Read input data.
    decltype(auto) inverse_task_vm = IO::read_inverse_task_info();
    decltype(auto) direct_task_vm = IO::read_direct_task_info();
    decltype(auto) entire_field_vm = IO::read_entire_field();
    decltype(auto) synthetic_curved_anomaly_vm = IO::read_curved_anomaly_field(_synthetic_curved_anomaly);
    decltype(auto) time_mesh_vm = IO::read_time();
    decltype(auto) receivers_mv = IO::read_receivers();
    decltype(auto) initial_curved_anomaly_vm = IO::read_curved_anomaly_field(_initial_curved_anomaly);
    
    InverseTask inverse_task(inverse_task_vm);
    inverse_task.solve(direct_task_vm
                     , entire_field_vm
                     , synthetic_curved_anomaly_vm
                     , time_mesh_vm
                     , receivers_mv
                     , initial_curved_anomaly_vm);
    return 0;
}   