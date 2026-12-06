#include <stddef.h>
#include <stdint.h>
/* Bounded, non-wrapping Conway grid. Buffers must be distinct. */
void life_step(const uint8_t *old, uint8_t *next, size_t w, size_t h)
{
    size_t x, y, xx, yy;
    for (y=0; y<h; ++y) for (x=0; x<w; ++x) {
        unsigned n=0;
        for (yy=y ? y-1 : 0; yy<h && yy<=y+1; ++yy)
            for (xx=x ? x-1 : 0; xx<w && xx<=x+1; ++xx)
                if (xx!=x || yy!=y) n += old[yy*w+xx]!=0;
        next[y*w+x] = n==3 || (n==2 && old[y*w+x]);
    }
}
