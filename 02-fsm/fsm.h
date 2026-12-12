#ifndef FSM_H
#define FSM_H

#include <stdint.h>
#include <stdbool.h>


typedef enum {
    STATE_DISABLED,
    STATE_HOMING,
    STATE_ENABLED, 
    STATE_FAULT
} fsm_state_t;

typedef enum {
    EV_START_HOMING,
    EV_HOMING_DONE,
    EV_ENABLE,
    EV_DISABLE,
    EV_FAULT,
    EV_CLEAR_FAULT
} fsm_event_t;


struct fsm_ctx {
    fsm_state_t state;
    bool is_homed;
    uint32_t fault_count;
};

void fsm_init(struct fsm_ctx *ctx);
bool fsm_dispatch(struct fsm_ctx *ctx, fsm_event_t ev);
const char *fsm_state_name(fsm_state_t state);


#endif