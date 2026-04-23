#include "Header.h"

int main() {
    /*
    {
        decltype(auto) anomaly_VM = IO::read_curved_anomaly_field(_synthetic_curved_anomaly);
        std::vector<field3D> fields{};
        decltype(auto) anom_fieldsVM = anomaly_VM.areas();
        for (const auto& field : anom_fieldsVM) {
            const auto [indexes, mu, gamma, sigma] = field;
            fields.push_back({ indexes, std::array<double, 3> {mu, gamma, sigma } });
        }

        CurvedCartesian3DBuffer buff(anomaly_VM.lines_x(), anomaly_VM.lines_y(), anomaly_VM.lines_z(),
            anomaly_VM.points(), anomaly_VM.areas_amount(), fields,
            anomaly_VM.delims_x(), anomaly_VM.delims_y(), anomaly_VM.delims_z(),
            anomaly_VM.borders_amount(), anomaly_VM.borders());
        decltype(auto) anomaly_mesh_generator = CurvedCartesian3DMeshGenerator(buff);
        decltype(auto) anom_mesh = anomaly_mesh_generator.generate();

        IO::write_mesh(anom_mesh, "Data\\Output\\TestMeshA\\");
    }
    
    return 0;
    */
    
    // Read input data.
    decltype(auto) inverse_task_vm = IO::read_inverse_task_info();
    decltype(auto) direct_task_vm = IO::read_direct_task_info();
    decltype(auto) synthetic_entire_field_vm = IO::read_entire_field("Data\\Input\\SyntheticParameters\\2DMesh.txt");
    decltype(auto) synthetic_curved_anomaly_vm = IO::read_curved_anomaly_field(_synthetic_curved_anomaly);
    decltype(auto) initial_curved_anomaly_vm = IO::read_curved_anomaly_field(_initial_curved_anomaly);
    decltype(auto) time_mesh_vm = IO::read_time();
    decltype(auto) receivers_vm = IO::read_receivers();
    
    InverseTask inverse_task(inverse_task_vm, receivers_vm);
    auto s_start = std::chrono::high_resolution_clock::now();
    inverse_task.generate_synthetic(direct_task_vm
                                  , synthetic_entire_field_vm
                                  , { synthetic_curved_anomaly_vm }
                                  , time_mesh_vm
                                  , receivers_vm);
    auto s_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> gen_s_elapsed = s_end - s_start;
    std::cout << "Generation synthetic with measures time: **" << gen_s_elapsed.count() << "** ms\n";

    decltype(auto) synthetic_measures = inverse_task.entire_field_synthetic_measures();
    decltype(auto) anomaly_synthetic_measures = inverse_task.anomaly_field_synthetic_measures();
    std::thread t1(IO::write_measures, synthetic_measures, "Data\\Output\\TestMeasures\\");
    //IO::write_measures(synthetic_measures, "Data\\Output\\TestMeasures\\");
    std::thread t2(IO::write_measures, anomaly_synthetic_measures, "Data\\Output\\TestAnomalyMeasures\\");
    t1.join(); t2.join();
    return 0;
}   