#ifndef INC_PATH_H_
#define INC_PATH_H_
#include <cstdint>

namespace path
{
using s8 = int8_t;
using s16 = int16_t;
using s32 = int32_t;
using s64 = int64_t;
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;

static constexpr f32 Epsilon = 1.0e-6f;
bool isEqual(f32 x0, f32 x1);
bool isZero(f32 x);

u8 toU8(f32 x);

class Context
{
public:
    static void initialize();
    static void terminate();
    static Context& instance();
private:
    Context(const Context& other) = delete;
    Context& operator=(const Context& other) = delete;
    static Context* instance_;
};
} // namespace pathtrace
#endif // INC_PATH_H_
