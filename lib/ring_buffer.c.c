/*
 * ring_buffer.c - Circular Buffer Implementation
 */

#include "ring_buffer.h"

void RB_Init(RingBuffer_t *rb, u8 *buf, u16 size) {
    rb->buffer = buf;
    rb->size = size;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

STD_ReturnType RB_Push(RingBuffer_t *rb, u8 data) {
    if (rb->count >= rb->size) return E_NOK;
    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % rb->size;
    rb->count++;
    return E_OK;
}

STD_ReturnType RB_Pop(RingBuffer_t *rb, u8 *data) {
    if (rb->count == 0) return E_NOK;
    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->size;
    rb->count--;
    return E_OK;
}

u16 RB_Count(const RingBuffer_t *rb) {
    return rb->count;
}

u16 RB_Capacity(const RingBuffer_t *rb) {
    return rb->size;
}

void RB_Clear(RingBuffer_t *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

u8 RB_IsEmpty(const RingBuffer_t *rb) {
    return (rb->count == 0);
}

u8 RB_IsFull(const RingBuffer_t *rb) {
    return (rb->count >= rb->size);
}