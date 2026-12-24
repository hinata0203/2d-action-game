#pragma once

class Vector2D
{
public:
    float x;
    float y;

public:
    Vector2D();
    Vector2D(float x, float y);

    Vector2D operator+(const Vector2D& other) const;
    Vector2D operator-(const Vector2D& other) const;
    Vector2D operator*(float scalar) const;

    float LengthSquared() const;
    float Length() const;

    void Normalize();
};