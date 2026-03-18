#pragma once

#include <vector>

#include "TasksImport.h"

enum EquationType {
    Parabolic,
    Elliptic
};

class TASKS_API DirectTaskVM {
private:
    uint16_t _amount_of_additional_layers;
    double _electric_current_density;
    double _induction_loop_radius;
    EquationType _equation_type;

    DirectTaskVM(uint16_t amount_of_additional_layers, double electric_current_density,
                 double induction_loop_radius, const EquationType equation_type) :
        _amount_of_additional_layers(amount_of_additional_layers), _electric_current_density(electric_current_density),
        _induction_loop_radius(induction_loop_radius), _equation_type(equation_type) {}

public:
    ~DirectTaskVM() {};
    static auto create(uint16_t amount_of_additional_layers, double electric_current_density,
                       double induction_loop_radius, const EquationType& equation_type) -> DirectTaskVM;

    inline auto amount_of_additional_layers() const noexcept -> uint16_t { return _amount_of_additional_layers; }
    inline auto electric_current_density() const noexcept -> double { return _electric_current_density; }
    inline auto induction_loop_radius() const noexcept -> double { return _induction_loop_radius; }
    inline auto equation_type() const noexcept -> EquationType { return _equation_type; }
};
