#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>


typedef enum {
    RB_OK = 0,
    RB_ERR_NULL,
    RB_ERR_INVALID_SIZE,
    RB_ERR_FULL,
    RB_ERR_EMPTY
} rb_status_t;

typedef struct {
    uint8_t *buffer;
    size_t tail;
    size_t head;
    size_t capacity;
} ring_buffer_t;


rb_status_t rb_init(ring_buffer_t *rb, uint8_t *buffer, size_t capacity);
rb_status_t rb_reset(ring_buffer_t *rb);

rb_status_t rb_push(ring_buffer_t *rb, uint8_t data);
rb_status_t rb_pop(ring_buffer_t *rb, uint8_t *out);
rb_status_t rb_peek(const ring_buffer_t *rb, uint8_t *out);

bool rb_is_empty(const ring_buffer_t *rb);
bool rb_is_full(const ring_buffer_t *rb);

size_t rb_count(const ring_buffer_t *rb);
size_t rb_free_slots(const ring_buffer_t *rb);

size_t rb_write(ring_buffer_t *rb, const uint8_t *data, size_t length);
size_t rb_read(ring_buffer_t *rb, uint8_t *out, size_t length);


#endif /* RING_BUFFER_H */