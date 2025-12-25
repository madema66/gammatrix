#pragma once

#include "imgui.h"
#include <vector>
#include <GLFW/glfw3.h>

struct PixelCanvas {
    std::vector<uint32_t> pixels;
    GLuint textureId = 0;
    int width = 0;
    int height = 0;

    void Init(int w, int h);
    void Clear(ImU32 color);
    void SetPixel(int x, int y, ImU32 color);
    void DrawLine(int x0, int y0, int x1, int y1, ImU32 color);
    void DrawCircle(int cx, int cy, int radius, ImU32 color);
    void UpdateTexture();
};
