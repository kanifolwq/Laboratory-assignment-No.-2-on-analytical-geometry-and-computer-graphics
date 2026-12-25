#include "Frame.h"

#include <algorithm>
#include <limits>

Frame::Frame(int w, int h): width(w), height(h){
    if (w <= 0 || h <= 0)
        return;

    std::size_t count = static_cast<std::size_t>(w) * h;

    colorBuffer.resize(count);
    depthBuffer.resize(count);

    clear({0, 0, 0});
}

bool Frame::inBounds(int x, int y) const{
    return x >= 0 && x < width &&
           y >= 0 && y < height;
}

std::size_t Frame::index(int x, int y) const{
    return static_cast<std::size_t>(y) * width + x;
}

void Frame::clear(Color background){
    int i;
    for (i = 0; i < width*height; i++){
        colorBuffer[i] = background;
        depthBuffer[i] = std::numeric_limits<double>::infinity();
    }
}

void Frame::setPixel(int x, int y, Color color){
    if (!inBounds(x, y))
        return;

    colorBuffer[index(x, y)] = color;
}

void Frame::putPixelIfCloser(int x, int y, double depth, Color color){
    if (!inBounds(x, y))
        return;

    if (depth < depthBuffer[index(x, y)]) {
        depthBuffer[index(x, y)] = depth;
        colorBuffer[index(x, y)] = color;
    }
}
