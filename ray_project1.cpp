#include "ray_project1.hpp"
#include <cmath>

static bool close(double a, double b) { return std::abs(a - b) < 1e-6; }

// Vector
Vector::Vector(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {}

double Vector::dot_product(Vector u) const { return x * u.x + y * u.y + z * u.z; }
Vector Vector::cross(Vector v) const { return Vector(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
double Vector::magnitude() const { return std::sqrt(dot_product(*this)); }
Vector Vector::project(Vector u) const { return dot_product(u) / u.dot_product(u) * u; }
Vector Vector::normalized() const { return 1 / magnitude() * (*this); }

Vector Vector::operator-(Vector u) const { return Vector(x - u.x, y - u.y, z - u.z); }
Vector Vector::operator-() const { return Vector(-x, -y, -z); }
Vector Vector::operator+(Vector u) const { return Vector(x + u.x, y + u.y, z + u.z); }
Vector operator*(double c, Vector v) { return Vector(c * v.x, c * v.y, c * v.z); }
bool Vector::operator==(const Vector &v) const { return close(x, v.x) && close(y, v.y) && close(z, v.z); }

// Ray
Ray::Ray(Vector start, Vector direction) : strt(start), dir(direction) {}

Vector Ray::get_start() const { return strt; }
Vector Ray::get_direction() const { return dir; }
bool Ray::operator==(const Ray &r) const { return strt == r.strt && dir == r.dir; }

// Color
Color::Color() : r(0), g(0), b(0) {}
Color::Color(double _r, double _g, double _b) : r(_r), g(_g), b(_b) {}

double Color::get_r() const { return r; }
double Color::get_g() const { return g; }
double Color::get_b() const { return b; }

Color Color::operator+(Color c) const { return Color(r + c.r, g + c.g, b + c.b); }
void Color::operator+=(Color c) { *this = *this + c; }
Color operator*(double c, Color v) { return Color(c * v.r, c * v.g, c * v.b); }
bool Color::operator==(const Color &c) const { return close(r, c.r) && close(g, c.g) && close(b, c.b); }
