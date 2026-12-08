#pragma once
#include <string>
#include <cstdint>
#include "../Bitmap/Bitmap.h"

class BitmapWriter
{
    public:
        static void save(const Bitmap& bitmap, const std::string& fileName);

    private:
        #pragma pack(push, 1)
        struct BitmapFileHeader{
            std::uint16_t type;
            std::uint32_t fileSize;
            std::uint16_t reserved1;
            std::uint16_t reserved2;
            std::uint32_t dataOffset;

        };
        struct BitmapInfoHeader{
            std::uint32_t headerSize;
            std::int32_t width;
            std::int32_t height;
            std::uint16_t planes;
            std::uint16_t bitCount;
            std::uint32_t compression;
            std::uint32_t imageSize;
            std::int32_t xPixelsPerMeter;
            std::int32_t yPixelsPerMeter;
            std::uint32_t colorsUsed;
            std::uint32_t colorsImportant;
        };
        #pragma pack(pop)
};
