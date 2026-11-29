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

constexpr int width  = 128;
constexpr int height = 128;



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

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
    std::vector<std::array<int, 2>> sorted_y = {
        {ax, ay},
        {bx, by},
        {cx, cy}
    };

    size_t target_index = 1;

    std::sort(sorted_y.begin(), sorted_y.end(),[target_index](const auto& a, const auto& b) {
        return a[target_index] < b[target_index];
    });

    ax = sorted_y[0][0]; ay = sorted_y[0][1];
    bx = sorted_y[1][0]; by = sorted_y[1][1];
    cx = sorted_y[2][0]; cy = sorted_y[2][1];

    int total_height = cy - ay;

    if(ax != bx) {
        int segment_height = by - ay;
        for (int y=ay; y<=by; y++) { // sweep the horizontal line from ay to by
            int x1 = ax + ((cx - ax)*(y - ay)) / total_height;
            int x2 = ax + ((bx - ax)*(y - ay)) / segment_height;
            framebuffer.set(x1, y, red);
            framebuffer.set(x2, y, green);
            
            for(int x = std::min(x1, x2); x <= std::max(x1,x2); x++) {
                framebuffer.set(x, y, color);
            }
        }
    }

    //line(sorted_y[0][0], sorted_y[0][1], sorted_y[1][0], sorted_y[1][1], framebuffer, green);
    //line(sorted_y[1][0], sorted_y[1][1], sorted_y[2][0], sorted_y[2][1], framebuffer, green);
    //line(sorted_y[2][0], sorted_y[2][1], sorted_y[0][0], sorted_y[0][1], framebuffer, red);
}

// void scanline_fill(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
//     std::vector<int> sorted_y = {ay, by, cy};
//     std::sort(sorted_y.begin(), sorted_y.end());

//     for(int i = 0; i < height; i++) {
//         for(int j = 0; j < width; j++) {

//         }
//     }

// }

int main(int argc, char** argv) {

    TGAImage framebuffer(width, height, TGAImage::RGB);
    
    // WIREFRAME DRAWING 
    // Model* wireframe = new Model("alice.obj", {-1, 1}, {-1, 1});

    // wireframe->normalize(width, height);

    // //draw(*wireframe, framebuffer);

    // delete wireframe;
    // wireframe = nullptr;
    

    int ax, ay, bx, by, cx, cy;
    ax = 7; ay = 45; bx = 35; by = 100; cx = 45; cy = 60;
    triangle(  ax, ay, bx, by, cx,  cy, framebuffer, red);

    ax = 120; ay = 35; bx = 90; by = 5; cx = 45; cy = 110;
    triangle(  ax, ay, bx, by, cx,  cy, framebuffer, white);

    ax = 115; ay = 83; bx = 80; by = 90; cx = 85; cy = 120;
    triangle(  ax, ay, bx, by, cx,  cy, framebuffer, green);

    framebuffer.write_tga_file("framebuffer.tga");

    return 0;
}

