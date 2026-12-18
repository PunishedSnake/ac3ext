/*
 * ac3/gte_ks.h - the GTE command words the game uses, each with its own
 * native function (game/platform/gte.c: gte_k_<word>); logic/port.h's
 * gte_op calls it when its command is a constant. A word not listed still
 * works, through gte_op_slow.
 */
#ifndef AC3_GTE_KS_H
#define AC3_GTE_KS_H
#define GTE_KS(X) X(180001) X(280030) X(486012) X(480012) X(49E012) X(4A6412) X(496012) X(48E012) \
    X(41E012) X(4DA412) X(780010) X(190003D) X(198003D) X(980011) X(A00428) X(A80428) X(F8002A) \
    X(1A8003E) X(108041B) X(D80420) X(C8041E) X(168002E) X(158002D) X(680029) X(178000C) X(1400006)
#endif
