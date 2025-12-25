#include "pixel_canvas.h"
#include <algorithm>
#include <cmath>
#include <stdlib.h>

void PixelCanvas::Init(int w, int h) {
  width = w;
  height = h;
  pixels.resize(width * height);
  Clear(IM_COL32(0, 0, 0, 255)); // Black background

  // Create OpenGL texture
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  // Upload initial data
  UpdateTexture();
}

void PixelCanvas::Clear(ImU32 color) {
  std::fill(pixels.begin(), pixels.end(), color);
}

void PixelCanvas::SetPixel(int x, int y, ImU32 color) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    pixels[y * width + x] = color;
  }
}

// Bresenham's line algorithm
void PixelCanvas::DrawLine(int x0, int y0, int x1, int y1, ImU32 color) {
  int dx = abs(x1 - x0);
  int dy = -abs(y1 - y0);
  int sx = x0 < x1 ? 1 : -1;
  int sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;

  while (true) {
    SetPixel(x0, y0, color);
    if (x0 == x1 && y0 == y1)
      break;
    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}
// Midpoint circle algorithm (Filled)
void PixelCanvas::DrawCircle(int cx, int cy, int radius, ImU32 color) {
  int x = radius;
  int y = 0;
  int err = 0;

  while (x >= y) {
    // Draw horizontal lines to fill the circle
    for (int i = cx - x; i <= cx + x; ++i) {
      SetPixel(i, cy + y, color);
      SetPixel(i, cy - y, color);
    }
    for (int i = cx - y; i <= cx + y; ++i) {
      SetPixel(i, cy + x, color);
      SetPixel(i, cy - x, color);
    }

    if (err <= 0) {
      y += 1;
      err += 2 * y + 1;
    }

    if (err > 0) {
      x -= 1;
      err -= 2 * x + 1;
    }
  }
}

void PixelCanvas::UpdateTexture() {
  glBindTexture(GL_TEXTURE_2D, textureId);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, pixels.data());
}
