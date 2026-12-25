#include "Frame.h"
#include <fstream>

bool Frame::savePPM(const std::string& filename) const{
    if (width <= 0 || height <= 0){
        return false;
    }

    if (colorBuffer.size() != static_cast<std::size_t>(width) * height){
        return false;
    }

    std::ofstream file(filename, std::ios::binary);

    if (!file){
        return false;
    }

    //заголовочное добро: P6 - формат PPM, 255 - макс знач RGB
    file << "P6\n";
    file << width << " " << height << "\n";
    file << "255\n";

    int i;
    for (i = 0; i < colorBuffer.size(); i++){
        file.put(colorBuffer[i].r);
        file.put(colorBuffer[i].g);
        file.put(colorBuffer[i].b);
    }

    file.close();

    return !file.fail();
}