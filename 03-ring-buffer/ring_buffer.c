#include "ring_buffer.h"
#include <string.h>


rb_status_t rb_init(ring_buffer_t *rb, uint8_t *buffer, size_t capacity)
{
    if((rb == NULL) || (buffer == NULL))
    {
        return RB_ERR_NULL;
    }

    if((capacity == 0) || ((capacity & (capacity - 1)) != 0))
    {
        return RB_ERR_INVALID_SIZE;
    }

    rb->buffer = buffer;
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    
    return RB_OK;

}

rb_status_t rb_reset(ring_buffer_t *rb)
{
    if(rb == NULL)
    {
        return RB_ERR_NULL;
    }

    rb->head = 0;
    rb->tail = 0;

    return RB_OK;
}

size_t rb_count(const ring_buffer_t *rb)
{
    if(rb == NULL)
    {
        return 0;
    }

    return rb->head - rb->tail;
}

size_t rb_free_slots(const ring_buffer_t *rb)
{
    if(rb == NULL)
    {
        return 0;
    }

    return rb->capacity - rb_count(rb);
}

bool rb_is_empty(const ring_buffer_t *rb)
{

    if(rb == NULL)
    {
        return true; //non existing buffer ==> no data
    }

    return rb_count(rb) == 0;
}

bool rb_is_full(const ring_buffer_t *rb)
{
    if(rb == NULL)
    {
        return false; //non existing buffer ==> not full for sure
    }

    return rb_count(rb) == rb->capacity;
}

rb_status_t rb_push(ring_buffer_t *rb, uint8_t data)
{
    if((rb == NULL) || (rb->buffer == NULL))
    {
        return RB_ERR_NULL;
    }

    if(rb_is_full(rb))
    {
        return RB_ERR_FULL;
    }

    size_t idx = rb->head & (rb->capacity - 1); 
    
    rb->buffer[idx] = data;
    rb->head++;

    return RB_OK;
}

rb_status_t rb_pop(ring_buffer_t *rb, uint8_t *out)
{
    if((rb == NULL) || (rb->buffer == NULL) || (out == NULL))
    {
        return RB_ERR_NULL;
    }

    if(rb_is_empty(rb))
    {
        return RB_ERR_EMPTY;
    }

    size_t idx = rb->tail & (rb->capacity - 1);

    *out = rb->buffer[idx];
    rb->tail++;

    return RB_OK;
}

rb_status_t rb_peek(const ring_buffer_t *rb, uint8_t *out)
{
    if((rb == NULL) || (rb->buffer == NULL) || (out == NULL))
    {
        return RB_ERR_NULL;
    }

    if(rb_is_empty(rb))
    {
        return RB_ERR_EMPTY;
    }

    size_t idx = rb->tail & (rb->capacity - 1);
    *out = rb->buffer[idx];

    return RB_OK;
}


static size_t min_size(size_t a, size_t b)
{
    return (a < b) ? a : b;
}



size_t rb_write(ring_buffer_t *rb, const uint8_t *data, size_t length)
{
    if((rb == NULL) || (data == NULL) || (rb->buffer == NULL) || (length == 0))
    {
        return 0;
    }


    size_t to_write = min_size(length, rb_free_slots(rb));
    if(to_write == 0)
    {
        return 0;
    }

    size_t idx = rb->head & (rb->capacity - 1);
    size_t space_to_end = rb->capacity - idx;

    size_t first_chunk = min_size(to_write, space_to_end);
    size_t second_chunk = to_write - first_chunk;

    memcpy(&rb->buffer[idx], data, first_chunk);

    if(second_chunk > 0)
    {
        memcpy(rb->buffer, &data[first_chunk], second_chunk);
    }

    rb->head += to_write;
    return to_write;
}

size_t rb_read(ring_buffer_t *rb, uint8_t *out, size_t length)
{
    if((rb == NULL) || (out == NULL) || (rb->buffer == NULL) || (length == 0))
    {
        return 0;
    }

    size_t to_read = min_size(length, rb_count(rb));
    if(to_read == 0)
    {
        return 0;
    }

    size_t idx = rb->tail & (rb->capacity - 1);
    size_t space_to_end = rb->capacity - idx;

    size_t first_chunk = min_size(to_read, space_to_end);
    size_t second_chunk = to_read - first_chunk;

    memcpy(out, &rb->buffer[idx], first_chunk);

    if(second_chunk > 0)
    {
        memcpy(out + first_chunk, rb->buffer, second_chunk);
    }

    rb->tail += to_read;
    return to_read;
}