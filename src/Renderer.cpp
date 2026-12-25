#include "Renderer.h"
#include "Config.h"
#include "Line.h"
#include "Rasterizer.h"
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Renderer::Renderer(int width, int height, double cameraDistance)
    : frame(width, height), pipeline(width, height, cameraDistance),
      cameraPosition{0, 0, cameraDistance} {}

void Renderer::renderWireframe(const Mesh& mesh, const std::vector<TransformedVertex>& vertices){
    const Color lineColor = {218, 249, 255};
    for (const Edge& edge : mesh.getEdges()) {
        ViewVertex a = vertices[edge.a].view;
        ViewVertex b = vertices[edge.b].view;
        if (!pipeline.clipSegment(a, b)) continue;

        ScreenVertex first, second;
        if (!pipeline.projectVertex(a, first) || !pipeline.projectVertex(b, second))
            continue;

        drawLine(frame, int(std::floor(first.x)), int(std::floor(first.y)),
                 int(std::floor(second.x)), int(std::floor(second.y)), lineColor);
    }
}

void Renderer::renderSolid(const Mesh& mesh, const std::vector<TransformedVertex>& vertices){
    for (const Triangle& triangle : mesh.getTriangles()) {
        const TransformedVertex& a = vertices[triangle.a];
        const TransformedVertex& b = vertices[triangle.b];
        const TransformedVertex& c = vertices[triangle.c];

        Vec3 ab = b.worldPosition - a.worldPosition;
        Vec3 ac = c.worldPosition - a.worldPosition;
        Vec3 normal = ab.cross(ac);
        Vec3 toCamera = cameraPosition - a.worldPosition;
        if (normal.dot(toCamera) <= 0.0) continue;

        for (const ViewTriangle& part : pipeline.clipTriangle(a.view, b.view, c.view)) {
            ScreenVertex p, q, r;
            if (pipeline.projectVertex(part.a, p) &&
                pipeline.projectVertex(part.b, q) &&
                pipeline.projectVertex(part.c, r)) {
                Rasterizer::drawTriangle(frame, p, q, r, triangle.color);
            }
        }
    }
}

const Frame& Renderer::renderFrame(const Mesh& mesh, DrawMode mode, double angle){
    const Color background = {13, 23, 42};
    frame.clear(background);

    Mat4 model = Mat4::rotationY(angle);
    std::vector<TransformedVertex> vertices = pipeline.transformVertices(mesh, model);
    if (mode == DrawMode::Wireframe)
        renderWireframe(mesh, vertices);
    else
        renderSolid(mesh, vertices);
    return frame;
}

void Renderer::renderSequence(const Mesh& mesh, DrawMode mode, const std::string& folder){
    std::filesystem::create_directories(folder);
    const double startAngle = PI / 6.0; // 30 градусов чтобы сразу видеть две грани
    const double angleStep = 2.0 * PI * ROTATIONS / FRAME_COUNT;
    double totalMs = 0.0;
    for (int k = 0; k < FRAME_COUNT; ++k) {
        double angle = startAngle + angleStep * k;

        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        renderFrame(mesh, mode, angle);
        std::chrono::steady_clock::duration elapsed = std::chrono::steady_clock::now() - start;
        
        totalMs += std::chrono::duration<double, std::milli>(elapsed).count();

        std::ostringstream name;
        name << folder << "/frame_" << std::setfill('0') << std::setw(4) << k << ".ppm";
        if (!frame.savePPM(name.str()))
            throw std::runtime_error("Cannot save " + name.str());
    }
    std::cout << folder << " | " << FRAME_COUNT << " frames, "
              << mesh.getEdges().size() << " edges, " << mesh.getTriangles().size()
              << " input triangles | " << std::fixed << std::setprecision(3)
              << totalMs / FRAME_COUNT << " ms/frame without file output | "
              << FPS << " fps playback\n";
}
