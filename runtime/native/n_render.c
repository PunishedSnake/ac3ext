/* Native: the game's model renderer (ACE3.BIN, resident).
 *
 *  80061768  draw_models(list a0, model table a1, work a2)
 *            per object: set the GTE translation from its rotation of the
 *            camera offset, RTPT every vertex into the work buffer (or one
 *            RTPS when the object is far), then emit its faces.
 *  800619E0  emit_quads_flat(work a0)   NCLIP + depth test, DPCS colour,
 *            9-word textured polys; near faces go to the subdivider 8006258C
 *  80061C3C  emit_quads_gouraud(work a0) same with DPCT colours, 13 words
 *
 * The comments give the guest address each piece comes from. Block edges (E)
 * sit exactly where the original executes a branch, jump, call or return.
 */
#include "native.h"

void nat_80061C3C(CPUState *__restrict cpu);
void nat_800619E0(CPUState *__restrict cpu);

#define SUBDIVIDE 0x8006258Cu

/* 80061A38 / 80061C8C: fetch the four vertex records of a quad, NCLIP the
 * first three, find the deepest Z of all four. Shared shape of both emitters;
 * returns with v0 = MAC0 read, edges taken. Expanded inline by the macro. */
#define QUAD_SETUP(BASE, IDX_ADDR, PC_SKIP_A, PC_A, PC_SKIP_B, PC_B, PC_SKIP_C, PC_C) \
    a1 = LW(IDX_ADDR);                                                             \
    a2 = a1 & 0xFF; a1 >>= 8; v0 = a2 << 4;                                       \
    a2 = a1 & 0xFF; a1 >>= 8; v1 = a2 << 4;                                       \
    a2 = a1 & 0xFF; a1 >>= 8;                                                     \
    t2 = BASE + v0; a0 = a1 << 4; v1 = BASE + v1; v0 = a2 << 4;                   \
    t1 = BASE + v0; a0 = BASE + a0;                                               \
    a1 = LW(t2);                                                                  \
    MTC2(13, LW(v1));                                                             \
    MTC2(14, LW(t1));                                                             \
    MTC2(12, a1);                                                                 \
    a2 = LW(a0);                                                                  \
    COP2(0x1400006);                                   /* NCLIP */               \
    a3 = LW(v1 + 4); v1 = LW(t2 + 4);                                             \
    v0 = (int32_t)a3 < (int32_t)v1;                                               \
    if (v0 == 0) E(PC_SKIP_A); else { E(PC_A); a3 = v1; }                         \
    a0 = LW(a0 + 4); v1 = LW(t1 + 4);                                             \
    v0 = (int32_t)a0 < (int32_t)v1;                                               \
    { int c_ = v0 == 0; v0 = (int32_t)a0 < (int32_t)a3;                           \
      if (c_) E(PC_SKIP_B); else { E(PC_B); a0 = v1; v0 = (int32_t)a0 < (int32_t)a3; } } \
    if (v0 == 0) E(PC_SKIP_C); else { E(PC_C); a0 = a3; }

