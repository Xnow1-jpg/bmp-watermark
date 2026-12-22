#include "bmp.h"
#include "watermark.h"
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 4) {
        return 1;
    }

    BMPImage original;
    BMPImage mark;
    BMPImage expected;

    original.load(argv[1]);
    mark.load(argv[2]);
    expected.load(argv[3]);

    applyWatermark(original, mark);

    if (original.getWidth() != expected.getWidth() ||
        original.getHeight() != expected.getHeight()) {
        return 1;
    }

    for (int y = 0; y < original.getHeight(); ++y) {
        for (int x = 0; x < original.getWidth(); ++x) {
            Pixel first = original.getPixel(x, y);
            Pixel second = expected.getPixel(x, y);

            if (first.red != second.red ||
                first.green != second.green ||
                first.blue != second.blue) {
                std::cerr << "Unexpected pixel color\n";
                return 1;
            }
        }
    }

    try {
        applyWatermark(mark, original);

        std::cerr << "Expected an error for a large watermark\n";
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "Size validation passed\n";
    }

    std::cout << "Watermark test passed\n";

    return 0;
}