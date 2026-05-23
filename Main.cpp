#include <cmath>
#include <vector>
#include "raylib.h"
#include "raymath.h"

struct Boid {
    Vector2 center_position;
    Vector2 velocity;
    float radius;
    Color color = BLUE;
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

        // collision with walls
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

        // boids[0].color = BLUE;
        // for (auto& boid : boids) {
        //     if (&boid == &boids[0]) continue;
        //
        //     float dx = boid.center_position.x - boids[0].center_position.x;
        //     float dy = boid.center_position.y - boids[0].center_position.y;
        //
        //     if (dx * dx + dy * dy < neighborRadius*neighborRadius) {
        //         // simple separation behavior
        //         boid.color = RED;
        //     }else {
        //         boid.color = BLACK;
        //     }
        // }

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