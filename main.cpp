#include <cmath>
#include "tgaimage.h"

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

void line(TGAImage &framebuffer, int ax, int ay, int bx, int by, TGAColor color) {
    int xt = 0;
    int yt = 0;

    for(float t = 0; t < 1; t += 0.02) {
        xt = std::round(ax + t * (bx - ax));
        yt = std::round(ay + t * (by - ay));

        framebuffer.set(xt, yt, color);
    }
}

int main(int argc, char** argv) {
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    int ax =  7, ay =  3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;

    framebuffer.set(ax, ay, white);
    framebuffer.set(bx, by, white);
    framebuffer.set(cx, cy, white);

    line(framebuffer, ax, ay, bx, by, blue);
    line(framebuffer, cx, cy, bx, by, green);
    line(framebuffer, cx, cy, ax, ay, yellow);
    line(framebuffer, ax, ay, cx, cy, red);

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}

