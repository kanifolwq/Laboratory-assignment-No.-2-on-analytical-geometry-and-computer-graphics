#pragma once

#include "Vec.h"
#include "Frame.h"

#include <vector>
#include <cstddef>

struct Vertex {
    Vec3 position;
    Vec3 normal{};
};

struct Edge {
    std::size_t a;
    std::size_t b;
};

struct Triangle {
    std::size_t a;
    std::size_t b;
    std::size_t c;
    Color color;
};

//режим освещения
enum class NormalMode {
    Face,
    Vertex
};

class Mesh {
private:
    std::vector<Vertex> vertices;
    std::vector<Edge> edges;
    std::vector<Triangle> triangles;
    
    NormalMode normalMode = NormalMode::Face;

    void addQuad(std::size_t a, std::size_t b, std::size_t c, std::size_t d, Color color);
public:
    static Mesh createCube();

    static Mesh createTorus(
        double R,
        double r,
        int nu,
        int nv
    );

    const std::vector<Vertex>& getVertices() const{
        return vertices;
    }

    const std::vector<Edge>& getEdges() const {
        return edges;
    }

    const std::vector<Triangle>& getTriangles() const {
        return triangles;
    }

    NormalMode getNormalMode() const {
        return normalMode;
    }
};