#ifndef INC_PATH_VECTOR_H_
#define INC_PATH_VECTOR_H_
#include "path.h"
namespace path
{
//--- Vector2
//----------------------------------------------------
class Vector2
{
public:
    f32 lengthSqr();
    f32 length();
    void normalize();
    float x_;
    float y_;
};

float dot(const Vector2& x0, const Vector2& x1);

//--- Vector3
//----------------------------------------------------
class Vector3
{
public:
    f32 lengthSqr();
    f32 length();
    void normalize();
    float x_;
    float y_;
    float z_;
};

float dot(const Vector3& x0, const Vector3& x1);
Vector3 cross(const Vector3& x0, const Vector3& x1);

//--- Vector4
//----------------------------------------------------
class Vector4
{
public:
    f32 lengthSqr();
    f32 length();
    void normalize();
    float x_;
    float y_;
    float z_;
    float w_;
};

float dot(const Vector4& x0, const Vector4& x1);
} // namespace path
#endif // INC_PATH_VECTOR_H_
