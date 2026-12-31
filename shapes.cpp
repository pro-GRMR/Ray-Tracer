#include "shapes.hpp"
#include <cmath>

Shape::Shape(Color col, double ref) : color(col), reflectivity(ref) {}
double Shape::get_reflectivity() const { return reflectivity; }
Color Shape::get_color() const { return color; }

Sphere::Sphere(Color col, double ref, Vector cen, double r) : Shape(col, ref), center(cen), radius(r) {}

double Sphere::get_collision_time(Ray r) const
{
    Vector d = r.get_direction(), oc = r.get_start() - center;
    double a = d.dot_product(d);
    double b = 2 * d.dot_product(oc);
    double c = oc.dot_product(oc) - radius * radius;

    double det = b * b - 4 * a * c;
    if (det < 0)
        return -1;

    double near = (-b - std::sqrt(det)) / (2 * a);
    double far = (-b + std::sqrt(det)) / (2 * a);
    return near >= 0 ? near : far; // far is negative too if the sphere is behind the ray
}

Vector Sphere::get_normal_vector(Vector s) const { return s - center; }

Plane::Plane(Color col, double ref, Vector p, Vector n) : Shape(col, ref), point(p), normal(n) {}

double Plane::get_collision_time(Ray r) const
{
    double dn = normal.dot_product(r.get_direction());
    if (std::abs(dn) < 1e-6) // parallel
        return -1;
    return normal.dot_product(point - r.get_start()) / dn;
}

Vector Plane::get_normal_vector(Vector) const { return normal; }
