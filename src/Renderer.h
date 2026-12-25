#pragma once
#include "Pipeline.h"
#include <string>

enum class DrawMode{Wireframe, Solid};

class Renderer{
private:
    Frame frame;
    Pipeline pipeline;
    Vec3 cameraPosition;

    void renderWireframe(const Mesh& mesh, const std::vector<TransformedVertex>& vertices);
    void renderSolid(const Mesh& mesh, const std::vector<TransformedVertex>& vertices);

public:
    Renderer(int width, int height, double cameraDistance);
    const Frame& renderFrame(const Mesh& mesh, DrawMode mode, double angle);
    void renderSequence(const Mesh& mesh, DrawMode mode, const std::string& folder);
};
