#include "Line.h"

void drawLine(Frame& frame, int x1, int y1, int x2, int y2, Color color) {
    int deltaX = abs(x2 - x1);
    int deltaY = abs(y2 - y1);
    int stepX = (x2 > x1) - (x2 < x1);
    int stepY = (y2 > y1) - (y2 < y1);

    bool steep = deltaY > deltaX;
    int majorDelta = steep ? deltaY : deltaX;
    int minorDelta = steep ? deltaX : deltaY;
    int decision = 2 * minorDelta - majorDelta;

    int step = 0;
    int currx = x1;
    int curry = y1;
    for (; step <= majorDelta; ++step) {
        frame.setPixel(currx, curry, color);
        if (step == majorDelta) {
            break;
        }

        if (decision >= 0) {
            if (steep) {
                currx += stepX;
            } else {
                curry += stepY;
            }
            decision -= 2 * majorDelta;
        }

        if (steep) {
            curry += stepY;
        } else {
            currx += stepX;
        }
        decision += 2 * minorDelta;
    }
}