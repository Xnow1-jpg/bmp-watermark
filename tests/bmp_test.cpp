#include "bmp.h"
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 3) {
        return 1;
    }

    BMPImage image;
    image.load(argv[1]);

    if (image.getWidth() != 3 || image.getHeight() != 2) {
        std::cerr << "Invalid image size\n";
        return 1;
    }

    Pixel pixel = image.getPixel(0, 0);

    if (pixel.red != 255 || pixel.green != 0 || pixel.blue != 0) {
        std::cerr << "Invalid pixel color\n";
        return 1;
    }

    image.save(argv[2]);

    BMPImage copy;
    copy.load(argv[2]);

    if (copy.getWidth() != image.getWidth() ||
        copy.getHeight() != image.getHeight()) {
        return 1;
    }

    for (int y = 0; y < image.getHeight(); y++) {
        for (int x = 0; x < image.getWidth(); x++) {
            Pixel first = image.getPixel(x, y);
            Pixel second = copy.getPixel(x, y);

            if (first.red != second.red ||
                first.green != second.green ||
                first.blue != second.blue) {
                std::cerr << "Pixels are different\n";
                return 1;
            }
        }
    }

    std::cout << "BMP test passed\n";

    return 0;
}