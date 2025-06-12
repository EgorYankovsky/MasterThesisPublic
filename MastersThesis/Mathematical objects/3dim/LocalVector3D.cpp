#include "LocalVector3D.h"
#include "../../Tasks/DirectTask.h"
#include <omp.h>

LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Rib>& ribs, double_t time) {
    _x0 = ribs[local_element.area[0]].p1->x;
    _x1 = ribs[local_element.area[0]].p2->x;
    _y0 = ribs[local_element.area[1]].p1->y;
    _y1 = ribs[local_element.area[1]].p2->y;    
    _z0 = ribs[local_element.area[4]].p1->z;
    _z1 = ribs[local_element.area[4]].p2->z;
    _t = time;
    _xm = 0.5 * (_x1 + _x0);
    _ym = 0.5 * (_y1 + _y0);
    _zm = 0.5 * (_z1 + _z0);
    //M = new LocalMatrixM3D(local_element, ribs, 1.0);

    std::array<double_t, 12> mults = { 
        DirectTask::get_E_at_vec(_xm, _y0, _z0, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y1, _z0, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y0, _z1, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y1, _z1, _t)[0],

        DirectTask::get_E_at_vec(_x0, _ym, _z0, _t)[1],
        DirectTask::get_E_at_vec(_x1, _ym, _z0, _t)[1],
        DirectTask::get_E_at_vec(_x0, _ym, _z1, _t)[1],
        DirectTask::get_E_at_vec(_x1, _ym, _z1, _t)[1],

        0.0, 0.0, 0.0, 0.0
    };

    v = {
        4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
        2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
        2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
        mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],
        
        4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
        2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
        2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
        mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],
        
        0.0, 0.0, 0.0, 0.0
    };
}

LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points, 
                             const std::vector<Rib>& ribs, double_t time) {
    const auto& r1 = ribs[local_element.area[0]];
    const auto& r2 = ribs[local_element.area[1]];
    const auto& r3 = ribs[local_element.area[4]];
    
    _x0 = points[r1.p1_index].x;
    _x1 = points[r1.p2_index].x;
    _y0 = points[r2.p1_index].y;
    _y1 = points[r2.p2_index].y;
    _z0 = points[r3.p1_index].z;
    _z1 = points[r3.p2_index].z;
    _t = time;
    _xm = 0.5 * (_x1 + _x0);
    _ym = 0.5 * (_y1 + _y0);
    _zm = 0.5 * (_z1 + _z0);
    //M = new LocalMatrixM3D(local_element, ribs, points, 1.0);
    /*
    v = {
        scalar_mult(DirectTask::get_E_at_vec(_xm, _y0, _z0, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_xm, _y1, _z0, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_xm, _y0, _z1, _t), vector3D{1.0, 0.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_xm, _y1, _z1, _t), vector3D{1.0, 0.0, 0.0}),
        
        scalar_mult(DirectTask::get_E_at_vec(_x0, _ym, _z0, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x1, _ym, _z0, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x0, _ym, _z1, _t), vector3D{0.0, 1.0, 0.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x1, _ym, _z1, _t), vector3D{0.0, 1.0, 0.0}),
        
        scalar_mult(DirectTask::get_E_at_vec(_x0, _y0, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x1, _y0, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x0, _y1, _zm, _t), vector3D{0.0, 0.0, 1.0}),
        scalar_mult(DirectTask::get_E_at_vec(_x1, _y1, _zm, _t), vector3D{0.0, 0.0, 1.0}),
    };
    */

    // not value, but vector q
    std::array<double_t, 12> mults = { 0.0 }; // Инициализируем нулями

    #pragma omp parallel sections num_threads(8)
        {
    #pragma omp section
            mults[0] = DirectTask::get_E_at_vec(_xm, _y0, _z0, _t)[0];

    #pragma omp section
            mults[1] = DirectTask::get_E_at_vec(_xm, _y1, _z0, _t)[0];

    #pragma omp section
            mults[2] = DirectTask::get_E_at_vec(_xm, _y0, _z1, _t)[0];

    #pragma omp section
            mults[3] = DirectTask::get_E_at_vec(_xm, _y1, _z1, _t)[0];

    #pragma omp section
            mults[4] = DirectTask::get_E_at_vec(_x0, _ym, _z0, _t)[1];

    #pragma omp section
            mults[5] = DirectTask::get_E_at_vec(_x1, _ym, _z0, _t)[1];

    #pragma omp section
            mults[6] = DirectTask::get_E_at_vec(_x0, _ym, _z1, _t)[1];

    #pragma omp section
            mults[7] = DirectTask::get_E_at_vec(_x1, _ym, _z1, _t)[1];

            // Остальные элементы (8-11) уже инициализированы нулями
        }

    //std::array<double_t, 12> mults = {
    //    DirectTask::get_E_at_vec(_xm, _y0, _z0, _t)[0],
    //    DirectTask::get_E_at_vec(_xm, _y1, _z0, _t)[0],
    //    DirectTask::get_E_at_vec(_xm, _y0, _z1, _t)[0],
    //    DirectTask::get_E_at_vec(_xm, _y1, _z1, _t)[0],

    //    DirectTask::get_E_at_vec(_x0, _ym, _z0, _t)[1],
    //    DirectTask::get_E_at_vec(_x1, _ym, _z0, _t)[1],
    //    DirectTask::get_E_at_vec(_x0, _ym, _z1, _t)[1],
    //    DirectTask::get_E_at_vec(_x1, _ym, _z1, _t)[1],

    //    0.0, 0.0, 0.0, 0.0
    //};

    v = {
        4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
        2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
        2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
        mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],

        4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
        2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
        2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
        mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],

        0.0, 0.0, 0.0, 0.0
    };
}

