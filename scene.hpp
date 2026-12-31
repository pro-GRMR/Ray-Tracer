#pragma once
#include <memory>
#include <utility>
#include <vector>
#include "shapes.hpp"

class Scene
{
private:
    Vector camera, light_source;
    double ambient, specular, sp;
    unsigned max_refl;
    Color background;
    double light_size = 0;
    int light_samples = 1;
    double light_visibility(Vector) const;
    std::vector<std::shared_ptr<Shape>> Shapes;

    std::pair<int, double> find_intersect_index(Ray) const;
    Color get_ray_color(Ray, int) const;

public:
    // camera, light, ambient factor, specular factor, specular exponent, max reflections, background
    Scene(Vector, Vector, double, double, double, unsigned, Color);
    Scene(Vector, Vector);

    void set_camera(Vector v) { camera = v; }
    void set_light(Vector v) { light_source = v; }
    void set_soft_light(double size, int n) { light_size = size; light_samples = n; }
    void add_shape(std::shared_ptr<Shape>);
    Color compute_point_color(Vector) const;
};
