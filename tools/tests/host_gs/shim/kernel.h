#ifndef SHIM_KERNEL_H
#define SHIM_KERNEL_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef int16_t s16; typedef int8_t s8; typedef int64_t s64;
typedef unsigned __int128 u128;
#ifdef HOST_DCACHE                     /* (flight_dcache.py: memory as the DMA controller sees it) */
void host_written_back(const void *from, const void *to);
#define SyncDCache(a,b) host_written_back(a, b)
#define FlushCache(x) host_written_back(NULL, NULL)
#else
#define SyncDCache(a,b) ((void)0)
#define FlushCache(x) ((void)0)
#endif
#define DIntr() 0
#define EIntr() 0
#define UNCACHED_SEG(x) (x)
#define INTC_VBLANK_S 2
#define INTC_VBLANK_E 3
#define INTC_GS 0
#endif
