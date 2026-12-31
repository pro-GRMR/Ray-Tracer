#pragma once
#include <vector>

template <typename T>
class Array2D
{
private:
    unsigned w, h;
    std::vector<T> arr;

public:
    Array2D(unsigned width, unsigned height) : w(width), h(height), arr(width * height) {}

    unsigned get_width() const { return w; }
    unsigned get_height() const { return h; }

    T get(unsigned x, unsigned y) const { return arr[x + y * w]; }
    void set(unsigned x, unsigned y, T value) { arr[x + y * w] = value; }
};
