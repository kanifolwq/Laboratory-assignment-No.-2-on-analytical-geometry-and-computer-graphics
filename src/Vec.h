#pragma once

class Vec3 {
public:
    double x;
    double y;
    double z;

    Vec3();
    Vec3(double x, double y, double z);

    Vec3 operator+(const Vec3& v) const;
    Vec3 operator-(const Vec3& v) const;
    Vec3 operator*(double k) const;
    Vec3 operator/(double k) const;

    double dot(const Vec3& v) const;
    Vec3 cross(const Vec3& v) const;

    double length() const;
    Vec3 normalize() const;
};

class Vec4 {
public:
    double x;
    double y;
    double z;
    double w;

    Vec4();
    Vec4(double x, double y, double z, double w);

    static Vec4 makePoint(const Vec3& v);
    static Vec4 makeDirection(const Vec3& v);
};