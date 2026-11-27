/*
 * core/stack.h - guest stack frames.
 *
 * The original functions keep locals on the PS1 stack and pass their
 * addresses to callees (output structures, temporary vectors). Those locals
 * must exist at the same guest addresses, so a function that had a stack
 * frame reserves it here:
 *
 *     GUEST_FRAME(frame, 0x48);               // sp -= 0x48 until return
 *     u32 info = FRAME_AT(frame, 0x20);       // guest address of a local
 *
 * The frame is released automatically when the C function returns.
 */
#ifndef AC3_CORE_STACK_H
#define AC3_CORE_STACK_H

#include "core/state.h"

struct guest_frame {
    u32 base;   /* guest address of the frame (the stack pointer inside it) */
    u32 size;   /* bytes reserved */
};

AC3_INLINE struct guest_frame guest_frame_push(u32 size)
{
    g_ac3.sp -= size;
    return (struct guest_frame){ g_ac3.sp, size };
}

AC3_INLINE void guest_frame_pop(struct guest_frame *frame) { g_ac3.sp += frame->size; }

#define GUEST_FRAME(name, size) \
    struct guest_frame name __attribute__((cleanup(guest_frame_pop))) = guest_frame_push(size)

#define FRAME_AT(frame, offset) ((frame).base + (u32)(offset))

#endif
