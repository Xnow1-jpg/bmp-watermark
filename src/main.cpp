#include "bmp.h"
#include "watermark.h"
#include <iostream>
#include <exception>

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <original.bmp> <watermark.bmp> <result.bmp>\n";
        return 1;
    }

    try {
        BMPImage original;
        BMPImage mark;

        original.load(argv[1]);
        mark.load(argv[2]);

        applyWatermark(original, mark);

        original.save(argv[3]);

        std::cout << "Result saved to " << argv[3] << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}