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

    struct BoidSteering {
        Vector2 separation = {0.0f, 0.0f};
        Vector2 alignment = {0.0f, 0.0f};
        Vector2 cohesion = {0.0f, 0.0f};
        int neighborCount = 0;
    };

    int main()
    {
        // Configuration
        constexpr int screenWidth = 1200;
        constexpr int screenHeight = 800;
        constexpr int numBoids = 100;
        constexpr float initialSpeed = 80.0f;
        constexpr float separationRadius = 20.0f;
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
            std::vector<BoidSteering> steering(boids.size());

            // Handle collision and calculate steering
            for (size_t i = 0; i < boids.size(); ++i) {
                auto& boid = boids[i];
                Vector2 separation_force_vector = {0, 0};
                Vector2 alignment_force_vector = {0, 0};
                Vector2 cohesion_force_vector = {0, 0};
                int neighborCount = 0;

                for (const auto& other : boids) {
                    if (&other == &boid) continue;

                    Vector2 offset = boid.center_position - other.center_position;
                    float distSq = offset.x * offset.x + offset.y * offset.y;

                    if (distSq > 0.0001f && distSq < separationRadius * separationRadius) {
                        float dist = sqrtf(distSq);
                        separation_force_vector += Vector2Normalize(offset) * (separationRadius - dist) / separationRadius;
                    }

                    if (distSq > 0.0001f && distSq < alignmentRadius * alignmentRadius) {
                        alignment_force_vector += other.velocity;
                        cohesion_force_vector += other.center_position;
                        neighborCount++;
                    }
                }

                steering[i].separation = separation_force_vector * 500.0f * dt;
                steering[i].alignment = alignment_force_vector;
                steering[i].cohesion = cohesion_force_vector;
                steering[i].neighborCount = neighborCount;
            }

            // Apply steering
            for (size_t i = 0; i < boids.size(); ++i) {
                auto& boid = boids[i];
                auto& s = steering[i];

                boid.velocity += s.separation;

                if (s.neighborCount > 0) {
                    s.alignment /= static_cast<float>(s.neighborCount);
                    s.cohesion /= static_cast<float>(s.neighborCount);

                    boid.velocity += (Vector2Normalize(s.alignment) * maxSpeed - boid.velocity) * dt;

                    Vector2 toCenter = s.cohesion - boid.center_position;
                    if (Vector2LengthSqr(toCenter) > 0.0001f) {
                        Vector2 desired_velocity = Vector2Normalize(toCenter) * maxSpeed;
                        Vector2 cohesion_steering = (desired_velocity - boid.velocity)*0.5f;
                        cohesion_steering = Vector2ClampValue(cohesion_steering, 0.0f, 40.0f);

                        boid.velocity += cohesion_steering * dt;
                    }
                }

                boid.velocity = Vector2ClampValue(boid.velocity, minSpeed, maxSpeed);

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