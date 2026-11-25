/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8003c250 */
/* upstream candidate. loop */


void resident_hud_frame_templates_8003c250(void)

{
  undefined2 uVar1;
  short *psVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  do {
    uVar7 = 0;
    iGp00000438 = *(int *)(iGp00000434 + iVar9 * 4);
    iVar6 = 0xacc;
                    /* Possible PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
    *(undefined *)(iGp00000438 + 0xaab) = 0x2e;
    *(undefined *)(iGp00000438 + 0xaa8) = 99;
    *(undefined *)(iGp00000438 + 0xaa9) = 99;
    *(undefined *)(iGp00000438 + 0xaaa) = 99;
    *(undefined2 *)(iGp00000438 + 0xaba) = 5;
    *(undefined *)(iGp00000438 + 0xaa7) = 9;
    *(undefined2 *)(iGp00000438 + 0xab2) = 0x5714;
    do {
      uVar3 = uVar7 & 3;
      psVar2 = &DAT_800b108c + uVar3 * 4;
      iVar5 = iGp00000438 + iVar6;
                    /* Probable PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
      *(undefined *)(iVar5 + 7) = 0x2e;
      *(undefined2 *)(iVar5 + 0x16) = 0x36;
      *(undefined *)(iVar5 + 3) = 9;
      *(undefined *)(iVar5 + 4) = 0x80;
      *(undefined *)(iVar5 + 5) = 0x80;
      *(undefined *)(iVar5 + 6) = 0x80;
      *(undefined2 *)(iVar5 + 0xe) = 0x7f99;
      *(short *)(iVar5 + 8) = *psVar2;
      *(undefined2 *)(iVar5 + 10) = (&DAT_800b1090)[uVar3 * 4];
      *(short *)(iVar5 + 0x10) = *psVar2 + 0x20;
      *(undefined2 *)(iVar5 + 0x12) = (&DAT_800b1090)[uVar3 * 4];
      *(short *)(iVar5 + 0x18) = *psVar2;
      *(short *)(iVar5 + 0x1a) = (&DAT_800b1090)[uVar3 * 4] + 0x20;
      iVar4 = uVar3 * 4;
      *(short *)(iVar5 + 0x20) = *psVar2 + 0x20;
      *(short *)(iVar5 + 0x22) = (&DAT_800b1090)[uVar3 * 4] + 0x20;
      *(undefined1 *)(iVar5 + 0xc) = (&DAT_800b10ac)[iVar4];
      *(undefined1 *)(iVar5 + 0xd) = (&DAT_800b10bc)[iVar4];
      *(undefined1 *)(iVar5 + 0x14) = (&DAT_800b10ad)[iVar4];
      *(undefined1 *)(iVar5 + 0x15) = (&DAT_800b10bd)[iVar4];
      *(undefined1 *)(iVar5 + 0x1c) = (&DAT_800b10ae)[iVar4];
      *(undefined1 *)(iVar5 + 0x1d) = (&DAT_800b10be)[iVar4];
      uVar7 = uVar7 + 1;
      *(undefined1 *)(iVar5 + 0x24) = (&DAT_800b10af)[iVar4];
      *(undefined1 *)(iVar5 + 0x25) = (&DAT_800b10bf)[iVar4];
      iVar6 = iVar6 + 0x28;
    } while ((int)uVar7 < 8);
    iVar8 = 0;
    iVar5 = 0xb94;
    iVar4 = 0xaf4;
    iVar6 = iGp00000438;
    do {
      uVar3 = iGp00000438 + iVar5;
      iVar5 = iVar5 + 0x28;
      uVar7 = iGp00000438 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar8 = iVar8 + 1;
      *(uint *)(iVar6 + 0xacc) = *(uint *)(iVar6 + 0xacc) & 0xff000000 | uVar7 & 0xffffff;
      *(uint *)(iVar6 + 0xb6c) = *(uint *)(iVar6 + 0xb6c) & 0xff000000 | uVar3 & 0xffffff;
      iVar6 = iVar6 + 0x28;
    } while (iVar8 < 3);
    iVar4 = 0;
    *(undefined2 *)(iGp00000438 + 0xc1a) = 0x7f18;
    *(undefined *)(iGp00000438 + 0xc19) = 0x37;
    *(undefined2 *)(iGp00000438 + 0xc1c) = 0x50;
                    /* Possible PsyQ macro: setSprt() */
    *(undefined *)(iGp00000438 + 0xc13) = 100;
    *(undefined2 *)(iGp00000438 + 0xc1e) = 0x49;
    *(undefined *)(iGp00000438 + 0xc0f) = 4;
    *(undefined *)(iGp00000438 + 0xc18) = 0;
    *(undefined2 *)(iGp00000438 + 0xc14) = 6;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)(iGp00000438 + 0xc13) = 0x66;
    *(undefined2 *)(iGp00000438 + 0xc16) = 0xc;
    *(undefined2 *)(iGp00000438 + 0xc2e) = 0x7f98;
                    /* Possible PsyQ macro: setSprt() */
    *(undefined *)(iGp00000438 + 0xc27) = 100;
                    /* Possible PsyQ macro: setPolyFT4() + setShadeTex(polyFT4, 1) */
    *(undefined *)(iGp00000438 + 0xc2d) = 0x2d;
    *(undefined *)(iGp00000438 + 0xc23) = 4;
    *(undefined *)(iGp00000438 + 0xc2c) = 0;
    *(undefined2 *)(iGp00000438 + 0xc32) = 10;
    *(undefined2 *)(iGp00000438 + 0xc28) = 10;
                    /* Possible PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
    *(undefined *)(iGp00000438 + 0xc27) = 0x66;
    *(undefined2 *)(iGp00000438 + 0xc30) = 0xc;
    *(undefined2 *)(iGp00000438 + 0xc2a) = 0xc;
    *(undefined *)(iGp00000438 + 0xa97) = 1;
    *(undefined *)(iGp00000438 + 0xa9f) = 1;
    iVar6 = 0xc34;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0xa98) = 0xe1000236;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000438 + 0xaa0) = 0xe1000236;
    do {
      iVar5 = iGp00000438 + iVar6;
      *(undefined *)(iVar5 + 3) = 3;
                    /* Probable PsyQ macro: setTile() + setSemiTrans(tile, 1) */
      *(undefined *)(iVar5 + 7) = 0x62;
      *(undefined *)(iVar5 + 4) = 0;
      *(undefined *)(iVar5 + 5) = 0;
      *(undefined *)(iVar5 + 6) = 0;
      iVar4 = iVar4 + 1;
      *(undefined2 *)(iVar5 + 8) = DAT_800b108c;
      uVar1 = DAT_800b1090;
      *(undefined2 *)(iVar5 + 0xc) = 0x40;
      *(undefined2 *)(iVar5 + 0xe) = 0x40;
      *(undefined2 *)(iVar5 + 10) = uVar1;
      iVar6 = iVar6 + 0x10;
    } while (iVar4 < 2);
    iVar9 = iVar9 + 1;
    *(undefined4 *)(iGp00000438 + 0xa5c) = 0xe6000000;
    *(undefined4 *)(iGp00000438 + 0xa60) = 0;
    *(undefined4 *)(iGp00000438 + 0xa68) = 0xe6000002;
    *(undefined4 *)(iGp00000438 + 0xa6c) = 0;
    *(undefined4 *)(iGp00000438 + 0xa74) = 0xe6000000;
    *(undefined4 *)(iGp00000438 + 0xa78) = 0;
    *(undefined4 *)(iGp00000438 + 0xa80) = 0xe6000002;
    *(undefined4 *)(iGp00000438 + 0xa84) = 0;
    *(undefined4 *)(iGp00000438 + 0xa8c) = 0xe6000000;
    *(undefined4 *)(iGp00000438 + 0xa90) = 0;
  } while (iVar9 < 2);
  return;
}



/* 8003c5b0 */
/* upstream candidate. Purpose unresolved */


void resident_radar_update_8003c5b0(undefined4 param_1)

{
  resident_radar_begin_8003c650();
  resident_radar_center_8003d08c(param_1);
  resident_radar_mark_ranges_8003d138();
  resident_radar_zoom_8003d280();
  resident_radar_frame_draw_8003d458();
  resident_radar_ground_draw_8003d5c0(param_1);
  resident_radar_marks_place_8003d9c8();
  resident_radar_marks_draw_8003de5c();
  resident_radar_link_8003c690();
  if ((*(char *)(iGp000002ec + 0x95a) == '\0') && ((*(uint *)(iGp000002ec + 0x128) & 0x8000) != 0))
  {
    resident_map_draw_8003e69c();
    resident_map_link_8003cb90();
  }
  return;
}



/* 8003c650 */
/* upstream candidate. Purpose unresolved */


void resident_radar_begin_8003c650(void)

{
  *(undefined4 *)(iGp00000434 + 0x14) = 0;
  *(undefined4 *)(iGp00000434 + 0x10) = 0;
  *(undefined4 *)(iGp00000434 + 0xc) = 0;
  *(undefined4 *)(iGp00000434 + 8) = 0;
  *(undefined4 *)(iGp00000434 + 0x18) = 0;
  uGp00000438 = *(undefined4 *)(iGp00000434 + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 8003c690 */
/* upstream candidate. loop */


void resident_radar_link_8003c690(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = *(uint **)(iGp000002e0 + 0x10);
  iVar3 = 0;
  if ((*(uint *)(iGp00000434 + 0x18) & 2) != 0) {
    iVar4 = 0xc74;
    puVar2 = puGp00000438;
    do {
      uVar1 = (int)puGp00000438 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x31d] = puVar2[0x31d] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < 3);
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000434 + 0x10)) {
    iVar4 = 0x918;
    puVar2 = puGp00000438;
    do {
      uVar1 = (int)puGp00000438 + iVar4;
      iVar4 = iVar4 + 0x10;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x246] = puVar2[0x246] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 4;
    } while (iVar3 < *(int *)(iGp00000434 + 0x10));
  }
  puGp00000438[0x303] = puGp00000438[0x303] & 0xff000000 | *puVar5 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x303) & 0xffffff;
  puGp00000438[0x308] = puGp00000438[0x308] & 0xff000000 | (uint)(puGp00000438 + 0x303) & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x308) & 0xffffff;
  puGp00000438[3] = puGp00000438[3] & 0xff000000 | (uint)(puGp00000438 + 0x308) & 0xffffff;
  uVar1 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 3) & 0xffffff;
  *puVar5 = uVar1;
  puGp00000438[0x2a2] = uVar1 | 0x2000000;
  *puVar5 = (uint)(puGp00000438 + 0x2a2) & 0xffffff;
  iVar3 = 0;
  if ((*(uint *)(iGp00000434 + 0x18) & 1) != 0) {
    iVar4 = 0xc54;
    puVar2 = puGp00000438;
    do {
      uVar1 = (int)puGp00000438 + iVar4;
      iVar4 = iVar4 + 0x10;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x315] = puVar2[0x315] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 4;
    } while (iVar3 < 2);
  }
  iVar3 = 0;
  puVar2 = puGp00000438 + 0x266;
  if (0 < *(int *)(iGp00000434 + 0x14)) {
    do {
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar2 = *puVar2 & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | (uint)puVar2 & 0xffffff;
      puVar2 = puVar2 + 6;
    } while (iVar3 < *(int *)(iGp00000434 + 0x14));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000434 + 8)) {
    iVar4 = 0x18;
    puVar2 = puGp00000438;
    do {
      uVar1 = (int)puGp00000438 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[6] = puVar2[6] & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000434 + 8));
  }
  puGp00000438[0x29f] = *puVar5 | 0x2000000;
  *puVar5 = (uint)(puGp00000438 + 0x29f) & 0xffffff;
  puGp00000438[0x2f9] = (uint)(puGp00000438 + 0x29f) & 0xffffff | puGp00000438[0x2f9] & 0xff000000;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x2db) & 0xffffff;
  puGp00000438[0x311] = puGp00000438[0x311] & 0xff000000 | (uint)(puGp00000438 + 0x2db) & 0xffffff;
  uVar1 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x311) & 0xffffff;
  *puVar5 = uVar1;
  puGp00000438[0x29c] = uVar1 | 0x2000000;
  *puVar5 = (uint)(puGp00000438 + 0x29c) & 0xffffff;
  puGp00000438[0x2a5] = puGp00000438[0x2a5] & 0xff000000 | (uint)(puGp00000438 + 0x29c) & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x2a5) & 0xffffff;
  puGp00000438[0x2a9] = puGp00000438[0x2a9] & 0xff000000 | (uint)(puGp00000438 + 0x2a5) & 0xffffff;
  uVar1 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x2a9) & 0xffffff;
  *puVar5 = uVar1;
  puGp00000438[0x299] = uVar1 | 0x2000000;
  *puVar5 = (uint)(puGp00000438 + 0x299) & 0xffffff;
  puGp00000438[0x2d1] = puGp00000438[0x2d1] & 0xff000000 | (uint)(puGp00000438 + 0x299) & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x2b3) & 0xffffff;
  puGp00000438[0x30d] = puGp00000438[0x30d] & 0xff000000 | (uint)(puGp00000438 + 0x2b3) & 0xffffff;
  uVar1 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x30d) & 0xffffff;
  *puVar5 = uVar1;
  puGp00000438[0x296] = uVar1 | 0x2000000;
  *puVar5 = (uint)(puGp00000438 + 0x296) & 0xffffff;
  *puGp00000438 = *puGp00000438 & 0xff000000 | (uint)(puGp00000438 + 0x296) & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puGp00000438 & 0xffffff;
  puGp00000438[0x2a7] = puGp00000438[0x2a7] & 0xff000000 | (uint)puGp00000438 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)(puGp00000438 + 0x2a7) & 0xffffff;
  return;
}



