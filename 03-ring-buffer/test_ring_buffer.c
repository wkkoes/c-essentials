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

    assert(rb_is_empty(&rb) == true);
    assert(rb_is_full(&rb) == false);
    assert(rb_free_slots(&rb) == 4);
}

int main(void)
{
    test_init();

    printf("Tests done\n");
}