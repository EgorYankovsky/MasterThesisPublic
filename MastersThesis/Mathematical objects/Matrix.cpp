#include "Matrix.h"

void 
Matrix::fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, const Vector& deltB) {
    auto matrix_size = get_size();
    auto& times = synthetic->get_times();
    auto rec = synthetic->get_receivers();
    for (size_t i(0); i < matrix_size; ++i) {
        for (size_t j(0); j < matrix_size; ++j) {
            for (size_t l(0); l < rec.size(); ++l) {
                for (size_t k(0); k < times.size(); ++k) {
                    auto omega_v = synthetic->get_EMF_at_anomalous_with_index(0.01, 0.01, 0.0, times[k], 0);
                    double_t omega = sqrt(omega_v[0] * omega_v[0] + omega_v[1] * omega_v[1] + omega_v[2] * omega_v[2]);
                    auto syn_v = synthetic->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                    double_t syn = sqrt(syn_v[0] * syn_v[0] + syn_v[1] * syn_v[1] + syn_v[2] * syn_v[2]);
                    auto cur_v = current->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                    double_t cur = sqrt(cur_v[0] * cur_v[0] + cur_v[1] * cur_v[1] + cur_v[2] * cur_v[2]);
                    _values[i][j] += pow(1.0 / omega, 2) * (syn - cur) / (deltB(i)) * (syn - cur) / (deltB(j));
                }
            }
        }
    }
}

void 
Matrix::fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, 
             const Vector& solution, const Vector& prev_solution) {
    auto matrix_size = get_size();
    auto& times = synthetic->get_times();
    auto rec = synthetic->get_receivers();
    for (size_t i(0); i < matrix_size; ++i) {
        for (size_t j(0); j < matrix_size; ++j) {
            for (size_t l(0); l < rec.size(); ++l) {
                for (size_t k(4); k < times.size(); ++k) {
                    auto omega_v = synthetic->get_EMF_at_anomalous_with_index(0.01, 0.01, 0.0, times[k], 0);
                    double_t omega = sqrt(omega_v[0] * omega_v[0] + omega_v[1] * omega_v[1] + omega_v[2] * omega_v[2]);
                    auto syn_v = synthetic->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                    double_t syn = sqrt(syn_v[0] * syn_v[0] + syn_v[1] * syn_v[1] + syn_v[2] * syn_v[2]);
                    auto cur_v = current->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                    double_t cur = sqrt(cur_v[0] * cur_v[0] + cur_v[1] * cur_v[1] + cur_v[2] * cur_v[2]);
                    _values[i][j] += pow(1.0 / omega, 2) * (syn - cur) / (solution(i) - prev_solution(i)) * (syn - cur) / (solution(j) - prev_solution(j));
                }
            }
        }
    }
}