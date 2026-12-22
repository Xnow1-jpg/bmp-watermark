#include "bmp.h"
#include <stdexcept>

int BMPImage::getWidth() const {
    return width;
}

int BMPImage::getHeight() const {
    return height;
}

Pixel& BMPImage::getPixel(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Invalid pixel coordinates");
    }

    return pixels[y * width + x];
}

const Pixel& BMPImage::getPixel(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Invalid pixel coordinates");
    }

    return pixels[y * width + x];
}