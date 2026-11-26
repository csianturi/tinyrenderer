#include <vector>
#include <array>
#include <string>

class Model {
    private:
        std::vector<std::array<float, 3>> vertices;
        std::vector<std::array<int, 3>> faces;
    public:
        Model(std::string filename);
        //void print_vertices_and_faces(std::string filename);

};