/* ---- 80061768 ---------------------------------------------------------- */
void nat_80061768(CPUState *__restrict cpu)
{
    NAT_REGS_DECL;
    NAT_ENTER();
    SP -= 40;
    SW(SP + 24, s2); s2 = a0;
    SW(SP + 28, s3); s3 = a1;
    SW(SP + 16, s0); s0 = a2;
    t8 = 2096;
    SW(SP + 32, ra);
    SW(SP + 20, s1);
    CTC2(21, t8); CTC2(22, t8); CTC2(23, t8);         /* far colour */
    E(0x800619ACu);                                    /* j */
    for (;;) {
        /* 800619AC */
        a2 = LW(s2 + 8);
        v1 = 0x00200000u;
        v0 = ~a2 & v1;
        t7 = a2;
        if (v0 == 0) { E(0x800619C4u); break; }
        E(0x800617A4u);
        /* 800617A4 */
        v0 = ((a2 & 0x1FF) << 2) + s3;
        s1 = LW(v0);
        v0 = s0 + 20;
        t4 = LW(v0); t5 = LW(v0 + 4); t6 = LW(v0 + 8);
        CTC2(5, t4); CTC2(6, t5); CTC2(7, t6);
        MTC2(0, LW(s2));
        MTC2(1, LW(s2 + 4));
        v0 = a2 & 0x00400000u;
        if (v0 == 0) E(0x800617F8u);
        else {
            E(0x800617E8u);
            v0 = LW(s0 + 12); v1 = LW(s0 + 16);
            SW(s0 + 16, v0); SW(s0 + 12, v1);
        }
        /* 800617F8 */
        COP2(0x0480012);                               /* MVMVA rot * V0 + TR */
        t4 = s0 - 16;
        t3 = s0 + 32;
        v0 = a2 >> 16;
        t6 = v0 & 0x1F;
        a0 = LW(s1 + 4);
        t5 = LW(t3 + 48);
        a1 = a0 + 4;
        t2 = LW(a0);
        v0 = MFC2(25); v1 = MFC2(26);
        CTC2(5, v0);
        v0 = MFC2(27);
        CTC2(6, v1); CTC2(7, v0);
        v0 = (int32_t)v0 < 28673;
        v1 = a0 + 20;
        if (v0 == 0) {
            E(0x80061840u);
            /* 80061840: far object, one point */
            MTC2(0, LW(a1 + 20));
            MTC2(1, LW(a1 + 32));
            COP2(0x0180001);                           /* RTPS */
            SW(t3 + 48, MFC2(14));
            v0 = t6 << 2;
            v1 = LW(s0 + 16);
            a0 = LW(t3 + 48);
            v0 = v0 + v1;
            SW(v0, a0);
            E(0x800619A8u);                            /* j */
        } else {
            E(0x80061870u);
            /* 80061870 */
            t1 = LW(a0 + 4); t0 = LW(a1 + 4); a3 = LW(a1 + 8);
            v0 = LW(a1 + 12); a2 = LW(a1 + 16);
            a0 = v0 >> 16;
            for (;;) {
                /* 80061888 */
                MTC2(0, t1); MTC2(2, t0); MTC2(4, a3);
                MTC2(1, v0); MTC2(3, a0); MTC2(5, a2);
                v1 += 20; a1 += 20;
                COP2(0x0280030);                       /* RTPT */
                t2 -= 3; t4 += 48;
                t1 = LW(a1); t0 = LW(v1 - 12); a3 = LW(v1 - 8);
                v0 = LW(v1 - 4); a2 = LW(v1);
                a0 = v0 >> 16;
                SW(t4 + 0, MFC2(12)); SW(t4 + 4, MFC2(17)); SW(t4 + 8, MFC2(8));
                SW(t4 + 16, MFC2(13)); SW(t4 + 20, MFC2(18)); SW(t4 + 24, MFC2(8));
                SW(t4 + 32, MFC2(14)); SW(t4 + 36, MFC2(19)); SW(t4 + 40, MFC2(8));
                if ((int32_t)t2 > 0) E(0x80061888u);
                else { E(0x800618F8u); break; }
            }
            /* 800618F8 */
            v0 = t7 << 16; v0 = t7 & v0; t7 ^= v0;
            v0 = 0x08000000u; v0 = t7 & v0;
            { int c = v0 == 0; v0 = 0x02000000u;
              if (c) E(0x80061918u); else { E(0x80061914u); SW(t3 + 32, t5); } }
            /* 80061918 */
            v0 = t7 & v0;
            { int c = v0 == 0; v0 = t6 << 2;
              if (c) E(0x8006193Cu);
              else { E(0x80061924u); v1 = LW(s0 + 12); v0 = v0 + v1; t5 = LW(v0 - 4); SW(t3 + 0, t5); } }
            /* 8006193C */
            v0 = 0x04000000u; v0 = t7 & v0;
            { int c = v0 == 0; v0 = t6 << 2;
              if (c) E(0x80061964u);
              else { E(0x8006194Cu); v1 = LW(s0 + 12); v0 = v0 + v1; t5 = LW(v0); SW(t3 + 16, t5); } }
            /* 80061964 */
            v0 = t6 << 2;
            v1 = LW(s0 + 16);
            a0 = LW(t3 + 48);
            v0 = v0 + v1;
            SW(v0, a0);
            v0 = LW(s1 + 4);
            v0 += 4;
            SW(s0 + 560, v0);
            v0 = LW(s1 + 16);
            a0 = s0;
            SW(s0 + 8, v0);
            NAT_CALL_NATIVE(nat_80061C3C, 0x80061C3Cu, 0x80061998u);
            /* 80061998 */
            v0 = LW(s1 + 12);
            a0 = s0;
            SW(s0 + 8, v0);
            NAT_CALL_NATIVE(nat_800619E0, 0x800619E0u, 0x800619A8u);
        }
        /* 800619A8 */
        s2 += 12;
    }
    /* 800619C4 */
    ra = LW(SP + 32); s3 = LW(SP + 28); s2 = LW(SP + 24); s1 = LW(SP + 20); s0 = LW(SP + 16);
    SP += 40;
    NAT_RETURN();
}

