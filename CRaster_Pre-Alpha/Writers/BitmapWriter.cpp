#include "BitmapWriter.h"
#include <fstream>
#include <stdexcept>
#include <limits>
#include <array>

constexpr std::uint32_t FILE_HEADER_SIZE = 14;
constexpr std::uint32_t INFO_HEADER_SIZE = 40;
constexpr std::uint32_t PIXEL_DATA_OFFSET = FILE_HEADER_SIZE + INFO_HEADER_SIZE;



void BitmapWriter::save(const Bitmap& bitmap, const std::string& fileName)
{


    // Getting the size of the bitmap
    std::size_t width = bitmap.getWidth();
    std::size_t height = bitmap.getHeight();

    // Individual size property overflow check
    if (width > static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()) || height > static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
    {
        throw std::length_error("Bitmap dimensions exceed BMP limits!");
    }

    // width overflow check before calculating row size and padding 
    if (width > std::numeric_limits<std::size_t>::max() / 3)
    {
        throw std::length_error("Invalid width!");
    } 
    // Convert dimensions to BMP-compatible types
    std::int32_t bmpWidth = static_cast<std::int32_t>(width);
    std::int32_t bmpHeight = static_cast<std::int32_t>(height);

    // metadata calculation
    std::size_t rowSize = width*3;
    std::size_t padding = (4-(rowSize%4))%4;

    // rowSize overflow check
    if (rowSize > (std::numeric_limits<std::size_t>::max() - padding)){
        throw std::length_error("Invalid Row Size!");
    }

    // Calculation of the paddedRow
    std::size_t paddedRow = rowSize + padding;

    // Check for multiplication overflow before calculating image size
    if ((paddedRow) > (std::numeric_limits<std::size_t>::max() / height))
    {
        throw std::length_error("Invalid Row Size with padding!");
    }

    // Calculation of the image size
    std::size_t imageSize = (paddedRow) * height;

    // image size overflow check
    if (imageSize > std::numeric_limits<std::uint32_t>::max() - PIXEL_DATA_OFFSET){
        throw std::length_error("Invalid image size!");
    }
    
    // Declaration of headers
    BitmapFileHeader fileHeader{
        0x4D42,
        static_cast<std::uint32_t>(imageSize+PIXEL_DATA_OFFSET),
        0,
        0,
        PIXEL_DATA_OFFSET
    };
    BitmapInfoHeader infoHeader{
        INFO_HEADER_SIZE,
        bmpWidth,
        bmpHeight,
        1,
        24,
        0,
        static_cast<std::uint32_t>(imageSize)
    };

    // Check whether the structures have the correct size
    static_assert(sizeof(BitmapFileHeader) == 14);
    static_assert(sizeof(BitmapInfoHeader) == 40);

    // File initialization 
    std::ofstream file(fileName, std::ios::binary);
    if (!file.is_open()){
        throw std::runtime_error("Error opening the file!");
    }

    // Headers insertion
    file.write(reinterpret_cast<const char*>(&fileHeader), sizeof(BitmapFileHeader));
    file.write(reinterpret_cast<const char*>(&infoHeader), sizeof(BitmapInfoHeader));
    if (!file)
    {
        throw std::runtime_error("Error writing BMP headers!");
    }

    // Empty array for padding
    std::array<char, 3> paddingBytes{};

    // Image data insertion
    for (std::size_t y = height; y-- > 0;)
    {
        for (std::size_t x = 0; x < width; ++x)
        {
            Pixel pixel = bitmap.getPixel(x, y);
            // Reverse order: RGB -> BGR for bmp
            std::array<std::uint8_t, 3> pixelData{
                pixel.blueChannel,
                pixel.greenChannel,
                pixel.redChannel
            };
            file.write(reinterpret_cast<const char*>(pixelData.data()), pixelData.size());
        }
        // Write row padding
        if (padding > 0){
            file.write(reinterpret_cast<const char*>(paddingBytes.data()), padding);
        }
    }

    // Check whether pixel data was written successfully
    if (!file) {
    throw std::runtime_error("Error writing BMP pixel data!");
    }
    file.close();   // End of file saving
    if (!file) {
    throw std::runtime_error("Error writing BMP pixel data!");
    }

}