/* 8003cb90 */
/* upstream candidate. loop */


void resident_map_link_8003cb90(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = *(uint **)(iGp000002e0 + 0x10);
  if ((*(uint *)(iGp000002e0 + 0xc) & 8) != 0) {
    *(uint *)(iGp00000438 + 0xffc) =
         *(uint *)(iGp00000438 + 0xffc) & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | iGp00000438 + 0xffcU & 0xffffff;
  }
  *(uint *)(iGp00000438 + 0x1078) =
       *(uint *)(iGp00000438 + 0x1078) & 0xff000000 | *puVar5 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | iGp00000438 + 0x1078U & 0xffffff;
  iVar4 = 0;
  if (0 < *(int *)(iGp00000434 + 0xc)) {
    iVar3 = 0x518;
    iVar2 = iGp00000438;
    do {
      uVar1 = iGp00000438 + iVar3;
      iVar3 = iVar3 + 0x10;
      iVar4 = iVar4 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *(uint *)(iVar2 + 0x518) = *(uint *)(iVar2 + 0x518) & 0xff000000 | *puVar5 & 0xffffff;
      *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
      iVar2 = iVar2 + 0x10;
    } while (iVar4 < *(int *)(iGp00000434 + 0xc));
  }
  iVar2 = 0;
  iVar3 = 0xfcc;
  *(uint *)(iGp00000438 + 0x1070) =
       *(uint *)(iGp00000438 + 0x1070) & 0xff000000 | *puVar5 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | iGp00000438 + 0x1070U & 0xffffff;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar3;
    iVar3 = iVar3 + 0x18;
    iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xfcc) = *(uint *)(iVar4 + 0xfcc) & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    iVar4 = iVar4 + 0x18;
  } while (iVar2 < 2);
  iVar3 = 0;
  iVar2 = 0x1010;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar2;
    iVar2 = iVar2 + 0x14;
    iVar3 = iVar3 + 1;
    uVar1 = uVar1 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0x1010) = *(uint *)(iVar4 + 0x1010) & 0xff000000 | *puVar5 & 0xffffff;
    iVar4 = iVar4 + 0x14;
    *puVar5 = *puVar5 & 0xff000000 | uVar1;
  } while (iVar3 < 4);
  iVar2 = 0;
  iVar3 = 0xf2c;
  *(uint *)(iGp00000438 + 0x1068) = *(uint *)(iGp00000438 + 0x1068) & 0xff000000 | uVar1;
  *puVar5 = *puVar5 & 0xff000000 | iGp00000438 + 0x1068U & 0xffffff;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar3;
    iVar3 = iVar3 + 0x10;
    iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xf2c) = *(uint *)(iVar4 + 0xf2c) & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    iVar4 = iVar4 + 0x10;
  } while (iVar2 < 10);
  iVar3 = 0;
  iVar2 = 0xecc;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar2;
    iVar2 = iVar2 + 0x18;
    iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xecc) = *(uint *)(iVar4 + 0xecc) & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    iVar4 = iVar4 + 0x18;
  } while (iVar3 < 4);
  iVar2 = 0;
  iVar3 = 0xcd4;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar3;
    iVar3 = iVar3 + 0x28;
    iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xcd4) = *(uint *)(iVar4 + 0xcd4) & 0xff000000 | *puVar5 & 0xffffff;
    iVar4 = iVar4 + 0x28;
    uVar1 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    *puVar5 = uVar1;
  } while (iVar2 < 3);
  iVar2 = 3;
  *(uint *)(iGp00000438 + 0xcc8) = uVar1 | 0x2000000;
  *puVar5 = iGp00000438 + 0xcc8U & 0xffffff;
  iVar3 = 0xd4c;
  iVar4 = iGp00000438 + 0x78;
  do {
    uVar1 = iGp00000438 + iVar3;
    iVar3 = iVar3 + 0x28;
    iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xcd4) = *(uint *)(iVar4 + 0xcd4) & 0xff000000 | *puVar5 & 0xffffff;
    iVar4 = iVar4 + 0x28;
    uVar1 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    *puVar5 = uVar1;
  } while (iVar2 < 7);
  iVar3 = 0;
  *(uint *)(iGp00000438 + 0xcbc) = uVar1 | 0x2000000;
  *puVar5 = iGp00000438 + 0xcbcU & 0xffffff;
  iVar2 = 0xdec;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar2;
    iVar2 = iVar2 + 0x28;
    iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xdec) = *(uint *)(iVar4 + 0xdec) & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    iVar4 = iVar4 + 0x28;
  } while (iVar3 < 4);
  iVar2 = 0;
  iVar3 = 0xe8c;
  iVar4 = iGp00000438;
  do {
    uVar1 = iGp00000438 + iVar3;
    iVar3 = iVar3 + 0x10;
    iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iVar4 + 0xe8c) = *(uint *)(iVar4 + 0xe8c) & 0xff000000 | *puVar5 & 0xffffff;
    iVar4 = iVar4 + 0x10;
    uVar1 = *puVar5 & 0xff000000 | uVar1 & 0xffffff;
    *puVar5 = uVar1;
  } while (iVar2 < 4);
  *(uint *)(iGp00000438 + 0xcb0) = uVar1 | 0x2000000;
  *puVar5 = iGp00000438 + 0xcb0U & 0xffffff;
  return;
}



/* 8003d08c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_center_8003d08c(int param_1)

{
  _DAT_1f800100 = **(int **)(param_1 + 4) >> 0xc;
  _DAT_1f800104 = *(int *)(*(int *)(param_1 + 4) + 8) >> 0xc;
  _DAT_1f800108 =
       (int)((uint)(ushort)(&DAT_800104ac)[*(ushort *)(*(int *)(param_1 + 8) + 2) & 0x3fff] << 0x10)
       >> 0x12;
  _DAT_1f80010c =
       (int)((uint)(ushort)(&DAT_800104ac)
                           [(*(ushort *)(*(int *)(param_1 + 8) + 2) & 0x3fff) + 0x1000] << 0x10) >>
       0x12;
  puGp0000043c = &DAT_1f800100;
  _DAT_1f800110 = (int)*(short *)(*(int *)(param_1 + 8) + 2);
  return;
}



/* 8003d138 */
/* upstream candidate. loop / invokes SquareRoot0 */


void resident_radar_mark_ranges_8003d138(void)

{
  int iVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  undefined *puVar6;
  int iVar7;
  uint *puVar8;
  
  iVar7 = 2;
  puVar8 = (uint *)&DAT_800c6fd8;
  puVar6 = &DAT_800c6a78;
  do {
    puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
    if (((*puVar8 & 0x2000) == 0) || ((*puVar5 & 0x40) != 0)) {
      *(undefined4 *)(puVar6 + 8) = 0xffffffff;
    }
    else {
      iVar4 = ((int)puVar5[2] >> 0xc) - *piGp0000043c;
      iVar3 = piGp0000043c[1] - ((int)puVar5[4] >> 0xc);
      iVar1 = iVar4;
      if (iVar4 < 0) {
        iVar1 = -iVar4;
      }
      if (iVar1 < 0x4000) {
        iVar1 = iVar3;
        if (iVar3 < 0) {
          iVar1 = -iVar3;
        }
        if (iVar1 < 0x4000) {
          lVar2 = SquareRoot0(iVar4 * iVar4 + iVar3 * iVar3);
          *(long *)(puVar6 + 8) = lVar2;
          goto LAB_8003d250;
        }
      }
      lVar2 = SquareRoot0((iVar4 >> 4) * (iVar4 >> 4) + (iVar3 >> 4) * (iVar3 >> 4));
      *(long *)(puVar6 + 8) = lVar2 << 4;
    }
LAB_8003d250:
    puVar8 = puVar8 + 1;
    iVar7 = iVar7 + 1;
    puVar6 = puVar6 + 0xc;
    if (0x3f < iVar7) {
      return;
    }
  } while( true );
}



