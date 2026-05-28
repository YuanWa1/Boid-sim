//
// Created by jxmwa on 5/27/2026.
//

#ifndef BOID_SIM_ENTITY_H
#define BOID_SIM_ENTITY_H


#include "raylib.h"
#include "raymath.h"

enum class EntityType {
    Boid,
    Predator,
    Unknown
};

class Entity {
public:
    Entity() = default;

    Vector2 getPosition() const { return center_position; }
    Vector2 getVelocity() const { return velocity; }
    float getRadius() const { return radius; }
    Color getColor() const { return color; }
    EntityType getType() const { return type; }

    void setPosition(const Vector2& position) { center_position = position; }
    void setVelocity(const Vector2& vel) { velocity = vel; }
    void setRadius(float r) { radius = r; }
    void setColor(const Color& c) { color = c; }
    void setType(EntityType entityType) { type = entityType; }

    virtual void update(float dt);
    virtual void draw() = 0;

    virtual ~Entity() = default;

protected:
    float radius = 0.0f;
    Vector2 center_position = {0.0f, 0.0f};
    Vector2 velocity = {0.0f, 0.0f};
    Color color = BLACK;
    EntityType type = EntityType::Unknown;
};


#endif //BOID_SIM_ENTITY_H
