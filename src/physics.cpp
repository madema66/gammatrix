#include "physics.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <omp.h>

// Gravitational constant styled for pixel coordinates (Solar Mass 2e30 vs Pixel
// Distances)
const double G = 6.67430e-11;

std::vector<Vector2>
computeGravitationalForces(const std::vector<PhysicsBody> &bodies) {
  std::vector<Vector2> forces(bodies.size(), {0.0f, 0.0f});
  const int n = static_cast<int>(bodies.size());

// Parallelize over bodies - each thread computes forces on its assigned bodies
#pragma omp parallel for schedule(dynamic, 16)
  for (int i = 0; i < n; ++i) {
    const PhysicsBody &b1 = bodies[i];
    float fx_total = 0.0f;
    float fy_total = 0.0f;

    // Calculate force from all other bodies on body i
    for (int j = 0; j < n; ++j) {
      if (i == j)
        continue;

      const PhysicsBody &b2 = bodies[j];

      float dx = b2.x - b1.x;
      float dy = b2.y - b1.y;

      float distSq = dx * dx + dy * dy;
      float dist = std::sqrt(distSq);

      // Prevent division by zero and limit extreme forces at close range
      if (dist < 1.0f)
        dist = 1.0f;
      if (distSq < 1.0f)
        distSq = 1.0f;

      float force = (float)((G * b1.mass * b2.mass) / distSq);
      fx_total += force * (dx / dist);
      fy_total += force * (dy / dist);
    }

    forces[i].x = fx_total;
    forces[i].y = fy_total;
  }

  return forces;
}
