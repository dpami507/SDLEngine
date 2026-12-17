#pragma once
#include "Tracked.h"
#include "Vector2.h"

struct Transform : public engine::memory::Tracked
{
    engine::math::Vector2 position;
    engine::math::Vector2 scale;
    float rotationAngle;
};
