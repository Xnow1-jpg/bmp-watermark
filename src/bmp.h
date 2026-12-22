#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct Pixel {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

class BMPImage {
private:
    int width = 0;
    int height = 0;
    std::vector<Pixel> pixels;

public:
    void load(const std::string& filename);
    void save(const std::string& filename) const;

    int getWidth() const;
    int getHeight() const;

    Pixel& getPixel(int x, int y);
    const Pixel& getPixel(int x, int y) const;
};