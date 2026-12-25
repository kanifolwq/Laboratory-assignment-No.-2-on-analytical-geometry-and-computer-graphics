#include "Renderer.h"
#include "Rasterizer.h"
#include "Line.h"
#include "Config.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

const double EPS = 1e-9;
const Color red{255,0,0}, green{0,255,0}, black{0,0,0};

void checkLines() {
    Frame frame(11, 11);
    for (int x : {0, 3, 5, 7, 10}) {
        for (int y : {0, 3, 5, 7, 10}) {
            frame.clear(black);
            drawLine(frame, 5, 5, x, y, red);
            assert(frame.colorBuffer[5 * 11 + 5].r == 255);
            assert(frame.colorBuffer[y * 11 + x].r == 255);
            int pixels = 0;
            for (Color c : frame.colorBuffer) if (c.r == 255) ++pixels;
            assert(pixels == 1 + std::max(std::abs(x - 5), std::abs(y - 5)));
        }
    }
}

void checkDepth() {
    Frame frame(8, 8);
    ScreenVertex a{0,0,0.2,1,1}, b{8,0,0.8,1,1}, c{0,8,0.8,1,1};
    ScreenVertex d{0,0,0.6,1,1}, e{8,0,0.6,1,1}, f{0,8,0.6,1,1};

    // У красного треугольника ближе угол A, у зелёного — сторона BC.
    for (int order = 0; order < 2; ++order) {
        frame.clear(black);
        if (order == 0) Rasterizer::drawTriangle(frame, a, b, c, red);
        Rasterizer::drawTriangle(frame, d, e, f, green);
        if (order == 1) Rasterizer::drawTriangle(frame, a, b, c, red);

        assert(frame.colorBuffer[0].r == 255);
        assert(frame.colorBuffer[6].g == 255);
        assert(std::abs(frame.depthBuffer[0] - 0.275) < EPS);
        assert(std::abs(frame.depthBuffer[6] - 0.6) < EPS);
    }
    frame.clear(black);
    for (double z : frame.depthBuffer) assert(std::isinf(z));
    Rasterizer::drawTriangle(frame, a, a, b, red);
    for (Color pixel : frame.colorBuffer) assert(pixel.r == 0);

    // Две половины квадрата должны закрывать все 64 пикселя.
    ScreenVertex g{8,8,0.6,1,1};
    Rasterizer::drawTriangle(frame, d, e, f, green);
    Rasterizer::drawTriangle(frame, e, g, f, green);
    for (Color pixel : frame.colorBuffer) assert(pixel.g == 255);
}

void checkScene() {
    Mesh cube = Mesh::createCube();
    assert(cube.getVertices().size() == 8);
    assert(cube.getEdges().size() == 12);
    assert(cube.getTriangles().size() == 12);
    for (const Triangle& triangle : cube.getTriangles()) {
        const auto& v = cube.getVertices();
        Vec3 a = v.at(triangle.a).position;
        Vec3 b = v.at(triangle.b).position;
        Vec3 c = v.at(triangle.c).position;
        Vec3 normal = (b - a).cross(c - a);
        assert(normal.dot(a) > 0);
    }

    Pipeline pipeline(160, 160, 5.0);
    ViewVertex a{{0,0,0},0}, b{{0,0,-0.2},1};
    assert(pipeline.clipSegment(a, b));
    assert(std::abs(a.position.z + NEAR_PLANE) < EPS);
    ScreenVertex screen;
    assert(pipeline.projectVertex(a, screen));
    assert(std::abs(screen.depth) < EPS);
    assert(!pipeline.projectVertex({{0,0,1}}, screen));
    assert(pipeline.clipTriangle({{0,0,0}},{{1,0,-2}},{{0,1,-2}}).size() == 2);

    for (double distance : {5.0, 2.0, 1.2}) {
        Renderer renderer(160, 160, distance);
        for (int k = 0; k < FRAME_COUNT; ++k) {
            double angle = 2 * PI * k / FRAME_COUNT;
            const Frame& wire = renderer.renderFrame(cube, DrawMode::Wireframe, angle);
            for (double z : wire.depthBuffer) assert(std::isinf(z));

            const Frame& solid = renderer.renderFrame(cube, DrawMode::Solid, angle);
            for (double z : solid.depthBuffer)
                assert(std::isinf(z) || (z >= -EPS && z <= 1 + EPS));
            if (distance == 5.0) assert(std::isfinite(solid.depthBuffer[80 * 160 + 80]));
        }
    }
}

int main() {
    checkLines();
    checkDepth();
    checkScene();
    std::cout << "OK: lines, depth, triangles, cube, clipping, rotation\n";
}
