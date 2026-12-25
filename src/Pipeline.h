#pragma once

#include "Mat4.h"
#include "Mesh.h"
#include <vector>

//относительно камеры
struct ViewVertex {
    Vec3 position;
    double brightness = 1.0;
};

//после M и V
struct TransformedVertex {
    Vec3 worldPosition;
    Vec3 worldNormal;
    ViewVertex view;
};

//на экране
struct ScreenVertex {
    double x, y;
    double depth;
    double invW;
    double brightness;
};

//треугольник относительно камеры
struct ViewTriangle {
    ViewVertex a, b, c;
};

class Pipeline {
private:
    int width;
    int height;
    Mat4 viewMatrix;
    Mat4 projectionMatrix;

    static ViewVertex intersection(const ViewVertex& a,
                                   const ViewVertex& b, double plane);

    static std::vector<ViewVertex> clipPolygon(
        const std::vector<ViewVertex>& polygon, double plane, bool isNear);

public:
    Pipeline(int width, int height, double cameraDistance);

    std::vector<TransformedVertex> transformVertices(
        const Mesh& mesh, const Mat4& modelMatrix) const;

    bool clipSegment(ViewVertex& a, ViewVertex& b) const;

    std::vector<ViewTriangle> clipTriangle(
        const ViewVertex& a, const ViewVertex& b, const ViewVertex& c) const;

    bool projectVertex(const ViewVertex& vertex, ScreenVertex& screen) const;
};