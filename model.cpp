#include "model.h"

Model::Model(std::string filename, std::array<int, 2> width_range, std::array<int, 2> height_range) {
    width_max = width_range[1];
    width_min = width_range[0];
    height_max = height_range[1];
    height_min = height_range[0];
    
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
            vertices.push_back({x, y, z});
        } else if (obj_row_type == "f") {
            row >> string_face_x >> string_face_y >> string_face_z;
            face_x = std::stoi(string_face_x);
            face_y = std::stoi(string_face_y);
            face_z = std::stoi(string_face_z);

            faces.push_back({face_x, face_y, face_z});
            
            //std::cout << obj_row_type << " " << face_x << " " << face_y << " " << face_z << std::endl;
        }
    }

    // for(int i = 0; i < vertices.size(); i++) {
    //         std::cout << "v: " << vertices[i][0] << " " << vertices[i][1] << " " << vertices[i][2] << std::endl;
    //     }

    // for(int i = 0; i < faces.size(); i++) {
    //         std::cout << "f: " << faces[i][0] << " " << faces[i][1] << " " << faces[i][2] << std::endl;
    //     }

}

void Model::normalize(int canvas_width, int canvas_height) {
    int out_x, out_y, out_z;

    for(int i = 0; i < vertices.size(); i++) {
        out_x = ((canvas_width) * (vertices[i][0] - width_min)) / (width_max - width_min);
        vertices[i][0] = out_x;

        out_y = ((canvas_height) * (vertices[i][1] - height_min)) / (height_max - height_min);
        vertices[i][1] = out_y;

        out_z = ((canvas_width) * (vertices[i][2] - width_min)) / (width_max - width_min);
        vertices[i][2] = out_z;
    }
}

std::array<int, 3> Model::return_face(int index) const {
    return faces[index];
}

std::array<float, 3> Model::return_vertex(int index) const {
    return vertices[index];
}

std::size_t Model::face_count() const {
    return faces.size();
}