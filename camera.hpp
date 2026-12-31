#pragma once
#include <cmath>
#include "ray_project1.hpp"

class Camera
{
private:
    Vector position, forward, right, up;
    double half_width;
    static Vector pick_up(Vector forward)
    {
        if(abs(forward.dot_product(Vector(0, 0, 1))) > 0.999)
            return Vector(0, 1, 0);
        return Vector(0, 0, 1);
    }

public:
    Camera(Vector pos, Vector look_at, double fov): 
        position(pos),
        forward((look_at - pos).normalized()),
        right(forward.cross(pick_up(forward)).normalized()),
        up(right.cross(forward)),
        half_width(std::tan(fov / 2 * std::acos(-1.0) / 180)) {}

    Vector screen_point(double x, double y, int width, int height) const
    {
        double across = (2.0 * x / width - 1) * half_width;
        double upward = (height - 2.0 * y) / width * half_width;

        return position + forward + across * right + upward * up;
    }
};