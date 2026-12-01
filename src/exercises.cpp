#include "renderer/exercises.hpp"
namespace renderer {
void line(Image&, Point, Point, Color) {
    // TODO 02: Bresenham
}
void triangle(Image&, Point, Point, Point, Color) {
    // TODO 03: edge tests inside a clipped bounding box
}
bool barycentric(Vec2, Vec2, Vec2, Vec2, std::array<double,3>&) {
    // TODO 04: signed areas
    return false;
}
bool depth_pixel(Image&, std::vector<double>&, Point, double, Color) {
    // TODO 05: bounds and depth comparison
    return false;
}
bool project(Vec3, double, Vec2&) {
    // TODO 06: perspective divide
    return false;
}
Vec3 world_to_view(Vec3, Vec3) {
    // TODO 07: translate world relative to camera
    return {};
}
Color lambert(Color, Vec3, Vec3) {
    // TODO 08: normalized dot product
    return black;
}
Color sample_texture(const Image&, Vec2) {
    // TODO 09: clamp and nearest texel
    return black;
}
}
