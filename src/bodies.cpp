#include "bodies.h"
#include "physics.h"
#include "pixel_canvas.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <ostream>

#define DRAW_SCALE 1e6
#define DRAW_SCALE_BODY_RADIUS 1e5
#define G 6.6743e-11
#define MASS_SUN 1.989e30
#define CANVAS_WIDTH 2000
#define CANVAS_HEIGHT 2000
#define UNIVERSE_WIDTH CANVAS_WIDTH *DRAW_SCALE
#define UNIVERSE_HEIGHT CANVAS_HEIGHT *DRAW_SCALE

float randomFloat(float min = 0, float max = 1) {
  return min + (max - min) * (float)std::rand() / (float)RAND_MAX;
}

void Body::initRandom(int bodyId) {
  float massToAssign = randomFloat(0.01, 1) * (1e18);

  bool initialIsSun = false;
  if (bodyId == 0) {
    initialIsSun = true;
    massToAssign = MASS_SUN;
  }

  float pos_x = randomFloat(-UNIVERSE_WIDTH, UNIVERSE_WIDTH);
  float pos_y = randomFloat(-UNIVERSE_HEIGHT, UNIVERSE_HEIGHT);

  if (initialIsSun) {
    pos_x = 0;
    pos_y = 0;
  }

  const float maxSpeed = 5;
  const float dist = std::sqrt(pos_x * pos_x + pos_y * pos_y);
  const float orbitationalSpeed = std::sqrt((G * MASS_SUN) / (dist));

  float initial_delta_x;
  float initial_delta_y;

  if (pos_x == 0)
    initial_delta_y = orbitationalSpeed;

  if (pos_y == 0)
    initial_delta_x = orbitationalSpeed;

  if (pos_x != 0 && pos_y != 0) {
    initial_delta_x = -orbitationalSpeed * (pos_y / dist);
    initial_delta_y = orbitationalSpeed * (pos_x / dist);
  }

  if (initialIsSun) {
    initial_delta_x = 0;
    initial_delta_y = 0;
  }

  float initial_r = (rand() % 200) + 55;
  float initial_g = (rand() % 200) + 55;
  float initial_b = (rand() % 200) + 55;

  if (initialIsSun) {
    initial_r = 255;
    initial_g = 255;
    initial_b = 0;
  }

  float initial_radius = calculateRadiusFromMass(massToAssign);

  if (initialIsSun) {
    initial_radius = 750000;
  }

  id = bodyId;
  x = pos_x;
  y = pos_y;
  delta_x = initial_delta_x;
  delta_y = initial_delta_y;
  mass = massToAssign;
  radius = initial_radius;
  color.r = initial_r;
  color.g = initial_g;
  color.b = initial_b;
  hasCollidedWith = -1;

  isSun = initialIsSun;
}

std::vector<Body> initBodies(int numberOfBodies) {
  std::vector<Body> bodies;
  for (int i = 0; i < numberOfBodies; i++) {
    Body body;
    body.initRandom(i);
    bodies.push_back(body);
    std::cout << "Body " << body.id << " created at (" << body.x << ", "
              << body.y << ") with velocity (" << body.delta_x << ", "
              << body.delta_y << ") mass " << body.mass << " radius "
              << body.radius << " color (" << body.color.r << ", "
              << body.color.g << ", " << body.color.b << ") and sun status "
              << body.isSun << std::endl;
  }
  return bodies;
}

void drawBodies(std::vector<Body> &bodies, PixelCanvas &canvas, float zoom,
                bool disableBodyZoom) {
  for (Body &body : bodies) {

    // if (body.x < 0)
    //   body.x += CANVAS_WIDTH;
    // if (body.x >= CANVAS_WIDTH)
    //   body.x -= CANVAS_WIDTH;

    // if (body.y < 0)
    //   body.y += CANVAS_HEIGHT;
    // if (body.y >= CANVAS_HEIGHT)
    //   body.y -= CANVAS_HEIGHT;

    const float bodyX = body.x / DRAW_SCALE;
    const float bodyY = body.y / DRAW_SCALE;

    if (disableBodyZoom) {
      canvas.DrawCircle(
          (CANVAS_WIDTH / 2) + (bodyX * zoom),
          (CANVAS_HEIGHT / 2) + (bodyY * zoom),
          (body.radius / DRAW_SCALE_BODY_RADIUS) * zoom,
          IM_COL32(body.color.r, body.color.g, body.color.b, 255));
    } else {
      canvas.DrawCircle(
          (CANVAS_WIDTH / 2) + (bodyX * zoom),
          (CANVAS_HEIGHT / 2) + (bodyY * zoom),
          body.radius / DRAW_SCALE_BODY_RADIUS,
          IM_COL32(body.color.r, body.color.g, body.color.b, 255));
    }
  }
}

void calculateMovements(std::vector<Body> &bodies) {
  std::vector<PhysicsBody> physicsBodies;
  physicsBodies.reserve(bodies.size());
  for (const auto &b : bodies) {
    physicsBodies.push_back(
        {b.x, b.y, b.mass, b.radius, b.hasCollidedWith, b.id});
  }

  PhysicsCalculationResult result = runPhysics(physicsBodies);

  for (size_t i = 0; i < bodies.size(); ++i) {
    Body &b = bodies[i];
    Vector2 f = result.gravitationalForces[i];

    if (b.mass > 0) {
      b.delta_x += f.x / b.mass;
      b.delta_y += f.y / b.mass;
    }
  }

  for (PhysicsBody &pb1 : result.collidingBodies) {
    Body &b1 = bodies.at(pb1.id);
    Body &b2 = bodies.at(pb1.collidesWith);

    b1.mass += b2.mass;
    b1.radius = calculateRadiusFromMass(b1.mass);
    b1.delta_x += b2.delta_x;
    b1.delta_y += b2.delta_y;

    std::cout << "Body " << b1.id << " collided with " << b2.id << std::endl;

    b2.initRandom(b2.id);
  }

  for (Body &body : bodies) {

    // std::cout << "Body " << body.id << " updated at (" << body.x << ", "
    //           << body.y << ") with velocity (" << body.delta_x << ", "
    //           << body.delta_y << ") mass " << body.mass << " radius "
    //           << body.radius << " color (" << body.color.r << ", "
    //           << body.color.g << ", " << body.color.b << ")" << std::endl;

    if (!body.isSun) {
      body.x += body.delta_x;
      body.y += body.delta_y;
    }
  }
}