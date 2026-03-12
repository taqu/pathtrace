#ifndef INC_PATH_RANDOM_H_
#define INC_PATH_RANDOM_H_
#include <cstdint>

namespace path
{
//--- RandomPCG32
//-----------------------------------------------------------------
class RandomPCG32
{
public:
    inline static constexpr uint64_t Multiplier = 6364136223846793005ULL;
    inline static constexpr uint64_t Increment = 1442695040888963407ULL;

    RandomPCG32();
    explicit RandomPCG32(uint32_t x);
    ~RandomPCG32();

    void srand(uint32_t x);
    void srand(uint64_t x);
    uint32_t rand();
    uint32_t range(uint32_t maxx);
    float frand();
private:
    uint64_t state_;
};

//--- Random
//-----------------------------------------------------------------
class Random
{
public:
    Random();
    Random(uint32_t x0, uint32_t x1);
    Random(uint64_t x0, uint64_t x1);
    ~Random();

    void srand(uint32_t x0, uint32_t x1);
    void srand(uint64_t x0, uint64_t x1);
    uint32_t rand();
    uint32_t range(uint32_t maxx);
    float frand();
private:
    Random(const Random&) = delete;
    Random& operator=(const Random&) = delete;

    RandomPCG32 state0_;
    RandomPCG32 state1_;
    uint32_t x1_;
};
} // namespace path
#endif // INC_PATH_RANDOM_H_
