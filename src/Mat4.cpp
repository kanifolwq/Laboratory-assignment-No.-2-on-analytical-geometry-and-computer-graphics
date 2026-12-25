#include "Mat4.h"
#include <cmath>

Mat4 Mat4::identity() {
    Mat4 result;

    for (int i = 0; i < 4; i++) {
        result.m[i][i] = 1.0;
    }

    return result;
}

Mat4 Mat4::rotationY(double angle) {
    Mat4 result = identity();

    result.m[0][0] = std::cos(angle);
    result.m[0][2] = std::sin(angle);

    result.m[2][0] = - std::sin(angle);
    result.m[2][2] = std::cos(angle);

    return result;
}

Mat4 Mat4::makeView(double distance) {
    Mat4 result = identity();

    result.m[2][3] = -distance;

    return result;
}

Mat4 Mat4::perspective(double fovY, double widthSlashHeight, double nearPlane, double farPlane) {
    Mat4 result;
    double f = 1.0 / std::tan(fovY / 2.0);

    result.m[0][0] = f / widthSlashHeight;
    result.m[1][1] = f;
    result.m[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.m[2][3] = -(2.0 * farPlane * nearPlane) / (farPlane - nearPlane);
    result.m[3][2] = -1.0;

    return result;
}

//мат на мат
Mat4 Mat4::operator*(const Mat4& other) const {
    Mat4 result;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                result.m[i][j] += m[i][k] * other.m[k][j];
            }
        }
    }

    return result;
}

//мат на век
Vec4 Mat4::operator*(const Vec4& v) const {
    Vec4 result;
    result.x = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w;
    result.y = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w;
    result.z = m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w;
    result.w = m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w;

    return result;
}