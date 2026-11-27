#include <cmath>
#include "tgaimage.h"
#include "model.h"

#define WIDTH_MIN 0;
#define WIDTH_MAX 800;
#define WIDTH_MIN 0;
#define HEIGHT_MAX 800;

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};



void line(int ax, int ay, int bx, int by, TGAImage &framebuffer, TGAColor color) {
    bool steep = std::abs(ax-bx) < std::abs(ay-by);
    if (steep) { // if the line is steep, we transpose the image
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax>bx) { // make it left−to−right
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    int y = ay;
    int ierror = 0;
    for (int x=ax; x<=bx; x++) {
        if (steep) // if transposed, de−transpose
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        ierror += 2 * std::abs(by-ay);
        if (ierror > bx - ax) {
            y += by > ay ? 1 : -1;
            ierror -= 2 * (bx-ax);
        }
    }
}

void draw(Model &wireframe, TGAImage &framebuffer) {
    std::array<float, 3> vertex_a, vertex_b, vertex_c;
    std::array<int, 3> face;
    std::size_t face_count = wireframe.face_count();

    for(int i = 0; i < face_count; i++) {
        face = wireframe.return_face(i); //[indexa, indexb, indexc]
        vertex_a = wireframe.return_vertex(face[0] - 1);
        vertex_b = wireframe.return_vertex(face[1] - 1);
        vertex_c = wireframe.return_vertex(face[2] - 1);

        float ax = vertex_a[0], ay = vertex_a[1];
        float bx = vertex_b[0], by = vertex_b[1];
        float cx = vertex_c[0], cy = vertex_c[1];

        std::cout << ax << " " << ay << std::endl;
        std::cout << bx << " " << by << std::endl;
        std::cout << cx << " " << cy << std::endl;

        framebuffer.set(ax, ay, red);
        framebuffer.set(bx, by, red);
        framebuffer.set(cx, cy, red);

        line(ax, ay, bx, by, framebuffer, red);
        line(cx, cy, bx, by, framebuffer, red);
        line(cx, cy, ax, ay, framebuffer, red);
        //line(ax, ay, cx, cy, framebuffer, red);

    }

    framebuffer.write_tga_file("framebuffer.tga");
}

int main(int argc, char** argv) {
    constexpr int width  = WIDTH_MAX;
    constexpr int height = HEIGHT_MAX;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    Model* wireframe = new Model("alice.obj", {-1, 1}, {-1, 1});

    wireframe->normalize(800, 800);

    draw(*wireframe, framebuffer);

    delete wireframe;
    wireframe = nullptr;

    return 0;
}

