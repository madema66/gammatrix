#pragma once
#include "pixel_canvas.h"
#include <vector>

struct RGBColor {
  float r;
  float g;
  float b;
};

struct Body {
  int id;
  float x;
  float y;
  float delta_x;
  float delta_y;
  float mass;
  float volume;
  float radius;

  RGBColor color;
  int hasCollidedWith;
  bool isSun;

  void initRandom(int bodyId);
};

std::vector<Body> initBodies(int numberOfBodies);
void drawBodies(std::vector<Body> &bodies, PixelCanvas &canvas, float zoom,
                bool disableBodyZoom);
void calculateMovements(std::vector<Body> &bodies);
// void checkCollisions(std::vector<Body> &bodies);
