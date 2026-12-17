#pragma once
#include <string>

#include "Rect.h"

namespace engine::graphics {
    struct Quad {
        std::string textureID;
        color::Color color;
        float rotation;
        Rect srcRect;
        Rect destRect;
    };
}
