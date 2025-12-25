#pragma once
#include <vector>

struct PhysicsBody {
  float x;
  float y;
  float mass;
};

struct Vector2 {
  float x;
  float y;
};

std::vector<Vector2>
computeGravitationalForces(const std::vector<PhysicsBody> &bodies);
