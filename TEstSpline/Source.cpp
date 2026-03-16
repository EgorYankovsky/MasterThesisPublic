#include <iostream>

#include <MeshHeader.h>
#include <Include/MeshWriters.h>

void test_cubic() {
    size_t additional_x = 4;
    size_t additional_y = 4;
    size_t additional_z = 5;

    std::vector<std::array<double, 3>> points {
        {-1000.0, -1000.0, -1000.0}, {-100.0, -1000.0, -1000.0}, {100.0, -1000.0, -1000.0}, {1000.0, -1000.0, -1000.0},
        {-1000.0,  -100.0, -1000.0},  {-100.0, -100.0, -1000.0}, {100.0,  -100.0, -1000.0}, {1000.0,  -100.0, -1000.0},
        {-1000.0,   100.0, -1000.0},  {-100.0,  100.0, -1000.0}, {100.0,   100.0, -1000.0}, {1000.0,   100.0, -1000.0},
        {-1000.0,  1000.0, -1000.0},  {-100.0, 1000.0, -1000.0}, {100.0,  1000.0, -1000.0}, {1000.0,  1000.0, -1000.0},
        
        {-1000.0, -1000.0,  -300.0}, {-100.0, -1000.0,  -300.0}, {100.0, -1000.0,  -300.0}, {1000.0, -1000.0,  -300.0},
        {-1000.0,  -100.0,  -300.0},  {-100.0, -100.0,  -300.0}, {100.0,  -100.0,  -300.0}, {1000.0,  -100.0,  -300.0},
        {-1000.0,   100.0,  -300.0},  {-100.0,  100.0,  -300.0}, {100.0,   100.0,  -300.0}, {1000.0,   100.0,  -300.0},
        {-1000.0,  1000.0,  -300.0},  {-100.0, 1000.0,  -300.0}, {100.0,  1000.0,  -300.0}, {1000.0,  1000.0,  -300.0},
        
        {-1000.0, -1000.0,  -200.0}, {-100.0, -1000.0,  -200.0}, {100.0, -1000.0,  -200.0}, {1000.0, -1000.0,  -200.0},
        {-1000.0,  -100.0,  -200.0},  {-100.0, -100.0,  -200.0}, {100.0,  -100.0,  -200.0}, {1000.0,  -100.0,  -200.0},
        {-1000.0,   100.0,  -200.0},  {-100.0,  100.0,  -200.0}, {100.0,   100.0,  -200.0}, {1000.0,   100.0,  -200.0},
        {-1000.0,  1000.0,  -200.0},  {-100.0, 1000.0,  -200.0}, {100.0,  1000.0,  -200.0}, {1000.0,  1000.0,  -200.0},
        
        {-1000.0, -1000.0,     0.0}, {-100.0, -1000.0,     0.0}, {100.0, -1000.0,     0.0}, {1000.0, -1000.0,     0.0},
        {-1000.0,  -100.0,     0.0},  {-100.0, -100.0,     0.0}, {100.0,  -100.0,     0.0}, {1000.0,  -100.0,     0.0},
        {-1000.0,   100.0,     0.0},  {-100.0,  100.0,     0.0}, {100.0,   100.0,     0.0}, {1000.0,   100.0,     0.0},
        {-1000.0,  1000.0,     0.0},  {-100.0, 1000.0,     0.0}, {100.0,  1000.0,     0.0}, {1000.0,  1000.0,     0.0},
        
        {-1000.0, -1000.0,  1000.0},  {-100.0, -1000.0,  1000.0}, {100.0, -1000.0,  1000.0}, {1000.0, -1000.0,  1000.0},
        {-1000.0,  -100.0,  1000.0},  {-100.0, -100.0,  1000.0}, {100.0,  -100.0,  1000.0}, {1000.0,  -100.0,  1000.0},
        {-1000.0,   100.0,  1000.0},  {-100.0,  100.0,  1000.0}, {100.0,   100.0,  1000.0}, {1000.0,   100.0,  1000.0},
        {-1000.0,  1000.0,  1000.0},  {-100.0, 1000.0,  1000.0}, {100.0,  1000.0,  1000.0}, {1000.0,  1000.0,  1000.0}
    };

    size_t areas_amount(3);
    std::vector<field3D> areas{
        {{1, 2, 1, 2, 1, 2}, {1.0, 1.0, 1.0}},
        {{0, 3, 0, 3, 0, 3}, {0.1, 0.1, 0.1}},
        {{0, 3, 0, 3, 3, 4}, {0.0, 0.0, 0.0}}
    };

    std::vector<std::pair<size_t, double>> points_x_delimeters{
        {1, 1.0},
        {1, 1.0},
        {1, 1.0},
    };
    std::vector<std::pair<size_t, double>> points_y_delimeters{
        {1, 1.0},
        {1, 1.0},
        {1, 1.0},
    };
    std::vector<std::pair<size_t, double>> points_z_delimeters{
        {1, 1.0},
        {1, 1.0},
        {1, 1.0},
        {1, 1.0},
    };

    size_t borders_amount(6);
    std::vector<std::array<size_t, 8>> borders_indexes{
        {1, 1, 0, 3, 0, 3, 0, 0},
        {1, 1, 0, 3, 0, 3, 4, 4},
        {1, 1, 0, 3, 0, 0, 0, 4},
        {1, 1, 0, 3, 3, 3, 0, 4},
        {1, 1, 0, 0, 0, 3, 0, 4},
        {1, 1, 3, 3, 0, 3, 0, 4},
    };

    std::shared_ptr<IMeshBuffer> mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
        points,
        areas_amount, areas,
        points_x_delimeters, points_y_delimeters, points_z_delimeters,
        borders_amount, borders_indexes);
    decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
    std::shared_ptr<IMeshGenerator> mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
    std::shared_ptr<ISpaceMesh> mesh = mesh_generator->generate();
    IO::write_mesh(mesh);
}

