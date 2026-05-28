//
// Created by jxmwa on 5/28/2026.
//

#include "Predator.h"

Predator::Predator(int screenWidth, int screenHeight){
    type = EntityType::Predator;
    color = RED;

    float initialSpeed = GetRandomValue(80,100);

    radius = static_cast<float>(GetRandomValue(0, 100)) / 100.0f + 10.0f;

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

void Predator::update(float dt) {
    Entity::update(dt);
}

void Predator::draw() {
    DrawCircleV(center_position, radius, color);
}
