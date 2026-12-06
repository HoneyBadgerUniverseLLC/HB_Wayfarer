#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
void life_step(const uint8_t *,uint8_t *,size_t,size_t);
int main(void) {
    uint8_t a[25]={0}, b[25]={0}, c[25]={0};
    a[11]=a[12]=a[13]=1;
    life_step(a,b,5,5);
    c[7]=c[12]=c[17]=1;
    assert(!memcmp(b,c,25));
    life_step(b,c,5,5);
    assert(!memcmp(a,c,25));
    return 0;
}
