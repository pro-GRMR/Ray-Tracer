#include <cassert>
#include <iostream>
#include <memory>
#include "scene.hpp"

int main()
{
    Vector camera(0, 0, 10), light(100, 100, -100);
    Color back(80, 91, 2.1);

    // ambient 0.9, specular 0.1, specular exponent 10, 9 reflections
    Scene scene1(camera, light, 0.9, 0.1, 10, 9, back);
    scene1.add_shape(std::make_shared<Plane>(Color(0, 0, 101), 0.2, Vector(2, 2, 2), Vector(1, 0, 0)));
    scene1.add_shape(std::make_shared<Sphere>(Color(1.1, 201.2, 9.1), 0.8, Vector(1, 1, 1), 1));

    // This ray hits the plane x = 2 on the side away from the light, so only ambient and
    // reflected background are left: a = 0.9 * 0.8 = 0.72, a * (0, 0, 101) + (1 - a) * 0.2 * back
    assert(scene1.compute_point_color(Vector(10, 10, 10)) == Color(4.48, 5.096, 72.8376));
    // This one points away from both shapes
    assert(scene1.compute_point_color(Vector(-10, 10, 10)) == back);

    // An empty scene shows its default background
    assert(Scene(camera, light).compute_point_color(Vector(10, 10, 10)) == Color(135, 206, 235));

    // Seen from inside, a sphere with the light outside gets ambient light only
    Scene scene2(Vector(0, 0, 0), Vector(0, 0, 5));
    scene2.add_shape(std::make_shared<Sphere>(Color(100, 100, 100), 0, Vector(0, 0, 0), 1));
    assert(scene2.compute_point_color(Vector(0, 0.1, 1)) == Color(80, 80, 80));

    // A plane is lit the same whichever way its normal points
    for (int side : {1, -1})
    {
        Scene scene3(Vector(0, 0, 1), Vector(0, 0, 1));
        scene3.add_shape(std::make_shared<Plane>(Color(100, 100, 100), 0, Vector(0, 0, 0), Vector(0, 0, side)));
        assert(scene3.compute_point_color(Vector(0, 0, 0)) == Color(227.5, 227.5, 227.5));
    }

    std::cout << "Scene tests are okay!" << std::endl;
}
