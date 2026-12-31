# Ray Tracer

A recursive ray tracer written in C++17. It renders spheres and planes with shadows, reflections and smooth edges.

![Rendered scene](output.png)

## Features

- Phong-style lighting: ambient, diffuse and specular
- Soft shadows from a square light
- Recursive reflections (up to 6 bounces)
- Multithreaded rendering on all processor cores
- Camera with a position, look-at point and field of view
- Anti-aliasing with a grid of rays per pixel
- Scenes loaded from a text file, so changes don't need a recompile
- PNG output

## Build and run

You need `g++` with C++17 support and `make`.

```
make
./main
```

This reads `scene.txt` and writes `output.png`.

## Scene file

Each line of `scene.txt` starts with a word that says what follows:

| Line | Values |
|---|---|
| `size` | width, height |
| `samples` | grid size per pixel (4 means 4 × 4 = 16 rays) |
| `camera` | position x y z, look-at x y z, field of view in degrees |
| `light` | position x y z |
| `soft` | light size, grid size (4 means 4 × 4 = 16 shadow rays); leave out for sharp shadows |
| `sphere` | color r g b, reflectivity, center x y z, radius |
| `plane` | color r g b, reflectivity, point x y z, normal x y z |

Colors go from 0 to 255, and reflectivity from 0 to 1. For example, a red, slightly reflective sphere:

```
sphere 255 0 0  0.3  0.25 0.45 0.4  0.4
```

## Credits

PNG files are written with [stb_image_write](https://github.com/nothings/stb).
