#ifndef INC_PATH_SAMPLER_H_
#define INC_PATH_SAMPLER_H_
#include "path.h"
namespace path
{
    class Sampler
{
public:
    Sampler();
    ~Sampler();
    Sampler(u32 seed);
private:
    Sampler(const Sampler&) = delete;
    Sampler& operator=(const Sampler&) = delete;
};

}
#endif // INC_PATH_SAMPLER_H_
