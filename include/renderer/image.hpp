#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace renderer {
struct Color {
    std::uint8_t r{}, g{}, b{};
    bool operator==(Color other) const { return r==other.r && g==other.g && b==other.b; }
};
inline constexpr Color black{0,0,0}, white{255,255,255}, red{255,0,0}, green{0,255,0}, blue{0,0,255};
class Image {
public:
    Image(int width, int height, Color clear = black);
    int width() const { return width_; }
    int height() const { return height_; }
    bool set(int x, int y, Color color);
    Color get(int x, int y) const;
    bool write_tga(const std::string& path) const;
private:
    int width_, height_;
    std::vector<Color> pixels_;
};
}
