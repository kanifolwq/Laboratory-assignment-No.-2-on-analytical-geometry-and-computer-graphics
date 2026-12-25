#pragma once

#include <cmath>

const int IMAGE_WIDTH = 640;
const int IMAGE_HEIGHT = 640;

const double FOV = 60.0;
const double CAMERA_DISTANCE = 5.0;

//ближняя и дальяя плоскость отсечения камеры
const double NEAR_PLANE = 0.1;
const double FAR_PLANE = 100.0;

const int FRAME_COUNT = 120;
const int FPS = 30;

//повороты в секунду
const int ROTATIONS = 1;

const double PI = std::acos(-1.0);