LocalVector3D::LocalVector3D(const LocalElementVector& local_element, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, size_t index_t) {
    const auto& r1 = ribs[local_element.area[0]];
    const auto& r2 = ribs[local_element.area[1]];
    const auto& r3 = ribs[local_element.area[4]];

    _x0 = points[r1.p1_index].x;
    _x1 = points[r1.p2_index].x;
    _y0 = points[r2.p1_index].y;
    _y1 = points[r2.p2_index].y;
    _z0 = points[r3.p1_index].z;
    _z1 = points[r3.p2_index].z;
    _t = 0.0; // !!!
    _xm = 0.5 * (_x1 + _x0);
    _ym = 0.5 * (_y1 + _y0);
    _zm = 0.5 * (_z1 + _z0);
    
    // not value, but vector q

    std::array<double_t, 12> mults = {
        DirectTask::get_E_at_vec(_xm, _y0, _z0, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y1, _z0, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y0, _z1, _t)[0],
        DirectTask::get_E_at_vec(_xm, _y1, _z1, _t)[0],

        DirectTask::get_E_at_vec(_x0, _ym, _z0, _t)[1],
        DirectTask::get_E_at_vec(_x1, _ym, _z0, _t)[1],
        DirectTask::get_E_at_vec(_x0, _ym, _z1, _t)[1],
        DirectTask::get_E_at_vec(_x1, _ym, _z1, _t)[1],

        0.0, 0.0, 0.0, 0.0
    };

    v = {
        4.0 * mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + mults[3],
        2.0 * mults[0] + 4.0 * mults[1] + mults[2] + 2.0 * mults[3],
        2.0 * mults[0] + mults[1] + 4.0 * mults[2] + 2.0 * mults[3],
        mults[0] + 2.0 * mults[1] + 2.0 * mults[2] + 4.0 * mults[3],

        4.0 * mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + mults[7],
        2.0 * mults[4] + 4.0 * mults[5] + mults[6] + 2.0 * mults[7],
        2.0 * mults[4] + mults[5] + 4.0 * mults[6] + 2.0 * mults[7],
        mults[4] + 2.0 * mults[5] + 2.0 * mults[6] + 4.0 * mults[7],

        0.0, 0.0, 0.0, 0.0
    };
}
