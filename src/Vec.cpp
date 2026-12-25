#include "Vec.h"
#include <cmath>

Vec3::Vec3() {x = 0; y = 0; z = 0;}

Vec3::Vec3(double x, double y, double z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

Vec3 Vec3::operator+(const Vec3& v) const {
    return Vec3(x + v.x, y + v.y, z + v.z);
}

Vec3 Vec3::operator-(const Vec3& v) const {
    return Vec3(x - v.x, y - v.y, z - v.z);
}

Vec3 Vec3::operator*(double k) const {
    return Vec3(x * k, y * k, z * k);
}

Vec3 Vec3::operator/(double k) const {
    return Vec3(x / k, y / k, z / k);
}

//скалярное
double Vec3::dot(const Vec3& v) const {
    return x * v.x + y * v.y + z * v.z;
}

//векторное
Vec3 Vec3::cross(const Vec3& v) const {
    return Vec3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
}

double Vec3::length() const {
    return std::sqrt(x * x + y * y + z * z);
}

Vec3 Vec3::normalize() const {
    double len = length();

    if (len == 0) {
        return Vec3();
    }

    return *this / len;
}

Vec4::Vec4() {x = 0; y = 0; z = 0; w = 0;}

Vec4::Vec4(double x, double y, double z, double w) {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

Vec4 Vec4::makePoint(const Vec3& v) {
    return Vec4(v.x, v.y, v.z, 1.0);
}

Vec4 Vec4::makeDirection(const Vec3& v) {
    return Vec4(v.x, v.y, v.z, 0.0);
}