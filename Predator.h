//
// Created by jxmwa on 5/28/2026.
//

#ifndef BOID_SIM_PREDATOR_H
#define BOID_SIM_PREDATOR_H

#include "Entity.h"

class Predator : public Entity {
public:
    Predator(int screenWidth, int screenHeight);
    void update(float dt) override;
    void draw() override;

private:
};


#endif //BOID_SIM_PREDATOR_H