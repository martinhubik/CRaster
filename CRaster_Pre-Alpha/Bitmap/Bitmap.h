#pragma once
#include <vector>
#include <cstddef>
#include "../Data/Pixel.h"

class Bitmap{
    public:
        Bitmap(std::size_t width, std::size_t height);
        void setPixel(std::size_t x, std::size_t y, const Pixel& pixel);
        Pixel getPixel(std::size_t x, std::size_t y) const;
        std::size_t getWidth() const;
        std::size_t getHeight() const;

    private:
        std::size_t width{};
        std::size_t height{};
        std::vector<Pixel> pixels;
        static std::size_t calculatePixelCount(std::size_t width, std::size_t height);
};