/* 8003d280 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_zoom_8003d280(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  undefined *puVar7;
  
  uVar4 = (uint)DAT_800c6d6e;
  iVar3 = 0x40000;
  if ((*(uint *)(iGp000002ec + 0x128) & 0x8000) != 0) {
    if (((uVar4 == 0xff) || ((*(uint *)(&DAT_800c6fd0 + uVar4 * 4) & 0x100) == 0)) ||
       (iVar2 = *(int *)(uVar4 * 0xc + -0x7ff39598), iVar2 == -1)) {
      iVar6 = 2;
      puVar7 = &DAT_800c6a78;
      puVar5 = (uint *)&DAT_800c6fd8;
      iVar2 = iVar3;
      do {
        if ((~*puVar5 & 0x100) == 0) {
          iVar3 = *(int *)(puVar7 + 8);
          if ((iVar3 != -1) && (iVar3 < iVar2)) {
            iVar2 = iVar3;
          }
        }
        puVar7 = puVar7 + 0xc;
        iVar6 = iVar6 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar6 < 0x40);
    }
    iVar2 = iVar2 + (iVar2 >> 2);
    goto LAB_8003d3fc;
  }
  if (uVar4 == 0xff) {
    iVar6 = 2;
    puVar7 = &DAT_800c6a78;
    iVar2 = iVar3;
    do {
      iVar3 = *(int *)(puVar7 + 8);
      if ((iVar3 != -1) && (iVar3 < iVar2)) {
        iVar2 = iVar3;
      }
      iVar6 = iVar6 + 1;
      puVar7 = puVar7 + 0xc;
    } while (iVar6 < 0x20);
LAB_8003d3dc:
    bVar1 = iVar2 < 0x3000;
    iVar3 = iVar2;
  }
  else {
    iVar2 = *(int *)(uVar4 * 0xc + -0x7ff39598);
    bVar1 = false;
    if (iVar2 != -1) goto LAB_8003d3dc;
  }
  if (bVar1) {
    iVar2 = 0x4000;
  }
  else {
    iVar2 = 0x10000;
    if (iVar3 < 0x6000) {
      iVar2 = 0x8000;
    }
  }
LAB_8003d3fc:
  uVar4 = (int)(_DAT_800c6d7c + iVar2) >> 1;
  if ((uVar4 & 1) != 0) {
    if ((int)_DAT_800c6d7c < (int)uVar4) {
      uVar4 = uVar4 + 1;
    }
    else {
      uVar4 = uVar4 - 1;
    }
  }
  if ((int)uVar4 < 0x2000) {
    uVar4 = 0x2000;
  }
  if (0x40000 < (int)uVar4) {
    uVar4 = 0x40000;
  }
  _DAT_800c6d7c = uVar4;
  return;
}



/* 8003d458 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_frame_draw_8003d458(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = iGp00000438 + *(int *)(iGp00000434 + 0x10) * 0x10 + 0x918;
  *(byte *)(iVar2 + 4) = DAT_800c6d68 >> 1;
  *(byte *)(iVar2 + 5) = DAT_800c6d69 >> 1;
  bVar1 = DAT_800c6d6a;
  *(undefined2 *)(iVar2 + 8) = 0;
  *(undefined2 *)(iVar2 + 10) = 0x2d;
  *(undefined2 *)(iVar2 + 0xe) = 0x2d;
  *(byte *)(iVar2 + 6) = bVar1 >> 1;
  *(undefined2 *)(iVar2 + 0xc) = 5;
  *(int *)(iGp00000434 + 0x10) = *(int *)(iGp00000434 + 0x10) + 1;
  *(byte *)(iVar2 + 0x14) = DAT_800c6d68 >> 1;
  *(byte *)(iVar2 + 0x15) = DAT_800c6d69 >> 1;
  bVar1 = DAT_800c6d6a;
  *(undefined2 *)(iVar2 + 0x18) = 0x56;
  *(byte *)(iVar2 + 0x16) = bVar1 >> 1;
  *(undefined2 *)(iVar2 + 0x1a) = 0xe;
  *(undefined2 *)(iVar2 + 0x1c) = 0x140;
  *(undefined2 *)(iVar2 + 0x1e) = 0xe;
  *(int *)(iGp00000434 + 0x10) = *(int *)(iGp00000434 + 0x10) + 1;
  *(byte *)(iGp00000438 + 0xc10) = DAT_800c6d6b;
  *(byte *)(iGp00000438 + 0xc11) = DAT_800c6d6c;
  *(byte *)(iGp00000438 + 0xc12) = DAT_800c6d6d;
  *(byte *)(iGp00000438 + 0xc24) = DAT_800c6d6b >> 1;
  *(byte *)(iGp00000438 + 0xc25) = DAT_800c6d6c >> 1;
  *(byte *)(iGp00000438 + 0xc26) = DAT_800c6d6d >> 1;
  if (_DAT_800c6d7c < 0x4001) {
    *(undefined *)(iGp00000438 + 0xc2c) = 0x18;
    return;
  }
  if (_DAT_800c6d7c < 0x8001) {
    *(undefined *)(iGp00000438 + 0xc2c) = 0xc;
    return;
  }
  *(undefined *)(iGp00000438 + 0xc2c) = 0;
  return;
}



/* 8003d5c0 */
/* upstream candidate. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_ground_draw_8003d5c0(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  iVar2 = *piGp0000043c;
  iVar9 = piGp0000043c[1];
  iVar6 = (iVar2 - _DAT_800c6d7c >> 0xc) << 0xc;
  iVar7 = (iVar2 + _DAT_800c6d7c >> 0xc) * 0x1000 + 0x1000;
  iVar10 = (iVar9 + _DAT_800c6d7c >> 0xc) * 0x1000 + 0x1000;
  iVar11 = (iVar9 - _DAT_800c6d7c >> 0xc) << 0xc;
  if (0x3ffff < iVar6) {
    iVar6 = 0x3ffff;
  }
  if (iVar6 < -0x40000) {
    iVar6 = -0x40000;
  }
  iVar8 = iVar7;
  if (0x3ffff < iVar7) {
    iVar8 = 0x3ffff;
  }
  if (iVar7 < -0x40000) {
    iVar8 = -0x40000;
  }
  iVar7 = iVar10;
  if (0x40000 < iVar10) {
    iVar7 = 0x40000;
  }
  if (iVar10 < -0x3ffff) {
    iVar7 = -0x3ffff;
  }
  iVar10 = iVar11;
  if (0x40000 < iVar11) {
    iVar10 = 0x40000;
  }
  if (iVar11 < -0x3ffff) {
    iVar10 = -0x3ffff;
  }
  iVar5 = piGp0000043c[3];
  iVar6 = iVar6 - iVar2;
  iVar11 = piGp0000043c[2];
  iVar7 = iVar9 - iVar7;
  iVar4 = (iVar6 * iVar5 + iVar7 * iVar11 >> 0xc) << 5;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  iVar3 = (-iVar6 * iVar11 + iVar7 * iVar5 >> 0xc) << 5;
  iVar12 = iVar3 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  iVar8 = iVar8 - iVar2;
  iVar2 = (iVar8 * iVar5 + iVar7 * iVar11 >> 0xc) << 5;
  iVar3 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (-iVar8 * iVar11 + iVar7 * iVar5 >> 0xc) << 5;
  iVar13 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar9 = iVar9 - iVar10;
  iVar2 = (iVar6 * iVar5 + iVar9 * iVar11 >> 0xc) << 5;
  iVar10 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (-iVar6 * iVar11 + iVar9 * iVar5 >> 0xc) << 5;
  iVar14 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (iVar8 * iVar5 + iVar9 * iVar11 >> 0xc) << 5;
  iVar15 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  iVar2 = (-iVar8 * iVar11 + iVar9 * iVar5 >> 0xc) << 5;
  iVar11 = iVar2 / _DAT_800c6d7c;
  if (_DAT_800c6d7c == 0) {
    trap(0x1c00);
  }
  if ((_DAT_800c6d7c == -1) && (iVar2 == -0x80000000)) {
    trap(0x1800);
  }
  *(short *)(iGp00000438 + 0xaac) = (short)(iVar4 / _DAT_800c6d7c) + 0x2c;
  *(short *)(iGp00000438 + 0xaae) = (short)iVar12 + 0x2e;
  *(short *)(iGp00000438 + 0xab4) = (short)iVar3 + 0x2c;
  *(short *)(iGp00000438 + 0xab6) = (short)iVar13 + 0x2e;
  *(short *)(iGp00000438 + 0xabc) = (short)iVar10 + 0x2c;
  *(short *)(iGp00000438 + 0xabe) = (short)iVar14 + 0x2e;
  *(short *)(iGp00000438 + 0xac4) = (short)iVar15 + 0x2c;
  *(short *)(iGp00000438 + 0xac6) = (short)iVar11 + 0x2e;
  cVar1 = (char)(iVar6 + *piGp0000043c >> 0xc) + '@';
  *(char *)(iGp00000438 + 0xac0) = cVar1;
  *(char *)(iGp00000438 + 0xab0) = cVar1;
  cVar1 = (char)(iVar8 + *piGp0000043c >> 0xc) + '@';
  *(char *)(iGp00000438 + 0xac8) = cVar1;
  *(char *)(iGp00000438 + 0xab8) = cVar1;
  cVar1 = (char)(iVar7 - piGp0000043c[1] >> 0xc) + '@';
  *(char *)(iGp00000438 + 0xab9) = cVar1;
  *(char *)(iGp00000438 + 0xab1) = cVar1;
  cVar1 = (char)(iVar9 - piGp0000043c[1] >> 0xc) + '@';
  *(char *)(iGp00000438 + 0xac9) = cVar1;
  *(char *)(iGp00000438 + 0xac1) = cVar1;
  return;
}



/* 8003d9c8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_marks_place_8003d9c8(void)

{
  resident_radar_marks_8003da08();
  if (_DAT_800c6d7c < 0x8001) {
    resident_radar_missile_marks_8003dcf0();
  }
  return;
}



/* 8003da08 */
/* upstream candidate. loop / invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_marks_8003da08(void)

{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  uint *puVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  uint **ppuVar12;
  int iVar13;
  int iVar14;
  
  iVar2 = _DAT_800c6d7c;
  uVar9 = 2;
  ppuVar12 = (uint **)&DAT_800c6ed8;
  iVar11 = 8;
  pbVar7 = &DAT_800c6a78;
  puVar10 = (uint *)&DAT_800c6fd8;
  bVar1 = 0x7fff < _DAT_800c6d7c;
  iVar13 = *piGp000002e8;
  do {
    puVar8 = *(uint **)(iVar11 + (int)piGp000002e8);
    *pbVar7 = *pbVar7 & 0xf0;
    if (((((~*puVar8 & 0x4000) == 0) && ((~*puVar10 & 1) == 0)) && ((*puVar10 & 0x2000) != 0)) &&
       (*(int *)(pbVar7 + 8) <= iVar2)) {
      iVar6 = ((int)puVar8[2] >> 0xc) - *piGp0000043c;
      iVar5 = piGp0000043c[1] - ((int)puVar8[4] >> 0xc);
      iVar4 = (iVar6 * piGp0000043c[3] + iVar5 * piGp0000043c[2] >> 0xc) << 5;
      iVar14 = iVar4 / iVar2;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      iVar4 = (-iVar6 * piGp0000043c[2] + iVar5 * piGp0000043c[3] >> 0xc) << 5;
      iVar5 = iVar4 / iVar2;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      if ((iVar14 + 0x1fU < 0x3f) && (iVar5 + 0x1fU < 0x3f)) {
        bVar3 = *pbVar7;
        pbVar7[6] = (char)iVar14 + 0x2c;
        pbVar7[7] = (char)iVar5 + 0x2e;
        *pbVar7 = bVar3 | 1;
        if (bVar1) {
          *pbVar7 = bVar3 | 9;
        }
        if (DAT_800c6d6e == uVar9) {
          *pbVar7 = *pbVar7 | 4;
        }
        iVar4 = (int)(*(int *)(iVar13 + 0xc) - puVar8[3]) >> 0xc;
        if (iVar4 < 0x1001) {
          bVar3 = 1;
          if (-0x1001 < iVar4) goto LAB_8003dc24;
          pbVar7[5] = 0;
        }
        else {
          bVar3 = 2;
LAB_8003dc24:
          pbVar7[5] = bVar3;
        }
        pbVar7[4] = (byte)((int)(((int)*(short *)((int)puVar8 + 0x1a) -
                                 (int)*(short *)(iVar13 + 0x1a)) + 0x200U & 0x3fff) >> 10);
        if (((*pbVar7 & 0x10) != 0) && (puVar8 = *ppuVar12, puVar8 != (uint *)0x0)) {
          bVar3 = 0x83;
          if (((*puVar8 & 2) == 0) && (bVar3 = 0x83, (puVar8[8] & 0x20000) == 0)) {
            iVar5 = 0x83 - ((int)(puVar8[1] - 0x8000) >> 6);
            iVar4 = iVar5;
            if (0x83 < iVar5) {
              iVar4 = 0x83;
            }
            bVar3 = (byte)iVar4;
            if (iVar5 < 0x13) {
              bVar3 = 0x13;
            }
          }
          pbVar7[3] = bVar3;
        }
      }
    }
    ppuVar12 = ppuVar12 + 1;
    iVar11 = iVar11 + 4;
    pbVar7 = pbVar7 + 0xc;
    uVar9 = uVar9 + 1;
    puVar10 = puVar10 + 1;
    if (0x3f < (int)uVar9) {
      return;
    }
  } while( true );
}



/* 8003dcf0 */
/* upstream candidate. loop / invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_missile_marks_8003dcf0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar1 = _DAT_800c6d7c;
  uVar6 = 0;
  pbVar5 = &DAT_800c68e0;
  iVar7 = 200;
  do {
    *pbVar5 = 0;
    if ((~*(uint *)(_DAT_800bd080 + 0x1548) & 1 << (uVar6 & 0x1f)) == 0) {
      iVar4 = (*(int *)(_DAT_800bd080 + iVar7 + 0x1c) >> 0xc) - *piGp0000043c;
      iVar3 = piGp0000043c[1] - (*(int *)(_DAT_800bd080 + iVar7 + 0x24) >> 0xc);
      iVar2 = (iVar4 * piGp0000043c[3] + iVar3 * piGp0000043c[2] >> 0xc) << 5;
      iVar8 = iVar2 / iVar1;
      if (iVar1 == 0) {
        trap(0x1c00);
      }
      if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      iVar2 = (-iVar4 * piGp0000043c[2] + iVar3 * piGp0000043c[3] >> 0xc) << 5;
      iVar3 = iVar2 / iVar1;
      if (iVar1 == 0) {
        trap(0x1c00);
      }
      if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
        trap(0x1800);
      }
      if ((iVar8 + 0x1fU < 0x3f) && (iVar3 + 0x1fU < 0x3f)) {
        pbVar5[7] = (char)iVar3 + 0x2e;
        pbVar5[6] = (char)iVar8 + 0x2c;
        pbVar5[1] = 2;
        pbVar5[2] = 0;
        *pbVar5 = *pbVar5 | 1;
      }
    }
    pbVar5 = pbVar5 + 0xc;
    uVar6 = uVar6 + 1;
    iVar7 = iVar7 + 0xa4;
  } while ((int)uVar6 < 0x20);
  return;
}



/* 8003de5c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radar_marks_draw_8003de5c(void)

{
  undefined *puVar1;
  int iVar2;
  uint *puVar3;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar2 = 2;
  puVar1 = &DAT_800c6a78;
  puVar3 = (uint *)&DAT_800c6fd8;
  do {
    if (((~*puVar3 & 0x2000) == 0) && (puVar1[2] == '\0')) {
      resident_radar_mark_draw_8003dff8(puVar1);
    }
    puVar1 = puVar1 + 0xc;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x40);
  iVar2 = 2;
  puVar1 = &DAT_800c6a78;
  puVar3 = (uint *)&DAT_800c6fd8;
  do {
    if (((~*puVar3 & 0x2000) == 0) && (puVar1[2] != '\0')) {
      resident_radar_mark_draw_8003dff8(puVar1);
    }
    puVar1 = puVar1 + 0xc;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x40);
  if (_DAT_800c6d7c < 0x8001) {
    iVar2 = 0;
    puVar1 = &DAT_800c68e0;
    do {
      resident_radar_mark_draw_8003dff8(puVar1);
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 0xc;
    } while (iVar2 < 0x20);
  }
  if (((*(short *)(iGp000002ec + 0x38c) == 0x12) || (*(short *)(iGp000002ec + 0x38c) == 0x25)) &&
     (*(int *)(iGp000002e0 + 8) == 1)) {
    local_28 = DAT_80023dec;
    local_24 = DAT_80023df0;
    local_20 = DAT_80023df4;
    local_1c = DAT_80023df8;
    local_18 = DAT_80023dfc;
    local_14 = DAT_80023e00;
    resident_radar_beacon_draw_8003e274(&local_28);
  }
  return;
}



/* 8003dff8 */
/* upstream candidate. visible returns 0 */


