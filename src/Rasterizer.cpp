#include "Rasterizer.h"
#include <algorithm>
#include <cmath>

//определяем с какой стороны от прямой находиться точка
double Rasterizer::edge(const ScreenVertex& a, const ScreenVertex& b, double x, double y){
    return (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
}

void Rasterizer::drawTriangle(Frame& frame, const ScreenVertex& a, const ScreenVertex& b, const ScreenVertex& c, Color color) {
    const double EPS = 1e-9;
    double area = edge(a, b, c.x, c.y);
    if (std::abs(area) < EPS) return;

    //ищем макс с нулем чтоб не вышло за грани
    int xMin = std::max(0, int(std::floor(std::min({a.x, b.x, c.x}))));
    int yMin = std::max(0, int(std::floor(std::min({a.y, b.y, c.y}))));
    int xMax = std::min(frame.getWidth() - 1, int(std::ceil(std::max({a.x, b.x, c.x}))));
    int yMax = std::min(frame.getHeight() - 1, int(std::ceil(std::max({a.y, b.y, c.y}))));

    for (int y = yMin; y <= yMax; ++y) {
        for (int x = xMin; x <= xMax; ++x) {
            double px = x + 0.5;
            double py = y + 0.5;
            double wa = edge(b, c, px, py) / area;
            double wb = edge(c, a, px, py) / area;
            double wc = edge(a, b, px, py) / area;

            if (wa < -EPS || wb < -EPS || wc < -EPS) continue;

            double depth = wa * a.depth + wb * b.depth + wc * c.depth;
            frame.putPixelIfCloser(x, y, depth, color);
        }
    }
}
