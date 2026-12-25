#pragma once
#include "Pipeline.h"

class Rasterizer {
private:
    static double edge(const ScreenVertex& a, const ScreenVertex& b, double x, double y);

public:
    static void drawTriangle(Frame& frame, const ScreenVertex& a, const ScreenVertex& b, const ScreenVertex& c, Color color);
};
