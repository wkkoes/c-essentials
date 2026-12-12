#include "fsm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_init_and_guard(void)
{
    struct fsm_ctx ctx;
    fsm_init(&ctx);

    assert(ctx.state == STATE_DISABLED);
    assert(ctx.is_homed  == false);
    assert(ctx.fault_count == 0);

    assert(!fsm_dispatch(&ctx, EV_ENABLE)); 
    assert(ctx.state == STATE_DISABLED);
}

int main(void)
{
    test_init_and_guard();

    printf("All tests passed\n");
    return 0;
}
