#include <vector>
#include <array>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstddef>
#include <stdexcept>

class Model {
    private:
        std::vector<std::array<float, 3>> vertices;
        std::vector<std::array<int, 3>> faces;
        int width_min, width_max, height_min, height_max;
    public:
        
        Model(std::string filename, std::array<int, 2>, std::array<int, 2>);
        void normalize(int, int);
        std::array<int, 3> return_face(int index) const;
        std::array<float, 3> return_vertex(int index) const;
        std::size_t face_count() const;
        //void print_vertices_and_faces(std::string filename);

};