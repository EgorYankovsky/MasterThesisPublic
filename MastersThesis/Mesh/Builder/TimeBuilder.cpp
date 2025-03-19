#include "TimeBuilder.h"

std::shared_ptr<TimeMesh> TimeBuilder::generate(const std::shared_ptr<TimeBuffer> tb) {
    std::shared_ptr<TimeMesh> mesh_ptr = std::make_shared<TimeMesh>();
    mesh_ptr->_time_nodes = *(new std::vector<double_t>());

    for (size_t i(0); i < tb->_times.size() - 1; ++i) {
        auto n = tb->_times_partition_information[i].delimiters_amount;
        auto k = tb->_times_partition_information[i].coefficient;
        auto t0_i = tb->_times[i]; auto t1_i = tb->_times[i + 1];

        double_t delimeter(0.0);
        for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
        auto deltT = (t1_i - t0_i) / delimeter;

        double_t sum(0.0);
        for (size_t ii(0); ii < n; ++ii) {
            mesh_ptr->_time_nodes.push_back(t0_i + deltT * sum);
            sum += pow(k, ii);
        }
    }
    mesh_ptr->_time_nodes.push_back(*(tb->_times.rbegin()));
    return mesh_ptr;
}