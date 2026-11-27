/*
 * ports/o134/accessors.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/accessors.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CARD_STATE (0x800DDA48u)

#define K_RESOURCE (0x800DDA2Cu)

#define K_CARD_OPERATION (744)
#define K_SAVE (760)

/* 800CD968 */
u32 o1_resource_handle(void)
{
    
    return mem_r32(K_RESOURCE);
}

/* 800D4D54 */
u32 o1_card_operation_clear(void)
{
    
    const u32 operation = mem_r32(mem_r32(K_CARD_STATE) + K_CARD_OPERATION);
    mem_w8(operation + 8, 0);
    return operation;
}

/* 800D5870 */
u32 o1_card_callback_clear(void)
{
    
    const u32 cards = mem_r32(K_CARD_STATE);
    mem_w32(cards + 40, 0);
    return cards;
}

/* 800D5A20 */
u32 o1_card_cursor(void)
{
    
    return ((u32)(mem_r16s(mem_r32(K_CARD_STATE) + 78)));
}

/* 800D5C74 */
u32 o1_save_pointer_address(void)
{
    
    return 0x800CC504u;
}

/* 800D5CF4 */
u32 o1_save_byte_45c(void)
{
    
    return mem_r32(mem_r32(K_CARD_STATE) + K_SAVE) + 0x45Cu;
}

/* 800D5D0C */
u32 o1_save_byte_45d(void)
{
    
    return mem_r32(mem_r32(K_CARD_STATE) + K_SAVE) + 0x45Du;
}

/* 800D5D24 */
u32 o1_save_byte_45e(void)
{
    
    return mem_r32(mem_r32(K_CARD_STATE) + K_SAVE) + 0x45Eu;
}

/* 800D5D3C */
u32 o1_save_byte_460(void)
{
    
    return mem_r32(mem_r32(K_CARD_STATE) + K_SAVE) + 0x460u;
}

/* 800D5968 */
void o1_empty_5968(void)
{  }

/* 800D8F34 */
void o1_empty_8f34(void)
{  }

/* 800DC424 */
void o1_empty_c424(void)
{  }

/* 800DC42C */
void o1_empty_c42c(void)
{  }

/* 800DC5E4 */
void o1_empty_c5e4(void)
{  }

/* 800DC694 */
void o1_empty_c694(void)
{  }

/* 800DC69C */
void o1_empty_c69c(void)
{  }

/* 800DC6A4 */
void o1_empty_c6a4(void)
{  }

/* 800DC6AC */
void o1_empty_c6ac(void)
{  }

/* 800DC6B4 */
void o1_empty_c6b4(void)
{  }

/* 800DC6BC */
void o1_empty_c6bc(void)
{  }
