//
// Created by jxmwa on 5/27/2026.
//

#include "Boid.h"

Boid::Boid(int screenWidth, int screenHeight) {
    type = EntityType::Boid;
    color = BLACK;

    int initialSpeed = GetRandomValue(60,80);

    radius = static_cast<float>(GetRandomValue(0, 100)) / 100.0f + 5.0f;

    center_position = {
        static_cast<float>(GetRandomValue(
            static_cast<int>(radius),
            static_cast<int>(screenWidth - radius)
        )),
        static_cast<float>(GetRandomValue(
            static_cast<int>(radius),
            static_cast<int>(screenHeight - radius)
        ))
    };

    float angle = static_cast<float>(GetRandomValue(0, 360)) * DEG2RAD;
    velocity = {
        cosf(angle) * initialSpeed,
        sinf(angle) * initialSpeed
    };
}

void Boid::setSteering(const BoidSteering& steering) {
    currentSteering = steering;
}

void Boid::update(float dt) {
    Vector2 totalForce = {0,0};
    if (Vector2LengthSqr(currentSteering.separation) > 0.0001f){
        totalForce += (Vector2Normalize(currentSteering.separation) * maxSpeed - velocity) * separationWeight;
    }

    if (currentSteering.neighborCount > 0) {
        totalForce += (Vector2Normalize(currentSteering.alignment / static_cast<float>(currentSteering.neighborCount))
                        * maxSpeed - velocity) * alignmentWeight;
        totalForce += (Vector2Normalize((currentSteering.cohesion / static_cast<float>(currentSteering.neighborCount))
                        - center_position) * maxSpeed - velocity) * cohesionWeight;
    }

    totalForce = Vector2ClampValue(totalForce, 0.0f, maxForce);

    velocity += totalForce * dt;
    velocity = Vector2ClampValue(velocity, minSpeed, maxSpeed);

    Entity::update(dt);
}

void Boid::draw() {
    Vector2 forward = Vector2Normalize(velocity) * 1.5f;

    if (Vector2Length(velocity) < 0.0001f)
    {
        forward = Vector2{ 1.0f, 0.0f };
    }

    Vector2 right = {
        forward.y,
        -forward.x
    };

    float R = radius;
    float halfWidth = R * 0.8660254f; // sqrt(3) / 2

    Vector2 front = {
        center_position.x + forward.x * R,
        center_position.y + forward.y * R
    };

    Vector2 backCenter = {
        center_position.x - forward.x * R * 0.5f,
        center_position.y - forward.y * R * 0.5f
    };

    Vector2 leftBack = {
        backCenter.x - right.x * halfWidth,
        backCenter.y - right.y * halfWidth
    };

    Vector2 rightBack = {
        backCenter.x + right.x * halfWidth,
        backCenter.y + right.y * halfWidth
    };

    DrawTriangle(front, rightBack, leftBack, color);
}
