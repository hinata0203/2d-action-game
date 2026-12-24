#include "Vector2D.h"
#include <cmath>

//ゼロベクトルで初期化する
Vector2D::Vector2D()
    : x(0.0f), y(0.0f)
{
}

//指定したX・Y座標で初期化する
Vector2D::Vector2D(float x, float y)
    : x(x), y(y)
{
}

//ベクトル同士の加算
Vector2D Vector2D::operator+(const Vector2D& other) const
{
    return Vector2D(
        x + other.x,
        y + other.y
    );
}

//ベクトル同士の減算
Vector2D Vector2D::operator-(const Vector2D& other) const
{
    return Vector2D(
        x - other.x,
        y - other.y
    );
}

//ベクトルにスカラーを掛けて大きさを変更する
Vector2D Vector2D::operator*(float scalar) const
{
    return Vector2D(
        x * scalar,
        y * scalar
    );
}

//ベクトルの長さの2乗を求める
//平方根を使わないため、長さの比較に利用すると効率が良い
float Vector2D::LengthSquared() const
{
    return x * x + y * y;
}

//ベクトルの長さを求める
float Vector2D::Length() const
{
    return std::sqrt(LengthSquared());
}

//ベクトルの向きを維持したまま、長さを1にする
void Vector2D::Normalize()
{
    float length = Length();

    if (length > 0.0f)
    {
        x /= length;
        y /= length;
    }
}