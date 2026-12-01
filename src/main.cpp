#include "renderer/image.hpp"
#include <iostream>
int main() {
    using namespace renderer;
    Image framebuffer(64,64);
    framebuffer.set(7,3,white);
    framebuffer.set(12,37,white);
    framebuffer.set(62,53,white);
    if (!framebuffer.write_tga("framebuffer.tga")) {
        std::cerr << "Failed to write framebuffer.tga\n";
        return 1;
    }
    std::cout << "Wrote framebuffer.tga\n";
}
