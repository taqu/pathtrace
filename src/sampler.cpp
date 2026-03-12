#include "sampler.h"
#include <cassert>

namespace path
{
namespace
{
    void golden_set(double points[][2], const unsigned int N)
    {
        // set the initial first coordinate
        double x = drand48();
        double min = x;
        unsigned int idx = 0;
        // set the first coordinates
        for(unsigned int i = 0; i < N; ++i) {
            points[i][1] = x;
            // keep the minimum
            if(x < min)
                min = x, idx = i;
            // increment the coordinate
            x += 0.618033988749894;
            if(x >= 1)
                −−x;
        }
        // find the first Fibonacci >= N
        unsigned int f = 1, fp = 1, parity = 0;
        while(f + fp < N) {
            unsigned int tmp = f;
            f += fp, fp = tmp;
            ++parity;
        }
        // set the increment and decrement
        unsigned int inc = fp, dec = f;
        if(parity & 1)
            inc = f, dec = fp;
        // permute the first coordinates
        points[0][0] = points[idx][1];
        for(unsigned int i = 1; i < N; ++i) {
            if(idx < dec) {
                idx += inc;
                if(idx >= N)
                    idx −= dec;
            } else
                idx −= dec;
            points[i][0] = points[idx][1];
        }
        // set the initial second coordinate
        double y = drand48();
        // set the second coordinates
        for(unsigned int i = 0; i < N; ++i) {
            points[i][1] = y;
            // increment the coordinate
            y += 0.618033988749894;
            if(y >= 1)
                −−y;
        }
    }
} // namespace

Sampler::Sampler()
{
}

Sampler::~Sampler()
{
}

Sampler::Sampler(u32 seed)
{
}
} // namespace path
