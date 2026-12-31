#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <functional>
#include <thread>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include "array2d.hpp"
#include "scene.hpp"
#include "camera.hpp"

// Colors can add up to more than 255, so clamp before converting to a byte
char to_byte(double c) { return static_cast<char>(static_cast<unsigned char>(std::min(255.0, std::max(0.0, c)))); }

bool write_ppm(const Array2D<Color> &pixels, const std::string &filename)
{
    std::ofstream out(filename, std::ios::binary);
    out << "P6\n" << pixels.get_width() << " " << pixels.get_height() << "\n255\n";
    for (unsigned y = 0; y < pixels.get_height(); y++)
    {
        for (unsigned x = 0; x < pixels.get_width(); x++)
        {
            Color c = pixels.get(x, y);
            out << to_byte(c.get_r()) << to_byte(c.get_g()) << to_byte(c.get_b());
        }
    }
    out.close();
    return bool(out);
}

bool write_png(const Array2D<Color> &pixels, const std::string &filename)
{
  int width = pixels.get_width(), height = pixels.get_height();
  std::vector<unsigned char> bytes;


    for (unsigned y = 0; y < pixels.get_height(); y++)
    {
        for (unsigned x = 0; x < pixels.get_width(); x++)
        {
            Color c = pixels.get(x, y);
            bytes.push_back(to_byte(c.get_r()));
            bytes.push_back(to_byte(c.get_g()));
            bytes.push_back(to_byte(c.get_b()));
        }
    }
  return stbi_write_png(filename.c_str(), width, height, 3, bytes.data(), width * 3) != 0;
}


bool load_scene(const std::string &filename, Scene &scene, int &width, int &height, Camera &camera, int &samples)
{
  std::ifstream in(filename);
  if (!in) return false;

  std::string type;
  while (in >> type)
  {

    if (type == "size")
    {
      in >> width >> height;
    }
    else if (type == "samples")
    {
        in >> samples;
    }
    else if (type == "camera")
    {
        double x, y, z, look_x, look_y, look_z, fov;
        in >> x >> y >> z >> look_x >> look_y >> look_z >> fov;
        scene.set_camera(Vector(x, y, z));
        camera = Camera(Vector(x, y, z), Vector(look_x, look_y, look_z), fov);
    }
    else if (type == "light")
    {
        double x, y, z;
        in >> x >> y >> z;
        scene.set_light(Vector(x, y, z));
    }
    else if (type == "soft")
    {
        double sz, cnt;
        in >> sz >> cnt;
        if(cnt < 1)
            return false;
        scene.set_soft_light(sz, cnt);
    }
    else if (type == "plane" || type == "sphere")
    {
        double r, g, b, refl, x, y, z;
        in >> r >> g >> b >> refl >> x >> y >> z;
        if (type == "sphere")
        {
            double radius;
            in >> radius;
            scene.add_shape(std::make_shared<Sphere>(Color(r, g, b), refl, Vector(x, y, z), radius));
        }
        if (type == "plane")
        {
            double normal_x, normal_y, normal_z;
            in >> normal_x >> normal_y >> normal_z;
            scene.add_shape(std::make_shared<Plane>(Color(r, g, b), refl, Vector(x, y, z), Vector(normal_x, normal_y, normal_z)));
        }
    }
    else
    {
      std::cerr << "Unknown word: " << type << std::endl;
      return false;
    }

    if (!in)
    {
      std::cerr << "Bad or missing number after: " << type << std::endl;
      return false;
    }
  }
  return width > 0 && height > 0 && samples > 0;
}


void render_rows(const Scene &scene, const Camera &camera, Array2D<Color> &image,
                 int samples, int first, int step)
{
    int width = image.get_width(), height = image.get_height();
    for (int y = first; y < height; y += step)
        for (int x = 0; x < width; x++)
        {
            Color total;
            for (int j = 0; j < samples; j++)
                for (int i = 0; i < samples; i++)
                {
                    double sub_x = x + (i + 0.5) / samples;
                    double sub_y = y + (j + 0.5) / samples;
                    
                    total += scene.compute_point_color(camera.screen_point(sub_x, sub_y, width, height));
                }
            total = 1.0 / (samples * samples) * total;
            image.set(x, y, total);
        }
}



int main()
{
    int width = 512, height = 512, samples = 1;

    Scene scene(Vector(0.5, -1.0, 0.5), Vector(0.0, -0.5, 1.0)); // camera, light
    Camera camera(Vector(0.5, -1.0, 0.5), Vector(0.5, 0.0, 0.5), 53.13);
    
    if (!load_scene("scene.txt", scene, width, height, camera, samples))
    {
        std::cerr << "Could not read scene.txt" << std::endl;
        return 1;
    }

    Array2D<Color> image(width, height);
            
    auto start = std::chrono::steady_clock::now();
    int cores = std::max(1u, std::thread::hardware_concurrency()); // number of cores
    std::vector<std::thread> threads;
    for (int t = 0; t < cores; t++)
        threads.push_back(std::thread(render_rows, std::cref(scene), std::cref(camera),
                                    std::ref(image), samples, t, cores));

    for (std::thread &t : threads)
        t.join(); // wait for this thread to finish
        auto rendered = std::chrono::steady_clock::now();

    if (!write_png(image, "output.png"))
    {
        std::cerr << "Could not write output.png" << std::endl;
        return 1;
    }
    
    auto saved = std::chrono::steady_clock::now();

    std::cout << "Wrote output.png" << std::endl;
    std::cout << "Render: " << std::chrono::duration<double>(rendered - start).count() << "s" << std::endl;
    std::cout << "Save: " << std::chrono::duration<double>(saved - rendered).count() << "s" << std::endl;

    return 0;
}