/* ---- 800619E0 ---------------------------------------------------------- */
void nat_800619E0(CPUState *__restrict cpu)
{
    NAT_REGS_DECL;
    NAT_ENTER();
    SP -= 56;
    SW(SP + 36, s5); s5 = a0;
    SW(SP + 32, s4); s4 = 0;
    SW(SP + 24, s2); s2 = s5 + 32;
    SW(SP + 48, ra);
    SW(SP + 44, s7);
    SW(SP + 40, s6);
    SW(SP + 28, s3);
    SW(SP + 20, s1);
    SW(SP + 16, s0);
    v0 = LW(s5 + 8);
    t0 = LW(s5 + 4);
    s7 = LW(s5 + 0);
    s6 = LW(v0);
    { int c = (int32_t)s6 <= 0; s3 = v0 + 4;
      if (c) { E(0x80061C0Cu); goto done; } E(0x80061A30u); }
    s1 = s5 + 564;
    s0 = v0 + 36;
    for (;;) {
        /* 80061A38 */
        QUAD_SETUP(s2, s0 - 16, 0x80061AB0u, 0x80061AACu, 0x80061AD0u, 0x80061AC8u, 0x80061ADCu, 0x80061AD8u)
        /* 80061ADC */
        v0 = MFC2(24);
        MTC2(12, a2);
        { int c = (int32_t)v0 > 0; v0 = a0 - 121;
          if (c) E(0x80061B00u);
          else {
              E(0x80061AECu);
              COP2(0x1400006);                         /* NCLIP, 4th vertex */
              v0 = MFC2(24);
              int c2 = (int32_t)v0 >= 0; v0 = a0 - 121;
              if (c2) { E(0x80061BF8u); goto next; }
              E(0x80061B00u);
          } }
        /* 80061B00 */
        v0 = v0 < 30591u;
        { int c = v0 == 0; a0 = (uint32_t)((int32_t)a0 >> 3);
          if (c) { E(0x80061BF8u); goto next; } E(0x80061B0Cu); }
        v0 = (int32_t)a0 < 911;
        { int c = v0 != 0; v1 = 0x00FF0000u;
          if (c) { E(0x80061B88u); goto near; } E(0x80061B18u); }
        /* 80061B18 */
        MTC2(8, LW(t2 + 8));
        MTC2(6, LW(s3 + 32));
        a0 <<= 2;
        a0 = s7 + a0;
        SW(t0 + 8, a1);
        v0 = LW(a0);
        v1 = 0x09000000u;
        v0 |= v1;
        SW(t0, v0);
        v0 = (t0 << 8) >> 8;
        SW(a0, v0);
        COP2(0x0780010);                               /* DPCS */
        a1 = LW(s0 - 4); a2 = LW(s0 - 12); a0 = LW(s0 - 8);
        SW(t0 + 28, a1);
        a1 >>= 16;
        SW(t0 + 12, a2);
        SW(t0 + 20, a0);
        SW(t0 + 36, a1);
        SW(t0 + 4, MFC2(22));
        SW(t0 + 16, MFC2(13));
        SW(t0 + 24, MFC2(14));
        SW(t0 + 32, MFC2(12));
        t0 += 40;
        E(0x80061BF8u);                                /* j */
        goto next;
    near:
        /* 80061B88 */
        SW(s5 + 612, a0);
        v0 = LW(s3);
        SW(s5 + 564, v0);
        a1 = LW(s0 - 24); a2 = LW(s0 - 20);
        SW(s1 + 8, a1); SW(s1 + 12, a2);
        a1 = LW(s0 - 12); a2 = LW(s0 - 8); a0 = LW(s0 - 4);
        v1 |= 0xFFFF;
        SW(s1 + 28, a0);
        a0 = s1;
        SW(s1 + 20, a1); SW(s1 + 24, a2);
        v0 = LW(s0);
        a1 = s5;
        v0 &= v1;
        v1 = 0x3C000000u;
        v0 |= v1;
        SW(s1 + 32, v0); SW(s1 + 36, v0); SW(s1 + 40, v0); SW(s1 + 44, v0);
        SW(s5 + 4, t0);
        NAT_CALL_GUEST(SUBDIVIDE, 0x80061BF4u);
        t0 = v0;                                       /* 80061BF4 */
    next:
        /* 80061BF8 */
        s4 += 1;
        s0 += 36;
        v0 = (int32_t)s4 < (int32_t)s6;
        s3 += 36;
        if (v0 != 0) E(0x80061A38u);
        else { E(0x80061C0Cu); break; }
    }
done:
    /* 80061C0C */
    SW(s5 + 4, t0);
    ra = LW(SP + 48); s7 = LW(SP + 44); s6 = LW(SP + 40); s5 = LW(SP + 36);
    s4 = LW(SP + 32); s3 = LW(SP + 28); s2 = LW(SP + 24); s1 = LW(SP + 20); s0 = LW(SP + 16);
    SP += 56;
    NAT_RETURN();
}

