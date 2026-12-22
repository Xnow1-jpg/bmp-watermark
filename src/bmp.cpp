#include "bmp.h"
#include <stdexcept>
#include <fstream>
#include <limits>
#include <cstddef>

uint32_t readNumber(const unsigned char* bytes, int count) {
    uint32_t number = 0;

    for (int i = 0; i < count; i++) {
        number |= uint32_t(bytes[i]) << (i * 8);
    }

    return number;
}

void writeNumber(unsigned char* bytes, int count, uint32_t number) {
    for (int i = 0; i < count; i++) {
        bytes[i] = number & 255;
        number >>= 8;
    }
}

int BMPImage::getWidth() const {
    return width;
}

int BMPImage::getHeight() const {
    return height;
}

Pixel& BMPImage::getPixel(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Wrong coordinates");
    }

    std::size_t index = std::size_t(y) * width + x;
    return pixels[index];
}

const Pixel& BMPImage::getPixel(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Wrong coordinates");
    }

    std::size_t index = std::size_t(y) * width + x;
    return pixels[index];
}

void BMPImage::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Cannot open file");
    }

    unsigned char header[54];

    if (!file.read(reinterpret_cast<char*>(header), 54)) {
        throw std::runtime_error("Cannot read header");
    }

    if (header[0] != 'B' || header[1] != 'M') {
        throw std::runtime_error("Not a BMP file");
    }

    uint32_t offset = readNumber(header + 10, 4);
    uint32_t headerSize = readNumber(header + 14, 4);
    uint32_t bmpWidth = readNumber(header + 18, 4);
    uint32_t bmpHeight = readNumber(header + 22, 4);
    uint32_t planes = readNumber(header + 26, 2);
    uint32_t bitDepth = readNumber(header + 28, 2);
    uint32_t compression = readNumber(header + 30, 4);

    if (headerSize != 40 || planes != 1 ||
        bitDepth != 24 || compression != 0) {
        throw std::runtime_error("Unsupported BMP format");
    }

    if (bmpWidth == 0 || bmpHeight == 0 ||
        bmpWidth > std::numeric_limits<int>::max() ||
        bmpHeight > std::numeric_limits<int>::max()) {
        throw std::runtime_error("Invalid image size");
    }

    int newWidth = bmpWidth;
    int newHeight = bmpHeight;

    uint64_t rowBytes = uint64_t(newWidth) * 3;

    int padding = 0;

    while ((rowBytes + padding) % 4 != 0) {
        padding++;
    }

    file.seekg(0, std::ios::end);
    std::streamoff fileSize = file.tellg();

    uint64_t dataSize = (rowBytes + padding) * newHeight;

    if (offset < 54 || fileSize < 0 ||
        offset + dataSize > uint64_t(fileSize)) {
        throw std::runtime_error("Invalid BMP data");
    }

    std::vector<Pixel> newPixels;
    uint64_t pixelCount = uint64_t(newWidth) * newHeight;

    if (pixelCount > newPixels.max_size()) {
        throw std::runtime_error("Image is too large");
    }

    newPixels.resize(pixelCount);

    file.seekg(offset, std::ios::beg);

    for (int y = newHeight - 1; y >= 0; y--) {
        for (int x = 0; x < newWidth; x++) {
            unsigned char color[3];

            if (!file.read(reinterpret_cast<char*>(color), 3)) {
                throw std::runtime_error("Cannot read pixel");
            }

            std::size_t index = std::size_t(y) * newWidth + x;

            newPixels[index].blue = color[0];
            newPixels[index].green = color[1];
            newPixels[index].red = color[2];
        }

        file.ignore(padding);

        if (file.gcount() != padding) {
            throw std::runtime_error("Cannot read padding");
        }
    }

    width = newWidth;
    height = newHeight;
    pixels.swap(newPixels);
}

void BMPImage::save(const std::string& filename) const {
    if (width <= 0 || height <= 0 || pixels.empty()) {
        throw std::runtime_error("Empty image");
    }

    uint64_t rowBytes = uint64_t(width) * 3;

    int padding = 0;

    while ((rowBytes + padding) % 4 != 0) {
        padding++;
    }

    uint64_t dataSize = (rowBytes + padding) * height;
    uint64_t fileSize = 54 + dataSize;

    if (fileSize > std::numeric_limits<uint32_t>::max()) {
        throw std::runtime_error("File is too large");
    }

    unsigned char header[54] = {};

    header[0] = 'B';
    header[1] = 'M';

    writeNumber(header + 2, 4, fileSize);
    writeNumber(header + 10, 4, 54);
    writeNumber(header + 14, 4, 40);
    writeNumber(header + 18, 4, width);
    writeNumber(header + 22, 4, height);
    writeNumber(header + 26, 2, 1);
    writeNumber(header + 28, 2, 24);
    writeNumber(header + 30, 4, 0);
    writeNumber(header + 34, 4, dataSize);

    std::ofstream file(filename, std::ios::binary);

    if (!file) {
        throw std::runtime_error("Cannot open file");
    }

    file.write(reinterpret_cast<char*>(header), 54);

    if (!file) {
        throw std::runtime_error("Cannot write header");
    }

    char paddingBytes[3] = {};

    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            const Pixel& pixel = getPixel(x, y);

            unsigned char color[3] = {
                pixel.blue,
                pixel.green,
                pixel.red
            };

            file.write(reinterpret_cast<char*>(color), 3);
        }

        file.write(paddingBytes, padding);

        if (!file) {
            throw std::runtime_error("Cannot write pixels");
        }
    }

    file.close();

    if (!file) {
        throw std::runtime_error("Cannot close file");
    }
}