std::vector<std::shared_ptr<IPoint>> points_z = {
    std::make_shared<PointXYZ>(-1.0,-1.0, 0.135335),
    std::make_shared<PointXYZ>(-0.5,-1.0, 0.223130),
    std::make_shared<PointXYZ>(0.0,-1.0, 0.367879),
    std::make_shared<PointXYZ>(0.5,-1.0, 0.223130),
    std::make_shared<PointXYZ>(1.0,-1.0, 0.135335),

    std::make_shared<PointXYZ>(-1.0,-0.5, 0.223130),
    std::make_shared<PointXYZ>(-0.5,-0.5, 0.367879),
    std::make_shared<PointXYZ>(0.0,-0.5, 0.606531),
    std::make_shared<PointXYZ>(0.5,-0.5, 0.367879),
    std::make_shared<PointXYZ>(1.0,-0.5, 0.223130),

    std::make_shared<PointXYZ>(-1.0, 0.0, 0.367879),
    std::make_shared<PointXYZ>(-0.5, 0.0, 0.606531),
    std::make_shared<PointXYZ>(0.0, 0.0, 1.0),
    std::make_shared<PointXYZ>(0.5, 0.0, 0.606531),
    std::make_shared<PointXYZ>(1.0, 0.0, 0.367879),

    std::make_shared<PointXYZ>(-1.0, 0.5, 0.223130),
    std::make_shared<PointXYZ>(-0.5, 0.5, 0.367879),
    std::make_shared<PointXYZ>(0.0, 0.5, 0.606531),
    std::make_shared<PointXYZ>(0.5, 0.5, 0.367879),
    std::make_shared<PointXYZ>(1.0, 0.5, 0.223130),

    std::make_shared<PointXYZ>(-1.0, 1.0, 0.135335),
    std::make_shared<PointXYZ>(-0.5, 1.0, 0.223130),
    std::make_shared<PointXYZ>(0.0, 1.0, 0.367879),
    std::make_shared<PointXYZ>(0.5, 1.0, 0.223130),
    std::make_shared<PointXYZ>(1.0, 1.0, 0.135335),
};

