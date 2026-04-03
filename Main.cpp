#include <cmath>
#include <vector>
#include "raylib.h"

struct Boid {
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color = BLACK;
};

int main()
{
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 800;
    constexpr int numBoids = 100;
    constexpr float initialSpeed = 80.0f;
    constexpr int neighborRadius = 50;

    InitWindow(screenWidth, screenHeight, "boid");
    SetTargetFPS(60);

    std::vector<Boid> boids;
    boids.reserve(numBoids);

    for (int i = 0; i < numBoids; ++i) {
        Boid boid;

        boid.radius = GetRandomValue(0, 100) / 100.0f + 5.0f;

        boid.position = {
            static_cast<float>(GetRandomValue(
                static_cast<int>(boid.radius),
                static_cast<int>(screenWidth - boid.radius)
            )),
            static_cast<float>(GetRandomValue(
                static_cast<int>(boid.radius),
                static_cast<int>(screenHeight - boid.radius)
            ))
        };

        float angle = GetRandomValue(0, 360) * DEG2RAD;
        boid.velocity = {
            cosf(angle) * initialSpeed,
            sinf(angle) * initialSpeed
        };

        boids.push_back(boid);
    }

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // update
        for (auto& boid : boids) {
            boid.position.x += boid.velocity.x * dt;
            boid.position.y += boid.velocity.y * dt;

            if (boid.position.x - boid.radius < 0) {
                boid.position.x = boid.radius;
                boid.velocity.x *= -1;
            }
            if (boid.position.x + boid.radius > screenWidth) {
                boid.position.x = screenWidth - boid.radius;
                boid.velocity.x *= -1;
            }
            if (boid.position.y - boid.radius < 0) {
                boid.position.y = boid.radius;
                boid.velocity.y *= -1;
            }
            if (boid.position.y + boid.radius > screenHeight) {
                boid.position.y = screenHeight - boid.radius;
                boid.velocity.y *= -1;
            }
            // for (auto& boid : boids) {
            //     if (&boid == &boid) continue;
            //
            //     float dx = boid.position.x - boid.position.x;
            //     float dy = boid.position.y - boid.position.y;
            //
            //     if (dx * dx + dy * dy < neighborRadius*neighborRadius) {
            //         // simple separation behavior
            //
            //     }
            // }
        }

        boids[0].color = BLUE;
        for (auto& boid : boids) {
            if (&boid == &boids[0]) continue;

            float dx = boid.position.x - boid.position.x;
            float dy = boid.position.y - boid.position.y;

            if (dx * dx + dy * dy < neighborRadius*neighborRadius) {
                // simple separation behavior
                boid.color = RED;
            }
        }

        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawCircleLines()

        for (const auto& boid : boids) {
            DrawCircleV(boid.position, boid.radius, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}