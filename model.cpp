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

    std::string obj_row_type;
    float x, y, z;
    std::string string_face_x, string_face_y, string_face_z;
    int face_x, face_y, face_z;

    while(std::getline(file, obj_line)) {
        std::istringstream row(obj_line);
        row >> obj_row_type;

        if(obj_row_type == "v") {
            row >> x >> y >> z;
            std::cout << obj_row_type << " " << x << " " << y << " " << z << std::endl;
        } else if (obj_row_type == "f") {
            row >> string_face_x >> string_face_y >> string_face_z;
            face_x = std::stoi(string_face_x);
            face_y = std::stoi(string_face_y);
            face_z = std::stoi(string_face_z);
            
            std::cout << obj_row_type << " " << face_x << " " << face_y << " " << face_z << std::endl;
        }
        
    }

}