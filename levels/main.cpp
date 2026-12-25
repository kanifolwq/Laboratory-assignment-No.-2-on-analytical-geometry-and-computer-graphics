#include "Config.h"
#include "Renderer.h"
#include <exception>
#include <iostream>

int main() {
    try {
        Mesh cube = Mesh::createCube();
        Renderer renderer(IMAGE_WIDTH, IMAGE_HEIGHT, CAMERA_DISTANCE);
        renderer.renderSequence(cube, DrawMode::Wireframe, "frames/level1");
        renderer.renderSequence(cube, DrawMode::Solid, "frames/level2");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
