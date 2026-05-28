#include <cmath>
#include <vector>
#include "raylib.h"
#include "raymath.h"

#include "Boid.h"
#include "Predator.h"

bool CanSee180(const Entity* boid, const Entity* other)
{
    Vector2 toOther = other->getPosition() - boid->getPosition();

    return Vector2DotProduct(toOther, boid->getVelocity()) > 0.0f;
}

void WrapAroundScreen(Entity& entity, int screenWidth, int screenHeight)
{
    Vector2 position = entity.getPosition();

    if (position.x < 0) position.x = screenWidth;
    if (position.x > screenWidth) position.x = 0;

    if (position.y < 0) position.y = screenHeight;
    if (position.y > screenHeight) position.y = 0;

    entity.setPosition(position);
}

void CalculateSteeringForBoid(const std::vector<Entity*>& entities,
                                        float separationRadius,
                                        float alignmentAndCohesionRadius)
{
    for (size_t i = 0; i < entities.size(); ++i) {
        auto* boid = dynamic_cast<Boid*>(entities[i]);
        if (boid == nullptr) continue;

        Vector2 separation_force_vector = {0, 0};
        Vector2 alignment_force_vector = {0, 0};
        Vector2 cohesion_force_vector = {0, 0};
        int neighborCount = 0;

        for (const auto* other : entities) {
            auto* otherBoid = dynamic_cast<const Boid*>(other);
            if (otherBoid == nullptr || otherBoid == boid) continue;

            Vector2 offset = boid->getPosition() - otherBoid->getPosition();
            float distSq = offset.x * offset.x + offset.y * offset.y;

            if (distSq > 0.0001f && distSq < separationRadius * separationRadius) {
                float dist = sqrtf(distSq);
                separation_force_vector += Vector2Normalize(offset) * (separationRadius - dist) / separationRadius;
            }

            if (distSq > 0.0001f && distSq < alignmentAndCohesionRadius * alignmentAndCohesionRadius && CanSee180(boid,otherBoid)) {
                alignment_force_vector += otherBoid->getVelocity();
                cohesion_force_vector += otherBoid->getPosition();
                neighborCount++;
            }
        }

        boid->setSteering({
            separation_force_vector,
            alignment_force_vector,
            cohesion_force_vector,
            neighborCount
        });
    }
}

int main()
{
    // Configuration
    constexpr int screenWidth = 1200;
    constexpr int screenHeight = 800;

    constexpr int numBoids = 100;
    constexpr int numPredators = 2;

    constexpr float separationRadius = 20.0f;
    constexpr float alignmentAndCohesionRadius = 60.0f;

    constexpr float predatorVisionRadius = 50.0f;

    InitWindow(screenWidth, screenHeight, "boid");
    SetTargetFPS(60);

    std::vector<Entity*> entities;

    // Initialize boids with random positions and velocities
    for (int i = 0; i < numBoids; ++i) {
        entities.push_back(new Boid(screenWidth,screenHeight));
    }

    // Initialize predators with random positions and velocities
    for (int i = 0; i < numPredators; ++i) {
        entities.push_back(new Predator(screenWidth,screenHeight));
    }

    // Main loop
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Handle collision and calculate steering
        CalculateSteeringForBoid(entities, separationRadius, alignmentAndCohesionRadius);

        for (size_t i = 0; i < entities.size(); ++i) {
            auto* entity = entities[i];
            entity->update(dt);
            // Wrap around screen edges
            WrapAroundScreen(*entity, screenWidth, screenHeight);
        }

        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        //Draw all entities
        for (const auto& entity : entities) {
            entity->draw();
        }

        EndDrawing();
    }

    CloseWindow();

    for (Entity* entity : entities) {
        delete entity;
    }
    entities.clear();

    return 0;
}
