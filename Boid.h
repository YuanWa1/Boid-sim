//
// Created by jxmwa on 5/27/2026.
//

#ifndef BOID_SIM_BOID_H
#define BOID_SIM_BOID_H

#include "Entity.h"

struct BoidSteering {
    Vector2 separation = {0.0f, 0.0f};
    Vector2 alignment = {0.0f, 0.0f};
    Vector2 cohesion = {0.0f, 0.0f};
    int neighborCount = 0;
};


class Boid : public Entity {
public:
    Boid(int screenWidth, int screenHeight);
    void update(float dt) override;
    void draw() override;

    void setSteering(const BoidSteering& steering);

private:
    BoidSteering currentSteering{};

    float separationWeight = 1.5f;
    float alignmentWeight = 1.2f;
    float cohesionWeight = 0.8f;

    float maxSpeed = 120.0f;
    float minSpeed = 60.0f;
    float maxForce = 500.0f;
};


#endif //BOID_SIM_BOID_H
