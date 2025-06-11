#include "3DAreaBuffer.h"

AreaBuffer2D AreaBuffer3D::get_converted_to_2D() const {
    AreaBuffer2D result;
    double_t last_x = *(_nodes_x.end() - 1); double_t last_y = *(_nodes_y.end() - 1);
    result._nodes_r = std::vector<double_t>{0.001, sqrt(last_x * last_x + last_y * last_y)};
    for (auto i = (_nodes_x_partition_information.end() - _nodes_x_partition_information.begin()) / 2;
        i < _nodes_x_partition_information.size(); ++i)
        result._nodes_r_partition_information.emplace_back(_nodes_x_partition_information[i].delimiters_amount * 8,
                                                           _nodes_x_partition_information[i].coefficient);
    result._nodes_z = _nodes_z;
    for (const auto& partition : _nodes_z_partition_information)
        result._nodes_z_partition_information.emplace_back(partition.delimiters_amount * 2, 
                                                           partition.coefficient);

    for (auto iter_area = _areas.begin(); iter_area != _areas.end(); iter_area++) {
        auto& area = *iter_area;
        AreaDescription2D ad2;
        ad2.area = { 0, result._nodes_r.size() - 1, area.area[4], area.area[5] };
        ad2.mu = area.mu;
        ad2.sigma = area.sigma;
        ad2.gamma = area.gamma;
        result._areas.push_back(ad2);
    }
    result._system_of_axes = SystemOfAxes::Cylindrical;
    result._mesh_type = MeshType::EntireField;
    for (auto iter_border = _borders.begin(); iter_border != _borders.end(); iter_border++) {
        auto& border = *iter_border;
        BorderDescription2D bd2;
        if (border.edges[0] == border.edges[1]) {
            bd2.edges[0] = border.edges[0] == 0 ? 0 : result._nodes_r.size() - 1;
            bd2.edges[1] = border.edges[0] == 0 ? 0 : result._nodes_r.size() - 1;
            bd2.edges[2] = border.edges[4];
            bd2.edges[3] = border.edges[5];
        }
        else if (border.edges[4] == border.edges[5]) {
            bd2.edges[0] = 0;
            bd2.edges[1] = result._nodes_r.size() - 1;
            bd2.edges[2] = border.edges[4];
            bd2.edges[3] = border.edges[5];
        }
        else continue;
        bd2.border_type = border.border_type;
        bd2.formula_num = border.formula_num;
        if (result._borders.size() < 4) result._borders.push_back(bd2);
        else break;
    }
    return result;
}
