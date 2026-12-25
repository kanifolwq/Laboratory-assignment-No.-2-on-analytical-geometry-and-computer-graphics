#pragma once

#include "Vec.h"

class Mat4 {
private:
    double m[4][4]{};

public:
    Mat4() = default;

    static Mat4 identity(); //единичная

    static Mat4 rotationY(double angle);

    static Mat4 makeView(double distance);

    static Mat4 perspective(double fovY, double widthSlashHeight, double nearPlane, double farPlane); //aspect = w/h

    Mat4 operator*(const Mat4& other) const;

    Vec4 operator*(const Vec4& v) const;
};