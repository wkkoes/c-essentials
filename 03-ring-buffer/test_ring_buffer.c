#include "ring_buffer.h"
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>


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

static void test_wraparound(void)
{
    ring_buffer_t rb;
    uint8_t buffer[4] = {0};
    uint8_t out = 0;

    assert(rb_init(&rb, buffer, 4) == RB_OK);

    assert(rb_push(&rb, 0x01) == RB_OK);
    assert(rb_push(&rb, 0x02) == RB_OK);
    assert(rb_push(&rb, 0x03) == RB_OK); //head = 3

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x01);
    assert(rb_count(&rb) == 2);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x02);
    assert(rb_count(&rb) == 1); //tail = 2

    assert(rb_push(&rb, 0x04) == RB_OK);
    assert(rb_push(&rb, 0x05) == RB_OK);
    assert(rb_push(&rb, 0x06) == RB_OK); //head = 6

    assert(rb_count(&rb) == 4);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x03);
    assert(rb_count(&rb) == 3);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x04);
    assert(rb_count(&rb) == 2);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x05);
    assert(rb_count(&rb) == 1);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x06);

    assert(rb_is_empty(&rb) == true);

    //loop test
    for(uint8_t i = 0; i < 50; i++)
    {
        assert(rb_push(&rb, i) == RB_OK);
        assert(rb_pop(&rb, &out) == RB_OK);
        assert(out == i);
    }
}

static void test_reset_and_nulls(void)
{
    ring_buffer_t rb;
    uint8_t buffer[4] = {0};
    uint8_t out = 0;

    ring_buffer_t rb_uninit = {0};

    assert(rb_init(&rb, buffer, 4) == RB_OK);

    assert(rb_push(&rb, 0x01) == RB_OK);
    assert(rb_push(&rb, 0x02) == RB_OK);

    assert(rb_reset(&rb) == RB_OK);
    assert(rb_is_empty(&rb) == true);
    assert(rb_count(&rb) == 0);

    assert(rb_push(&rb, 0x11) == RB_OK);
    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0x11);
    assert(rb_count(&rb) == 0);

    //NULL behaviour
    assert(rb_reset(NULL) == RB_ERR_NULL);
    assert(rb_push(NULL, 0x01) == RB_ERR_NULL);
    assert(rb_pop(&rb, NULL) == RB_ERR_NULL);
    assert(rb_pop(NULL, &out) == RB_ERR_NULL);
    assert(rb_peek(&rb, NULL) == RB_ERR_NULL);
    assert(rb_peek(NULL, &out) == RB_ERR_NULL);
    assert(rb_count(NULL) == 0);
    assert(rb_free_slots(NULL) == 0);
    assert(rb_is_empty(NULL) == true);
    assert(rb_is_full(NULL) == false);
    assert(rb_push(&rb_uninit, 0x01) == RB_ERR_NULL);

}

static void test_index_overflow(void)
{
    ring_buffer_t rb;
    uint8_t buffer[4] = {0};
    uint8_t out = 0;

    assert(rb_init(&rb, buffer, 4) == RB_OK);

    rb.head = SIZE_MAX - 1;
    rb.tail = SIZE_MAX - 1;

    assert(rb_push(&rb, 0xA1) == RB_OK); //head = SIZE_MAX
    assert(rb_push(&rb, 0xA2) == RB_OK); //head = 0
    assert(rb_push(&rb, 0xA3) == RB_OK); //head = 1
    assert(rb_push(&rb, 0xA4) == RB_OK); //head = 2

    assert(rb.tail == SIZE_MAX -1);
    assert(rb_is_full(&rb) == true);
    assert(rb_count(&rb) == 4);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0xA1);
    assert(rb_count(&rb) == 3);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0xA2);
    assert(rb_count(&rb) == 2);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0xA3);
    assert(rb_count(&rb) == 1);

    assert(rb_pop(&rb, &out) == RB_OK);
    assert(out == 0xA4);
    assert(rb_is_empty(&rb) == true);
}

static void test_write_read(void)
{
    ring_buffer_t rb;
    uint8_t buffer[8] = {0};
    uint8_t out[10] = {0};

    assert(rb_init(&rb, buffer, 8) == RB_OK);

    //casual write and partial read
    const uint8_t in1[4] = {1, 2, 3, 4};
    
    assert(rb_write(&rb, in1, 4) == 4);
    assert(rb_read(&rb, out, 2) == 2);
    assert(memcmp(out, in1, 2) == 0);

    //folding + clamp rb_write
    const uint8_t in2[8] = {5, 6, 7, 8, 9, 10, 11, 12};
    assert(rb_write(&rb, in2, 8) == 6);
    assert(rb_is_full(&rb) == true);

    //folding + clamp rb_read
    assert(rb_read(&rb, out, 10) == 8);

    uint8_t expected[8] = {3, 4, 5, 6, 7, 8, 9, 10};
    assert(memcmp(out, expected, 8) == 0);
    assert(rb_is_empty(&rb) == true);

    //NULL behaviour
    assert(rb_write(NULL, in1, 4) == 0);
    assert(rb_write(&rb, NULL, 4) == 0);
    assert(rb_write(&rb, in1, 0) == 0);

    assert(rb_read(NULL, out, 4) == 0);
    assert(rb_read(&rb, NULL, 4) == 0);
    assert(rb_read(&rb, out, 0) == 0);
}


int main(void)
{
    test_init();
    test_push_pop();
    test_wraparound();
    test_reset_and_nulls();
    test_index_overflow();
    test_write_read();
 
    printf("Tests done\n");
    return 0;
}