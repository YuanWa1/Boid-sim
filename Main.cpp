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

    bool CanSee180(const Boid& boid, const Boid& other)
    {
        Vector2 toOther = other.center_position - boid.center_position;

        return Vector2DotProduct(toOther, boid.velocity) > 0.0f;
    }

    int main()
    {
        // Configuration
        constexpr int screenWidth = 1200;
        constexpr int screenHeight = 800;
        constexpr int numBoids = 100;
        constexpr float initialSpeed = 80.0f;
        constexpr float separationRadius = 20.0f;
        constexpr float alignmentRadius = 60.0f;
        constexpr float maxSpeed = 120.0f;
        constexpr float minSpeed = 60.0f;
        constexpr float maxForce = 500.0f;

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

                    if (distSq > 0.0001f && distSq < alignmentRadius * alignmentRadius && CanSee180(boid,other)) {
                        alignment_force_vector += other.velocity;
                        cohesion_force_vector += other.center_position;
                        neighborCount++;
                    }
                }

                steering[i].separation = separation_force_vector;
                steering[i].alignment = alignment_force_vector;
                steering[i].cohesion = cohesion_force_vector;
                steering[i].neighborCount = neighborCount;
            }

            // Apply steering
            float separationWeight = 1.5f;
            float alignmentWeight = 1.2f;
            float cohesionWeight = 0.8f;

            for (size_t i = 0; i < boids.size(); ++i) {
                auto& boid = boids[i];
                auto& s = steering[i];

                Vector2 totalForce = {0,0};
                if (Vector2LengthSqr(s.separation) > 0.0001f){
                    totalForce += (Vector2Normalize(s.separation) * maxSpeed - boid.velocity) * separationWeight;
                }

                if (s.neighborCount > 0) {
                    totalForce += (Vector2Normalize(s.alignment / s.neighborCount) * maxSpeed - boid.velocity) * alignmentWeight;
                    totalForce += (Vector2Normalize((s.cohesion / s.neighborCount) - boid.center_position)* maxSpeed - boid.velocity) * cohesionWeight;
                }

                totalForce = Vector2ClampValue(totalForce, 0.0f, maxForce);

                boid.velocity += totalForce * dt;
                boid.velocity = Vector2ClampValue(boid.velocity, minSpeed, maxSpeed);

                boid.center_position.x += boid.velocity.x * dt;
                boid.center_position.y += boid.velocity.y * dt;

                // Wrap around screen edges
                if (boid.center_position.x < 0) {
                    boid.center_position.x = screenWidth;
                }
                if (boid.center_position.x > screenWidth) {
                    boid.center_position.x = 0;
                }
                if (boid.center_position.y < 0) {
                    boid.center_position.y = screenHeight;
                }
                if (boid.center_position.y > screenHeight) {
                    boid.center_position.y = 0;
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