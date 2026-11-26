#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>

class Model {
    private:
        std::vector<std::array<int, 3>> vertices;
        std::vector<std::array<int, 3>> faces;
    public:
        //Model(std::string filename);
        void print_vertices_and_faces(std::string filename);

};

void Model::print_vertices_and_faces(std::string filename) {
    std::ifstream file(filename);

    std::string obj_line;
    std::getline(file, obj_line);

    std::istringstream row(obj_line);

    std::string obj_row_type;
    float x, y, z;
    row >> obj_row_type >> x >> y >> z;

    std::cout << x << " " << y << " " << z << std::endl;

}