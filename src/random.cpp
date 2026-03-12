#include "random.h"
#include <cassert>

namespace path
{
namespace rand_impl
{
    inline uint32_t rotr32(uint32_t x, uint32_t r)
    {
        return (x >> r) | (x << (static_cast<uint32_t>(-static_cast<int32_t>(r)) & 31));
    }

    inline uint64_t rotr64(uint64_t x, uint32_t r)
    {
        return (x >> r) | (x << (static_cast<uint32_t>(-static_cast<int32_t>(r)) & 63));
    }

    union w128
    {
        uint32_t u_[4];
        uint64_t u64_[2];
    };

    template<class T>
    float frandom_downey_opt32(T& random)
    {
        constexpr int32_t lowExp = 0;
        constexpr int32_t highExp = 127;
        const uint32_t u = random.rand();
        const uint32_t b = u & 0xFFU;
        int32_t exponent = highExp - 1;
        if(0 == b) {
            exponent -= 8;
            while(true) {
                const uint32_t bits = random.rand();
                if(0 == bits) {
                    exponent -= 32;
                    if(exponent < lowExp) {
                        exponent = lowExp;
                        break;
                    }
                } else {
                    int32_t c = std::countr_zero(bits);
                    exponent -= c;
                    break;
                }
            }
        } else {
            int32_t c = std::countr_zero(b);
            exponent -= c;
        }
        const uint32_t mantissa = (u >> 8) & 0x7FFFFFUL;
        if(0 == mantissa && (u >> 31)) {
            ++exponent;
        }
        return std::bit_cast<float, uint32_t>((exponent << 23) | mantissa);
    }

    template<class T>
    double frandom_downey_opt64(T& random)
    {
        constexpr int32_t lowExp = 0;
        constexpr int32_t highExp = 1023;
        const uint64_t u = random.rand();
        const uint64_t b = u & 0xFFU;
        int64_t exponent = highExp - 1;
        if(0 == b) {
            exponent -= 8;
            while(true) {
                const uint64_t bits = random.rand();
                if(0 == bits) {
                    exponent -= 64;
                    if(exponent < lowExp) {
                        exponent = lowExp;
                        break;
                    }
                } else {
                    int32_t c = std::countr_zero(bits);
                    exponent -= c;
                    break;
                }
            }
        } else {
            int32_t c = std::countr_zero(b);
            exponent -= c;
        }
        const uint64_t mantissa = (u >> 8) & 0xF'FFFF'FFFF'FFFFULL;
        if(0 == mantissa && (u >> 63)) {
            ++exponent;
        }
        return std::bit_cast<double, uint64_t>((exponent << 52) | mantissa);
    }

    template<class T>
    uint32_t range(T& r, uint32_t maxx)
    {
        uint32_t t = (static_cast<uint32_t>(-static_cast<int32_t>(maxx))) % maxx;
        uint64_t m;
        uint32_t l;
        do {
            uint32_t x = r.rand();
            m = uint64_t(x) * uint64_t(maxx);
            l = uint32_t(m);
        } while(l < t);
        return m >> 32;
    }

    template<class T>
    uint64_t range(T& r, uint64_t maxx)
    {
        uint64_t x = r.rand();
#if _MSC_VER
        __uint128_t m = __uint128_t(x) * __uint128_t(maxx);
        uint64_t l = (uint64_t)m;
        if(l < maxx) {
            uint64_t t = (static_cast<uint64_t>(-static_cast<int64_t>(maxx))) % maxx;
            while(l < t) {
                x = r.rand();
                m = __uint128_t(x) * __uint128_t(maxx);
                l = (uint64_t)m;
            }
        }
        return m.high_;
#else
        __uint128_t m = (__uint128_t)x * (__uint128_t)maxx;
        uint64_t l = (uint64_t)m;
        if(l < maxx) {
            uint64_t t = -maxx % maxx;
            while(l < t) {
                x = r.rand();
                m = (__uint128_t)x * (__uint128_t)maxx;
                l = (uint64_t)m;
            }
        }
        return (uint64_t)(m >> 64);
#endif
    }

} // namespace rand_impl

//--- RandomPCG32
//-----------------------------------------------------------------
RandomPCG32::RandomPCG32()
{
    srand(1234U);
}

RandomPCG32::RandomPCG32(uint32_t x)
{
    srand(x);
}

RandomPCG32::~RandomPCG32()
{
}

void RandomPCG32::srand(uint32_t x)
{
    uint32_t* state32 = reinterpret_cast<uint32_t*>(&state_);
    state32[0] = x;
    state32[1] = 1812433253UL * (state32[0] ^ (state32[0] >> 30)) + 1;
}

void RandomPCG32::srand(uint64_t x)
{
    state_ = x;
}

uint32_t RandomPCG32::rand()
{
    uint64_t x = state_;
    state_ = state_ * Multiplier + Increment;
    uint32_t count = static_cast<uint32_t>(x >> 59);
    x ^= x >> 18;
    return rand_impl::rotr32(static_cast<uint32_t>(x >> 27), count);
}

uint32_t RandomPCG32::range(uint32_t maxx)
{
    return rand_impl::range(*this, maxx);
}

float RandomPCG32::frand()
{
    return rand_impl::frandom_downey_opt32(*this);
}

//--- Random
//-----------------------------------------------------------------
Random::Random()
{
    srand(1234U, 5678U);
}

Random::Random(uint32_t x0, uint32_t x1)
{
    srand(x0, x1);
}

Random::Random(uint64_t x0, uint64_t x1)
{
    srand(x0, x1);
}

Random::~Random()
{
}

void Random::srand(uint32_t x0, uint32_t x1)
{
    state0_.srand(x0);
    state1_.srand(x1);
    x1_ = state1_.rand();
}

void Random::srand(uint64_t x0, uint64_t x1)
{
    state0_.srand(x0);
    state1_.srand(x1);
    x1_ = state1_.rand();
}

uint32_t Random::rand()
{
    uint32_t x = state0_.rand();
    if(0 == x) [[unlikely]] {
        x1_ = state1_.rand();
    }
    return x + x1_;
}

uint32_t Random::range(uint32_t maxx)
{
    return rand_impl::range(*this, maxx);
}

float Random::frand()
{
    return rand_impl::frandom_downey_opt32(*this);
}
} // namespace path