undefined4 resident_radar_mark_draw_8003dff8(byte *param_1)

{
  byte bVar1;
  undefined uVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  
  if ((~*param_1 & 1) != 0) {
    return 0;
  }
  iVar5 = iGp00000438 + *(int *)(iGp00000434 + 8) * 0x14 + 0x18;
  *(undefined2 *)(iVar5 + 0xe) = 0x7f98;
  if ((*param_1 & 8) == 0) {
    bVar1 = param_1[1];
    if (bVar1 == 0) {
      bVar1 = param_1[5];
      if (bVar1 == 0) {
        bVar1 = param_1[4];
        *(undefined *)(iVar5 + 0xd) = 0x33;
        *(undefined2 *)(iVar5 + 0x10) = 4;
        *(undefined2 *)(iVar5 + 0x12) = 4;
        *(byte *)(iVar5 + 0xc) = bVar1 * '\x04' + '>';
      }
      else if (bVar1 == 1) {
        bVar1 = param_1[4];
        *(undefined *)(iVar5 + 0xd) = 0xb;
        *(undefined2 *)(iVar5 + 0x10) = 6;
        *(undefined2 *)(iVar5 + 0x12) = 6;
        *(byte *)(iVar5 + 0xc) = bVar1 * '\x06';
      }
      else if (bVar1 == 2) {
        bVar1 = param_1[4];
        *(undefined *)(iVar5 + 0xd) = 0x11;
        *(undefined2 *)(iVar5 + 0x10) = 8;
        *(undefined2 *)(iVar5 + 0x12) = 8;
        *(byte *)(iVar5 + 0xc) = bVar1 << 3;
      }
    }
    else {
      if (bVar1 == 1) {
        bVar1 = param_1[5];
        *(undefined *)(iVar5 + 0xc) = 0x62;
        *(undefined *)(iVar5 + 0xd) = 6;
        sVar3 = bVar1 + 2;
        goto LAB_8003e140;
      }
      if (bVar1 == 2) {
        *(undefined *)(iVar5 + 0xc) = 0x62;
        *(undefined *)(iVar5 + 0xd) = 6;
        *(undefined2 *)(iVar5 + 0x10) = 1;
        *(undefined2 *)(iVar5 + 0x12) = 1;
      }
    }
  }
  else {
    *(undefined *)(iVar5 + 0xc) = 0x62;
    *(undefined *)(iVar5 + 0xd) = 6;
    sVar3 = 2;
    if (param_1[2] == 1) {
      sVar3 = 3;
    }
LAB_8003e140:
    *(short *)(iVar5 + 0x10) = sVar3;
    *(short *)(iVar5 + 0x12) = sVar3;
  }
  uVar4 = 0x83;
  if ((*param_1 & 0x10) != 0) {
    uVar4 = (uint)param_1[3];
  }
  if (((*param_1 & 4) != 0) && ((*(uint *)(iGp000002e0 + 0xc) & 2) != 0)) {
    uVar4 = uVar4 >> 3;
  }
  bVar1 = param_1[2];
  uVar2 = (undefined)uVar4;
  if (bVar1 == 1) {
    *(undefined *)(iVar5 + 4) = uVar2;
    *(undefined *)(iVar5 + 5) = 0;
  }
  else {
    if (bVar1 < 2) {
      if (bVar1 == 0) {
        uVar2 = (undefined)(uVar4 >> 1);
        *(undefined *)(iVar5 + 4) = uVar2;
        *(undefined *)(iVar5 + 5) = uVar2;
        *(undefined *)(iVar5 + 6) = uVar2;
      }
      goto LAB_8003e224;
    }
    if (bVar1 == 2) {
      *(undefined *)(iVar5 + 4) = 0;
      *(undefined *)(iVar5 + 5) = 0;
      *(undefined *)(iVar5 + 6) = uVar2;
      goto LAB_8003e224;
    }
    if (bVar1 != 3) goto LAB_8003e224;
    *(undefined *)(iVar5 + 4) = uVar2;
    *(undefined *)(iVar5 + 5) = uVar2;
  }
  *(undefined *)(iVar5 + 6) = 0;
LAB_8003e224:
  *(ushort *)(iVar5 + 8) = (ushort)param_1[6] - (*(short *)(iVar5 + 0x10) >> 1);
  *(ushort *)(iVar5 + 10) = (ushort)param_1[7] - (*(short *)(iVar5 + 0x12) >> 1);
  *(int *)(iGp00000434 + 8) = *(int *)(iGp00000434 + 8) + 1;
  return 0;
}



/* 8003e274 */
/* upstream candidate. loop / visible returns 0 / invokes RotTransPers, SetRotMatrix, SetTransMatrix, SquareRoot0, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_radar_beacon_draw_8003e274(int *param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  long lVar7;
  int iVar8;
  short *psVar9;
  uint uVar10;
  byte *pbVar11;
  short sVar12;
  ushort *puVar13;
  short sVar14;
  int iVar15;
  short sVar16;
  int iVar17;
  int iVar18;
  MATRIX MStack_48;
  SVECTOR local_28;
  short local_20;
  short local_1e;
  long lStack_18;
  int local_14;
  
  iVar17 = (*param_1 >> 0xc) - *piGp0000043c;
  iVar15 = piGp0000043c[1] - (param_1[2] >> 0xc);
  iVar8 = iVar17;
  if (iVar17 < 0) {
    iVar8 = -iVar17;
  }
  if (iVar8 < 0x4000) {
    iVar8 = iVar15;
    if (iVar15 < 0) {
      iVar8 = -iVar15;
    }
    if (iVar8 < 0x4000) {
      lVar7 = SquareRoot0(iVar17 * iVar17 + iVar15 * iVar15);
      goto LAB_8003e32c;
    }
  }
  lVar7 = SquareRoot0((iVar17 >> 4) * (iVar17 >> 4) + (iVar15 >> 4) * (iVar15 >> 4));
  lVar7 = lVar7 << 4;
LAB_8003e32c:
  if (lVar7 <= _DAT_800c6d7c) {
    iVar8 = (iVar17 * piGp0000043c[3] + iVar15 * piGp0000043c[2] >> 0xc) << 5;
    iVar18 = iVar8 / _DAT_800c6d7c;
    if (_DAT_800c6d7c == 0) {
      trap(0x1c00);
    }
    if ((_DAT_800c6d7c == -1) && (iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    iVar8 = (-iVar17 * piGp0000043c[2] + iVar15 * piGp0000043c[3] >> 0xc) << 5;
    iVar15 = iVar8 / _DAT_800c6d7c;
    if (_DAT_800c6d7c == 0) {
      trap(0x1c00);
    }
    if ((_DAT_800c6d7c == -1) && (iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    if ((iVar18 + 0x1fU < 0x3f) && (sVar16 = (short)iVar18 + 0x2c, iVar15 + 0x1fU < 0x3f)) {
      sVar14 = (short)iVar15 + 0x2e;
      iVar8 = 0;
      iVar15 = 0xc54;
      puVar13 = (ushort *)&gp0x000000f4;
      do {
        uVar2 = *puVar13;
        puVar13 = puVar13 + 1;
        pbVar11 = &gp0x000000f8 + iVar8;
        iVar8 = iVar8 + 1;
        uVar3 = *(ushort *)((int)param_1 + 0x12);
        bVar1 = *pbVar11;
        iVar17 = iGp00000438 + iVar15;
        uVar4 = *(ushort *)(piGp0000043c + 4);
        iVar15 = iVar15 + 0x10;
        *(undefined *)(iVar17 + 5) = 0;
        *(undefined *)(iVar17 + 6) = 0;
        *(short *)(iVar17 + 8) = sVar16;
        *(short *)(iVar17 + 10) = sVar14;
        uVar10 = (uint)uVar2 + ((uint)uVar4 - (uint)uVar3) & 0x3fff;
        sVar12 = (&DAT_800104ac)[uVar10];
        *(undefined *)(iVar17 + 4) = 0xff;
        *(short *)(iVar17 + 0xe) =
             sVar14 + (short)((int)(short)(&DAT_800104ac)[uVar10 + 0x1000] >> (bVar1 & 0x1f));
        *(short *)(iVar17 + 0xc) = sVar16 + (short)((int)sVar12 >> (bVar1 & 0x1f));
      } while (iVar8 < 2);
      *(undefined4 *)(iGp00000434 + 0x18) = 1;
      iVar8 = resident_distance_80083dfc(param_1,*(int *)(iGp000002e0 + 0x28) + 4);
      if (iVar8 < 0x8000) {
        local_28.vx = (short)(*param_1 - *(int *)(*(int *)(iGp000002e0 + 0x28) + 4) >> 0xc);
        local_28.vy = (short)(param_1[1] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 8) >> 0xc);
        MStack_48.t[2] = 0;
        MStack_48.t[1] = 0;
        MStack_48.t[0] = 0;
        local_28.vz = (short)(param_1[2] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc) >> 0xc);
        SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
        SetTransMatrix(&MStack_48);
        RotTransPers(&local_28,(long *)&local_20,&lStack_18,&local_14);
        if (-1 < local_14) {
          iVar15 = 0x8000 - iVar8 >> 10;
          iVar8 = iVar15;
          if (8 < iVar15) {
            iVar8 = 8;
          }
          sVar16 = (short)iVar8;
          iVar8 = 0;
          if (iVar15 < 2) {
            sVar16 = 2;
          }
          sVar12 = 2;
          sVar14 = 1;
          psVar9 = (short *)(iGp00000438 + 0xc82);
          do {
            iVar15 = *(int *)(iGp000002e0 + 0xc);
            sVar5 = sVar14 * sVar16;
            *(undefined *)(psVar9 + -4) = 0;
            uVar10 = (iVar8 + (iVar15 >> 2 & 3U)) * 0x40;
            *(char *)(psVar9 + -5) = (char)uVar10;
            *(char *)((int)psVar9 + -9) = (char)((uVar10 & 0xc0) >> 1);
            psVar9[-3] = local_20;
            sVar6 = sVar12 * sVar16;
            sVar14 = sVar14 + 2;
            psVar9[-2] = local_1e - sVar5;
            iVar8 = iVar8 + 1;
            psVar9[-1] = local_20 + sVar16;
            sVar12 = sVar12 + 2;
            psVar9[1] = local_20 - sVar16;
            sVar6 = local_1e - sVar6;
            psVar9[2] = sVar6;
            *psVar9 = sVar6;
            psVar9 = psVar9 + 10;
          } while (iVar8 < 3);
          *(uint *)(iGp00000434 + 0x18) = *(uint *)(iGp00000434 + 0x18) | 2;
        }
      }
    }
  }
  return 0;
}



/* 8003e69c */
/* upstream candidate. loop */


