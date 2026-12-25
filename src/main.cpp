#include <iostream>

#include "Config.h"
#include "Mat4.h"

void printVec(const Vec4& v)
{
    std::cout << v.x << " "
              << v.y << " "
              << v.z << " "
              << v.w << "\n";
}

int main()
{
    double aspect =
        static_cast<double>(IMAGE_WIDTH)
        / IMAGE_HEIGHT;

    double fovY = FOV * PI / 180.0;

    Mat4 modelMatrix =
        Mat4::rotationY(PI / 2.0);

    Mat4 viewMatrix =
        Mat4::makeView(CAMERA_DISTANCE);

    Mat4 projectionMatrix =
        Mat4::perspective(
            fovY,
            aspect,
            NEAR_PLANE,
            FAR_PLANE
        );

    Vec4 point = Vec4::makePoint({1, 1, 1});

    Vec4 world = modelMatrix * point;

    Vec4 view = viewMatrix * world;

    Vec4 clip = projectionMatrix * view;

    std::cout << "World: ";
    printVec(world);

    std::cout << "View: ";
    printVec(view);

    std::cout << "Clip: ";
    printVec(clip);

    Mat4 mvp =
        projectionMatrix * viewMatrix * modelMatrix;

    std::cout << "MVP: ";
    printVec(mvp * point);

    if (clip.w > 0.0) {

        std::cout << "NDC: "
                  << clip.x / clip.w << " "
                  << clip.y / clip.w << " "
                  << clip.z / clip.w << "\n";
    }

    return 0;
}