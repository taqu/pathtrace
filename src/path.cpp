#include "path.h"
#include <algorithm>

namespace path
{
    bool isEqual(f32 x0, f32 x1)
{
        return std::abs(x0 - x1) < Epsilon;
}

bool isZero(f32 x)
{
    return std::abs(x) < Epsilon;
}

u8 toU8(f32 x)
{
    x = std::clamp(x, 0.0f, 1.0f);
    s32 i = static_cast<s32>(x * 256.0f);
    return i<256?i:255;
}
}