void resident_map_draw_8003e69c(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  short *psVar14;
  char *pcVar15;
  uint uVar16;
  uint uVar17;
  short sVar18;
  short sVar19;
  byte *pbVar20;
  int iVar21;
  int iVar22;
  uint *puVar23;
  uint *puVar24;
  short sStack_30;
  short sStack_2e;
  ushort uStack_28;
  ushort uStack_26;
  
  iVar21 = iGp00000438;
  iVar22 = *piGp000002e8;
  iVar7 = (*(int *)(iVar22 + 8) >> 0x17) + 0x80;
  iVar9 = (-*(int *)(iVar22 + 0x10) >> 0x17) + 0x80;
  if (0xff < iVar7) {
    iVar7 = 0xff;
  }
  if (iVar7 < 0) {
    iVar7 = 0;
  }
  if (0xff < iVar9) {
    iVar9 = 0xff;
  }
  if (iVar9 < 0) {
    iVar9 = 0;
  }
  if (iVar7 < 0x40) {
    uStack_28 = 0;
  }
  else {
    uStack_28 = (short)iVar7 - 0x40;
    if (0xc0 < iVar7) {
      uStack_28 = 0x80;
    }
  }
  if (iVar9 < 0x40) {
    uStack_26 = 0;
  }
  else {
    uStack_26 = (short)iVar9 - 0x40;
    if (0xc0 < iVar9) {
      uStack_26 = 0x80;
    }
  }
  iVar7 = 0;
  pcVar15 = (char *)(iGp00000438 + 0xcf9);
  do {
    pcVar11 = &gp0x000000fc + iVar7;
    pcVar12 = &gp0x00000104 + iVar7;
    pcVar13 = &gp0x0000010c + iVar7;
    cVar5 = (char)((uint)(((int)((uint)uStack_28 << 0x10) >> 0x10) -
                         ((int)((uint)uStack_28 << 0x10) >> 0x1f)) >> 1);
    pcVar15[-0x19] = *pcVar11 + cVar5;
    cVar6 = (char)((uint)(((int)((uint)uStack_26 << 0x10) >> 0x10) -
                         ((int)((uint)uStack_26 << 0x10) >> 0x1f)) >> 1);
    pcVar15[-0x18] = *pcVar12 + cVar6;
    pcVar15[-0x11] = *pcVar13 + *pcVar11 + cVar5;
    pcVar10 = &gp0x00000114 + iVar7;
    pcVar15[-0x10] = *pcVar12 + cVar6;
    iVar7 = iVar7 + 1;
    pcVar15[-9] = *pcVar11 + cVar5;
    pcVar15[-8] = *pcVar10 + *pcVar12 + cVar6;
    pcVar15[-1] = *pcVar13 + *pcVar11 + cVar5;
    *pcVar15 = *pcVar10 + *pcVar12 + cVar6;
    pcVar15 = pcVar15 + 0x28;
  } while (iVar7 < 7);
  iVar7 = 0;
  resident_map_place_8003ec0c(iVar22 + 8,&sStack_30,&uStack_28);
  sVar19 = sStack_30 + 0x60;
  sVar18 = sStack_2e + 0x38;
  *(short *)(iVar21 + 0x1004) = sStack_30 + 0x5c;
  *(short *)(iVar21 + 0x1006) = sStack_2e + 0x34;
  uVar1 = *(ushort *)(iVar22 + 0x1a);
  *(undefined *)(iVar21 + 0x1009) = 0x3b;
  *(byte *)(iVar21 + 0x1008) = ((byte)(0x4200 - (uVar1 & 0x3fff) >> 7) & 0x78) + 0x80;
  psVar14 = (short *)(iGp00000438 + 0xfe2);
  uVar8 = 0x1aacU - (int)*(short *)(iVar22 + 0x1a) & 0x3fff;
  do {
    uVar16 = uVar8 + 0x2aa & 0x3fff;
    uVar17 = uVar16 + 0x2aa & 0x3fff;
    iVar7 = iVar7 + 1;
    sVar2 = (&DAT_800104ac)[uVar8];
    sVar3 = (&DAT_800104ac)[uVar8 + 0x1000];
    sVar4 = (&DAT_800104ac)[uVar16 + 0x1000];
    psVar14[-5] = sVar19;
    psVar14[-4] = sVar18;
    psVar14[-6] = sVar18 + (sVar3 >> 10);
    psVar14[-7] = sVar19 + (sVar2 >> 10);
    sVar2 = (&DAT_800104ac)[uVar16];
    psVar14[-2] = sVar18 + (sVar4 >> 10);
    psVar14[-3] = sVar19 + (sVar2 >> 10);
    sVar2 = (&DAT_800104ac)[uVar17 + 0x1000];
    psVar14[-1] = sVar19 + ((short)(&DAT_800104ac)[uVar17] >> 10);
    *psVar14 = sVar18 + (sVar2 >> 10);
    psVar14 = psVar14 + 0xc;
    uVar8 = uVar17;
  } while (iVar7 < 2);
  iVar21 = 2;
  puVar24 = (uint *)&DAT_800c6fd8;
  iVar7 = iGp00000438 + *(int *)(iGp00000434 + 0xc) * 0x10 + 0x518;
  psVar14 = (short *)(iVar7 + 10);
  do {
    uVar8 = ~*puVar24;
    if (((((uVar8 & 0x100) == 0) && ((~*(uint *)piGp000002e8[iVar21] & 0x4000) == 0)) &&
        ((uVar8 & 1) == 0)) &&
       (((uVar8 & 0x2000) == 0 &&
        (iVar9 = resident_map_place_8003ec0c((uint *)piGp000002e8[iVar21] + 2,&sStack_30,&uStack_28), -1 < iVar9)))
       ) {
      iVar7 = iVar7 + 0x10;
      psVar14[-1] = sStack_30 + 0x60;
      *(undefined *)(psVar14 + -3) = 0xff;
      *(undefined *)((int)psVar14 + -5) = 0x40;
      *(undefined *)(psVar14 + -2) = 0x40;
      psVar14[1] = 2;
      psVar14[2] = 2;
      *(byte *)((int)psVar14 + -3) = *(byte *)((int)psVar14 + -3) & 0xfd;
      *psVar14 = sStack_2e + 0x38;
      psVar14[-1] = psVar14[-1] + -1;
      *psVar14 = sStack_2e + 0x37;
      psVar14 = psVar14 + 8;
      *(int *)(iGp00000434 + 0xc) = *(int *)(iGp00000434 + 0xc) + 1;
    }
    iVar21 = iVar21 + 1;
    puVar24 = puVar24 + 1;
  } while (iVar21 < 0x40);
  iVar21 = 2;
  puVar24 = (uint *)&DAT_800c6fd8;
  pbVar20 = (byte *)(iVar7 + 7);
  do {
    puVar23 = (uint *)piGp000002e8[iVar21];
    if ((((*puVar24 & 0x100) == 0) && (uVar8 = ~*puVar24, (~*puVar23 & 0x4000) == 0)) &&
       (((uVar8 & 1) == 0 &&
        (((uVar8 & 0x2000) == 0 &&
         (iVar7 = resident_map_place_8003ec0c(puVar23 + 2,&sStack_30,&uStack_28), -1 < iVar7)))))) {
      *(short *)(pbVar20 + 1) = sStack_30 + 0x60;
      *(short *)(pbVar20 + 3) = sStack_2e + 0x38;
      if ((*puVar23 & 0x40) == 0) {
        if ((*puVar23 & 0x100) == 0) {
          pbVar20[-3] = 0x40;
          pbVar20[-2] = 0x40;
          pbVar20[-1] = 0x40;
        }
        else {
          pbVar20[-3] = 0xff;
          pbVar20[-2] = 0xff;
          pbVar20[-1] = 0;
        }
      }
      else {
        pbVar20[-3] = 0;
        pbVar20[-2] = 0;
        pbVar20[-1] = 0xff;
      }
      *(undefined2 *)(pbVar20 + 5) = 2;
      *(undefined2 *)(pbVar20 + 7) = 2;
      *pbVar20 = *pbVar20 | 2;
      pbVar20 = pbVar20 + 0x10;
      *(int *)(iGp00000434 + 0xc) = *(int *)(iGp00000434 + 0xc) + 1;
    }
    iVar21 = iVar21 + 1;
    puVar24 = puVar24 + 1;
  } while (iVar21 < 0x40);
  return;
}



/* 8003e6a0 */
/* unresolved. loop */


