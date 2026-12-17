#pragma once
#include <iostream>
#include <string>

#include "Tracked.h"

namespace engine::math
{
    class Vector2 : public engine::memory::Tracked
    {
    public:
        static inline Vector2 zero() { return Vector2(0, 0); }
        static inline Vector2 one() { return Vector2(1, 1); }

        static inline Vector2 up() { return Vector2(0, 1); }
        static inline Vector2 down() { return Vector2(0, -1); }
        static inline Vector2 right() { return Vector2(1, 0); }
        static inline Vector2 left() { return Vector2(-1, 0); }

        inline Vector2(double x, double y) : x(x), y(y) {}
        inline Vector2(double val) : x(val), y(val) {}
        inline Vector2() : x(0), y(0) {}

        //Return normalizied value
        Vector2 normalized();
        //Return magnitude
        double magnitude();

        //Vector Addition
        Vector2 operator+(const Vector2& lVector) const;
        Vector2& operator+=(const Vector2& lVector);

        //Vector Subraction
        Vector2 operator-(const Vector2& lVector) const;
        Vector2& operator-=(const Vector2& lVector);

        //Vector Multiply with Double
        Vector2 operator*(const double& lDouble) const;
        Vector2& operator*=(const double& lDouble);

        //Dot Product
        double dot(const Vector2& otherVector);
        static double dot(const Vector2& aVector, const Vector2& bVector);

        //cout
        friend std::ostream& operator<<(std::ostream& os, const Vector2& vector);

        //Variables
        float x, y;
    };
}