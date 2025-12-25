#include "physics.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

// Gravitational constant styled for pixel coordinates (Solar Mass 2e30 vs Pixel
// Distances)
const double G = 6.67430e-11;

std::vector<Vector2>
computeGravitationalForces(const std::vector<PhysicsBody> &bodies) {
  std::vector<Vector2> forces(bodies.size(), {0.0f, 0.0f});

  for (size_t i = 0; i < bodies.size(); ++i) {
    for (size_t j = i + 1; j < bodies.size(); ++j) {
      const PhysicsBody &b1 = bodies[i];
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

      float force = (float)((G * b1.mass * b2.mass) / (distSq));
      float fx = force * (dx / dist);
      float fy = force * (dy / dist);

      forces[i].x += fx;
      forces[i].y += fy;

      forces[j].x -= fx;
      forces[j].y -= fy;
    }
  }
  return forces;
}
