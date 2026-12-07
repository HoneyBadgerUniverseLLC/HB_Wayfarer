#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

void life_step(const uint8_t *, uint8_t *, size_t, size_t);

/* Independent small-grid oracle: inspect every cell by coordinate distance. */
static void check_all(size_t w, size_t h)
{
    unsigned pattern, limit = 1u << (w*h);
    uint8_t old[9], next[9];
    for (pattern=0; pattern<limit; ++pattern) {
        size_t i, j;
        for (i=0; i<w*h; ++i)
            old[i] = (pattern & (1u << i)) ? 7 : 0;
        memset(next, 0xa5, sizeof next);
        life_step(old, next, w, h);
        for (i=0; i<w*h; ++i) {
            unsigned n=0;
            for (j=0; j<w*h; ++j) {
                int dx=(int)(i%w)-(int)(j%w);
                int dy=(int)(i/w)-(int)(j/w);
                if (i!=j && dx>=-1 && dx<=1 && dy>=-1 && dy<=1)
                    n += old[j]!=0;
            }
            assert(next[i] == (n==3 || (n==2 && old[i]!=0)));
        }
        for (; i<sizeof next; ++i) assert(next[i]==0xa5);
        for (i=0; i<w*h; ++i)
            assert(old[i] == ((pattern & (1u << i)) ? 7 : 0));
    }
}

int main(void)
{
    uint8_t a[25]={0}, b[25]={0}, c[25]={0};
    uint8_t sentinel=0xa5;
    a[11]=a[12]=a[13]=1;
    life_step(a,b,5,5);
    c[7]=c[12]=c[17]=1;
    assert(!memcmp(b,c,25));
    life_step(b,c,5,5);
    assert(!memcmp(a,c,25));

    check_all(3,3);
    check_all(1,3);
    check_all(3,1);
    check_all(2,2);
    check_all(1,1);
    life_step(NULL,&sentinel,0,3);
    life_step(NULL,&sentinel,3,0);
    life_step(NULL,&sentinel,SIZE_MAX,2);
    assert(sentinel==0xa5);
    return 0;
}
