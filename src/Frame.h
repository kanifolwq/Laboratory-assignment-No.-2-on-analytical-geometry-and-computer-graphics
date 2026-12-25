#pragma once

#include <vector>
#include <string>
#include <cstddef>

struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

class Frame {
private:
    int width;
    int height;

    bool inBounds(int x, int y) const;

public:
    std::vector<Color> colorBuffer;
    std::vector<double> depthBuffer;

    std::size_t index(int x, int y) const;
    
    Frame(int width, int height); //решил обойтись без деструктора тк std::vector уже имеет эдакий

    int getWidth() const;
    int getHeight() const;

    void clear(Color background);

    void setPixel(int x, int y, Color color);

    void putPixelIfCloser(int x, int y, double depth, Color color);

    bool savePPM(const std::string& filename) const;
};
