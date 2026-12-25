#include "Pipeline.h"
#include "Config.h"
#include <algorithm>
#include <stdexcept>

Pipeline::Pipeline(int w, int h, double cameraDistance): width(w), height(h){
    if (w <= 0 || h <= 0){
        throw std::invalid_argument("Invalid image size");
    }

    double aspect = static_cast<double>(width) / height;
    double fovY = FOV * PI / 180.0;

    viewMatrix = Mat4::makeView(cameraDistance);
    projectionMatrix = Mat4::perspective(fovY, aspect, NEAR_PLANE, FAR_PLANE);
}

std::vector<TransformedVertex> Pipeline::transformVertices(const Mesh& mesh, const Mat4& modelMatrix) const{
    std::vector<TransformedVertex> result;
    result.reserve(mesh.getVertices().size());

    for (const Vertex& vertex : mesh.getVertices()) {
        Vec4 world = modelMatrix * Vec4::makePoint(vertex.position);
        Vec4 view = viewMatrix * world;

        Vec4 normal = modelMatrix * Vec4::makeDirection(vertex.normal);

        TransformedVertex transformed;
        transformed.worldPosition = {world.x, world.y, world.z};
        transformed.worldNormal = {normal.x, normal.y, normal.z};
        transformed.view.position = {view.x, view.y, view.z};

        result.push_back(transformed);
    }

    return result;
}

ViewVertex Pipeline::intersection(const ViewVertex& a, const ViewVertex& b, double plane){
    double dA = -a.position.z;
    double dB = -b.position.z;
    double t = (plane - dA) / (dB - dA);

    ViewVertex result;
    result.position = a.position + (b.position - a.position) * t;
    result.position.z = -plane;
    result.brightness = a.brightness + (b.brightness - a.brightness) * t;

    return result;
}

//прост проверка на нахождение в поле зрения камеры
bool Pipeline::clipSegment(ViewVertex& a, ViewVertex& b) const{
    if (-a.position.z < NEAR_PLANE && -b.position.z < NEAR_PLANE)
        return false;
    if (-a.position.z > FAR_PLANE && -b.position.z > FAR_PLANE)
        return false;

    if (-a.position.z < NEAR_PLANE)
        a = intersection(a, b, NEAR_PLANE);
    if (-b.position.z < NEAR_PLANE)
        b = intersection(a, b, NEAR_PLANE);

    if (-a.position.z > FAR_PLANE)
        a = intersection(a, b, FAR_PLANE);
    if (-b.position.z > FAR_PLANE)
        b = intersection(a, b, FAR_PLANE);

    return true;
}

std::vector<ViewVertex> Pipeline::clipPolygon(const std::vector<ViewVertex>& polygon, double plane, bool isNear){
    std::vector<ViewVertex> result;

    if (polygon.empty())
        return result;

    ViewVertex a = polygon.back();

    for (const ViewVertex& b : polygon) {
        double dA = -a.position.z;
        double dB = -b.position.z;

        bool insideA = isNear ? dA >= plane : dA <= plane;
        bool insideB = isNear ? dB >= plane : dB <= plane;

        if (insideA != insideB && dA != plane && dB != plane)
            result.push_back(intersection(a, b, plane));

        if (insideB)
            result.push_back(b);

        a = b;
    }

    return result;
}

std::vector<ViewTriangle> Pipeline::clipTriangle(const ViewVertex& a, const ViewVertex& b, const ViewVertex& c) const{
    std::vector<ViewVertex> polygon = {a, b, c};

    polygon = clipPolygon(polygon, NEAR_PLANE, true);
    polygon = clipPolygon(polygon, FAR_PLANE, false);

    std::vector<ViewTriangle> result;

    for (std::size_t i = 1; i + 1 < polygon.size(); ++i) {
        Vec3 ab = polygon[i].position - polygon[0].position;
        Vec3 ac = polygon[i + 1].position - polygon[0].position;

        Vec3 normal = ab.cross(ac);

        if (normal.dot(normal) > 0.0)
            result.push_back({polygon[0], polygon[i], polygon[i + 1]});
    }

    return result;
}

bool Pipeline::projectVertex(const ViewVertex& vertex, ScreenVertex& screen) const{
    double distance = -vertex.position.z;

    if (distance < NEAR_PLANE || distance > FAR_PLANE)
        return false;

    Vec4 clip = projectionMatrix * Vec4::makePoint(vertex.position);

    if (clip.w <= 0.0)
        return false;

    double invW = 1.0 / clip.w;

    screen.x = (clip.x * invW + 1.0) * width / 2.0;
    screen.y = (1.0 - clip.y * invW) * height / 2.0;

    screen.depth = (clip.z * invW + 1.0) / 2.0;
    if (screen.depth < 0.0) {
        screen.depth = 0.0;
    }
    else if (screen.depth > 1.0) {
        screen.depth = 1.0;
    }
    
    screen.invW = invW;
    screen.brightness = vertex.brightness;

    return true;
}