void resident_entry_8003e6a0(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  char cVar6;
  int *in_v0;
  int iVar7;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  short *psVar14;
  char *pcVar15;
  uint uVar16;
  uint uVar17;
  short sVar18;
  short sVar19;
  byte *pbVar20;
  int iVar21;
  int iVar22;
  uint *puVar23;
  uint *puVar24;
  short local_30;
  short local_2e;
  ushort local_28;
  ushort local_26;
  
  iVar21 = iGp00000438;
  iVar22 = *in_v0;
  iVar7 = (*(int *)(iVar22 + 8) >> 0x17) + 0x80;
  iVar9 = (-*(int *)(iVar22 + 0x10) >> 0x17) + 0x80;
  if (0xff < iVar7) {
    iVar7 = 0xff;
  }
  if (iVar7 < 0) {
    iVar7 = 0;
  }
  if (0xff < iVar9) {
    iVar9 = 0xff;
  }
  if (iVar9 < 0) {
    iVar9 = 0;
  }
  if (iVar7 < 0x40) {
    local_28 = 0;
  }
  else {
    local_28 = (short)iVar7 - 0x40;
    if (0xc0 < iVar7) {
      local_28 = 0x80;
    }
  }
  if (iVar9 < 0x40) {
    local_26 = 0;
  }
  else {
    local_26 = (short)iVar9 - 0x40;
    if (0xc0 < iVar9) {
      local_26 = 0x80;
    }
  }
  iVar7 = 0;
  pcVar15 = (char *)(iGp00000438 + 0xcf9);
  do {
    pcVar11 = &gp0x000000fc + iVar7;
    pcVar12 = &gp0x00000104 + iVar7;
    pcVar13 = &gp0x0000010c + iVar7;
    cVar5 = (char)((uint)(((int)((uint)local_28 << 0x10) >> 0x10) -
                         ((int)((uint)local_28 << 0x10) >> 0x1f)) >> 1);
    pcVar15[-0x19] = *pcVar11 + cVar5;
    cVar6 = (char)((uint)(((int)((uint)local_26 << 0x10) >> 0x10) -
                         ((int)((uint)local_26 << 0x10) >> 0x1f)) >> 1);
    pcVar15[-0x18] = *pcVar12 + cVar6;
    pcVar15[-0x11] = *pcVar13 + *pcVar11 + cVar5;
    pcVar10 = &gp0x00000114 + iVar7;
    pcVar15[-0x10] = *pcVar12 + cVar6;
    iVar7 = iVar7 + 1;
    pcVar15[-9] = *pcVar11 + cVar5;
    pcVar15[-8] = *pcVar10 + *pcVar12 + cVar6;
    pcVar15[-1] = *pcVar13 + *pcVar11 + cVar5;
    *pcVar15 = *pcVar10 + *pcVar12 + cVar6;
    pcVar15 = pcVar15 + 0x28;
  } while (iVar7 < 7);
  iVar7 = 0;
  resident_map_place_8003ec0c(iVar22 + 8,&local_30,&local_28);
  sVar19 = local_30 + 0x60;
  sVar18 = local_2e + 0x38;
  *(short *)(iVar21 + 0x1004) = local_30 + 0x5c;
  *(short *)(iVar21 + 0x1006) = local_2e + 0x34;
  uVar1 = *(ushort *)(iVar22 + 0x1a);
  *(undefined *)(iVar21 + 0x1009) = 0x3b;
  *(byte *)(iVar21 + 0x1008) = ((byte)(0x4200 - (uVar1 & 0x3fff) >> 7) & 0x78) + 0x80;
  psVar14 = (short *)(iGp00000438 + 0xfe2);
  uVar8 = 0x1aacU - (int)*(short *)(iVar22 + 0x1a) & 0x3fff;
  do {
    uVar16 = uVar8 + 0x2aa & 0x3fff;
    uVar17 = uVar16 + 0x2aa & 0x3fff;
    iVar7 = iVar7 + 1;
    sVar2 = (&DAT_800104ac)[uVar8];
    sVar3 = (&DAT_800104ac)[uVar8 + 0x1000];
    sVar4 = (&DAT_800104ac)[uVar16 + 0x1000];
    psVar14[-5] = sVar19;
    psVar14[-4] = sVar18;
    psVar14[-6] = sVar18 + (sVar3 >> 10);
    psVar14[-7] = sVar19 + (sVar2 >> 10);
    sVar2 = (&DAT_800104ac)[uVar16];
    psVar14[-2] = sVar18 + (sVar4 >> 10);
    psVar14[-3] = sVar19 + (sVar2 >> 10);
    sVar2 = (&DAT_800104ac)[uVar17 + 0x1000];
    psVar14[-1] = sVar19 + ((short)(&DAT_800104ac)[uVar17] >> 10);
    *psVar14 = sVar18 + (sVar2 >> 10);
    psVar14 = psVar14 + 0xc;
    uVar8 = uVar17;
  } while (iVar7 < 2);
  iVar21 = 2;
  puVar24 = (uint *)&DAT_800c6fd8;
  iVar7 = iGp00000438 + *(int *)(iGp00000434 + 0xc) * 0x10 + 0x518;
  psVar14 = (short *)(iVar7 + 10);
  do {
    puVar23 = *(uint **)(iVar21 * 4 + iGp000002e8);
    uVar8 = ~*puVar24;
    if (((((uVar8 & 0x100) == 0) && ((~*puVar23 & 0x4000) == 0)) && ((uVar8 & 1) == 0)) &&
       (((uVar8 & 0x2000) == 0 &&
        (iVar9 = resident_map_place_8003ec0c(puVar23 + 2,&local_30,&local_28), -1 < iVar9)))) {
      iVar7 = iVar7 + 0x10;
      psVar14[-1] = local_30 + 0x60;
      *(undefined *)(psVar14 + -3) = 0xff;
                    /* Possible PsyQ macro: setLineF2() */
      *(undefined *)((int)psVar14 + -5) = 0x40;
      *(undefined *)(psVar14 + -2) = 0x40;
      psVar14[1] = 2;
      psVar14[2] = 2;
      *(byte *)((int)psVar14 + -3) = *(byte *)((int)psVar14 + -3) & 0xfd;
      *psVar14 = local_2e + 0x38;
      psVar14[-1] = psVar14[-1] + -1;
      *psVar14 = local_2e + 0x37;
      psVar14 = psVar14 + 8;
      *(int *)(iGp00000434 + 0xc) = *(int *)(iGp00000434 + 0xc) + 1;
    }
    iVar21 = iVar21 + 1;
    puVar24 = puVar24 + 1;
  } while (iVar21 < 0x40);
  iVar21 = 2;
  puVar24 = (uint *)&DAT_800c6fd8;
  pbVar20 = (byte *)(iVar7 + 7);
  do {
    puVar23 = *(uint **)(iVar21 * 4 + iGp000002e8);
    if ((((*puVar24 & 0x100) == 0) && (uVar8 = ~*puVar24, (~*puVar23 & 0x4000) == 0)) &&
       (((uVar8 & 1) == 0 &&
        (((uVar8 & 0x2000) == 0 &&
         (iVar7 = resident_map_place_8003ec0c(puVar23 + 2,&local_30,&local_28), -1 < iVar7)))))) {
      *(short *)(pbVar20 + 1) = local_30 + 0x60;
      *(short *)(pbVar20 + 3) = local_2e + 0x38;
      if ((*puVar23 & 0x40) == 0) {
        if ((*puVar23 & 0x100) == 0) {
          pbVar20[-3] = 0x40;
          pbVar20[-2] = 0x40;
          pbVar20[-1] = 0x40;
        }
        else {
          pbVar20[-3] = 0xff;
          pbVar20[-2] = 0xff;
          pbVar20[-1] = 0;
        }
      }
      else {
        pbVar20[-3] = 0;
        pbVar20[-2] = 0;
        pbVar20[-1] = 0xff;
      }
      *(undefined2 *)(pbVar20 + 5) = 2;
      *(undefined2 *)(pbVar20 + 7) = 2;
      *pbVar20 = *pbVar20 | 2;
      pbVar20 = pbVar20 + 0x10;
      *(int *)(iGp00000434 + 0xc) = *(int *)(iGp00000434 + 0xc) + 1;
    }
    iVar21 = iVar21 + 1;
    puVar24 = puVar24 + 1;
  } while (iVar21 < 0x40);
  return;
}



/* 8003ec0c */
/* upstream candidate. visible returns 0, 0xffffffff */


undefined4 resident_map_place_8003ec0c(int *param_1,short *param_2,short *param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (*param_1 >> 0x17) + 0x80;
  iVar3 = (-param_1[2] >> 0x17) + 0x80;
  if (0xff < iVar2) {
    iVar2 = 0xff;
  }
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  if (0xff < iVar3) {
    iVar3 = 0xff;
  }
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  *param_2 = (short)iVar2 - *param_3;
  uVar1 = param_3[1];
  param_2[1] = (short)(iVar3 - (uint)uVar1);
  if (-1 < *param_2) {
    iVar2 = (int)((iVar3 - (uint)uVar1) * 0x10000) >> 0x10;
    if (-1 < iVar2) {
      if ((*param_2 < 0x80) && (iVar2 < 0x80)) {
        return 0;
      }
      return 0xffffffff;
    }
  }
  return 0xffffffff;
}



/* 8003ecbc */
/* upstream candidate. loop */


void resident_hud_radar_templates_8003ecbc(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iGp00000444 = resident_mem_alloc_80027410(0x18);
  iVar4 = 0;
  do {
    iGp00000448 = resident_mem_alloc_80027410(0x1558);
    iVar3 = 0;
    *(int *)(iGp00000444 + iVar4 * 4) = iGp00000448;
    do {
      iVar2 = iVar3 * 0x10;
      *(undefined *)(iVar2 + iGp00000448 + 0xb) = 3;
                    /* Possible PsyQ macro: setLineF2() */
      *(undefined *)(iVar2 + iGp00000448 + 0xf) = 0x40;
      *(undefined *)(iVar2 + iGp00000448 + 0xc) = 0;
      *(undefined *)(iVar2 + iGp00000448 + 0xd) = 0xff;
      *(undefined *)(iVar2 + iGp00000448 + 0xe) = 0;
      iVar3 = iVar3 + 1;
      *(byte *)(iVar2 + iGp00000448 + 0xf) = *(byte *)(iVar2 + iGp00000448 + 0xf) | 2;
    } while (iVar3 < 0x40);
    iVar2 = 0;
    iVar3 = 0;
    do {
      *(undefined *)(iVar3 + iGp00000448 + 0x40b) = 5;
                    /* Possible PsyQ macro: setLineF3() */
      *(undefined *)(iVar3 + iGp00000448 + 0x40f) = 0x48;
      *(undefined *)(iVar3 + iGp00000448 + 0x40c) = 0;
      *(undefined4 *)(iVar3 + iGp00000448 + 0x41c) = 0x55555555;
      *(undefined *)(iVar3 + iGp00000448 + 0x40d) = 0xff;
      *(undefined *)(iVar3 + iGp00000448 + 0x40e) = 0;
      iVar2 = iVar2 + 1;
      *(byte *)(iVar3 + iGp00000448 + 0x40f) = *(byte *)(iVar3 + iGp00000448 + 0x40f) | 2;
      iVar3 = iVar3 + 0x18;
    } while (iVar2 < 0x80);
    iVar2 = 0;
    iVar3 = 0;
    do {
      *(undefined *)(iVar3 + iGp00000448 + 0x100b) = 4;
                    /* Possible PsyQ macro: setSprt() */
      *(undefined *)(iVar3 + iGp00000448 + 0x100f) = 100;
      iVar2 = iVar2 + 1;
      iVar1 = iGp00000448 + iVar3;
      *(undefined2 *)(iVar1 + 0x1016) = 0x7f9b;
      *(byte *)(iVar1 + 0x100f) = *(byte *)(iVar1 + 0x100f) | 2;
      iVar3 = iVar3 + 0x14;
    } while (iVar2 < 0x40);
    iVar2 = 0;
    iVar3 = 0;
    do {
      *(undefined *)(iVar3 + iGp00000448 + 0x150b) = 4;
                    /* Possible PsyQ macro: setSprt() */
      *(undefined *)(iVar3 + iGp00000448 + 0x150f) = 100;
      iVar2 = iVar2 + 1;
      iVar1 = iGp00000448 + iVar3;
      *(undefined2 *)(iVar1 + 0x1516) = 0x7f98;
      *(byte *)(iVar1 + 0x150f) = *(byte *)(iVar1 + 0x150f) | 2;
      iVar3 = iVar3 + 0x14;
    } while (iVar2 < 4);
    *(undefined *)(iGp00000448 + 3) = 1;
    iVar4 = iVar4 + 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000448 + 4) = 0xe1000636;
  } while (iVar4 < 2);
  resident_radar_blips_clear_8003f284();
  resident_radar_center_reset_800409ac();
  return;
}



/* 8003ef40 */
/* upstream candidate. Purpose unresolved */


void resident_hud_lock_8003ef40(void)

