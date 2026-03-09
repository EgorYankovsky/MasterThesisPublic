#include "pch.h"
#include "Potential.h"

auto Potential::get_at_2D(const double& x
                        , const double& y
                        , const double& z
                        , const double& t) const -> vector3D {
    return vector3D();
}

auto Potential::get_at_2D(const double& x
                        , const double& y
                        , const double& z
                        , const size_t& time_index) const -> vector3D {
    return vector3D();
}

auto Potential::get_at_3D(const double& x
                        , const double& y
                        , const double& z
                        , const double& t) const -> vector3D {
    return vector3D();
}

auto Potential::get_at_3D(const double& x
                        , const double& y
                        , const double& z
                        , const size_t& time_index) const -> vector3D {
    return vector3D();
}

auto
Potential::get_at(double x
                , double y
                , double z
                , double t) const -> vector3D {
    vector3D sln{};
    try {

    }
    catch (const std::exception&) {
        exit(-1);
    }
    return sln;
}

auto 
Potential::get_at(double x
                , double y
                , double z
                , size_t time_index) const -> vector3D {
    vector3D sln{};
    try {
        decltype(auto) mesh_as_2D = std::dynamic_pointer_cast<CylindricalMesh>(_mesh);
        decltype(auto) mesh_as_3D = std::dynamic_pointer_cast<CartesianMesh>(_mesh);
        decltype(auto) current_sltn = _solution->at(time_index);
        if (mesh_as_2D) {
            decltype(auto) pnt = std::make_shared<PointXYZ>(x, y, z);
        }
        else if (mesh_as_3D) {

        }
        else throw std::exception("No such mesh, dude");
    }
    catch (const std::exception&) {
        exit(-1);
    }
    return sln;
}