/* ---- 80061C3C ---------------------------------------------------------- */
void nat_80061C3C(CPUState *__restrict cpu)
{
    NAT_REGS_DECL;
    NAT_ENTER();
    SP -= 48;
    SW(SP + 32, s4); s4 = a0;
    SW(SP + 28, s3); s3 = 0;
    SW(SP + 20, s1); s1 = s4 + 32;
    SW(SP + 44, ra);
    SW(SP + 40, s6);
    SW(SP + 36, s5);
    SW(SP + 24, s2);
    SW(SP + 16, s0);
    v0 = LW(s4 + 8);
    t0 = LW(s4 + 4);
    s6 = LW(s4 + 0);
    s5 = LW(v0);
    { int c = (int32_t)s5 <= 0; s2 = v0 + 4;
      if (c) { E(0x80061E24u); goto done; } E(0x80061C88u); }
    s0 = v0 + 28;
    for (;;) {
        /* 80061C8C */
        QUAD_SETUP(s1, s0 - 8, 0x80061D04u, 0x80061D00u, 0x80061D24u, 0x80061D1Cu, 0x80061D30u, 0x80061D2Cu)
        /* 80061D30 */
        v0 = MFC2(24);
        MTC2(12, a2);
        { int c = (int32_t)v0 > 0; v0 = a0 - 121;
          if (c) E(0x80061D54u);
          else {
              E(0x80061D40u);
              COP2(0x1400006);                         /* NCLIP, 4th vertex */
              v0 = MFC2(24);
              int c2 = (int32_t)v0 >= 0; v0 = a0 - 121;
              if (c2) { E(0x80061E10u); goto next; }
              E(0x80061D54u);
          } }
        /* 80061D54 */
        v0 = v0 < 30591u;
        { int c = v0 == 0; a0 = (uint32_t)((int32_t)a0 >> 3);
          if (c) { E(0x80061E10u); goto next; } E(0x80061D60u); }
        v0 = (int32_t)a0 < 911;
        if (v0 != 0) { E(0x80061DF8u); goto near; }
        E(0x80061D6Cu);
        /* 80061D6C */
        MTC2(8, LW(t2 + 8));
        MTC2(6, LW(s2 + 32));
        MTC2(20, LW(s2 + 36));
        MTC2(21, LW(s2 + 40));
        MTC2(22, LW(s2 + 44));
        SW(t0 + 8, a1);
        COP2(0x0F8002A);                               /* DPCT */
        a0 <<= 2;
        a0 = s6 + a0;
        v0 = LW(a0);
        v1 = 0x0C000000u;
        v0 |= v1;
        SW(t0, v0);
        v0 = (t0 << 8) >> 8;
        SW(a0, v0);
        a1 = LW(s0 + 4); a2 = LW(s0 - 4); a0 = LW(s0);
        SW(t0 + 16, MFC2(20));
        SW(t0 + 28, MFC2(21));
        SW(t0 + 40, MFC2(22));
        SW(t0 + 12, a2);
        SW(t0 + 24, a0);
        COP2(0x0780010);                               /* DPCS */
        SW(t0 + 36, a1);
        a1 >>= 16;
        SW(t0 + 48, a1);
        SW(t0 + 4, MFC2(22));
        SW(t0 + 20, MFC2(13));
        SW(t0 + 32, MFC2(14));
        SW(t0 + 44, MFC2(12));
        t0 += 52;
        E(0x80061E10u);                                /* j */
        goto next;
    near:
        /* 80061DF8 */
        SW(s4 + 612, a0);
        a0 = s2;
        a1 = s4;
        SW(s4 + 4, t0);
        NAT_CALL_GUEST(SUBDIVIDE, 0x80061E0Cu);
        t0 = v0;                                       /* 80061E0C */
    next:
        /* 80061E10 */
        s3 += 1;
        s0 += 48;
        v0 = (int32_t)s3 < (int32_t)s5;
        s2 += 48;
        if (v0 != 0) E(0x80061C8Cu);
        else { E(0x80061E24u); break; }
    }
done:
    /* 80061E24 */
    SW(s4 + 4, t0);
    ra = LW(SP + 44); s6 = LW(SP + 40); s5 = LW(SP + 36); s4 = LW(SP + 32);
    s3 = LW(SP + 28); s2 = LW(SP + 24); s1 = LW(SP + 20); s0 = LW(SP + 16);
    SP += 48;
    NAT_RETURN();
}
