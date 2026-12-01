#include "renderer/image.hpp"
#include <fstream>
#include <stdexcept>
namespace renderer {
Image::Image(int width, int height, Color clear) : width_(width), height_(height) {
    if (width < 1 || height < 1 || width > 4096 || height > 4096)
        throw std::invalid_argument("image dimensions must be 1..4096");
    pixels_.assign(static_cast<std::size_t>(width)*height, clear);
}
bool Image::set(int x, int y, Color color) {
    if (x<0 || y<0 || x>=width_ || y>=height_) return false;
    pixels_[static_cast<std::size_t>(y)*width_+x]=color;
    return true;
}
Color Image::get(int x, int y) const {
    if (x<0 || y<0 || x>=width_ || y>=height_) throw std::out_of_range("pixel");
    return pixels_[static_cast<std::size_t>(y)*width_+x];
}
bool Image::write_tga(const std::string& path) const {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    unsigned char h[18]{};
    h[2]=2; // uncompressed true-color
    h[12]=width_ & 255; h[13]=(width_ >> 8) & 255;
    h[14]=height_ & 255; h[15]=(height_ >> 8) & 255;
    h[16]=24; h[17]=0x20; // top-left origin
    out.write(reinterpret_cast<const char*>(h),18);
    for (auto p : pixels_) {
        unsigned char bgr[]{p.b,p.g,p.r};
        out.write(reinterpret_cast<const char*>(bgr),3);
    }
    out.flush();
    return static_cast<bool>(out);
}
}
