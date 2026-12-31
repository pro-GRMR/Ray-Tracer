#pragma once
#include "ray_project1.hpp"

class Shape
{
private:
    Color color;
    double reflectivity;

public:
    Shape(Color, double);
    virtual ~Shape() = default;
    // Time at which the ray hits the shape, or a negative number if it misses.
    virtual double get_collision_time(Ray) const = 0;
    // Normal at a point on the surface (not necessarily unit length).
    virtual Vector get_normal_vector(Vector) const = 0;
    Color get_color() const;
    double get_reflectivity() const;
};

class Sphere : public Shape
{
private:
    Vector center;
    double radius;

public:
    Sphere(Color, double, Vector, double);
    double get_collision_time(Ray) const override;
    Vector get_normal_vector(Vector) const override;
};

class Plane : public Shape
{
private:
    Vector point, normal;

public:
    Plane(Color, double, Vector, Vector);
    double get_collision_time(Ray) const override;
    Vector get_normal_vector(Vector) const override;
};
