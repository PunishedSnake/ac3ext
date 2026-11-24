/* GTE (COP2). M1 status: register file only; command execution is a stub.
 * Plan: port the transform/lighting ops to VU0 macro mode (milestone M2),
 * using psxrecomp's gte.cpp as the reference for exact PS1 results. */
#include "ac3rt.h"

uint32_t gte_read_data(CPUState *cpu, uint8_t reg)              { return cpu->gte_data[reg & 31]; }
uint32_t gte_read_ctrl(CPUState *cpu, uint8_t reg)              { return cpu->gte_ctrl[reg & 31]; }
void     gte_write_data(CPUState *cpu, uint8_t reg, uint32_t v) { cpu->gte_data[reg & 31] = v; }
void     gte_write_ctrl(CPUState *cpu, uint8_t reg, uint32_t v) { cpu->gte_ctrl[reg & 31] = v; }

void gte_execute(CPUState *cpu, uint32_t cmd)
{
    static uint32_t warned[64];
    uint32_t op = cmd & 0x3F;
    (void)cpu;
    if (!warned[op]++)
        rt_log("GTE: command %02" PRIX32 " not implemented yet (cmd %08" PRIX32 ")\n", op, cmd);
}

/* Precision (PGXP-style) hook: unused, the VU0 GTE will keep sub-pixel results itself. */
void gte_precision_store_word(uint32_t addr, uint8_t reg) { (void)addr; (void)reg; }
