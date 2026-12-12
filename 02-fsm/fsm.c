#include "fsm.h"
#include <stddef.h>

void fsm_init(struct fsm_ctx *ctx)
{
    if(ctx == NULL) 
    {
        return;
    }

        ctx->state = STATE_DISABLED;
        ctx->is_homed = false;
        ctx->fault_count = 0;
}

static bool handle_disabled(struct fsm_ctx *ctx, fsm_event_t ev)
{
    switch(ev)
    {
        case EV_START_HOMING:
            ctx->state = STATE_HOMING;
            ctx->is_homed = false;
            return true;


        case EV_ENABLE:
            if(ctx->is_homed)
            {
                ctx->state = STATE_ENABLED;
                return true;
            }
            return false;
        

        case EV_FAULT:
            ctx->state = STATE_FAULT;
            ctx->is_homed = false;
            ctx->fault_count++;
            return true;
        
        case EV_DISABLE:
        case EV_HOMING_DONE:
        case EV_CLEAR_FAULT:
            return false;

    }
    return false;
}

static bool handle_homing(struct fsm_ctx *ctx, fsm_event_t ev)
{
    switch(ev)
    {
        case EV_HOMING_DONE:
            ctx->state = STATE_DISABLED;
            ctx->is_homed = true;
            return true;

        case EV_DISABLE:
            ctx->state = STATE_DISABLED;
            ctx->is_homed = false;
            return true;
        
        case EV_FAULT:
            ctx->state = STATE_FAULT;
            ctx->is_homed = false; 
            ctx->fault_count++;
            return true;

        case EV_ENABLE:
        case EV_START_HOMING:
        case EV_CLEAR_FAULT:
            return false;
    }
    return false;
}

static bool handle_enabled(struct fsm_ctx *ctx, fsm_event_t ev)
{
    switch(ev)
    {
        case EV_DISABLE:
            ctx->state = STATE_DISABLED;
            ctx->is_homed = true;
            return true;

        case EV_FAULT:
            ctx->state = STATE_FAULT;
            ctx->is_homed = false;
            ctx->fault_count++;
            return true;

        case EV_CLEAR_FAULT:
        case EV_ENABLE:
        case EV_START_HOMING:
        case EV_HOMING_DONE:
            return false;

    }
    return false;
} 

static bool handle_fault(struct fsm_ctx *ctx, fsm_event_t ev)
{
    switch(ev)
    {
        case EV_CLEAR_FAULT:
            ctx->state = STATE_DISABLED;
            ctx->is_homed = false;
            return true;

        case EV_DISABLE:
        case EV_ENABLE:
        case EV_FAULT:
        case EV_HOMING_DONE:
        case EV_START_HOMING:
            return false;
    }
    return false;
}

bool fsm_dispatch(struct fsm_ctx *ctx, fsm_event_t ev)
{
    if(ctx == NULL)
    {
        return false;
    }

    switch(ctx->state)
    {
        case STATE_DISABLED:
            return handle_disabled(ctx, ev);

        case STATE_HOMING:
            return handle_homing(ctx, ev);

        case STATE_ENABLED:
            return handle_enabled(ctx, ev);

        case STATE_FAULT:
            return handle_fault(ctx, ev);

        }
        return false;
}

const char *fsm_state_name(fsm_state_t state)
{
    switch(state)
    {
        case STATE_DISABLED:
            return "DISABLED";
        
        case STATE_ENABLED:
            return "ENABLED";
        
        case STATE_FAULT:
            return "FAULT";
        
        case STATE_HOMING:
            return "HOMING";

        default:
            return "UNKNOWN";
    }
}
