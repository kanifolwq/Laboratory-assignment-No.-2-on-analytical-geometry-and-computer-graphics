#include "Mesh.h"

void Mesh::addQuad(std::size_t a, std::size_t b, std::size_t c, std::size_t d, Color color){
    triangles.push_back({a, b, c, color});
    triangles.push_back({a, c, d, color});
}

Mesh Mesh::createCube(){
    Mesh cube;
    cube.vertices = {
        {{-1, -1,  1}}, //0
        {{ 1, -1,  1}}, //1
        {{ 1,  1,  1}}, //2
        {{-1,  1,  1}}, //3
        {{-1, -1, -1}}, //4
        {{ 1, -1, -1}}, //5
        {{ 1,  1, -1}}, //6
        {{-1,  1, -1}}  //7
    };
    cube.edges = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };
    
    //перед
    cube.addQuad(0, 1, 2, 3, {255, 0, 0});

    //зад
    cube.addQuad(5, 4, 7, 6, {0, 255, 0});

    //лево
    cube.addQuad(4, 0, 3, 7, {0, 0, 255});

    //право
    cube.addQuad(1, 5, 6, 2, {255, 255, 0});

    //верх
    cube.addQuad(3, 2, 6, 7, {0, 255, 255});

    //низ
    cube.addQuad(4, 5, 1, 0, {255, 0, 255});

    return cube;
}