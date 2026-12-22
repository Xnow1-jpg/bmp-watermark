#include "watermark.h"
#include <stdexcept>

void applyWatermark(BMPImage& original, const BMPImage& mark) {
    if (original.getWidth() <= 0 || original.getHeight() <= 0 ||
        mark.getWidth() <= 0 || mark.getHeight() <= 0) {
        throw std::runtime_error("Empty image");
    }

    if (mark.getWidth() > original.getWidth() ||
        mark.getHeight() > original.getHeight()) {
        throw std::runtime_error("Watermark is too large");
    }

    int offsetX = original.getWidth() - mark.getWidth();
    int offsetY = original.getHeight() - mark.getHeight();

    for (int y = 0; y < mark.getHeight(); ++y) {
        for (int x = 0; x < mark.getWidth(); ++x) {
            Pixel& pixel = original.getPixel(x + offsetX, y + offsetY);
            const Pixel& markPixel = mark.getPixel(x, y);

            pixel.red = (pixel.red + markPixel.red) / 2;
            pixel.green = (pixel.green + markPixel.green) / 2;
            pixel.blue = (pixel.blue + markPixel.blue) / 2;
        }
    }
}