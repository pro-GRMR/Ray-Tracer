#include "scene.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

Scene::Scene(Vector cam, Vector light, double ambient_factor, double specular_factor, double specular_exponent, unsigned max_reflection, Color backgr)
    : camera(cam), light_source(light), ambient(ambient_factor), specular(specular_factor), sp(specular_exponent), max_refl(max_reflection), background(backgr) {}

Scene::Scene(Vector cam, Vector light) : Scene(cam, light, 0.4, 0.5, 8, 6, Color(135, 206, 235)) {}

void Scene::add_shape(std::shared_ptr<Shape> s) { Shapes.push_back(s); }

// Index of the first shape the ray hits and the time of the hit, or index -1 if it hits nothing.
std::pair<int, double> Scene::find_intersect_index(Ray r) const
{
    double min_time = std::numeric_limits<double>::infinity();
    int index = -1;
    for (unsigned i = 0; i < Shapes.size(); i++)
    {
        double time = Shapes[i]->get_collision_time(r);
        if (time > 0 && time < min_time)
        {
            min_time = time;
            index = i;
        }
    }
    return {index, min_time};
}


// How much of the light can be seen from a point: 0 is none, 1 is all of it
double Scene::light_visibility(Vector start) const
{
    int clear = 0;
    for (int j = 0; j < light_samples; j++)
        for (int i = 0; i < light_samples; i++)
        {
            double dx = ((i + 0.5) / light_samples - 0.5) * light_size;
            double dy = ((j + 0.5) / light_samples - 0.5) * light_size;
            
            Vector to_point = light_source + Vector(dx, dy, 0) - start;
            
            if (find_intersect_index(Ray(start, to_point.normalized())).second >= to_point.magnitude())
                clear++;
            
        }
    return 1.0 / (light_samples * light_samples) * clear;
}



Color Scene::get_ray_color(Ray r, int refl_left) const
{
    auto [index, time] = find_intersect_index(r);
    if (index == -1)
        return background;

    const Shape &shape = *Shapes[index];
    double reflectivity = shape.get_reflectivity();

    Vector v = r.get_direction().normalized();
    Vector hit = r.get_start() + time * r.get_direction();
    Vector n = shape.get_normal_vector(hit).normalized();
    if (n.dot_product(v) > 0) // make the normal face the viewer
        n = -n;

    // Rays leaving the surface start slightly off it, so they don't hit it again
    Vector start = hit + 1e-6 * n;
    Vector to_light = light_source - hit;
    Vector lt = to_light.normalized();

    // Ambient
    double a = ambient * (1 - reflectivity);
    Color result = a * shape.get_color();

    // Diffuse and specular, unless something blocks the light
    double visible = light_visibility(start);

    if (visible > 0)
    {
        Vector h = (lt - v).normalized();
        result += visible * (1 - a) * (1 - reflectivity) * std::max(0.0, n.dot_product(lt)) * shape.get_color();
        result += visible * specular * std::pow(std::max(0.0, h.dot_product(n)), sp) * Color(255, 255, 255);
    }

    // Reflection
    if (refl_left > 0 && reflectivity > 0)
        result += (1 - a) * reflectivity * get_ray_color(Ray(start, v - 2 * v.project(n)), refl_left - 1);

    return result;
}

Color Scene::compute_point_color(Vector p) const { return get_ray_color(Ray(camera, p - camera), max_refl); }
