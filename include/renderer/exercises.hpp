#pragma once
#include "renderer/image.hpp"
#include <array>
#include <vector>
namespace renderer {
struct Point { int x{}, y{}; };
struct Vec2 { double x{}, y{}; };
struct Vec3 { double x{}, y{}, z{}; };
// 02: all octants, both endpoints, clipped writes.
void line(Image&, Point a, Point b, Color);
// 03: filled triangle; include edges; ignore degenerate triangles.
void triangle(Image&, Point a, Point b, Point c, Color);
// 04: weights for a,b,c; false if degenerate.
bool barycentric(Vec2 a, Vec2 b, Vec2 c, Vec2 p, std::array<double,3>& weights);
// 05: smaller depth wins, equal depth keeps previous pixel. Buffer is row-major.
bool depth_pixel(Image&, std::vector<double>& depth, Point p, double z, Color);
// 06: +z camera, focal length f in pixels; reject z<=0.
bool project(Vec3 p, double f, Vec2& result);
// 07: translation-only camera as first exercise.
Vec3 world_to_view(Vec3 world, Vec3 camera_position);
// 08: Lambert shading; normalize inputs, clamp dot to [0,1]; zero vector -> black.
Color lambert(Color base, Vec3 normal, Vec3 light);
// 09: nearest texel, clamp UV to [0,1], v=0 at top.
Color sample_texture(const Image&, Vec2 uv);
}
