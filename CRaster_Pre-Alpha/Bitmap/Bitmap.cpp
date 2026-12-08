#include "../Bitmap/Bitmap.h"
#include <limits>
#include <stdexcept>

Bitmap::Bitmap(std::size_t width, std::size_t height)
    : width(width), height(height), pixels(calculatePixelCount(width, height)) 
{
    
}

std::size_t Bitmap::calculatePixelCount(std::size_t width, std::size_t height){
    if (width == 0 || height == 0)
    {
        throw std::invalid_argument("Invalid resolution!");
    }
    if (width > (std::numeric_limits<std::size_t>::max() / height))
    {
        throw std::length_error("Bitmap dimensions are too large!");
    }
    return width*height;
}

void Bitmap::setPixel(std::size_t x, std::size_t y, const Pixel& pixel)
{
    if (x >= width || y >= height)
    {
        throw std::out_of_range("Coordinates out of range!");
    }

    std::size_t index = y * width + x;
    pixels[index] = pixel;

}

Pixel Bitmap::getPixel(std::size_t x, std::size_t y) const
{
    if (x >= width || y >= height)
    {
        throw std::out_of_range("Coordinates out of range!");
    }
    std::size_t index = y * width + x;
    return pixels[index];
}

std::size_t Bitmap::getWidth() const
{
    return width;
}

std::size_t Bitmap::getHeight() const
{
    return height;
}