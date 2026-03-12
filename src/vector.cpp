#include "vector.h"
#include "path.h"
#include <cmath>

namespace path
{
//--- Vector2
//----------------------------------------------------
f32 Vector2::lengthSqr()
{
    return x_ * x_ + y_ * y_;
}

f32 Vector2::length()
{
    return ::sqrt(x_ * x_ + y_ * y_);
}

void Vector2::normalize()
{
    f32 l = length();
    if(isZero(l)) {
        return;
    }
    l = 1.0f / l;

    x_ *= l;
    y_ *= l;
}

float dot(const Vector2& x0, const Vector2& x1)
{
    return x0.x_ * x1.x_ + x0.y_ * x1.y_;
}

//--- Vector3
//----------------------------------------------------
f32 Vector3::lengthSqr()
{
    return x_ * x_ + y_ * y_ + z_ * z_;
}

f32 Vector3::length()
{
    return ::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
}

void Vector3::normalize()
{
    f32 l = length();
    if(isZero(l)) {
        return;
    }
    l = 1.0f / l;

    x_ *= l;
    y_ *= l;
    z_ *= l;
}

float dot(const Vector3& x0, const Vector3& x1)
{
    return x0.x_ * x1.x_ + x0.y_ * x1.y_ + x0.z_ * x1.z_;
}

Vector3 cross(const Vector3& x0, const Vector3& x1)
{
    return Vector3(x0.y_ * x1.z_ - x0.z_ * x1.y_,
                   x0.z_ * x1.x_ - x0.x_ * x1.z_,
                   x0.x_ * x1.y_ - x0.y_ * x1.x_);
}

//--- Vector4
//----------------------------------------------------
f32 Vector4::lengthSqr()
{
    return x_ * x_ + y_ * y_ + z_ * z_ + w_ * w_;
}

f32 Vector4::length()
{
    return ::sqrt(x_ * x_ + y_ * y_ + z_ * z_ + w_ * w_);
}

void Vector4::normalize()
{
    f32 l = length();
    if(isZero(l)) {
        return;
    }
    l = 1.0f / l;

    x_ *= l;
    y_ *= l;
    z_ *= l;
    w_ *= l;
}

float dot(const Vector4& x0, const Vector4& x1)
{
    return x0.x_ * x1.x_ + x0.y_ * x1.y_ + x0.z_ * x1.z_ + x0.w_ * x1.w_;
}
} // namespace path
