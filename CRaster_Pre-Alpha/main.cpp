#include <iostream>
#include "Bitmap/Bitmap.h"
#include "Writers/BitmapWriter.h"

constexpr int WIDTH = 1024;
constexpr int HEIGHT = 1024;
const std::string FILENAME = "image.bmp";

int main()
{
    Pixel green = {0,255,0};
    Pixel red = {255,0,0};
    Pixel blue = {0,0,255};
    Pixel yellow = {255,255,0};
    Pixel black = {0,0,0};
    Pixel white = {255,255,255};
    Pixel gray = {128,128,128};
    Pixel cyan = {0,255,255};
    Pixel windows_blue = {0,120,215};



    Bitmap bitmap(WIDTH,HEIGHT);

    for (int y = 0; y < HEIGHT / 2; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            bitmap.setPixel(x, y, white);
        }
    }

    for (int y = HEIGHT / 2; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            bitmap.setPixel(x, y, red);
        }
    }

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x <= y && x <=WIDTH/2 && x <= HEIGHT - y; x++)
        {
            bitmap.setPixel(x, y, blue);
        }
    }

    
    
    BitmapWriter bitmapWriter;
    bitmapWriter.save(bitmap, FILENAME);
    return 0;
}