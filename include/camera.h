#ifndef INC_PATH_CAMERA_H_
#define INC_PATH_CAMERA_H_
#include "path.h"
#include "vector.h"

namespace path
{
    class Sampler;
class Camera
{
public:
    Camera(
        const Vector3& origin,
        const Vector3& forward,
        const Vector3& right,
        const Vector3& up,
        Sampler*&& sampler) noexcept;

    Camera(Camera&& other) noexcept;
    Camera& operator=(Camera&& other) noexcept;
private:
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;
    Vector3 origin_;
    Vector3 forward_;
    Vector3 right_;
    Vector3 up_;
    Sampler* sampler_;
};
} // namespace path
#endif // INC_PATH_CAMERA_H_
