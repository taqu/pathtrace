#include "camera.h"
#include <cassert>

namespace path
{
Camera::Camera(
    const Vector3& origin,
    const Vector3& forward,
    const Vector3& right,
    const Vector3& up,
    Sampler*&& sampler) noexcept
    : origin_(origin)
    , forward_(forward)
    , right_(right)
    , up_(up)
    , sampler_(sampler)
{
    assert(nullptr != sampler_);
    sampler = nullptr;
}

Camera::Camera(Camera&& other) noexcept
    : origin_(other.origin_)
    , forward_(other.forward_)
    , right_(other.right_)
    , up_(other.up_)
    , sampler_(other.sampler_)
{
    other.sampler_ = nullptr;
}

Camera& Camera::operator=(Camera&& other) noexcept
{
    if(this != &other) {
        origin_ = other.origin_;
        forward_ = other.forward_;
        right_ = other.right_;
        up_ = other.up_;
        sampler_ = other.sampler_;

        other.sampler_ = nullptr;
    }
    return *this;
}

} // namespace path