#pragma once
#include <vector>

struct PhysicsBody {
  float x;
  float y;
  float mass;
  float radius;
  int collidesWith;
  int id;
};

struct Vector2 {
  float x;
  float y;
};

struct PhysicsCalculationResult {
  std::vector<Vector2> gravitationalForces;
  std::vector<PhysicsBody> collidingBodies;
};

PhysicsCalculationResult runPhysics(std::vector<PhysicsBody> &bodies);

float calculateRadiusFromMass(float mass);