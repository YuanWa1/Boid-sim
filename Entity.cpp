//
// Created by jxmwa on 5/27/2026.
//

#include "Entity.h"

void Entity::update(float dt) {
    center_position.x += velocity.x * dt;
    center_position.y += velocity.y * dt;
}
