#include "ring_buffer.h"
#include <stdio.h>
#include <assert.h>


static void test_init(void)
{
    ring_buffer_t rb;
    uint8_t buffer[4] = {0};

    assert(rb_init(NULL, buffer, 8) == RB_ERR_NULL);
    assert(rb_init(&rb, NULL, 8) == RB_ERR_NULL);   
    
    assert(rb_init(&rb, buffer, 0) == RB_ERR_INVALID_SIZE);
    assert(rb_init(&rb, buffer, 3) == RB_ERR_INVALID_SIZE);

    assert(rb_init(&rb, buffer, 4) == RB_OK);

    assert(rb_count(&rb) == 0);
    assert(rb_is_empty(&rb) == true);
    assert(rb_is_full(&rb) == false);
    assert(rb_free_slots(&rb) == 4);
}

static void test_push_pop(void)
{
    ring_buffer_t rb;
    uint8_t buffer[4] = {0};
    uint8_t out = 0;

    assert(rb_init(&rb, buffer, 4) == RB_OK);

    assert(rb_pop(&rb, &out) == RB_ERR_EMPTY);
    assert(rb_peek(&rb, &out) == RB_ERR_EMPTY);

    assert(rb_push(&rb, 0x11) == RB_OK);
    assert(rb_push(&rb, 0x22) == RB_OK);
    assert(rb_push(&rb, 0x33) == RB_OK);
    assert(rb_push(&rb, 0x44) == RB_OK);

    assert(rb_is_full(&rb) == true);
    assert(rb_count(&rb) == 4);

    assert(rb_push(&rb, 0x55) == RB_ERR_FULL);
    assert(rb_count(&rb) == 4);

    assert(rb_peek(&rb, &out) == RB_OK);
    assert(out == 0x11);
    assert(rb_count(&rb) == 4);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x11);
    assert(rb_count(&rb) == 3);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x22);
    assert(rb_count(&rb) == 2);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x33);
    assert(rb_count(&rb) == 1);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x44);
    assert(rb_count(&rb) == 0);

    assert(rb_is_empty(&rb) == true);
}



int main(void)
{
    test_init();
    test_push_pop();

    printf("Tests done\n");
    return 0;
}