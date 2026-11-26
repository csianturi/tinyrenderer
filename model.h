#include <vector>
#include <array>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

class Model {
    private:
        std::vector<std::array<float, 3>> vertices;
        std::vector<std::array<int, 3>> faces;
    public:
        Model(std::string filename);
        void normalize(int canvas_width, int canvas_height, int model_width, int model_height);
        std::array<int, 3> return_face(int index) const;
        std::array<float, 3> return_vertex(int index) const;
        //void print_vertices_and_faces(std::string filename);

};