{
  int iVar1;
  
  if (((*(byte *)(iGp000002ec + 0x3aa) - 5 < 2) || (*(byte *)(iGp000002ec + 0x3aa) == 9)) ||
     ((iVar1 = resident_target_is_lockable_8003a5c0(), iVar1 == 1 &&
      ((*(byte *)(iGp000002ec + 0x3ab) - 5 < 2 || (*(byte *)(iGp000002ec + 0x3ab) == 9)))))) {
    DAT_800c6d70 = 1;
  }
  else {
    DAT_800c6d70 = 0;
  }
  resident_hud_lock_targets_8003f2cc();
  resident_lock_box_update_80040a24();
  return;
}



/* 8003ef44 */
/* unresolved. Purpose unresolved */


void resident_entry_8003ef44(void)

{
  int in_v0;
  int iVar1;
  
  if (((*(byte *)(in_v0 + 0x3aa) - 5 < 2) || (*(byte *)(in_v0 + 0x3aa) == 9)) ||
     ((iVar1 = resident_target_is_lockable_8003a5c0(), iVar1 == 1 &&
      ((*(byte *)(iGp000002ec + 0x3ab) - 5 < 2 || (*(byte *)(iGp000002ec + 0x3ab) == 9)))))) {
    DAT_800c6d70 = 1;
  }
  else {
    DAT_800c6d70 = 0;
  }
  resident_hud_lock_targets_8003f2cc();
  resident_lock_box_update_80040a24();
  return;
}



/* 8003efe0 */
/* upstream candidate. Purpose unresolved */


void resident_lock_draw_8003efe0(void)

{
  resident_lock_draw_begin_8003f018();
  resident_lock_draw_targets_8003f520();
  resident_lock_draw_acquisition_80040e70();
  resident_lock_draw_link_8003f054();
  return;
}



/* 8003f018 */
/* upstream candidate. Purpose unresolved */


void resident_lock_draw_begin_8003f018(void)

{
  *(undefined4 *)(iGp00000444 + 0x14) = 0;
  *(undefined4 *)(iGp00000444 + 0x10) = 0;
  *(undefined4 *)(iGp00000444 + 0xc) = 0;
  *(undefined4 *)(iGp00000444 + 8) = 0;
  uGp00000448 = *(undefined4 *)(iGp00000444 + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 8003f054 */
/* upstream candidate. loop */


void resident_lock_draw_link_8003f054(void)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  
  puVar4 = *(uint **)(iGp000002e0 + 0x10);
  iVar2 = 0;
  if (0 < *(int *)(iGp00000444 + 8)) {
    iVar5 = 8;
    puVar3 = puGp00000448;
    do {
      uVar1 = (int)puGp00000448 + iVar5;
      iVar5 = iVar5 + 0x10;
      iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar3[2] = puVar3[2] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar1 & 0xffffff;
      puVar3 = puVar3 + 4;
    } while (iVar2 < *(int *)(iGp00000444 + 8));
  }
  iVar2 = 0;
  if (0 < *(int *)(iGp00000444 + 0xc)) {
    iVar5 = 0x408;
    puVar3 = puGp00000448;
    do {
      uVar1 = (int)puGp00000448 + iVar5;
      iVar5 = iVar5 + 0x18;
      iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar3[0x102] = puVar3[0x102] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar1 & 0xffffff;
      puVar3 = puVar3 + 6;
    } while (iVar2 < *(int *)(iGp00000444 + 0xc));
  }
  iVar2 = 0;
  if (0 < *(int *)(iGp00000444 + 0x10)) {
    iVar5 = 0x1008;
    puVar3 = puGp00000448;
    do {
      uVar1 = (int)puGp00000448 + iVar5;
      iVar5 = iVar5 + 0x14;
      iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar3[0x402] = puVar3[0x402] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar1 & 0xffffff;
      puVar3 = puVar3 + 5;
    } while (iVar2 < *(int *)(iGp00000444 + 0x10));
  }
  iVar2 = 0;
  if (0 < *(int *)(iGp00000444 + 0x14)) {
    iVar5 = 0x1508;
    puVar3 = puGp00000448;
    do {
      uVar1 = (int)puGp00000448 + iVar5;
      iVar5 = iVar5 + 0x14;
      iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar3[0x542] = puVar3[0x542] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar1 & 0xffffff;
      puVar3 = puVar3 + 5;
    } while (iVar2 < *(int *)(iGp00000444 + 0x14));
  }
  *puGp00000448 = *puGp00000448 & 0xff000000 | *puVar4 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)puGp00000448 & 0xffffff;
  return;
}



/* 8003f284 */
/* upstream candidate. loop */


void resident_radar_blips_clear_8003f284(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  puVar2 = (undefined4 *)&DAT_800c67a0;
  do {
    puVar1 = (undefined *)*puVar2;
    if (puVar1 != (undefined *)0x0) {
      *puVar1 = 0;
      puVar1[1] = 0;
      *(undefined2 *)(puVar1 + 6) = 0;
      *(undefined2 *)(puVar1 + 8) = 0;
      *(undefined2 *)(puVar1 + 10) = 0;
    }
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 0x40);
  return;
}



/* 8003f2cc */
/* upstream candidate. loop */


void resident_hud_lock_targets_8003f2cc(void)

{
  undefined uVar1;
  int iVar2;
  uint *puVar3;
  undefined *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  
  uVar5 = 2;
  DAT_800c6d72 = 0xff;
  puVar6 = (undefined4 *)&DAT_800c67a8;
  do {
    iVar2 = uVar5 * 4;
    puVar4 = (undefined *)*puVar6;
    puVar3 = *(uint **)(&DAT_800c6ed0 + iVar2);
    if ((((puVar4 != (undefined *)0x0) && (*puVar4 = 0, puVar3 != (uint *)0x0)) &&
        ((~**(uint **)(iVar2 + iGp000002e8) & 0x4000) == 0)) &&
       ((((*(uint *)(&DAT_800c6fd0 + iVar2) & 0x1000) != 0 && (puVar4[2] != '\0')) &&
        (((~puVar3[8] & 0x20000) == 0 && ((~*puVar3 & 1) == 0)))))) {
      *puVar4 = 1;
      if (DAT_800c6d6e == uVar5) {
        *puVar4 = 2;
        if (((((~**(uint **)(iVar2 + iGp000002e8) & 0x40) != 0) && ((*puVar3 & 8) != 0)) &&
            ((*(uint *)(&DAT_800c6fd0 + iVar2) & 0x4000) != 0)) &&
           (((~*puGp00000340 & 4) != 0 && (DAT_800c6d70 == '\0')))) {
          if ((puVar4[1] == '\0') || (bGp00000355 != uVar5)) {
            uVar1 = resident_lock_start_800409d4(uVar5);
            puVar4[1] = uVar1;
          }
          else if (cGp00000354 == '\x02') {
            *puVar4 = 3;
            DAT_800c6d72 = (undefined)uVar5;
          }
          else if (cGp00000354 == '\0') {
            puVar4[1] = 0;
          }
        }
      }
      else if ((puVar4[1] != '\0') && (bGp00000355 == uVar5)) {
        uVar1 = resident_lock_clear_80040a18(puVar4[1]);
        puVar4[1] = uVar1;
      }
    }
    uVar5 = uVar5 + 1;
    puVar6 = puVar6 + 1;
  } while ((int)uVar5 < 0x40);
  return;
}



/* 8003f520 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_lock_draw_targets_8003f520(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  undefined4 unaff_s8;
  int local_60;
  short local_58;
  short local_50;
  short local_48;
  short local_40;
  uint *local_34;
  int local_30;
  
  local_60 = 0;
  local_34 = (uint *)&DAT_800c6fd0;
  local_30 = 0;
  do {
    if ((((*local_34 & 0x1000) != 0) &&
        (pcVar7 = *(char **)(&DAT_800c67a0 + local_30), pcVar7 != (char *)0x0)) &&
       (cVar2 = *pcVar7, cVar2 != '\0')) {
      if (cVar2 == '\x01') {
        unaff_s8 = 0xff00;
      }
      else if (cVar2 == '\x02') {
        unaff_s8 = 0;
        if ((_DAT_800c6d60 & 2) != 0) {
          unaff_s8 = 0x40ff40;
        }
      }
      else if (cVar2 == '\x03') {
        unaff_s8 = 0xff;
      }
      if (((*local_34 & 0x40000) == 0) || (pcVar7[5] == '\x01')) {
        local_40 = *(short *)(pcVar7 + 6);
        local_58 = *(short *)(pcVar7 + 8) - local_40;
        local_50 = *(short *)(pcVar7 + 8) + local_40;
        local_48 = (*(short *)(pcVar7 + 10) - local_40) + -4;
        local_40 = *(short *)(pcVar7 + 10) + local_40;
      }
      else {
        local_58 = *(short *)(pcVar7 + 8) - *(short *)(pcVar7 + 6);
        local_50 = *(short *)(pcVar7 + 8) + *(short *)(pcVar7 + 6);
        local_48 = *(short *)(pcVar7 + 10) + -4;
        local_40 = local_48;
      }
      if (*pcVar7 != '\x01') {
        iVar3 = *(int *)(&DAT_800c6ed0 + local_30);
        if (iVar3 == 0) goto LAB_8003fa24;
        if ((*local_34 & 0x400) != 0) {
          resident_lock_draw_heading_80040530(local_60);
        }
        iVar5 = (int)local_50;
        iVar6 = *(int *)(iVar3 + 4) >> 2;
        iVar4 = (int)local_40;
        iVar3 = iGp00000448 + *(int *)(iGp00000444 + 0x14) * 0x14 + 0x1508;
        resident_hud_digit_8003b7b0(iVar6 / 1000,iVar5 + 2,iVar4,2,iVar3,0);
        *(int *)(iGp00000444 + 0x14) = *(int *)(iGp00000444 + 0x14) + 1;
        resident_hud_digit_8003b7b0(iVar6 / 100 + (iVar6 / 1000) * -10,iVar5 + 7,iVar4,2,iVar3 + 0x14,0);
        *(int *)(iGp00000444 + 0x14) = *(int *)(iGp00000444 + 0x14) + 1;
        resident_hud_digit_8003b7b0(iVar6 / 10 + (iVar6 / 100) * -10,iVar5 + 0xc,iVar4,2,iVar3 + 0x28,0);
        *(int *)(iGp00000444 + 0x14) = *(int *)(iGp00000444 + 0x14) + 1;
        resident_hud_digit_8003b7b0(iVar6 % 10,iVar5 + 0x11,iVar4,2,iVar3 + 0x3c,0);
        *(int *)(iGp00000444 + 0x14) = *(int *)(iGp00000444 + 0x14) + 1;
        resident_lock_draw_type_8004084c(pcVar7[3],(int)local_58,(int)local_48);
      }
      if (pcVar7[4] != -1) {
        resident_lock_draw_character_80040900(pcVar7[4],(int)local_50,(int)local_48);
      }
      cVar2 = pcVar7[5];
      if (cVar2 == '\x01') {
        cVar2 = '\x01';
LAB_8003f924:
        resident_lock_draw_status_80040740(cVar2,(int)local_58,(int)local_40);
      }
      else {
        if (cVar2 == '\x02') {
          cVar2 = pcVar7[5];
          goto LAB_8003f924;
        }
        if (cVar2 == '\x03') {
          unaff_s8 = 0xff4000;
          resident_lock_draw_type_8004084c(pcVar7[3],(int)local_58,(int)local_48);
          cVar2 = pcVar7[5];
          goto LAB_8003f924;
        }
      }
      if (((*local_34 & 0x40000) == 0) || (*pcVar7 != '\x01')) {
        if ((*puGp00000340 & 4) == 0) {
          bVar1 = pcVar7[2] & 0xf;
          if (bVar1 == 2) {
            resident_lock_draw_hexagon_8003fd48(local_60,unaff_s8);
          }
          else if (bVar1 < 3) {
            if (bVar1 == 1) {
              resident_lock_draw_rectangle_8003fa80(local_60,unaff_s8);
            }
          }
          else if (bVar1 == 3) goto LAB_8003fa0c;
        }
        else {
LAB_8003fa0c:
          resident_lock_draw_cross_800401ac(local_60,unaff_s8);
        }
      }
      else {
        resident_lock_draw_type_8004084c(pcVar7[3],(int)local_58,(int)local_48);
      }
    }
LAB_8003fa24:
    local_34 = local_34 + 1;
    local_30 = local_30 + 4;
    local_60 = local_60 + 1;
    if (0x3f < local_60) {
      return;
    }
  } while( true );
}



/* 8003fa80 */
/* upstream candidate. Purpose unresolved */


