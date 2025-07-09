#include "Vector.h"

Vector::Vector(const std::vector<double_t>& p, const std::vector<double_t>& g) {
    for (const auto& value : p) _values.push_back(value);
    for (const auto& value : g) _values.push_back(value);
}

void 
Vector::fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> first,
             std::shared_ptr<DirectTask> current, const Vector& deltB) {
    auto vector_size = get_size();
    auto& times = synthetic->get_times();
    auto rec = synthetic->get_receivers();
    for (size_t i(0); i < vector_size; ++i) {
        for (size_t l(0); l < rec.size(); ++l) {
            for (size_t k(0); k < times.size(); ++k) {
                auto omega_v = synthetic->get_EMF_at_anomalous_with_index(0.01, 0.01, 0.0, times[k], 0);
                double_t omega = sqrt(omega_v[0] * omega_v[0] + omega_v[1] * omega_v[1] + omega_v[2] * omega_v[2]);
                auto syn_v = synthetic->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t syn = sqrt(syn_v[0] * syn_v[0] + syn_v[1] * syn_v[1] + syn_v[2] * syn_v[2]);
                auto fir_v = synthetic->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t fir = sqrt(fir_v[0] * fir_v[0] + fir_v[1] * fir_v[1] + fir_v[2] * fir_v[2]);
                auto cur_v = current->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t cur = sqrt(cur_v[0] * cur_v[0] + cur_v[1] * cur_v[1] + cur_v[2] * cur_v[2]);
                _values[i] -= pow(1.0 / omega, 2) * (syn - fir) * (syn - cur) / (deltB(i));
            }
        }
    }
}

void 
Vector::fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, std::shared_ptr<DirectTask> previous,
             const Vector& solution, const Vector& prev_solution) {    
    auto vector_size = get_size();
    auto& times = synthetic->get_times();
    auto rec = synthetic->get_receivers();
    for (size_t i(0); i < vector_size; ++i) {
        for (size_t l(0); l < rec.size(); ++l) {
            for (size_t k(4); k < times.size(); ++k) {
                auto omega_v = synthetic->get_EMF_at_anomalous_with_index(0.01, 0.01, 0.0, times[k], 0);
                double_t omega = sqrt(omega_v[0] * omega_v[0] + omega_v[1] * omega_v[1] + omega_v[2] * omega_v[2]);
                auto syn_v = synthetic->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t syn = sqrt(syn_v[0] * syn_v[0] + syn_v[1] * syn_v[1] + syn_v[2] * syn_v[2]);
                auto prev_v = previous->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t prev = sqrt(prev_v[0] * prev_v[0] + prev_v[1] * prev_v[1] + prev_v[2] * prev_v[2]);
                auto cur_v = current->get_EMF_at_anomalous_with_index(rec[l].x, rec[l].y, rec[l].z, times[k], 0);
                double_t cur = sqrt(cur_v[0] * cur_v[0] + cur_v[1] * cur_v[1] + cur_v[2] * cur_v[2]);
                _values[i] -= pow(1.0 / omega, 2) * (syn - prev) * (syn - cur) / (solution(i) - prev_solution(i));
            }
        }
    }
}

void Vector::add(Vector* v) {
    for (size_t i(0); i < _values.size(); ++i)
        _values[i] += v->get_at(i);
}
