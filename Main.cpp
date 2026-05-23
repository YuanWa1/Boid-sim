#include <cmath>
#include <vector>
#include "raylib.h"
#include "raymath.h"

struct Boid {
    Vector2 center_position = {0.0f, 0.0f};
    Vector2 velocity = {0.0f, 0.0f};
    float radius = 0.0f;
    Color color = BLACK;
};

int main()
{
    // Configuration
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 800;
    constexpr int numBoids = 100;
    constexpr float initialSpeed = 80.0f;
    constexpr int SeparationRadius = 20.0f;
    constexpr float alignmentRadius = 50.0f;
    constexpr float maxSpeed = 120.0f;
    constexpr float minSpeed = 60.0f;

    InitWindow(screenWidth, screenHeight, "boid");
    SetTargetFPS(60);

    std::vector<Boid> boids;
    boids.reserve(numBoids);

    // Initialize boids with random positions and velocities
    for (int i = 0; i < numBoids; ++i) {
        Boid boid;

        boid.radius = static_cast<float>(GetRandomValue(0, 100)) / 100.0f + 5.0f;

        boid.center_position = {
            static_cast<float>(GetRandomValue(
                static_cast<int>(boid.radius),
                static_cast<int>(screenWidth - boid.radius)
            )),
            static_cast<float>(GetRandomValue(
                static_cast<int>(boid.radius),
                static_cast<int>(screenHeight - boid.radius)
            ))
        };

        float angle = static_cast<float>(GetRandomValue(0, 360)) * DEG2RAD;
        boid.velocity = {
            cosf(angle) * initialSpeed,
            sinf(angle) * initialSpeed
        };

        boids.push_back(boid);
    }

    // Main loop
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Handle collision
        for (auto& boid : boids) {
            boid.center_position.x += boid.velocity.x * dt;
            boid.center_position.y += boid.velocity.y * dt;

            if (boid.center_position.x - boid.radius < 0) {
                boid.center_position.x = boid.radius;
                boid.velocity.x *= -1;
            }
            if (boid.center_position.x + boid.radius > screenWidth) {
                boid.center_position.x = screenWidth - boid.radius;
                boid.velocity.x *= -1;
            }
            if (boid.center_position.y - boid.radius < 0) {
                boid.center_position.y = boid.radius;
                boid.velocity.y *= -1;
            }
            if (boid.center_position.y + boid.radius > screenHeight) {
                boid.center_position.y = screenHeight - boid.radius;
                boid.velocity.y *= -1;
            }

            // Separation
            Vector2 separation_force_vector = {0, 0};
            for (auto& other : boids) {
                if (&other == &boid) continue;

                Vector2 offset = boid.center_position - other.center_position;
                float distSq = offset.x * offset.x + offset.y * offset.y;

                if (distSq > 0.0001f && distSq < SeparationRadius * SeparationRadius) {
                    float dist = sqrtf(distSq);
                    separation_force_vector += Vector2Normalize(offset) * (SeparationRadius - dist) / SeparationRadius;
                }
            }
            boid.velocity += separation_force_vector * 500.0f * dt;

            // Alignment
            Vector2 alignment_force_vector = {0, 0};
            int neighborCount = 0;

            for (auto& other : boids) {
                if (&other == &boid) continue;

                Vector2 offset = boid.center_position - other.center_position;
                float distSq = offset.x * offset.x + offset.y * offset.y;

                if (distSq > 0.0001f && distSq < alignmentRadius * alignmentRadius) {
                    alignment_force_vector += other.velocity;
                    neighborCount++;
                }
            }

            if (neighborCount > 0) {
                alignment_force_vector /= static_cast<float>(neighborCount);
                boid.velocity += (Vector2Normalize(alignment_force_vector) * maxSpeed - boid.velocity) * dt;
            }

            boid.velocity = Vector2ClampValue(boid.velocity, minSpeed, maxSpeed);
        }

        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto& boid : boids) {
            Vector2 forward = Vector2Normalize(boid.velocity) * 1.5f;

            if (Vector2Length(boid.velocity) < 0.0001f)
            {
                forward = (Vector2){ 1.0f, 0.0f };
            }

            Vector2 right = {
                forward.y,
                -forward.x
            };

            float R = boid.radius;
            float halfWidth = R * 0.8660254f; // sqrt(3) / 2

            Vector2 front = {
                boid.center_position.x + forward.x * R,
                boid.center_position.y + forward.y * R
            };

            Vector2 backCenter = {
                boid.center_position.x - forward.x * R * 0.5f,
                boid.center_position.y - forward.y * R * 0.5f
            };

            Vector2 leftBack = {
                backCenter.x - right.x * halfWidth,
                backCenter.y - right.y * halfWidth
            };

            Vector2 rightBack = {
                backCenter.x + right.x * halfWidth,
                backCenter.y + right.y * halfWidth
            };

            DrawTriangle(front, rightBack, leftBack, boid.color);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}