int resident_lock_draw_rectangle_8003fa80(int param_1,uint param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  
  iVar6 = *(int *)(&DAT_800c67a0 + param_1 * 4);
  param_2 = param_2 | 0x4a000000;
  if ((iVar6 == 0) || (*(uint **)(&DAT_800c6ed0 + param_1 * 4) == (uint *)0x0)) {
    iVar6 = 1;
  }
  else {
    sVar1 = *(short *)(iVar6 + 6);
    sVar2 = *(short *)(iVar6 + 8) - sVar1;
    sVar3 = *(short *)(iVar6 + 8) + *(short *)(iVar6 + 6);
    sVar4 = *(short *)(iVar6 + 10) - *(short *)(iVar6 + 6);
    sVar5 = *(short *)(iVar6 + 10) + *(short *)(iVar6 + 6);
    if ((**(uint **)(&DAT_800c6ed0 + param_1 * 4) & 0x100) == 0) {
      iVar6 = iGp00000448 + *(int *)(iGp00000444 + 0xc) * 0x18 + 0x408;
      *(uint *)(iVar6 + 4) = param_2;
      *(short *)(iVar6 + 0x10) = sVar2;
      *(short *)(iVar6 + 0xc) = sVar2;
      sVar1 = sVar1 >> 2;
      *(short *)(iVar6 + 8) = sVar2 + sVar1;
      *(short *)(iVar6 + 0x12) = sVar4;
      *(short *)(iVar6 + 0xe) = sVar4;
      *(short *)(iVar6 + 10) = sVar4;
      *(short *)(iVar6 + 0x12) = sVar4 + sVar1;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar6 + 0x1c) = param_2;
      *(short *)(iVar6 + 0x28) = sVar3;
      *(short *)(iVar6 + 0x24) = sVar3;
      *(short *)(iVar6 + 0x20) = sVar3 - sVar1;
      *(short *)(iVar6 + 0x2a) = sVar4;
      *(short *)(iVar6 + 0x26) = sVar4;
      *(short *)(iVar6 + 0x22) = sVar4;
      *(short *)(iVar6 + 0x2a) = sVar4 + sVar1;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar6 + 0x34) = param_2;
      *(short *)(iVar6 + 0x40) = sVar2;
      *(short *)(iVar6 + 0x3c) = sVar2;
      *(short *)(iVar6 + 0x38) = sVar2 + sVar1;
      *(short *)(iVar6 + 0x42) = sVar5;
      *(short *)(iVar6 + 0x3e) = sVar5;
      *(short *)(iVar6 + 0x3a) = sVar5;
      *(short *)(iVar6 + 0x42) = sVar5 - sVar1;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar6 + 0x4c) = param_2;
      *(short *)(iVar6 + 0x58) = sVar3;
      *(short *)(iVar6 + 0x54) = sVar3;
      *(short *)(iVar6 + 0x50) = sVar3 - sVar1;
      *(short *)(iVar6 + 0x5a) = sVar5;
      *(short *)(iVar6 + 0x56) = sVar5;
      *(short *)(iVar6 + 0x52) = sVar5;
      *(short *)(iVar6 + 0x5a) = sVar5 - sVar1;
    }
    else {
      iVar6 = iGp00000448 + *(int *)(iGp00000444 + 0xc) * 0x18 + 0x408;
      *(uint *)(iVar6 + 4) = param_2;
      *(short *)(iVar6 + 0xc) = sVar2;
      *(short *)(iVar6 + 8) = sVar2;
      *(short *)(iVar6 + 0x10) = sVar3;
      *(short *)(iVar6 + 10) = sVar5;
      *(short *)(iVar6 + 0x12) = sVar4;
      *(short *)(iVar6 + 0xe) = sVar4;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar6 + 0x1c) = param_2;
      *(short *)(iVar6 + 0x24) = sVar3;
      *(short *)(iVar6 + 0x20) = sVar3;
      *(short *)(iVar6 + 0x28) = sVar2;
      *(short *)(iVar6 + 0x22) = sVar4;
      *(short *)(iVar6 + 0x2a) = sVar5;
      *(short *)(iVar6 + 0x26) = sVar5;
    }
    iVar6 = *(int *)(iGp00000444 + 0xc) + 1;
    *(int *)(iGp00000444 + 0xc) = iVar6;
  }
  return iVar6;
}



/* 8003fd48 */
/* upstream candidate. Purpose unresolved */


int resident_lock_draw_hexagon_8003fd48(int param_1,uint param_2)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  short local_20;
  short local_c;
  short local_8;
  
  iVar8 = *(int *)(&DAT_800c67a0 + param_1 * 4);
  param_2 = param_2 | 0x4a000000;
  if ((iVar8 == 0) || (*(uint **)(&DAT_800c6ed0 + param_1 * 4) == (uint *)0x0)) {
    iVar8 = 1;
  }
  else {
    uVar2 = *(ushort *)(iVar8 + 6);
    local_20 = *(short *)(iVar8 + 8) - uVar2;
    sVar1 = *(short *)(iVar8 + 8);
    sVar5 = *(short *)(iVar8 + 8) + *(short *)(iVar8 + 6);
    sVar6 = *(short *)(iVar8 + 10) - *(short *)(iVar8 + 6);
    local_c = *(short *)(iVar8 + 10) - (*(short *)(iVar8 + 6) >> 1);
    local_8 = *(short *)(iVar8 + 10) + (*(short *)(iVar8 + 6) >> 1);
    sVar7 = *(short *)(iVar8 + 10) + *(short *)(iVar8 + 6);
    if ((**(uint **)(&DAT_800c6ed0 + param_1 * 4) & 0x100) == 0) {
      iVar8 = iGp00000448 + *(int *)(iGp00000444 + 0xc) * 0x18 + 0x408;
      *(uint *)(iVar8 + 4) = param_2;
      *(short *)(iVar8 + 0x10) = sVar1;
      *(short *)(iVar8 + 0xc) = sVar1;
      sVar3 = (short)uVar2 >> 2;
      *(short *)(iVar8 + 8) = sVar1 - sVar3;
      *(short *)(iVar8 + 0x10) = sVar1 + sVar3;
      *(short *)(iVar8 + 0xe) = sVar6;
      sVar4 = (short)uVar2 >> 3;
      *(short *)(iVar8 + 0x12) = sVar6 + sVar4;
      *(short *)(iVar8 + 10) = sVar6 + sVar4;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar8 + 0x1c) = param_2;
      *(short *)(iVar8 + 0x28) = local_20;
      *(short *)(iVar8 + 0x24) = local_20;
      *(short *)(iVar8 + 0x20) = local_20;
      *(short *)(iVar8 + 0x28) = local_20 + sVar3;
      *(short *)(iVar8 + 0x2a) = local_c;
      *(short *)(iVar8 + 0x26) = local_c;
      sVar6 = (short)(((int)((uint)uVar2 << 0x10) >> 0x13) * 9 >> 2);
      *(short *)(iVar8 + 0x22) = local_c + sVar6;
      *(short *)(iVar8 + 0x2a) = local_c - sVar4;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar8 + 0x34) = param_2;
      *(short *)(iVar8 + 0x40) = local_20;
      *(short *)(iVar8 + 0x3c) = local_20;
      *(short *)(iVar8 + 0x38) = local_20;
      *(short *)(iVar8 + 0x40) = local_20 + sVar3;
      *(short *)(iVar8 + 0x42) = local_8;
      *(short *)(iVar8 + 0x3e) = local_8;
      *(short *)(iVar8 + 0x3a) = local_8 - sVar6;
      *(short *)(iVar8 + 0x42) = local_8 + sVar4;
      iVar8 = *(int *)(iGp00000444 + 0xc) + 1;
      iVar9 = iGp00000448 + iVar8 * 0x18 + 0x408;
      *(int *)(iGp00000444 + 0xc) = iVar8;
      *(uint *)(iVar9 + 4) = param_2;
      *(short *)(iVar9 + 0x10) = sVar1;
      *(short *)(iVar9 + 0xc) = sVar1;
      *(short *)(iVar9 + 8) = sVar1 - sVar3;
      *(short *)(iVar9 + 0x10) = sVar1 + sVar3;
      *(short *)(iVar9 + 0xe) = sVar7;
      *(short *)(iVar9 + 0x12) = sVar7 - sVar4;
      *(short *)(iVar9 + 10) = sVar7 - sVar4;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar9 + 0x1c) = param_2;
      *(short *)(iVar9 + 0x28) = sVar5;
      *(short *)(iVar9 + 0x24) = sVar5;
      *(short *)(iVar9 + 0x20) = sVar5;
      *(short *)(iVar9 + 0x28) = sVar5 - sVar3;
      *(short *)(iVar9 + 0x2a) = local_c;
      *(short *)(iVar9 + 0x26) = local_c;
      *(short *)(iVar9 + 0x22) = local_c + sVar6;
      *(short *)(iVar9 + 0x2a) = local_c - sVar4;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar9 + 0x34) = param_2;
      *(short *)(iVar9 + 0x40) = sVar5;
      *(short *)(iVar9 + 0x3c) = sVar5;
      *(short *)(iVar9 + 0x38) = sVar5;
      *(short *)(iVar9 + 0x40) = sVar5 - sVar3;
      *(short *)(iVar9 + 0x42) = local_8;
      *(short *)(iVar9 + 0x3e) = local_8;
      *(short *)(iVar9 + 0x3a) = local_8 - sVar6;
      *(short *)(iVar9 + 0x42) = local_8 + sVar4;
    }
    else {
      iVar8 = iGp00000448 + *(int *)(iGp00000444 + 0xc) * 0x18 + 0x408;
      *(uint *)(iVar8 + 4) = param_2;
      *(short *)(iVar8 + 8) = local_20;
      *(short *)(iVar8 + 0xc) = sVar1;
      *(short *)(iVar8 + 0x10) = sVar5;
      *(short *)(iVar8 + 10) = local_c;
      *(short *)(iVar8 + 0xe) = sVar6;
      *(short *)(iVar8 + 0x12) = local_c;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar8 + 0x1c) = param_2;
      *(short *)(iVar8 + 0x24) = local_20;
      *(short *)(iVar8 + 0x20) = local_20;
      *(short *)(iVar8 + 0x28) = sVar1;
      *(short *)(iVar8 + 0x22) = local_c;
      *(short *)(iVar8 + 0x26) = local_8;
      *(short *)(iVar8 + 0x2a) = sVar7;
      *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
      *(uint *)(iVar8 + 0x34) = param_2;
      *(short *)(iVar8 + 0x3c) = sVar5;
      *(short *)(iVar8 + 0x38) = sVar5;
      *(short *)(iVar8 + 0x40) = sVar1;
      *(short *)(iVar8 + 0x3a) = local_c;
      *(short *)(iVar8 + 0x3e) = local_8;
      *(short *)(iVar8 + 0x42) = sVar7;
    }
    iVar8 = *(int *)(iGp00000444 + 0xc) + 1;
    *(int *)(iGp00000444 + 0xc) = iVar8;
  }
  return iVar8;
}


