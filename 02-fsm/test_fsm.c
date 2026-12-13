#include "fsm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define UNKNOWN_EVENT_STATE_BEHAVIOUR 99

static void setup_enabled_state(struct fsm_ctx *ctx)
{
    fsm_init(ctx);

    assert(fsm_dispatch(ctx, EV_START_HOMING));
    assert(fsm_dispatch(ctx, EV_HOMING_DONE));
    assert(fsm_dispatch(ctx, EV_ENABLE));
    assert(ctx->state == STATE_ENABLED);
    assert(ctx->is_homed == true);
}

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

static void test_defensive_null_invalid(void)
{
    struct fsm_ctx ctx;

    fsm_init(NULL);
    fsm_init(&ctx);

    assert(!fsm_dispatch(NULL, EV_ENABLE));
    assert(!fsm_dispatch(&ctx, (fsm_event_t)UNKNOWN_EVENT_STATE_BEHAVIOUR));
    assert(ctx.state == STATE_DISABLED);
    assert(strcmp(fsm_state_name((fsm_state_t)UNKNOWN_EVENT_STATE_BEHAVIOUR), "UNKNOWN") == 0);
}

static void test_happy_path(void)
{
    struct fsm_ctx ctx;
    fsm_init(&ctx);

    //DISABLED -> HOMING
    assert(fsm_dispatch(&ctx, EV_START_HOMING));
    assert(ctx.state == STATE_HOMING);
    assert(ctx.is_homed == false);

    //HOMING -> DISABLED
    assert(fsm_dispatch(&ctx, EV_HOMING_DONE));
    assert(ctx.is_homed == true);
    assert(ctx.state == STATE_DISABLED);

    //DISABLED -> ENABLED
    assert(fsm_dispatch(&ctx, EV_ENABLE));
    assert(ctx.state == STATE_ENABLED);

    //ENABLED -> DISABLED
    assert(fsm_dispatch(&ctx, EV_DISABLE));
    assert(ctx.state == STATE_DISABLED);
    assert(ctx.is_homed == true);

    //FAULT CHECK
    assert(ctx.fault_count == 0);
}

static void test_fault_and_recovery(void)
{
    struct fsm_ctx ctx;
    fsm_init(&ctx);

    setup_enabled_state(&ctx);

    //FAULT OCCURED
    assert(fsm_dispatch(&ctx, EV_FAULT));
    assert(ctx.state == STATE_FAULT);
    assert(ctx.is_homed == false);
    assert(ctx.fault_count == 1);

    //ILLEGAL EV_ENABLE
    assert(!fsm_dispatch(&ctx, EV_ENABLE));
    assert(ctx.state == STATE_FAULT);   
    assert(ctx.fault_count == 1);

    //RECOVERY
    assert(fsm_dispatch(&ctx, EV_CLEAR_FAULT));
    assert(ctx.state == STATE_DISABLED);
    assert(ctx.is_homed == false);
    assert(ctx.fault_count == 1);
}

 

int main(void)
{
    test_init_and_guard();
    test_defensive_null_invalid();
    test_happy_path();
    test_fault_and_recovery();

    printf("All tests passed\n");
    return 0;
}
