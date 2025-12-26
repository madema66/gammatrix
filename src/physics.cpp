#include "physics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

#define M_PI 3.14159265358979323846 /* pi */

#include <omp.h>

// Gravitational constant styled for pixel coordinates (Solar Mass 2e30 vs Pixel
// Distances)
const double G = 6.67430e-11;

float calculateGravitationalForce(const PhysicsBody &b1, const PhysicsBody &b2,
                                  float dist, float distSq) {

  // Prevent division by zero and limit extreme forces at close range
  if (dist < 1.0f)
    dist = 1.0f;
  if (distSq < 1.0f)
    distSq = 1.0f;

  return (float)((G * b1.mass * b2.mass) / distSq);
}

bool doesCollide(const PhysicsBody &b1, const PhysicsBody &b2, float distance) {
  const float HITBOX = 2;

  return ((b1.radius + b2.radius) * HITBOX) >= distance;
}

PhysicsCalculationResult runPhysics(std::vector<PhysicsBody> &bodies) {
  std::vector<Vector2> forces(bodies.size(), {0.0f, 0.0f});
  std::vector<PhysicsBody> collidingBodies;
  const int n = static_cast<int>(bodies.size());

// Parallelize over bodies - each thread computes forces on its assigned bodies
#pragma omp parallel for schedule(dynamic, 16)
  for (int i = 0; i < n; ++i) {
    PhysicsBody &b1 = bodies[i];
    float fx_total = 0.0f;
    float fy_total = 0.0f;

    // Calculate force from all other bodies on body i
    for (int j = 0; j < n; ++j) {
      if (i == j)
        continue;

      PhysicsBody &b2 = bodies[j];

      float dx = b2.x - b1.x;
      float dy = b2.y - b1.y;

      float distSq = dx * dx + dy * dy;
      float dist = std::sqrt(distSq);

      float force = calculateGravitationalForce(b1, b2, dist, distSq);

      fx_total += force * (dx / dist);
      fy_total += force * (dy / dist);

      if (doesCollide(b1, b2, dist)) {
        if (b1.mass > b2.mass) {
          b1.collidesWith = b2.id;
          collidingBodies.push_back(b1);
        } else {
          b2.collidesWith = b1.id;
          collidingBodies.push_back(b2);
        }
      }
    }

    forces[i].x = fx_total;
    forces[i].y = fy_total;
  }

  return {forces, collidingBodies};
}

float calculateRadiusFromMass(float mass) {
  float volume = mass / 2;
  return std::cbrt(3 * volume / (4 * M_PI));
}