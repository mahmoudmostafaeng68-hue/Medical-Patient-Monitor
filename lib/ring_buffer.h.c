/*
 * ring_buffer.h - Circular Buffer Implementation
 */

#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include "std_types.h"

/* ===================== Ring Buffer Structure ===================== */
typedef struct {
    u8 *buffer;
    u16 head;
    u16 tail;
    u16 size;
    u16 count;
} RingBuffer_t;

/* ===================== Public API ===================== */
void RB_Init(RingBuffer_t *rb, u8 *buf, u16 size);
STD_ReturnType RB_Push(RingBuffer_t *rb, u8 data);
STD_ReturnType RB_Pop(RingBuffer_t *rb, u8 *data);
STD_ReturnType RB_Peek(RingBuffer_t *rb, u16 index, u8 *data);
u16 RB_Count(const RingBuffer_t *rb);
u16 RB_Capacity(const RingBuffer_t *rb);
void RB_Clear(RingBuffer_t *rb);
u8 RB_IsEmpty(const RingBuffer_t *rb);
u8 RB_IsFull(const RingBuffer_t *rb);

#endif /* RING_BUFFER_H */