std::vector<std::shared_ptr<IPoint>> points_y = {
    std::make_shared<PointXYZ>(-1.0, 0.0, -1.0),
    std::make_shared<PointXYZ>(-0.5,-0.75,-1.0),
    std::make_shared<PointXYZ>( 0.0,-1.0, -1.0),
    std::make_shared<PointXYZ>( 0.5,-0.75,-1.0),
    std::make_shared<PointXYZ>( 1.0, 0.0, -1.0),

    std::make_shared<PointXYZ>(-1.0, 0.75,-0.5),
    std::make_shared<PointXYZ>(-0.5, 0.0, -0.5),
    std::make_shared<PointXYZ>( 0.0,-0.25,-0.5),
    std::make_shared<PointXYZ>( 0.5, 0.0, -0.5),
    std::make_shared<PointXYZ>( 1.0, 0.75,-0.5),

    std::make_shared<PointXYZ>(-1.0, 1.0,  0.0),
    std::make_shared<PointXYZ>(-0.5, 0.25, 0.0),
    std::make_shared<PointXYZ>( 0.0, 0.0,  0.0),
    std::make_shared<PointXYZ>( 0.5, 0.25, 0.0),
    std::make_shared<PointXYZ>( 1.0, 1.0,  0.0),

    std::make_shared<PointXYZ>(-1.0, 0.75, 0.5),
    std::make_shared<PointXYZ>(-0.5, 0.0,  0.5),
    std::make_shared<PointXYZ>( 0.0,-0.25, 0.5),
    std::make_shared<PointXYZ>( 0.5, 0.0,  0.5),
    std::make_shared<PointXYZ>( 1.0, 0.75, 0.5),

    std::make_shared<PointXYZ>(-1.0, 0.0,  1.0),
    std::make_shared<PointXYZ>(-0.5,-0.75, 1.0),
    std::make_shared<PointXYZ>( 0.0,-1.0,  1.0),
    std::make_shared<PointXYZ>( 0.5,-0.75, 1.0),
    std::make_shared<PointXYZ>( 1.0, 0.0,  1.0),
};

std::vector<std::shared_ptr<IPoint>> points_x = {
    std::make_shared<PointXYZ>( 0.25,-1.0,-1.0),
    std::make_shared<PointXYZ>(-0.25,-0.5,-1.0),
    std::make_shared<PointXYZ>( 0.25, 0.0,-1.0),
    std::make_shared<PointXYZ>(-0.25, 0.5,-1.0),
    std::make_shared<PointXYZ>( 0.25, 1.0,-1.0),

    std::make_shared<PointXYZ>(-0.25,-1.0,-0.5),
    std::make_shared<PointXYZ>( 0.25,-0.5,-0.5),
    std::make_shared<PointXYZ>(-0.25, 0.0,-0.5),
    std::make_shared<PointXYZ>( 0.25, 0.5,-0.5),
    std::make_shared<PointXYZ>(-0.25, 1.0,-0.5),

    std::make_shared<PointXYZ>(0.25,-1.0, 0.0),
    std::make_shared<PointXYZ>(-0.25,-0.5, 0.0),
    std::make_shared<PointXYZ>(0.25, 0.0, 0.0),
    std::make_shared<PointXYZ>(-0.25, 0.5, 0.0),
    std::make_shared<PointXYZ>(0.25, 1.0, 0.0),

    std::make_shared<PointXYZ>(-0.25, -1.0, 0.5),
    std::make_shared<PointXYZ>( 0.25, -0.5, 0.5),
    std::make_shared<PointXYZ>(-0.25,  0.0, 0.5),
    std::make_shared<PointXYZ>( 0.25,  0.5, 0.5),
    std::make_shared<PointXYZ>(-0.25,  1.0, 0.5),

    std::make_shared<PointXYZ>( 0.25, -1.0, 1.0),
    std::make_shared<PointXYZ>(-0.25, -0.5, 1.0),
    std::make_shared<PointXYZ>( 0.25,  0.0, 1.0),
    std::make_shared<PointXYZ>(-0.25,  0.5, 1.0),
    std::make_shared<PointXYZ>( 0.25,  1.0, 1.0),
};




int main() {

    auto f = [](const double& x, const double& y, const double& z) -> double { return (x-1)*(x-1) + y + (z+3)*(z+3); };
    
    std::vector<std::shared_ptr<INumericalIntegration>> integrals = {
        std::make_shared<Gauss2>(),
        std::make_shared<Gauss3>(),
        std::make_shared<Gauss4>(),
        std::make_shared<Gauss5>()
    };

    for (const auto& I : integrals)
        std::cout << std::scientific << std::setprecision(15) << I->Integrate(f) << std::endl;


    //test_cubic();
	return 0;
}