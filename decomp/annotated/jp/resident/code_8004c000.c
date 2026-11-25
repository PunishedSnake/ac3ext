/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8004c2c8 */
/* upstream candidate. Purpose unresolved */


void resident_link_engage_8004c2c8(int param_1)

{
  uint *puVar1;
  int iVar2;
  
  puVar1 = (uint *)(param_1 * 4 + iGp000003a4);
  *puVar1 = *puVar1 | 1;
  iVar2 = param_1 * 0x14 + iGp00000398;
  *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 2) * 4) =
       *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 2) * 4) | 0x200000;
  *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 3) * 4) =
       *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 3) * 4) | 0x400000;
  return;
}



/* 8004c338 */
/* upstream candidate. Purpose unresolved */


void resident_link_release_8004c338(int param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)(param_1 * 4 + iGp000003a4);
  uVar1 = *puVar3;
  if ((uVar1 & 1) != 0) {
    *puVar3 = uVar1 & 0xfffffffe;
    iVar2 = param_1 * 0x14 + iGp00000398;
    *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 2) * 4) =
         *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 2) * 4) & 0xffdfffff;
    *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 3) * 4) =
         *(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar2 + 3) * 4) & 0xffbfffff;
  }
  return;
}



/* 8004c3c4 */
/* upstream candidate. loop */


void resident_links_propagate_8004c3c4(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  
  iVar3 = 0;
  if (bGp0000037d != 0) {
    iVar4 = 0;
    iVar7 = 0;
    do {
      if ((*(uint *)(iVar7 + iGp000003a4) & 1) != 0) {
        uVar5 = (uint)*(byte *)(iVar4 + iGp00000398 + 2);
        uVar1 = (uint)*(byte *)(iVar4 + iGp00000398 + 3);
        puVar6 = *(uint **)(uVar5 * 4 + iGp000002e8);
        puVar2 = *(uint **)(uVar1 * 4 + iGp000002e8);
        if ((*(short *)((int)puVar6 + 0x4e) < 1) && (0 < *(short *)((int)puVar2 + 0x4e))) {
          if (((~*(uint *)(&DAT_800c6fd0 + uVar1 * 4) & 1) != 0) && ((*puVar2 & 0x10000) != 0)) {
            if (uVar1 < 0x20) {
              resident_entity_destroy_80038320(uVar1);
            }
            else {
              resident_ground_activate_8004e94c(uVar1 - 0x20);
            }
          }
          *(undefined2 *)((int)puVar2 + 0x4e) = 0;
          if (*(short *)(iVar4 + iGp00000398) == 5) {
            resident_link_release_8004c338(iVar3);
          }
        }
        if (((*(uint *)(iGp000002e0 + 4) & 0xe) != 0) && (uVar1 < 0x20)) {
          if (((*(uint *)(&DAT_800c6fd0 + uVar5 * 4) & 4) != 0) &&
             ((~*(uint *)(&DAT_800c6fd0 + uVar1 * 4) & 4) != 0)) {
            resident_entity_destroy_80038320(uVar1);
          }
          if (((~*puVar6 & 0x4000) != 0) && ((*puVar2 & 0x4000) != 0)) {
            *puVar2 = *puVar2 & 0xffffbfff;
          }
        }
      }
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      iVar7 = iVar7 + 4;
    } while (iVar3 < (int)(uint)bGp0000037d);
  }
  return;
}



/* 8004c3c8 */
/* unresolved. loop */


void resident_entry_8004c3c8(void)

{
  int in_v0;
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  
  iVar3 = 0;
  if (in_v0 != 0) {
    iVar4 = 0;
    iVar7 = 0;
    do {
      if ((*(uint *)(iVar7 + iGp000003a4) & 1) != 0) {
        uVar5 = (uint)*(byte *)(iVar4 + iGp00000398 + 2);
        uVar1 = (uint)*(byte *)(iVar4 + iGp00000398 + 3);
        puVar6 = *(uint **)(uVar5 * 4 + iGp000002e8);
        puVar2 = *(uint **)(uVar1 * 4 + iGp000002e8);
        if ((*(short *)((int)puVar6 + 0x4e) < 1) && (0 < *(short *)((int)puVar2 + 0x4e))) {
          if (((~*(uint *)(&DAT_800c6fd0 + uVar1 * 4) & 1) != 0) && ((*puVar2 & 0x10000) != 0)) {
            if (uVar1 < 0x20) {
              resident_entity_destroy_80038320(uVar1);
            }
            else {
              resident_ground_activate_8004e94c(uVar1 - 0x20);
            }
          }
          *(undefined2 *)((int)puVar2 + 0x4e) = 0;
          if (*(short *)(iVar4 + iGp00000398) == 5) {
            resident_link_release_8004c338(iVar3);
          }
        }
        if (((*(uint *)(iGp000002e0 + 4) & 0xe) != 0) && (uVar1 < 0x20)) {
          if (((*(uint *)(&DAT_800c6fd0 + uVar5 * 4) & 4) != 0) &&
             ((~*(uint *)(&DAT_800c6fd0 + uVar1 * 4) & 4) != 0)) {
            resident_entity_destroy_80038320(uVar1);
          }
          if (((~*puVar6 & 0x4000) != 0) && ((*puVar2 & 0x4000) != 0)) {
            *puVar2 = *puVar2 & 0xffffbfff;
          }
        }
      }
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      iVar7 = iVar7 + 4;
    } while (iVar3 < (int)(uint)bGp0000037d);
  }
  return;
}



/* 8004c5b8 */
/* upstream candidate. loop */


void resident_relations_follow_links_8004c5b8(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  
  iVar8 = 0;
  if (bGp0000037d != 0) {
    iVar10 = 0;
    do {
      if ((*(uint *)(iVar8 * 4 + iGp000003a4) & 1) != 0) {
        uVar9 = (uint)*(byte *)(iVar10 + iGp00000398 + 3);
        uVar7 = (uint)*(byte *)(iVar10 + iGp00000398 + 2);
        if (uVar7 == 0) {
          (*(undefined4 **)(&DAT_800c6ed0 + uVar9 * 4))[1] = 1;
        }
        else {
          puVar2 = *(undefined4 **)(&DAT_800c6ed0 + uVar7 * 4);
          puVar4 = puVar2;
          puVar1 = *(undefined4 **)(&DAT_800c6ed0 + uVar9 * 4);
          do {
            puVar5 = puVar1;
            puVar3 = puVar4;
            uVar11 = puVar3[1];
            uVar12 = puVar3[2];
            uVar13 = puVar3[3];
            *puVar5 = *puVar3;
            puVar5[1] = uVar11;
            puVar5[2] = uVar12;
            puVar5[3] = uVar13;
            puVar4 = puVar3 + 4;
            puVar1 = puVar5 + 4;
          } while (puVar4 != puVar2 + 8);
          uVar11 = puVar3[5];
          puVar5[4] = *puVar4;
          puVar5[5] = uVar11;
        }
        uVar7 = **(uint **)(uVar7 * 4 + iGp000002e8);
        if ((~uVar7 & 0x4000) == 0) {
          puVar6 = *(uint **)(uVar9 * 4 + iGp000002e8);
          uVar9 = *puVar6;
          if (((~uVar9 & 0x4000) == 0) && ((uVar7 & 0x2000) != 0)) {
            *puVar6 = uVar9 | 0x2000;
          }
        }
      }
      iVar8 = iVar8 + 1;
      iVar10 = iVar10 + 0x14;
    } while (iVar8 < (int)(uint)bGp0000037d);
  }
  return;
}



/* 8004c6ec */
/* upstream candidate. loop */


void resident_hud_marks_templates_8004c6ec(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iGp00000478 = resident_mem_alloc_80027410(0x120);
  iVar3 = 0;
  do {
    iGp00000474 = resident_mem_alloc_80027410(0x788);
    iVar1 = 0;
    iVar2 = 0;
    *(int *)(iGp00000478 + iVar3 * 4) = iGp00000474;
    do {
      *(undefined *)(iVar2 + iGp00000474 + 0x283) = 9;
      iVar1 = iVar1 + 1;
                    /* Possible PsyQ macro: setPolyFT4() */
      *(undefined *)(iVar2 + iGp00000474 + 0x287) = 0x2c;
      iVar2 = iVar2 + 0x28;
    } while (iVar1 < 0x20);
    iVar2 = 0;
    iVar1 = 0;
    do {
      *(undefined *)(iVar1 + iGp00000474 + 3) = 4;
      iVar2 = iVar2 + 1;
                    /* Probable PsyQ macro: setSprt() */
      *(undefined *)(iVar1 + iGp00000474 + 7) = 100;
      iVar1 = iVar1 + 0x14;
    } while (iVar2 < 0x20);
    *(undefined *)(iGp00000474 + 0x783) = 1;
    iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000474 + 0x784) = 0xe1000656;
    iVar1 = 0;
  } while (iVar3 < 2);
  do {
    iVar3 = iVar1 * 8;
    iVar1 = iVar1 + 1;
    *(undefined *)(iGp00000478 + iVar3 + 8) = 0;
  } while (iVar1 < 0x20);
  *(undefined4 *)(iGp00000478 + 0x10c) = 0;
  *(undefined4 *)(iGp00000478 + 0x108) = 0;
  *(undefined4 *)(iGp00000478 + 0x110) = 0;
  *(undefined4 *)(iGp00000478 + 0x114) = 0;
  *(undefined4 *)(iGp00000478 + 0x118) = 0;
  *(undefined4 *)(iGp00000478 + 0x11c) = 0xff;
  return;
}



/* 8004c824 */
/* upstream candidate. Purpose unresolved */


void resident_messages_begin_8004c824(void)

{
  *(undefined4 *)(iGp00000478 + 0x10c) = 0;
  *(undefined4 *)(iGp00000478 + 0x108) = 0;
  uGp00000474 = *(undefined4 *)(iGp00000478 + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 8004c858 */
/* upstream candidate. body: return *(undefined4 *)(iGp00000478 + 0x11c); */


undefined4 resident_message_shown_8004c858(void)

{
  return *(undefined4 *)(iGp00000478 + 0x11c);
}



/* 8004c86c */
/* upstream candidate. loop */


void resident_messages_link_8004c86c(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  
  puVar4 = *(uint **)(iGp000002e0 + 0x10);
  iVar3 = 0;
  if (0 < *(int *)(iGp00000478 + 0x108)) {
    iVar5 = 0x280;
    puVar2 = puGp00000474;
    do {
      uVar1 = (int)puGp00000474 + iVar5;
      iVar5 = iVar5 + 0x28;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0xa0] = puVar2[0xa0] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000478 + 0x108));
  }
  iVar3 = 0;
  puVar2 = puGp00000474;
  if (0 < *(int *)(iGp00000478 + 0x10c)) {
    do {
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar2 = *puVar2 & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | (uint)puVar2 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000478 + 0x10c));
  }
  puGp00000474[0x1e0] = puGp00000474[0x1e0] & 0xff000000 | *puVar4 & 0xffffff;
  *puVar4 = *puVar4 & 0xff000000 | (uint)(puGp00000474 + 0x1e0) & 0xffffff;
  return;
}



/* 8004c998 */
/* upstream candidate. Purpose unresolved */


void resident_messages_frame_8004c998(void)

{
  if ((*(uint *)(iGp000002e0 + 4) & 0x2c0e) == 0) {
    if (*(int *)(iGp00000478 + 0x11c) != 0xff) {
      resident_message_reset_8004ce9c();
    }
  }
  else {
    resident_messages_begin_8004c824();
    resident_messages_update_8004ca28();
    if ((~*puGp000002ec & 0x20000000) != 0) {
      resident_messages_link_8004c86c();
    }
  }
  return;
}



/* 8004c99c */
/* unresolved. Purpose unresolved */


void resident_entry_8004c99c(void)

{
  int in_v0;
  
  if ((*(uint *)(in_v0 + 4) & 0x2c0e) == 0) {
    if (*(int *)(iGp00000478 + 0x11c) != 0xff) {
      resident_message_reset_8004ce9c();
    }
  }
  else {
    resident_messages_begin_8004c824();
    resident_messages_update_8004ca28();
    if ((~*puGp000002ec & 0x20000000) != 0) {
      resident_messages_link_8004c86c();
    }
  }
  return;
}



/* 8004ca28 */
/* upstream candidate. loop */


void resident_messages_update_8004ca28(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  undefined uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  char *pcVar12;
  char *pcVar13;
  int iVar14;
  int iVar15;
  short sVar16;
  int iVar17;
  int iVar18;
  
  iVar18 = 0;
  iVar17 = 0;
  sVar16 = *(short *)(iGp00000478 + 0x118) + 0x7f58;
  if (0 < *(int *)(iGp00000478 + 0x110)) {
    iVar15 = 8;
    do {
      pcVar13 = (char *)(iGp00000478 + iVar15);
      cVar1 = *pcVar13;
      iVar8 = (uint)(byte)pcVar13[1] * 4;
      pcVar12 = &DAT_800b1914 + iVar8;
      if (cVar1 != '\0') {
        if (cVar1 == '\x01') {
          iVar9 = iGp00000474 + *(int *)(iGp00000478 + 0x10c) * 0x14;
          *(undefined *)(iVar9 + 4) = 0x80;
          *(undefined *)(iVar9 + 5) = 0x80;
          *(undefined *)(iVar9 + 6) = 0x80;
          *(byte *)(iVar9 + 7) = *(byte *)(iVar9 + 7) | 2;
          *(undefined2 *)(iVar9 + 8) = *(undefined2 *)(pcVar13 + 4);
          *(undefined2 *)(iVar9 + 10) = *(undefined2 *)(pcVar13 + 6);
          *(char *)(iVar9 + 0xc) = *pcVar12;
          uVar6 = (&DAT_800b1915)[iVar8];
          *(short *)(iVar9 + 0xe) = sVar16;
          *(undefined *)(iVar9 + 0xd) = uVar6;
          *(ushort *)(iVar9 + 0x10) = (ushort)(byte)(&DAT_800b1916)[iVar8];
          *(ushort *)(iVar9 + 0x12) = (ushort)(byte)(&DAT_800b1917)[iVar8];
          *(int *)(iGp00000478 + 0x10c) = *(int *)(iGp00000478 + 0x10c) + 1;
          if ((~*puGp000002ec & 0x20000000) != 0) {
            *(short *)(pcVar13 + 2) = *(short *)(pcVar13 + 2) + 1;
          }
          if (*(int *)(iGp00000478 + 0x114) <= (int)*(short *)(pcVar13 + 2)) {
            *pcVar13 = '\x03';
LAB_8004ce40:
            *(undefined2 *)(pcVar13 + 2) = 0;
          }
        }
        else if (cVar1 == '\x02') {
          sVar5 = *(short *)(pcVar13 + 4);
          sVar7 = *(short *)(pcVar13 + 6);
          bVar2 = (&DAT_800b1916)[iVar8];
          bVar3 = (&DAT_800b1917)[iVar8];
          iVar9 = iGp00000474 + *(int *)(iGp00000478 + 0x108) * 0x28 + 0x280;
          *(short *)(iVar9 + 10) = sVar7;
          *(short *)(iVar9 + 0x12) = sVar7;
          *(short *)(iVar9 + 8) = sVar5;
          *(ushort *)(iVar9 + 0x10) = sVar5 + (ushort)bVar2;
          *(short *)(iVar9 + 0x18) = sVar5;
          *(ushort *)(iVar9 + 0x1a) = sVar7 + (ushort)bVar3;
          *(ushort *)(iVar9 + 0x20) = sVar5 + (ushort)bVar2;
          *(ushort *)(iVar9 + 0x22) = sVar7 + (ushort)bVar3;
          *(byte *)(iVar9 + 7) = *(byte *)(iVar9 + 7) | 2;
          *(char *)(iVar9 + 0xc) = *pcVar12;
          *(undefined *)(iVar9 + 0xd) = (&DAT_800b1915)[iVar8];
          *(char *)(iVar9 + 0x14) = *pcVar12 + (&DAT_800b1916)[iVar8];
          *(undefined *)(iVar9 + 0x15) = (&DAT_800b1915)[iVar8];
          *(char *)(iVar9 + 0x1c) = *pcVar12;
          *(undefined *)(iVar9 + 0x1d) = (&DAT_800b1915)[iVar8] + (&DAT_800b1917)[iVar8];
          *(char *)(iVar9 + 0x24) = *pcVar12 + (&DAT_800b1916)[iVar8];
          *(undefined *)(iVar9 + 0x25) = (&DAT_800b1915)[iVar8] + (&DAT_800b1917)[iVar8];
          *(short *)(iVar9 + 0xe) = sVar16;
          *(undefined2 *)(iVar9 + 0x16) = 0x56;
          uVar6 = (undefined)((int)*(short *)(pcVar13 + 2) << 5);
          *(undefined *)(iVar9 + 4) = uVar6;
          *(undefined *)(iVar9 + 5) = uVar6;
          *(undefined *)(iVar9 + 6) = uVar6;
          *(int *)(iGp00000478 + 0x108) = *(int *)(iGp00000478 + 0x108) + 1;
          if ((~*puGp000002ec & 0x20000000) != 0) {
            *(short *)(pcVar13 + 2) = *(short *)(pcVar13 + 2) + 1;
          }
          if (7 < *(short *)(pcVar13 + 2)) {
            *pcVar13 = '\x01';
            goto LAB_8004ce40;
          }
        }
        else if (cVar1 == '\x03') {
          iVar14 = (int)(uint)(byte)(&DAT_800b1916)[iVar8] >> ((int)*(short *)(pcVar13 + 2) & 0x1fU)
          ;
          sVar5 = *(short *)(pcVar13 + 4) +
                  (short)((int)((uint)(byte)(&DAT_800b1916)[iVar8] - iVar14) >> 1);
          iVar9 = (int)(uint)(byte)(&DAT_800b1917)[iVar8] >> ((int)*(short *)(pcVar13 + 2) & 0x1fU);
          sVar10 = *(short *)(pcVar13 + 6) +
                   (short)((int)((uint)(byte)(&DAT_800b1917)[iVar8] - iVar9) >> 1);
          iVar11 = iGp00000474 + *(int *)(iGp00000478 + 0x108) * 0x28 + 0x280;
          sVar7 = sVar5 + (short)iVar14;
          *(short *)(iVar11 + 10) = sVar10;
          *(short *)(iVar11 + 0x12) = sVar10;
          sVar10 = sVar10 + (short)iVar9;
          *(undefined *)(iVar11 + 4) = 0x80;
          *(undefined *)(iVar11 + 5) = 0x80;
          *(undefined *)(iVar11 + 6) = 0x80;
          *(short *)(iVar11 + 8) = sVar5;
          *(short *)(iVar11 + 0x10) = sVar7;
          *(short *)(iVar11 + 0x18) = sVar5;
          *(short *)(iVar11 + 0x1a) = sVar10;
          *(short *)(iVar11 + 0x20) = sVar7;
          *(short *)(iVar11 + 0x22) = sVar10;
          *(byte *)(iVar11 + 7) = *(byte *)(iVar11 + 7) | 2;
          *(char *)(iVar11 + 0xc) = *pcVar12;
          *(undefined *)(iVar11 + 0xd) = (&DAT_800b1915)[iVar8];
          *(char *)(iVar11 + 0x14) = *pcVar12 + (&DAT_800b1916)[iVar8];
          *(undefined *)(iVar11 + 0x15) = (&DAT_800b1915)[iVar8];
          *(char *)(iVar11 + 0x1c) = *pcVar12;
          *(undefined *)(iVar11 + 0x1d) = (&DAT_800b1915)[iVar8] + (&DAT_800b1917)[iVar8];
          *(char *)(iVar11 + 0x24) = *pcVar12 + (&DAT_800b1916)[iVar8];
          cVar1 = (&DAT_800b1915)[iVar8];
          cVar4 = (&DAT_800b1917)[iVar8];
          *(short *)(iVar11 + 0xe) = sVar16;
          *(char *)(iVar11 + 0x25) = cVar1 + cVar4;
          *(undefined2 *)(iVar11 + 0x16) = 0x56;
          *(int *)(iGp00000478 + 0x108) = *(int *)(iGp00000478 + 0x108) + 1;
          if ((~*puGp000002ec & 0x20000000) != 0) {
            *(short *)(pcVar13 + 2) = *(short *)(pcVar13 + 2) + 1;
          }
          if ((iVar14 == 0) && (iVar9 == 0)) {
            *pcVar13 = '\0';
            goto LAB_8004ce40;
          }
        }
        if (*pcVar13 != '\0') {
          iVar17 = iVar17 + 1;
        }
      }
      iVar18 = iVar18 + 1;
      iVar15 = iVar15 + 8;
    } while (iVar18 < *(int *)(iGp00000478 + 0x110));
  }
  if (iVar17 == 0) {
    *(undefined4 *)(iGp00000478 + 0x110) = 0;
    *(undefined4 *)(iGp00000478 + 0x11c) = 0xff;
  }
  return;
}



/* 8004ce9c */
/* upstream candidate. body: *(undefined4 *)(iGp00000478 + 0x110) = 0; *(undefined4 *)(iGp00000478 + 0x11c) = 0xff; return; */


void resident_message_reset_8004ce9c(void)

{
  *(undefined4 *)(iGp00000478 + 0x110) = 0;
  *(undefined4 *)(iGp00000478 + 0x11c) = 0xff;
  return;
}



/* 8004ceb0 */
/* upstream candidate. loop */


void resident_message_show_8004ceb0(int param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  if ((param_1 != 0xff) && (*(int *)(iGp00000478 + 0x11c) != param_1)) {
    iVar3 = param_1 * 0x1c;
    *(int *)(iGp00000478 + 0x11c) = param_1;
    *(uint *)(iGp00000478 + 0x114) = (uint)(byte)(&DAT_800b1a11)[iVar3];
    sVar2 = *(short *)(&DAT_800b1a12 + iVar3);
    *(undefined4 *)(iGp00000478 + 0x110) = 0;
    *(int *)(iGp00000478 + 0x118) = (int)sVar2;
    bVar1 = (&DAT_800b1a10)[iVar3];
    if ((bVar1 & 1) == 0) {
      if ((bVar1 & 2) != 0) {
        resident_cd_cancel_streams_8002c71c(0);
        resident_cd_request_stream_8002c8d8(*(int *)(&DAT_800b1a28 + iVar3) * 0xc + -0x7ff4e650,0,0);
      }
    }
    else {
      resident_cue_add_8002f19c((&DAT_800b1a28)[iVar3],0x1e);
    }
    iVar4 = 0;
    if (0 < *(int *)(&DAT_800b1a14 + iVar3)) {
      iVar5 = 8;
      do {
        resident_message_layout_8004d038(&DAT_800b1a10 + iVar3 + iVar5);
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 8;
      } while (iVar4 < *(int *)(&DAT_800b1a14 + iVar3));
    }
    for (iVar3 = *(int *)(iGp00000478 + 0x110); iVar3 < 0x20; iVar3 = iVar3 + 1) {
      *(undefined *)(iGp00000478 + iVar3 * 8 + 8) = 0;
    }
    iVar3 = 0;
    if (0 < *(int *)(iGp00000478 + 0x110)) {
      iVar4 = 0;
      do {
        *(undefined *)(iGp00000478 + iVar4 + 8) = 2;
        iVar3 = iVar3 + 1;
        iVar4 = iVar3 * 8;
      } while (iVar3 < *(int *)(iGp00000478 + 0x110));
    }
  }
  return;
}



/* 8004d038 */
/* upstream candidate. loop */


void resident_message_layout_8004d038(short *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined *puVar5;
  short sVar6;
  int iVar7;
  
  iVar7 = 0;
  sVar6 = *param_1;
  sVar1 = param_1[1];
  while( true ) {
    while( true ) {
      pcVar4 = (char *)(*(int *)(param_1 + 2) + iVar7);
      if (*pcVar4 == '\0') {
        return;
      }
      iVar7 = iVar7 + 1;
      iVar2 = resident_glyph_index_8004d124(*pcVar4);
      if (iVar2 != 0x50) break;
      sVar6 = sVar6 + 10;
    }
    if (iVar2 == -1) break;
    iVar3 = *(int *)(iGp00000478 + 0x110);
    *(int *)(iGp00000478 + 0x110) = iVar3 + 1;
    puVar5 = (undefined *)(iGp00000478 + iVar3 * 8 + 8);
    *puVar5 = 0;
    puVar5[1] = (char)iVar2;
    *(undefined2 *)(puVar5 + 2) = 0;
    *(short *)(puVar5 + 4) = sVar6;
    *(short *)(puVar5 + 6) = sVar1;
    sVar6 = (ushort)(byte)(&DAT_800b1916)[iVar2 * 4] + sVar6 + -1;
  }
  return;
}



/* 8004d124 */
/* upstream candidate. visible returns 0x1a, 0x1b, -1 */


int resident_glyph_index_8004d124(byte param_1)

{
  int iVar1;
  
  if ((byte)(param_1 + 0xbf) < 0x1a) {
    return param_1 - 0x41;
  }
  if ((byte)(param_1 - 0x30) < 10) {
    return param_1 - 0x13;
  }
  if (param_1 == 0x2e) {
    return 0x1a;
  }
  if (param_1 == 0x21) {
    return 0x1b;
  }
  if (param_1 == 0x3f) {
    iVar1 = 0x1c;
  }
  else {
    iVar1 = 0x50;
    if (param_1 != 0x20) {
      return -1;
    }
  }
  return iVar1;
}



/* 8004d1ac */
/* upstream candidate. loop */


void resident_units_parse_8004d1ac(void)

{
  int iVar1;
  int *piVar2;
  byte **ppbVar3;
  int iVar4;
  uint *puVar5;
  undefined4 *puVar6;
  short *psVar7;
  undefined4 *puVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  int **ppiVar12;
  
  iVar11 = DAT_800bcf50;
  iVar10 = 0;
  pbVar9 = (byte *)(DAT_800bcf50 + *(int *)(DAT_800bcf50 + 4));
  bGp0000036a = *pbVar9;
  bGp0000037d = pbVar9[4];
  ppiVar12 = (int **)&DAT_800c7110;
  bGp00000374 = pbVar9[8];
  pbGp00000378 = pbVar9 + *(int *)(pbVar9 + 0x10) * 4;
  bGp0000037c = pbVar9[0xc];
  psGp00000398 = (short *)(pbVar9 + *(int *)(pbVar9 + 0x14) * 4);
  pbGp0000038c = pbVar9 + *(int *)(pbVar9 + 0x18) * 4;
  pbGp000003b8 = pbVar9 + *(int *)(pbVar9 + 0x1c) * 4;
  pbGp000003d4 = pbVar9 + *(int *)(pbVar9 + 0x20) * 4;
  pbGp000003d0 = pbVar9 + *(int *)(pbVar9 + 0x24) * 4;
  pbGp000003c4 = pbVar9 + *(int *)(pbVar9 + 0x28) * 4;
  pbGp000003cc = pbVar9 + *(int *)(pbVar9 + 0x2c) * 4;
  pbGp00000390 = pbVar9 + *(int *)(pbVar9 + 0x30) * 4;
  pbGp000003b4 = pbVar9 + *(int *)(pbVar9 + 0x34) * 4;
  pbGp000003bc = pbVar9 + *(int *)(pbVar9 + 0x38) * 4;
  pbGp000003ac = pbVar9 + *(int *)(pbVar9 + 0x3c) * 4;
  iVar1 = *(int *)(pbVar9 + 0x40);
  piVar2 = (int *)(pbVar9 + iVar1 * 4);
  do {
    if (*piVar2 == -1) {
      *ppiVar12 = (int *)0x0;
    }
    else {
      *ppiVar12 = (int *)((int)(pbVar9 + iVar1 * 4) + (*piVar2 * 8 + 0x10) * 4);
    }
    ppiVar12 = ppiVar12 + 1;
    iVar10 = iVar10 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar10 < 0x10);
  iVar10 = 0;
  iVar1 = *(int *)(pbVar9 + 0x44);
  ppbVar3 = (byte **)&DAT_800c6e90;
  piVar2 = (int *)(pbVar9 + iVar1 * 4);
  do {
    if (*piVar2 == -1) {
      *ppbVar3 = (byte *)0x0;
    }
    else {
      *ppbVar3 = (byte *)((int)(pbVar9 + iVar1 * 4) + *piVar2);
    }
    ppbVar3 = ppbVar3 + 1;
    iVar10 = iVar10 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar10 < 4);
  iGp00000380 = resident_mem_alloc_80027410((uint)bGp0000036a * 0xc);
  iVar1 = 0;
  if (bGp0000036a != 0) {
    iVar10 = 0;
    do {
      puVar6 = (undefined4 *)(iVar10 + iGp00000380);
      *puVar6 = 1;
      *(undefined2 *)(puVar6 + 1) = *(undefined2 *)(pbGp00000378 + iVar10 + 2);
      *(byte *)((int)puVar6 + 6) = pbGp00000378[iVar10 + 4];
      iVar1 = iVar1 + 1;
      *(undefined *)(iVar10 + iGp00000380 + 7) = 0;
      iVar4 = iVar10 + iGp00000380;
      iVar10 = iVar10 + 0xc;
      *(undefined4 *)(iVar4 + 8) = 0;
    } while (iVar1 < (int)(uint)bGp0000036a);
  }
  puGp000003a4 = (uint *)resident_mem_alloc_80027410((uint)bGp0000037d << 2);
  iVar1 = 0;
  puVar5 = puGp000003a4;
  psVar7 = psGp00000398;
  if (bGp0000037d != 0) {
    do {
      if (*psVar7 == 4) {
        *puVar5 = 0;
      }
      else {
        *puVar5 = *puVar5 | 1;
      }
      iVar1 = iVar1 + 1;
      puVar5 = puVar5 + 1;
      psVar7 = psVar7 + 10;
    } while (iVar1 < (int)(uint)bGp0000037d);
  }
  iGp000003b0 = iVar11 + *(int *)(iVar11 + 8);
  resident_aircraft_records_8004d4d0();
  resident_ground_records_8004d680();
  iVar11 = 0;
  puVar8 = (undefined4 *)&DAT_800c6ed0;
  puVar6 = (undefined4 *)&DAT_800c67a0;
  do {
    *puVar6 = 0;
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
    iVar11 = iVar11 + 1;
    puVar6 = puVar6 + 1;
  } while (iVar11 < 0x40);
  iGp000003a8 = *(int *)(iGp000002e0 + 0x264);
  iGp0000036c = iGp000003a8 + 0x20;
  resident_terrain_patches_all_80048b48();
  return;
}



/* 8004d4d0 */
/* upstream candidate. loop */


void resident_aircraft_records_8004d4d0(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iGp00000384 = resident_mem_alloc_80027410((uint)bGp00000374 << 6);
  iGp0000034c = resident_mem_alloc_80027410(0x1700);
  iVar6 = 0;
  if (bGp00000374 != 0) {
    iVar5 = 0;
    iVar4 = 0;
    iVar7 = 0;
    do {
      iVar2 = iVar4 + iGp00000384;
      uVar1 = *(undefined4 *)(iVar6 * 4 + iGp000002e8);
      iVar3 = iGp0000038c + iVar5;
      *(int *)(iVar2 + 8) = iGp0000034c + iVar7;
      *(int *)(iVar2 + 0xc) = iVar3;
      *(undefined4 *)(iVar2 + 4) = uVar1;
      *(uint *)(iVar2 + 0x10) = iGp000003b8 + (uint)*(byte *)(iVar3 + 0x20) * 0x10;
      *(uint *)(iVar2 + 0x14) = iGp000003b0 + (uint)*(byte *)(iVar3 + 3) * 0x28;
      *(uint *)(iVar2 + 0x18) = iGp000003d0 + (uint)*(byte *)(iVar3 + 0x21) * 0x18;
      if (*(byte *)(iVar3 + 0x22) == 0xff) {
        *(undefined4 *)(iVar2 + 0x1c) = 0;
      }
      else {
        *(uint *)(iVar2 + 0x1c) = iGp000003c4 + (uint)*(byte *)(iVar3 + 0x22) * 0xc;
      }
      if (*(char *)(iVar5 + iGp0000038c + 0x23) == -1) {
        *(undefined4 *)(iVar4 + iGp00000384 + 0x20) = 0;
      }
      else {
        *(uint *)(iVar4 + iGp00000384 + 0x20) =
             iGp000003cc + (uint)*(byte *)(iVar5 + iGp0000038c + 0x23) * 8;
      }
      iVar7 = iVar7 + 0xb8;
      iVar6 = iVar6 + 1;
      iVar3 = iVar4 + iGp00000384;
      iVar2 = iVar5 + iGp0000038c;
      *(undefined4 *)(iVar3 + 0x24) = 0;
      iVar5 = iVar5 + 0x2c;
      *(undefined4 *)(iVar3 + 0x28) = *(undefined4 *)(iVar2 + 0x24);
      uVar1 = *(undefined4 *)(iVar2 + 0x28);
      iVar4 = iVar4 + 0x40;
      *(undefined4 *)(iVar3 + 0x3c) = 0;
      *(undefined4 *)(iVar3 + 0x38) = 0;
      *(undefined4 *)(iVar3 + 0x34) = 0;
      *(undefined4 *)(iVar3 + 0x2c) = uVar1;
      *(uint *)(iVar3 + 0x30) = iGp000003d4 + (uint)*(byte *)(iVar3 + 0x28) * 0x20;
    } while (iVar6 < (int)(uint)bGp00000374);
  }
  return;
}



/* 8004d4d4 */
/* unresolved. loop */


void resident_entry_8004d4d4(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iGp00000384 = resident_mem_alloc_80027410(param_1 << 6);
  iGp0000034c = resident_mem_alloc_80027410(0x1700);
  iVar6 = 0;
  if (bGp00000374 != 0) {
    iVar5 = 0;
    iVar4 = 0;
    iVar7 = 0;
    do {
      iVar2 = iVar4 + iGp00000384;
      uVar1 = *(undefined4 *)(iVar6 * 4 + iGp000002e8);
      iVar3 = iGp0000038c + iVar5;
      *(int *)(iVar2 + 8) = iGp0000034c + iVar7;
      *(int *)(iVar2 + 0xc) = iVar3;
      *(undefined4 *)(iVar2 + 4) = uVar1;
      *(uint *)(iVar2 + 0x10) = iGp000003b8 + (uint)*(byte *)(iVar3 + 0x20) * 0x10;
      *(uint *)(iVar2 + 0x14) = iGp000003b0 + (uint)*(byte *)(iVar3 + 3) * 0x28;
      *(uint *)(iVar2 + 0x18) = iGp000003d0 + (uint)*(byte *)(iVar3 + 0x21) * 0x18;
      if (*(byte *)(iVar3 + 0x22) == 0xff) {
        *(undefined4 *)(iVar2 + 0x1c) = 0;
      }
      else {
        *(uint *)(iVar2 + 0x1c) = iGp000003c4 + (uint)*(byte *)(iVar3 + 0x22) * 0xc;
      }
      if (*(char *)(iVar5 + iGp0000038c + 0x23) == -1) {
        *(undefined4 *)(iVar4 + iGp00000384 + 0x20) = 0;
      }
      else {
        *(uint *)(iVar4 + iGp00000384 + 0x20) =
             iGp000003cc + (uint)*(byte *)(iVar5 + iGp0000038c + 0x23) * 8;
      }
      iVar7 = iVar7 + 0xb8;
      iVar6 = iVar6 + 1;
      iVar3 = iVar4 + iGp00000384;
      iVar2 = iVar5 + iGp0000038c;
      *(undefined4 *)(iVar3 + 0x24) = 0;
      iVar5 = iVar5 + 0x2c;
      *(undefined4 *)(iVar3 + 0x28) = *(undefined4 *)(iVar2 + 0x24);
      uVar1 = *(undefined4 *)(iVar2 + 0x28);
      iVar4 = iVar4 + 0x40;
      *(undefined4 *)(iVar3 + 0x3c) = 0;
      *(undefined4 *)(iVar3 + 0x38) = 0;
      *(undefined4 *)(iVar3 + 0x34) = 0;
      *(undefined4 *)(iVar3 + 0x2c) = uVar1;
      *(uint *)(iVar3 + 0x30) = iGp000003d4 + (uint)*(byte *)(iVar3 + 0x28) * 0x20;
    } while (iVar6 < (int)(uint)bGp00000374);
  }
  return;
}



/* 8004d680 */
/* upstream candidate. loop */


void resident_ground_records_8004d680(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = resident_mem_alloc_80027410((uint)bGp0000037c * 0x28);
  iGp00000388 = iVar1;
  iVar4 = 0;
  if (bGp0000037c != 0) {
    iVar5 = 0;
    iVar3 = iGp00000390;
    do {
      uVar2 = *(undefined4 *)(iVar5 + iGp000002d8);
      *(int *)(iVar1 + 8) = iVar3;
      *(undefined4 *)(iVar1 + 4) = uVar2;
      *(uint *)(iVar1 + 0xc) = iGp000003b8 + (uint)*(byte *)(iVar3 + 0x20) * 0x10;
      if (*(byte *)(iVar3 + 0x21) == 0xff) {
        *(undefined4 *)(iVar1 + 0x10) = 0;
      }
      else {
        *(uint *)(iVar1 + 0x10) = iGp000003b4 + (uint)*(byte *)(iVar3 + 0x21) * 0x18;
      }
      *(uint *)(iVar1 + 0x14) = iGp000003bc + (uint)*(byte *)(iVar3 + 0x22) * 0x30;
      if (*(byte *)(iVar3 + 0x23) == 0xff) {
        *(undefined4 *)(iVar1 + 0x18) = 0;
      }
      else {
        *(uint *)(iVar1 + 0x18) = iGp000003ac + (uint)*(byte *)(iVar3 + 0x23) * 0x10;
      }
      *(undefined4 *)(iVar1 + 0x24) = 0;
      *(undefined4 *)(iVar1 + 0x20) = 0;
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      iVar1 = iVar1 + 0x28;
      iVar5 = iVar5 + 4;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x24;
    } while (iVar4 < (int)(uint)bGp0000037c);
  }
  return;
}



/* 8004d684 */
/* unresolved. loop */


void resident_entry_8004d684(void)

{
  int in_v0;
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = resident_mem_alloc_80027410(in_v0 * 0x28);
  iGp00000388 = iVar1;
  iVar4 = 0;
  if (bGp0000037c != 0) {
    iVar5 = 0;
    iVar3 = iGp00000390;
    do {
      uVar2 = *(undefined4 *)(iVar5 + iGp000002d8);
      *(int *)(iVar1 + 8) = iVar3;
      *(undefined4 *)(iVar1 + 4) = uVar2;
      *(uint *)(iVar1 + 0xc) = iGp000003b8 + (uint)*(byte *)(iVar3 + 0x20) * 0x10;
      if (*(byte *)(iVar3 + 0x21) == 0xff) {
        *(undefined4 *)(iVar1 + 0x10) = 0;
      }
      else {
        *(uint *)(iVar1 + 0x10) = iGp000003b4 + (uint)*(byte *)(iVar3 + 0x21) * 0x18;
      }
      *(uint *)(iVar1 + 0x14) = iGp000003bc + (uint)*(byte *)(iVar3 + 0x22) * 0x30;
      if (*(byte *)(iVar3 + 0x23) == 0xff) {
        *(undefined4 *)(iVar1 + 0x18) = 0;
      }
      else {
        *(uint *)(iVar1 + 0x18) = iGp000003ac + (uint)*(byte *)(iVar3 + 0x23) * 0x10;
      }
      *(undefined4 *)(iVar1 + 0x24) = 0;
      *(undefined4 *)(iVar1 + 0x20) = 0;
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      iVar1 = iVar1 + 0x28;
      iVar5 = iVar5 + 4;
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x24;
    } while (iVar4 < (int)(uint)bGp0000037c);
  }
  return;
}



/* 8004d794 */
/* upstream candidate. Purpose unresolved */


void resident_player_start_8004d794(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  uint uStack_20;
  uint uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  iVar4 = *(int *)(iGp00000384 + 0xc);
  uStack_20 = *(uint *)(iVar4 + 4);
  uStack_1c = *(uint *)(iVar4 + 8);
  uStack_18 = *(undefined4 *)(iVar4 + 0xc);
  uStack_14 = *(undefined4 *)(iVar4 + 0x10);
  uVar2 = iVar4 + 0x17U & 3;
  uVar5 = iVar4 + 0x14U & 3;
  auStack_10 = (undefined  [4])
               ((*(int *)((iVar4 + 0x17U) - uVar2) << (3 - uVar2) * 8 |
                uStack_20 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
               *(uint *)((iVar4 + 0x14U) - uVar5) >> uVar5 * 8);
  uVar2 = iVar4 + 0x1bU & 3;
  uVar5 = iVar4 + 0x18U & 3;
  uVar5 = (*(int *)((iVar4 + 0x1bU) - uVar2) << (3 - uVar2) * 8 |
          uStack_1c & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
          *(uint *)((iVar4 + 0x18U) - uVar5) >> uVar5 * 8;
  puVar1 = auStack_10 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | (uint)auStack_10 >> (3 - uVar2) * 8;
  uVar2 = (int)&uStack_c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | uVar5 >> (3 - uVar2) * 8;
  uStack_c = uVar5;
  resident_player_place_80072780(&uStack_20);
  return;
}



/* 8004d798 */
/* unresolved. Purpose unresolved */


void resident_entry_8004d798(void)

{
  undefined *puVar1;
  uint uVar2;
  uint *puVar3;
  int in_v0;
  int iVar4;
  uint uVar5;
  uint local_20;
  uint local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined auStack_10 [4];
  undefined4 uStack_c;
  
  iVar4 = *(int *)(in_v0 + 0xc);
  local_20 = *(uint *)(iVar4 + 4);
  local_1c = *(uint *)(iVar4 + 8);
  local_18 = *(undefined4 *)(iVar4 + 0xc);
  local_14 = *(undefined4 *)(iVar4 + 0x10);
  uVar2 = iVar4 + 0x17U & 3;
  uVar5 = iVar4 + 0x14U & 3;
  auStack_10 = (undefined  [4])
               ((*(int *)((iVar4 + 0x17U) - uVar2) << (3 - uVar2) * 8 |
                local_20 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
               *(uint *)((iVar4 + 0x14U) - uVar5) >> uVar5 * 8);
  uVar2 = iVar4 + 0x1bU & 3;
  uVar5 = iVar4 + 0x18U & 3;
  uVar5 = (*(int *)((iVar4 + 0x1bU) - uVar2) << (3 - uVar2) * 8 |
          local_1c & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
          *(uint *)((iVar4 + 0x18U) - uVar5) >> uVar5 * 8;
  puVar1 = auStack_10 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | (uint)auStack_10 >> (3 - uVar2) * 8;
  uVar2 = (int)&uStack_c + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_c + 3U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 | uVar5 >> (3 - uVar2) * 8;
  uStack_c = uVar5;
  resident_player_place_80072780(&local_20);
  return;
}



/* 8004d800 */
/* upstream candidate. visible returns 0 */


undefined4 resident_relation_reset_8004d800(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)(&DAT_800c6ed0 + param_1 * 4);
  *puVar1 = 0;
  puVar1[1] = 0x100000;
  puVar1[4] = 0;
  puVar1[3] = 0;
  puVar1[2] = 0;
  *(undefined2 *)(puVar1 + 6) = 0;
  *(undefined2 *)((int)puVar1 + 0x1a) = 0;
  *(undefined2 *)(puVar1 + 7) = 0;
  *(undefined2 *)((int)puVar1 + 0x1e) = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  return 0;
}



/* 8004d84c */
/* upstream candidate. loop */


void resident_air_units_setup_8004d84c(void)

{
  char cVar1;
  undefined uVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uVar5;
  int **ppiVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  uint uVar10;
  undefined4 uVar11;
  uint uVar12;
  undefined4 uVar13;
  int *piVar14;
  uint *puVar15;
  char *pcVar16;
  int iVar17;
  undefined *puVar18;
  int iVar19;
  undefined2 *puVar20;
  int iVar21;
  
  iVar17 = 2;
  puVar8 = (undefined4 *)&DAT_800c6fd8;
  ppiVar6 = (int **)(piGp000002e8 + 2);
  do {
    piVar14 = *ppiVar6;
    ppiVar6 = ppiVar6 + 1;
    *piVar14 = iVar17;
    *puVar8 = 0;
    iVar17 = iVar17 + 1;
    puVar8 = puVar8 + 1;
  } while (iVar17 < 0x20);
  iVar17 = 2;
  if (2 < bGp00000374) {
    iVar21 = 0x170;
    piVar14 = (int *)&DAT_800c6ed8;
    iVar19 = 8;
    do {
      puVar15 = *(uint **)(iVar19 + (int)piGp000002e8);
      iVar7 = iVar17 * 0x40 + iGp00000384;
      pcVar16 = *(char **)(iVar7 + 0xc);
      puVar20 = *(undefined2 **)(iVar7 + 0x10);
      puVar18 = *(undefined **)(iVar7 + 0x30);
      *puVar15 = *puVar15 | 0x4000;
      uVar4 = resident_mem_alloc_80027410(0xc);
      *(undefined4 *)(&DAT_800c67a0 + iVar19) = uVar4;
      iVar7 = resident_mem_alloc_80027410(0x28);
      *piVar14 = iVar7;
      resident_relation_reset_8004d800(iVar17);
      cVar1 = *pcVar16;
      if (cVar1 == '\0') {
        uVar5 = *puVar15 | 0x40;
LAB_8004d980:
        *puVar15 = uVar5;
      }
      else {
        if (cVar1 == '\x01') {
          uVar5 = *puVar15 | 0x80;
          goto LAB_8004d980;
        }
        if (cVar1 == '\x02') {
          uVar5 = *puVar15 | 0x100;
          goto LAB_8004d980;
        }
      }
      *(char *)(puVar15 + 1) = pcVar16[2];
      *(undefined2 *)((int)puVar15 + 0x4e) = *puVar20;
      *(ushort *)(puVar15 + 0x12) = (ushort)(byte)pcVar16[1];
      uVar9 = *(uint *)(pcVar16 + 4);
      uVar10 = *(uint *)(pcVar16 + 8);
      uVar5 = *(uint *)(pcVar16 + 0xc);
      uVar12 = *(uint *)(pcVar16 + 0x10);
      puVar15[2] = uVar9;
      puVar15[3] = uVar10;
      puVar15[4] = uVar5;
      puVar15[5] = uVar12;
      uVar5 = (uint)(pcVar16 + 0x17) & 3;
      uVar12 = (uint)(pcVar16 + 0x14) & 3;
      uVar9 = (*(int *)(pcVar16 + 0x17 + -uVar5) << (3 - uVar5) * 8 |
              uVar9 & 0xffffffffU >> (uVar5 + 1) * 8) & -1 << (4 - uVar12) * 8 |
              *(uint *)(pcVar16 + 0x14 + -uVar12) >> uVar12 * 8;
      uVar5 = (uint)(pcVar16 + 0x1b) & 3;
      uVar12 = (uint)(pcVar16 + 0x18) & 3;
      uVar12 = (*(int *)(pcVar16 + 0x1b + -uVar5) << (3 - uVar5) * 8 |
               uVar10 & 0xffffffffU >> (uVar5 + 1) * 8) & -1 << (4 - uVar12) * 8 |
               *(uint *)(pcVar16 + 0x18 + -uVar12) >> uVar12 * 8;
      uVar5 = (int)puVar15 + 0x1bU & 3;
      puVar3 = (uint *)(((int)puVar15 + 0x1bU) - uVar5);
      *puVar3 = *puVar3 & -1 << (uVar5 + 1) * 8 | uVar9 >> (3 - uVar5) * 8;
      uVar5 = (uint)(puVar15 + 6) & 3;
      puVar3 = (uint *)((int)(puVar15 + 6) - uVar5);
      *puVar3 = *puVar3 & 0xffffffffU >> (4 - uVar5) * 8 | uVar9 << uVar5 * 8;
      uVar5 = (int)puVar15 + 0x1fU & 3;
      puVar3 = (uint *)(((int)puVar15 + 0x1fU) - uVar5);
      *puVar3 = *puVar3 & -1 << (uVar5 + 1) * 8 | uVar12 >> (3 - uVar5) * 8;
      uVar5 = (uint)(puVar15 + 7) & 3;
      puVar3 = (uint *)((int)(puVar15 + 7) - uVar5);
      *puVar3 = *puVar3 & 0xffffffffU >> (4 - uVar5) * 8 | uVar12 << uVar5 * 8;
      uVar4 = resident_distance_80083dfc(puVar15 + 2,*piGp000002e8 + 8);
      *(undefined4 *)(*piVar14 + 4) = uVar4;
      puVar15[8] = 0;
      puVar15[9] = 0;
      uVar5 = *(uint *)(*(int *)(iVar17 * 0x40 + iGp00000384 + 0x14) + 4);
      *(undefined2 *)(puVar15 + 0xc) = 0;
      *(undefined2 *)((int)puVar15 + 0x32) = 0;
      *(undefined2 *)(puVar15 + 0xd) = 0;
      puVar15[0xe] = 0;
      puVar15[0xf] = 0;
      puVar15[0x10] = 0;
      puVar15[0x15] = 0x80200000;
      puVar8 = (undefined4 *)(iGp0000034c + iVar21);
      puVar15[10] = uVar5;
      *puVar8 = 0;
      uVar2 = *puVar18;
      *(undefined *)((int)puVar8 + 0x1d) = 0;
      *(undefined *)((int)puVar8 + 0x1e) = 0;
      puVar8[0xe] = 0;
      *(undefined *)(puVar8 + 7) = uVar2;
      iVar19 = iVar19 + 4;
      *(undefined *)((int)puVar8 + 0x1f) = puVar18[1];
      uVar4 = *(undefined4 *)(puVar18 + 0xc);
      uVar11 = *(undefined4 *)(puVar18 + 0x10);
      uVar13 = *(undefined4 *)(puVar18 + 0x14);
      puVar8[8] = *(undefined4 *)(puVar18 + 8);
      puVar8[9] = uVar4;
      puVar8[10] = uVar11;
      puVar8[0xb] = uVar13;
      piVar14 = piVar14 + 1;
      puVar8[0xc] = *(undefined4 *)(puVar18 + 0x18);
      uVar4 = *(undefined4 *)(puVar18 + 0x1c);
      iVar17 = iVar17 + 1;
      *(undefined *)(puVar8 + 0xf) = 0xff;
      *(undefined *)((int)puVar8 + 0x3d) = 0xff;
      *(undefined *)((int)puVar8 + 0x3e) = 0;
      puVar8[0xd] = uVar4;
      *(undefined2 *)(puVar8 + 0x10) = 0;
      *(undefined *)((int)puVar8 + 0x62) = 0xff;
      *(undefined *)((int)puVar8 + 99) = 0xff;
      *(undefined *)(puVar8 + 0x19) = 0;
      *(undefined *)((int)puVar8 + 0x3f) = 0xff;
      *(undefined *)(puVar8 + 0x18) = 0xff;
      *(undefined *)((int)puVar8 + 0x61) = 0;
      iVar21 = iVar21 + 0xb8;
      *(undefined2 *)((int)puVar8 + 0x66) = 0;
      *(undefined2 *)((int)puVar8 + 0xb6) = 0;
      *(undefined2 *)(puVar8 + 1) = 0;
      *(undefined2 *)((int)puVar8 + 6) = 0;
      *(undefined2 *)(puVar8 + 2) = 0;
      puVar8[3] = 0;
      puVar8[4] = 0;
      puVar8[5] = 0;
      *(undefined2 *)(puVar8 + 0x20) = 0;
      *(undefined2 *)((int)puVar8 + 0x82) = 0;
      *(undefined2 *)(puVar8 + 0x21) = 0;
    } while (iVar17 < (int)(uint)bGp00000374);
  }
  return;
}



/* 8004db40 */
/* upstream candidate. loop */


void resident_air_phase_units_8004db40(void)

{
  byte bVar1;
  byte bVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  
  bVar1 = (&DAT_800b1fc0)[*(int *)(iGp000002e0 + 8)];
  iVar5 = 2;
  do {
    puVar3 = *(uint **)(iVar5 * 4 + iGp000002e8);
    if (((~*puVar3 & 0x4000) == 0) && (0 < *(short *)((int)puVar3 + 0x4e))) {
      iVar4 = *(int *)(iVar5 * 0x40 + iGp00000384 + 0xc);
      bVar2 = *(byte *)(iVar4 + 0x1d);
      if ((bVar2 == bVar1) || (bVar2 == (bVar1 & 0xf0))) {
        resident_air_show_8004e0fc(iVar5);
      }
      bVar2 = *(byte *)(iVar4 + 0x1e);
      if ((bVar2 == bVar1) || (bVar2 == (bVar1 & 0xf0))) {
        resident_air_activate_8004e124(iVar5);
      }
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x20);
  return;
}



/* 8004dc38 */
/* upstream candidate. switch dispatch / loop / invokes rand */


void resident_wingmen_start_8004dc38(void)

{
  undefined uVar1;
  int iVar2;
  uint uVar3;
  uint **ppuVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  int iVar14;
  uint *puVar15;
  int iVar16;
  byte *pbVar17;
  
  pbVar17 = &DAT_800b1fc4 + iGp00000334 * 4;
  uVar3 = (uint)*pbVar17;
  if ((((uVar3 - 2 < 2) || (uVar3 == 0)) || (uVar3 == 1)) ||
     ((uVar3 == 7 && (*(short *)(iGp000002ec + 0x38c) != 7)))) {
    iVar16 = 2;
    puVar6 = (uint *)&DAT_800c6fd8;
    ppuVar4 = (uint **)(piGp000002e8 + 2);
    do {
      puVar15 = *ppuVar4;
      if (((*puVar15 & 0x40) == 0) || (uVar3 = *puVar15 & 0xfffffbff, (*puVar6 & 0x400000) == 0)) {
        uVar3 = *puVar15 & 0xffffbfff;
      }
      *puVar15 = uVar3;
      puVar6 = puVar6 + 1;
      iVar16 = iVar16 + 1;
      ppuVar4 = ppuVar4 + 1;
    } while (iVar16 < 0x20);
  }
  iVar16 = 0;
  do {
    uVar3 = (uint)pbVar17[iVar16 + 2];
    if (uVar3 != 0) {
      puVar6 = (uint *)piGp000002e8[uVar3];
      *puVar6 = *puVar6 | 0x4000;
      iVar14 = iGp0000034c + uVar3 * 0xb8;
      resident_air_show_8004e0fc(uVar3);
      resident_air_activate_8004e124(uVar3);
      *(undefined *)(iVar14 + 0x1c) = 8;
      *(undefined *)(iVar14 + 0x1d) = 0;
      *(undefined *)(iVar14 + 0x1e) = 0;
      *(undefined4 *)(iVar14 + 0x38) = 0;
      *(undefined *)(iVar14 + 0x3e) = 0;
      *(undefined *)(iVar14 + 100) = 0;
      *(uint *)(&DAT_800c6fd0 + uVar3 * 4) = *(uint *)(&DAT_800c6fd0 + uVar3 * 4) & 0xffefffff;
      *(undefined2 *)(iVar14 + 4) = 0;
      *(undefined2 *)(iVar14 + 6) = 0;
      *(undefined2 *)(iVar14 + 8) = 0;
      *(undefined4 *)(iVar14 + 0xc) = 0;
      *(undefined4 *)(iVar14 + 0x10) = 0;
      *(undefined4 *)(iVar14 + 0x14) = 0;
      *(undefined2 *)(iVar14 + 0x80) = 0;
      *(undefined2 *)(iVar14 + 0x82) = 0;
      *(undefined2 *)(iVar14 + 0x84) = 0;
      switch(*pbVar17) {
      case 2:
      case 3:
        iVar5 = piGp000002e8[uVar3];
        iVar7 = *piGp000002e8;
        uVar3 = *(uint *)(iVar7 + 8);
        uVar10 = *(uint *)(iVar7 + 0xc);
        uVar11 = *(undefined4 *)(iVar7 + 0x10);
        uVar13 = *(undefined4 *)(iVar7 + 0x14);
        *(uint *)(iVar5 + 8) = uVar3;
        *(uint *)(iVar5 + 0xc) = uVar10;
        *(undefined4 *)(iVar5 + 0x10) = uVar11;
        *(undefined4 *)(iVar5 + 0x14) = uVar13;
        *(int *)(iVar5 + 0x10) = *(int *)(iVar5 + 0x10) + 0x1000000;
        *(int *)(iVar5 + 0xc) = *(int *)(iVar5 + 0xc) + -0x100000;
        if (1 < *(int *)(iGp000002ec + 0x394)) {
          uVar8 = rand();
          if ((uVar8 & 1) == 0) {
            iVar2 = *(int *)(iVar5 + 8) + -0x400000;
          }
          else {
            iVar2 = *(int *)(iVar5 + 8) + 0x400000;
          }
          *(int *)(iVar5 + 8) = iVar2;
        }
        uVar8 = iVar7 + 0x1bU & 3;
        uVar9 = iVar7 + 0x18U & 3;
        uVar9 = (*(int *)((iVar7 + 0x1bU) - uVar8) << (3 - uVar8) * 8 |
                uVar3 & 0xffffffffU >> (uVar8 + 1) * 8) & -1 << (4 - uVar9) * 8 |
                *(uint *)((iVar7 + 0x18U) - uVar9) >> uVar9 * 8;
        uVar3 = iVar7 + 0x1fU & 3;
        uVar8 = iVar7 + 0x1cU & 3;
        uVar10 = (*(int *)((iVar7 + 0x1fU) - uVar3) << (3 - uVar3) * 8 |
                 uVar10 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
                 *(uint *)((iVar7 + 0x1cU) - uVar8) >> uVar8 * 8;
        uVar3 = iVar5 + 0x1bU & 3;
        puVar6 = (uint *)((iVar5 + 0x1bU) - uVar3);
        *puVar6 = *puVar6 & -1 << (uVar3 + 1) * 8 | uVar9 >> (3 - uVar3) * 8;
        uVar3 = iVar5 + 0x18U & 3;
        puVar6 = (uint *)((iVar5 + 0x18U) - uVar3);
        *puVar6 = *puVar6 & 0xffffffffU >> (4 - uVar3) * 8 | uVar9 << uVar3 * 8;
        uVar3 = iVar5 + 0x1fU & 3;
        puVar6 = (uint *)((iVar5 + 0x1fU) - uVar3);
        *puVar6 = *puVar6 & -1 << (uVar3 + 1) * 8 | uVar10 >> (3 - uVar3) * 8;
        uVar3 = iVar5 + 0x1cU & 3;
        puVar6 = (uint *)((iVar5 + 0x1cU) - uVar3);
        *puVar6 = *puVar6 & 0xffffffffU >> (4 - uVar3) * 8 | uVar10 << uVar3 * 8;
        uVar11 = *(undefined4 *)(iVar7 + 0x3c);
        uVar13 = *(undefined4 *)(iVar7 + 0x40);
        uVar12 = *(undefined4 *)(iVar7 + 0x44);
        *(undefined4 *)(iVar5 + 0x38) = *(undefined4 *)(iVar7 + 0x38);
        *(undefined4 *)(iVar5 + 0x3c) = uVar11;
        *(undefined4 *)(iVar5 + 0x40) = uVar13;
        *(undefined4 *)(iVar5 + 0x44) = uVar12;
        *(undefined4 *)(iVar5 + 0x28) = *(undefined4 *)(iVar7 + 0x40);
        uVar1 = 0x13;
        break;
      default:
        goto switchD_8004de20_caseD_4;
      case 5:
      case 6:
        iVar5 = uVar3 * 0x2c + iGp0000038c;
        uVar3 = *(uint *)(iVar5 + 8);
        uVar10 = *(uint *)(iVar5 + 0xc);
        uVar8 = *(uint *)(iVar5 + 0x10);
        puVar6[2] = *(uint *)(iVar5 + 4);
        puVar6[3] = uVar3;
        puVar6[4] = uVar10;
        puVar6[5] = uVar8;
        uVar3 = *(uint *)(iVar5 + 0x18);
        puVar6[6] = *(uint *)(iVar5 + 0x14);
        puVar6[7] = uVar3;
        uVar1 = 0x14;
        break;
      case 7:
        iVar5 = piGp000002e8[uVar3];
        iVar7 = *piGp000002e8;
        uVar8 = *(uint *)(iVar7 + 8);
        uVar9 = *(uint *)(iVar7 + 0xc);
        uVar11 = *(undefined4 *)(iVar7 + 0x10);
        uVar13 = *(undefined4 *)(iVar7 + 0x14);
        *(uint *)(iVar5 + 8) = uVar8;
        *(uint *)(iVar5 + 0xc) = uVar9;
        *(undefined4 *)(iVar5 + 0x10) = uVar11;
        *(undefined4 *)(iVar5 + 0x14) = uVar13;
        *(int *)(iVar5 + 8) = *(int *)(iVar5 + 8) + *(int *)(iVar7 + 0x38) * 0x96;
        *(int *)(iVar5 + 0x10) = *(int *)(iVar5 + 0x10) + *(int *)(iVar7 + 0x40) * 0x96;
        uVar3 = iVar7 + 0x1bU & 3;
        uVar10 = iVar7 + 0x18U & 3;
        uVar8 = (*(int *)((iVar7 + 0x1bU) - uVar3) << (3 - uVar3) * 8 |
                uVar8 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar10) * 8 |
                *(uint *)((iVar7 + 0x18U) - uVar10) >> uVar10 * 8;
        uVar3 = iVar7 + 0x1fU & 3;
        uVar10 = iVar7 + 0x1cU & 3;
        uVar10 = (*(int *)((iVar7 + 0x1fU) - uVar3) << (3 - uVar3) * 8 |
                 uVar9 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar10) * 8 |
                 *(uint *)((iVar7 + 0x1cU) - uVar10) >> uVar10 * 8;
        uVar3 = iVar5 + 0x1bU & 3;
        puVar6 = (uint *)((iVar5 + 0x1bU) - uVar3);
        *puVar6 = *puVar6 & -1 << (uVar3 + 1) * 8 | uVar8 >> (3 - uVar3) * 8;
        uVar3 = iVar5 + 0x18U & 3;
        puVar6 = (uint *)((iVar5 + 0x18U) - uVar3);
        *puVar6 = *puVar6 & 0xffffffffU >> (4 - uVar3) * 8 | uVar8 << uVar3 * 8;
        uVar3 = iVar5 + 0x1fU & 3;
        puVar6 = (uint *)((iVar5 + 0x1fU) - uVar3);
        *puVar6 = *puVar6 & -1 << (uVar3 + 1) * 8 | uVar10 >> (3 - uVar3) * 8;
        uVar3 = iVar5 + 0x1cU & 3;
        puVar6 = (uint *)((iVar5 + 0x1cU) - uVar3);
        *puVar6 = *puVar6 & 0xffffffffU >> (4 - uVar3) * 8 | uVar10 << uVar3 * 8;
        uVar1 = 0x16;
        if (iVar16 == 0) {
          uVar1 = 0x15;
        }
      }
      *(undefined *)(iVar14 + 0x3d) = uVar1;
    }
switchD_8004de20_caseD_4:
    iVar16 = iVar16 + 1;
    if (1 < iVar16) {
      return;
    }
  } while( true );
}



/* 8004e060 */
/* upstream candidate. loop */


void resident_wingmen_route_reset_8004e060(void)

{
  undefined uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    uVar2 = (uint)(byte)(&DAT_800b1fc6)[iGp00000334 * 4 + iVar4];
    if (uVar2 != 0) {
      puVar3 = (uint *)(iGp0000034c + uVar2 * 0xb8);
      uVar1 = **(undefined **)(uVar2 * 0x40 + iGp00000384 + 0x30);
      *(undefined *)((int)puVar3 + 0x1d) = 0;
      *(undefined *)((int)puVar3 + 0x1e) = 0;
      puVar3[0xe] = 0;
      *(undefined *)((int)puVar3 + 0x3d) = 0xff;
      *(undefined *)(puVar3 + 0xf) = 0xff;
      *puVar3 = *puVar3 | 0x200000;
      *(undefined *)(puVar3 + 7) = uVar1;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  return;
}



/* 8004e0fc */
/* upstream candidate. Purpose unresolved */


void resident_air_show_8004e0fc(int param_1)

{
  uint *puVar1;
  
  puVar1 = *(uint **)(param_1 * 4 + iGp000002e8);
  *puVar1 = *puVar1 | 0x10000;
  return;
}



/* 8004e124 */
/* upstream candidate. Purpose unresolved */


void resident_air_activate_8004e124(int param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  iVar1 = param_1 * 0x40 + iGp00000384;
  puVar3 = (uint *)(&DAT_800c6fd0 + param_1 * 4);
  puVar5 = *(uint **)(param_1 * 4 + iGp000002e8);
  iVar2 = *(int *)(iVar1 + 0xc);
  uVar4 = *puVar3;
  iVar1 = *(int *)(iVar1 + 0x10);
  *puVar3 = uVar4 | 1;
  if ((*(byte *)(iVar2 + 0x1c) & 1) != 0) {
    *puVar3 = uVar4 | 0x101;
  }
  if ((*(byte *)(iVar2 + 0x1c) & 2) != 0) {
    *puVar3 = *puVar3 | 0x200;
  }
  if ((*(byte *)(iVar2 + 0x1c) & 4) != 0) {
    *puVar3 = *puVar3 | 0x80000;
  }
  if (*(char *)(iVar1 + 7) != '\0') {
    *puVar3 = *puVar3 | 0x1000;
  }
  if (*(char *)(iVar1 + 8) != '\0') {
    *puVar3 = *puVar3 | 0x2000;
  }
  if ((*(byte *)(iVar1 + 6) & 2) != 0) {
    *puVar3 = *puVar3 | 0x4000;
  }
  if ((*(byte *)(iVar1 + 6) & 1) != 0) {
    *puVar3 = *puVar3 | 0x8000;
  }
  if (*(char *)(iVar1 + 10) == '\0') {
    *puVar3 = *puVar3 | 0x10;
  }
  if (*(char *)(iVar1 + 3) != -1) {
    *puVar3 = *puVar3 | 0x800000;
  }
  if (*(char *)(iVar1 + 4) == '\0') {
    *puVar3 = *puVar3 | 0x400;
  }
  if (((*puVar3 & 0x1000) != 0) && (*(short *)(puVar5 + 0x12) != 0)) {
    *puVar3 = *puVar3 | 0x800;
  }
  resident_blip_setup_8004eba4(param_1,iVar1);
  resident_map_mark_setup_8004ecc4(param_1,iVar1);
  if (*(char *)(iVar1 + 9) == '\x01') {
    uVar4 = *puVar5 | 0x800;
  }
  else {
    if (*(char *)(iVar1 + 9) != '\x02') goto LAB_8004e33c;
    uVar4 = *puVar5 | 0x1000;
  }
  *puVar5 = uVar4;
LAB_8004e33c:
  if (*(short *)(iVar1 + 0xc) == -1) {
    *(undefined2 *)((int)puVar5 + 0x4a) = 0;
  }
  else {
    *(undefined2 *)((int)puVar5 + 0x4a) = *(undefined2 *)(iVar1 + 0xc);
    *puVar5 = *puVar5 | 0x200;
  }
  if (*(short *)(iVar1 + 0xe) == -1) {
    *(undefined2 *)(puVar5 + 0x13) = 0;
  }
  else {
    *(undefined2 *)(puVar5 + 0x13) = *(undefined2 *)(iVar1 + 0xe);
    *puVar5 = *puVar5 | 0x400;
  }
  return;
}



/* 8004e3a8 */
/* upstream candidate. loop */


void resident_ground_units_setup_8004e3a8(void)

{
  char cVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined4 *puVar6;
  int **ppiVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int *piVar11;
  uint *puVar12;
  char *pcVar13;
  int iVar14;
  undefined2 *puVar15;
  int iVar16;
  
  iVar14 = 0;
  iVar8 = 0x80;
  ppiVar7 = ppiGp000002d8;
  do {
    puVar6 = (undefined4 *)(&DAT_800c6fd0 + iVar8);
    iVar8 = iVar8 + 4;
    piVar11 = *ppiVar7;
    ppiVar7 = ppiVar7 + 1;
    iVar3 = iVar14 + 0x20;
    iVar14 = iVar14 + 1;
    *piVar11 = iVar3;
    *puVar6 = 0;
  } while (iVar14 < 0x20);
  iVar8 = 0;
  if (bGp0000037c != 0) {
    iVar14 = 0x80;
    iVar16 = 0x20;
    iVar3 = 0;
    do {
      puVar12 = (uint *)ppiGp000002d8[iVar8];
      pcVar13 = *(char **)(iGp00000388 + iVar3 + 8);
      puVar15 = *(undefined2 **)(iGp00000388 + iVar3 + 0xc);
      *puVar12 = *puVar12 | 0x4000;
      uVar4 = resident_mem_alloc_80027410(0xc);
      *(undefined4 *)(&DAT_800c67a0 + iVar14) = uVar4;
      uVar4 = resident_mem_alloc_80027410(0x28);
      *(undefined4 *)(&DAT_800c6ed0 + iVar14) = uVar4;
      resident_relation_reset_8004d800(iVar16);
      cVar1 = *pcVar13;
      if (cVar1 == '\0') {
        uVar5 = *puVar12 | 0x40;
LAB_8004e4dc:
        *puVar12 = uVar5;
      }
      else {
        if (cVar1 == '\x01') {
          uVar5 = *puVar12 | 0x80;
          goto LAB_8004e4dc;
        }
        if (cVar1 == '\x02') {
          uVar5 = *puVar12 | 0x100;
          goto LAB_8004e4dc;
        }
      }
      puVar12[0x15] = 0;
      *(undefined *)((int)puVar12 + 5) = 0;
      uVar9 = *(uint *)(pcVar13 + 8);
      uVar10 = *(uint *)(pcVar13 + 0xc);
      uVar5 = *(uint *)(pcVar13 + 0x10);
      puVar12[2] = *(uint *)(pcVar13 + 4);
      puVar12[3] = uVar9;
      puVar12[4] = uVar10;
      puVar12[5] = uVar5;
      uVar5 = *(uint *)(pcVar13 + 0x18);
      puVar12[6] = *(uint *)(pcVar13 + 0x14);
      puVar12[7] = uVar5;
      if (pcVar13[2] == -1) {
        *(undefined *)(puVar12 + 1) = 0;
      }
      else {
        *(char *)(puVar12 + 1) = pcVar13[2];
      }
      if (pcVar13[0x1f] == '\x01') {
        *(byte *)((int)puVar12 + 5) = *(byte *)((int)puVar12 + 5) | 2;
      }
      *(undefined2 *)((int)puVar12 + 6) = 0;
      iVar16 = iVar16 + 1;
      *(ushort *)(puVar12 + 0x12) = (ushort)(byte)pcVar13[1];
      uVar2 = *puVar15;
      puVar12[8] = 0;
      puVar12[9] = 0;
      puVar12[10] = 0;
      *(undefined2 *)(puVar12 + 0xc) = 0;
      *(undefined2 *)((int)puVar12 + 0x32) = 0;
      *(undefined2 *)(puVar12 + 0xd) = 0;
      puVar12[0xe] = 0;
      puVar12[0xf] = 0;
      puVar12[0x10] = 0;
      puVar12[0x15] = 0x80000000;
      *(undefined2 *)((int)puVar12 + 0x4e) = uVar2;
      iVar3 = iVar3 + 0x28;
      uVar4 = resident_distance_80083dfc(puVar12 + 2,*piGp000002e8 + 8);
      iVar8 = iVar8 + 1;
      *(undefined4 *)(*(int *)(&DAT_800c6ed0 + iVar14) + 4) = uVar4;
      *(undefined *)(puVar12 + 0x16) = 0;
      *(undefined *)((int)puVar12 + 0x59) = 0;
      *(undefined *)((int)puVar12 + 0x5a) = 0;
      *(undefined *)((int)puVar12 + 0x5b) = 0xff;
      iVar14 = iVar14 + 4;
      puVar12[0x17] = 0;
      puVar12[0x18] = 0;
      puVar12[0x19] = 0;
      puVar12[0x1a] = 1;
    } while (iVar8 < (int)(uint)bGp0000037c);
  }
  return;
}



/* 8004e620 */
/* upstream candidate. loop */


void resident_ground_phase_units_8004e620(void)

{
  byte bVar1;
  byte bVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = 0;
  bVar1 = (&DAT_800b2024)[*(int *)(iGp000002e0 + 8)];
  iVar6 = 0;
  do {
    puVar3 = *(uint **)(iVar5 * 4 + iGp000002e8 + 0x80);
    if (((~*puVar3 & 0x4000) == 0) && (0 < *(short *)((int)puVar3 + 0x4e))) {
      iVar4 = *(int *)(iVar6 + iGp00000388 + 8);
      bVar2 = *(byte *)(iVar4 + 0x1d);
      if ((bVar2 == bVar1) || (bVar2 == (bVar1 & 0xf0))) {
        resident_ground_show_8004e900(iVar5);
      }
      bVar2 = *(byte *)(iVar4 + 0x1e);
      if ((bVar2 == bVar1) || (bVar2 == (bVar1 & 0xf0))) {
        resident_ground_activate_8004e94c(iVar5);
      }
    }
    iVar5 = iVar5 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar5 < 0x20);
  if ((*(short *)(iGp000002ec + 0x38c) == 0xd) && (*(int *)(iGp000002e0 + 8) == 0)) {
    resident_zone_timers_reset_80053b5c();
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x15) && (*(int *)(iGp000002e0 + 8) == 1)) {
    resident_run_script_328_80053b78();
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x2b) && (*(int *)(iGp000002e0 + 8) == 0)) {
    resident_scripts_run_reset_80053ba0();
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x37) && (*(int *)(iGp000002e0 + 8) == 0)) {
    resident_ground_shuffle_800539d0();
  }
  resident_lock_reset_80051824();
  return;
}



/* 8004e80c */
/* upstream candidate. loop */


bool resident_ground_start_units_8004e80c(void)

{
  char cVar1;
  bool bVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  
  if ((byte)(&DAT_800b1fc4)[iGp00000334 * 4] - 5 < 2) {
    iVar4 = 0;
    iVar5 = 0;
    do {
      puVar3 = *(uint **)(iVar4 * 4 + iGp000002e8 + 0x80);
      if ((((~*puVar3 & 0x4000) == 0) && (0 < *(short *)((int)puVar3 + 0x4e))) &&
         ((cVar1 = *(char *)(*(int *)(iVar5 + iGp00000388 + 8) + 0x1d), cVar1 == '\x11' ||
          (cVar1 == '\x10')))) {
        resident_ground_show_8004e900(iVar4);
      }
      iVar4 = iVar4 + 1;
      bVar2 = iVar4 < 0x20;
      iVar5 = iVar5 + 0x28;
    } while (bVar2);
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}



/* 8004e900 */
/* upstream candidate. Purpose unresolved */


void resident_ground_show_8004e900(int param_1)

{
  uint *puVar1;
  
  puVar1 = *(uint **)(param_1 * 4 + iGp000002e8 + 0x80);
  if (*(char *)(*(int *)(param_1 * 0x28 + iGp00000388 + 8) + 2) != -1) {
    *puVar1 = *puVar1 | 0x10000;
  }
  return;
}



/* 8004e94c */
/* upstream candidate. Purpose unresolved */


void resident_ground_activate_8004e94c(int param_1)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  uint *puVar5;
  
  puVar3 = (uint *)(&DAT_800c7050 + param_1 * 4);
  iVar1 = param_1 * 0x28 + iGp00000388;
  puVar5 = *(uint **)(param_1 * 4 + iGp000002e8 + 0x80);
  iVar4 = *(int *)(iVar1 + 8);
  uVar2 = *puVar3;
  iVar1 = *(int *)(iVar1 + 0xc);
  *puVar3 = uVar2 | 1;
  if ((*(byte *)(iVar4 + 0x1c) & 1) != 0) {
    *puVar3 = uVar2 | 0x101;
  }
  if ((*(byte *)(iVar4 + 0x1c) & 2) != 0) {
    *puVar3 = *puVar3 | 0x200;
  }
  if (*(char *)(iVar1 + 7) != '\0') {
    *puVar3 = *puVar3 | 0x1000;
  }
  if (*(char *)(iVar1 + 8) != '\0') {
    *puVar3 = *puVar3 | 0x2000;
  }
  if ((*(byte *)(iVar1 + 6) & 2) != 0) {
    *puVar3 = *puVar3 | 0x4000;
  }
  if ((*(byte *)(iVar1 + 6) & 1) != 0) {
    *puVar3 = *puVar3 | 0x8000;
  }
  if (*(char *)(iVar1 + 10) == '\0') {
    *puVar3 = *puVar3 | 0x10;
  }
  if (*(char *)(iVar1 + 3) != -1) {
    *puVar3 = *puVar3 | 0x800000;
  }
  if (*(char *)(iVar1 + 4) == '\0') {
    *puVar3 = *puVar3 | 0x400;
  }
  if ((*puVar3 & 0x1000) != 0) {
    *puVar3 = *puVar3 | 0x800;
  }
  resident_blip_setup_8004eba4(param_1 + 0x20,iVar1);
  resident_map_mark_setup_8004ecc4(param_1 + 0x20,iVar1);
  if (*(char *)(iVar1 + 9) == '\x01') {
    uVar2 = *puVar5 | 0x800;
  }
  else {
    if (*(char *)(iVar1 + 9) != '\x02') goto LAB_8004eb38;
    uVar2 = *puVar5 | 0x1000;
  }
  *puVar5 = uVar2;
LAB_8004eb38:
  if (*(short *)(iVar1 + 0xc) == -1) {
    *(undefined2 *)((int)puVar5 + 0x4a) = 0;
  }
  else {
    *(undefined2 *)((int)puVar5 + 0x4a) = *(undefined2 *)(iVar1 + 0xc);
    *puVar5 = *puVar5 | 0x200;
  }
  if (*(short *)(iVar1 + 0xe) == -1) {
    *(undefined2 *)(puVar5 + 0x13) = 0;
  }
  else {
    *(undefined2 *)(puVar5 + 0x13) = *(undefined2 *)(iVar1 + 0xe);
    *puVar5 = *puVar5 | 0x400;
  }
  return;
}



/* 8004eba4 */
/* upstream candidate. visible returns 0xffffffff, 3, 2, 0 */


uint resident_blip_setup_8004eba4(int param_1,int param_2)

{
  undefined uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = *(int *)(&DAT_800c67a0 + param_1 * 4);
  if (iVar3 == 0) {
    return 0xffffffff;
  }
  puVar4 = *(uint **)(param_1 * 4 + iGp000002e8);
  if (*(char *)(param_2 + 7) == '\0') {
    *(undefined *)(iVar3 + 2) = 0;
  }
  else {
    uVar1 = 3;
    if ((~*(byte *)(param_2 + 6) & 2) == 0) {
      if (*(char *)(param_2 + 4) == '\0') {
        uVar1 = 1;
      }
      else {
        uVar1 = 2;
        if (*(char *)(param_2 + 4) != '\x01') goto LAB_8004ec24;
      }
    }
    *(undefined *)(iVar3 + 2) = uVar1;
  }
LAB_8004ec24:
  if (*(char *)(param_2 + 5) == '\x01') {
    *(byte *)(iVar3 + 2) = *(byte *)(iVar3 + 2) | 0x80;
  }
  *(undefined *)(iVar3 + 4) = *(undefined *)(param_2 + 3);
  *(undefined *)(iVar3 + 3) = *(undefined *)(puVar4 + 0x12);
  uVar2 = *(uint *)(&DAT_800c6fd0 + param_1 * 4);
  if ((uVar2 & 0x100) != 0) {
    *(undefined *)(iVar3 + 5) = 1;
    return uVar2 & 0x100;
  }
  uVar2 = *puVar4;
  if ((uVar2 & 0x40) != 0) {
    *(undefined *)(iVar3 + 5) = 3;
    return 3;
  }
  if ((uVar2 & 0x100) != 0) {
    *(undefined *)(iVar3 + 5) = 2;
    return 2;
  }
  *(undefined *)(iVar3 + 5) = 0;
  return 0;
}



/* 8004ecc4 */
/* upstream candidate. Purpose unresolved */


void resident_map_mark_setup_8004ecc4(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1 * 0xc;
  if (*(char *)(param_2 + 5) == '\x01') {
    *(byte *)(iVar1 + -0x7ff395a0) = *(byte *)(iVar1 + -0x7ff395a0) | 0x10;
  }
  if (*(char *)(param_2 + 4) == '\0') {
    *(undefined *)(iVar1 + -0x7ff3959f) = 0;
  }
  else if (*(char *)(param_2 + 4) == '\x01') {
    *(undefined *)(iVar1 + -0x7ff3959f) = 1;
  }
  if ((*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x100) != 0) {
    *(undefined *)(iVar1 + -0x7ff3959e) = 1;
    return;
  }
  uVar2 = **(uint **)(param_1 * 4 + iGp000002e8);
  if ((uVar2 & 0x40) != 0) {
    *(undefined *)(iVar1 + -0x7ff3959e) = 2;
    return;
  }
  if ((uVar2 & 0x100) == 0) {
    *(undefined *)(iVar1 + -0x7ff3959e) = 0;
    return;
  }
  *(undefined *)(iVar1 + -0x7ff3959e) = 3;
  return;
}



/* 8004ed9c */
/* upstream candidate. Purpose unresolved */


void resident_beh_pursue_8004ed9c(int param_1,undefined4 param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar6 = iGp0000034c + param_1 * 0xb8;
  iVar3 = *(int *)((uint)*(byte *)(iVar6 + 0x3f) * 4 + iGp000002e8);
  if (*(char *)(iVar6 + 0x3e) == '\0') {
    *(undefined *)(iVar6 + 0x3e) = 1;
  }
  *(int *)(iVar6 + 0x68) = *(int *)(iVar3 + 8) + *(int *)(iVar3 + 0x38);
  *(int *)(iVar6 + 0x6c) = *(int *)(iVar3 + 0xc) + *(int *)(iVar3 + 0x3c);
  *(int *)(iVar6 + 0x70) = *(int *)(iVar3 + 0x10) + *(int *)(iVar3 + 0x40);
  uVar1 = iVar3 + 0x1bU & 3;
  uVar5 = iVar3 + 0x18U & 3;
  uVar4 = (*(int *)((iVar3 + 0x1bU) - uVar1) << (3 - uVar1) * 8 |
          param_3 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar5) * 8 |
          *(uint *)((iVar3 + 0x18U) - uVar5) >> uVar5 * 8;
  uVar1 = iVar3 + 0x1fU & 3;
  uVar5 = iVar3 + 0x1cU & 3;
  uVar5 = (*(int *)((iVar3 + 0x1fU) - uVar1) << (3 - uVar1) * 8 |
          param_4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar5) * 8 |
          *(uint *)((iVar3 + 0x1cU) - uVar5) >> uVar5 * 8;
  uVar1 = iVar6 + 0x7bU & 3;
  puVar2 = (uint *)((iVar6 + 0x7bU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar4 >> (3 - uVar1) * 8;
  uVar1 = iVar6 + 0x78U & 3;
  puVar2 = (uint *)((iVar6 + 0x78U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  uVar1 = iVar6 + 0x7fU & 3;
  puVar2 = (uint *)((iVar6 + 0x7fU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar5 >> (3 - uVar1) * 8;
  uVar1 = iVar6 + 0x7cU & 3;
  puVar2 = (uint *)((iVar6 + 0x7cU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar5 << uVar1 * 8;
  resident_goal_clamp_800505dc(param_1,iVar6 + 0x68);
  *(undefined *)(iVar6 + 99) = 4;
  *(undefined *)(iVar6 + 0x61) = 4;
  return;
}



/* 8004ee68 */
/* upstream candidate. Purpose unresolved */


void resident_beh_station_8004ee68(int param_1)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  puVar4 = *(uint **)(param_1 * 4 + iGp000002e8);
  iVar2 = *(int *)((uint)*(byte *)(iVar3 + 0x3f) * 4 + iGp000002e8);
  if (*(char *)(iVar3 + 0x3e) == '\0') {
    *(undefined *)(iVar3 + 0x3e) = 1;
  }
  resident_from_local_800451ac(iVar2 + 8,iVar3 + 0x44,iVar3 + 0x68);
  resident_goal_clamp_800505dc(param_1,iVar3 + 0x68);
  if (*(int *)(iVar3 + 0x88) < 0x2000) {
    *(uint *)(&DAT_800c6fd0 + param_1 * 4) = *(uint *)(&DAT_800c6fd0 + param_1 * 4) | 0x20;
    *(undefined *)(iVar3 + 99) = 0;
  }
  else {
    *(undefined *)(iVar3 + 99) = 4;
  }
  uVar1 = 7;
  if (((~*puVar4 & 0x40) != 0) && (uVar1 = 7, *(char *)(iVar3 + 0x3f) == '\0')) {
    uVar1 = 4;
  }
  *(undefined *)(iVar3 + 0x61) = uVar1;
  return;
}



/* 8004ef80 */
/* upstream candidate. Purpose unresolved */


void resident_beh_formation_8004ef80(int param_1)

{
  undefined uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  iVar2 = *(int *)((uint)*(byte *)(iVar3 + 0x3f) * 4 + iGp000002e8);
  if (*(char *)(iVar3 + 0x3e) == '\0') {
    *(undefined *)(iVar3 + 0x3e) = 1;
  }
  resident_from_local_800451ac(iVar2 + 8,iVar3 + 0x44,iVar3 + 0x68);
  resident_goal_clamp_800505dc(param_1,iVar3 + 0x68);
  uVar1 = 7;
  if (0x1fff < *(int *)(iVar3 + 0x88)) {
    uVar1 = 4;
  }
  *(undefined *)(iVar3 + 99) = uVar1;
  *(undefined *)(iVar3 + 0x61) = 5;
  return;
}



/* 8004f034 */
/* upstream candidate. Purpose unresolved */


void resident_beh_attack_8004f034(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar5 = iGp0000034c + param_1 * 0xb8;
  iVar1 = *(int *)((uint)*(byte *)(iVar5 + 0x3f) * 4 + iGp000002e8);
  if (*(char *)(iVar5 + 0x3e) == '\0') {
    *(undefined *)(iVar5 + 0x3e) = 1;
  }
  uVar2 = *(undefined4 *)(iVar1 + 0xc);
  uVar3 = *(undefined4 *)(iVar1 + 0x10);
  uVar4 = *(undefined4 *)(iVar1 + 0x14);
  *(undefined4 *)(iVar5 + 0x68) = *(undefined4 *)(iVar1 + 8);
  *(undefined4 *)(iVar5 + 0x6c) = uVar2;
  *(undefined4 *)(iVar5 + 0x70) = uVar3;
  *(undefined4 *)(iVar5 + 0x74) = uVar4;
  resident_goal_clamp_800505dc(param_1,iVar5 + 0x68);
  *(undefined *)(iVar5 + 99) = 4;
  *(undefined *)(iVar5 + 0x61) = 6;
  return;
}



/* 8004f0c8 */
/* upstream candidate. invokes rand */


void resident_beh_attack_player_8004f0c8(int param_1)

{
  char cVar1;
  byte bVar2;
  undefined uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  int iVar7;
  short sVar8;
  int *piVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  byte *pbVar13;
  uint *puVar14;
  
  puVar14 = (uint *)(iGp0000034c + param_1 * 0xb8);
  iVar7 = param_1 * 0x40 + iGp00000384;
  iVar12 = piGp000002e8[param_1];
  iVar11 = *piGp000002e8;
  pbVar13 = *(byte **)(iVar7 + 0x18);
  cVar1 = *(char *)((int)puVar14 + 0x3e);
  piVar9 = *(int **)(iVar7 + 0x14);
  if (cVar1 == '\0') {
    *(undefined *)((int)puVar14 + 0x3e) = 1;
    sVar8 = *(short *)(pbVar13 + 0xe);
    *(short *)(puVar14 + 0x10) = sVar8;
    if (1 < *(int *)(iGp000002ec + 0x394)) {
      *(short *)(puVar14 + 0x10) = sVar8 >> 1;
    }
    puVar14[0x1b] = *(uint *)(iVar11 + 0xc);
    return;
  }
  if (cVar1 == '\x01') {
    *(undefined *)((int)puVar14 + 0x3f) = 0;
    bVar2 = *(byte *)(iGp000002e0 + 0xc);
    puVar14[0x1a] = *(int *)(iVar11 + 8) + *(int *)(iVar11 + 0x38) * 0x1000;
    puVar14[0x1c] = *(int *)(iVar11 + 0x10) + *(int *)(iVar11 + 0x40) * 0x1000;
    if (1 < *(int *)(iGp000002ec + 0x394)) {
      sVar8 = (&DAT_800104ac)[(uint)bVar2 * 0x40 + 0x1000];
      puVar14[0x1a] =
           puVar14[0x1a] +
           (int)(short)(&DAT_800104ac)[(uint)bVar2 * 0x40] * (uint)pbVar13[1] * 0x1000;
      puVar14[0x1c] = puVar14[0x1c] + (int)sVar8 * (uint)pbVar13[1] * 0x1000;
    }
    resident_goal_clamp_800505dc(param_1,puVar14 + 0x1a);
    *(undefined *)((int)puVar14 + 99) = 4;
    sVar8 = *(short *)(puVar14 + 0x10);
    *(undefined *)((int)puVar14 + 0x61) = 3;
    *(short *)(puVar14 + 0x10) = sVar8 + -1;
    if (sVar8 != 1) {
      return;
    }
    *(undefined *)((int)puVar14 + 0x3e) = 2;
    return;
  }
  if (cVar1 != '\x02') {
    if (cVar1 != '\x03') {
      return;
    }
    if ((*puVar14 & 0x400000) == 0) {
      return;
    }
    *(undefined *)((int)puVar14 + 0x3d) = 0xff;
    return;
  }
  *(undefined *)((int)puVar14 + 0x3e) = 3;
  iVar7 = *piVar9;
  if (iVar7 == 3) {
    return;
  }
  if (iVar7 == 1) {
    sVar8 = *(short *)(piVar9 + 5);
    if (sVar8 == 0) {
      sVar8 = 0x1000;
    }
    if ((*(uint *)(iGp000002e0 + 0xc) & 1) == 0) {
      sVar8 = -sVar8;
    }
    *(undefined2 *)(puVar14 + 0x1e) = 0x800;
    uVar3 = 0xc;
    *(undefined2 *)((int)puVar14 + 0x7a) = 0;
    *(short *)(puVar14 + 0x1f) = sVar8;
    goto LAB_8004f498;
  }
  sVar8 = *(short *)(iGp000002ec + 0x38c);
  if (((sVar8 == 0x20) || (sVar8 == 0x2f)) || (sVar8 == 0x35)) {
    *(undefined2 *)(puVar14 + 0x1e) = 0x2000;
    *(undefined2 *)((int)puVar14 + 0x7a) = 0;
    if ((*(uint *)(iGp000002e0 + 0xc) & 1) == 0) {
      sVar8 = *(short *)(iVar12 + 0x1c);
      sVar4 = 0x1000;
    }
    else {
      sVar8 = *(short *)(iVar12 + 0x1c);
      sVar4 = -0x1000;
    }
    sVar4 = sVar4 - sVar8;
  }
  else {
    if ((1 < *pbVar13) && ((*(uint *)(iGp000002e0 + 0xc) & 7) == 0)) {
      uVar10 = *(uint *)(iVar12 + 8) & 3;
      if (uVar10 == 1) {
        uVar5 = 0x2000;
LAB_8004f3b0:
        *(undefined2 *)(puVar14 + 0x1e) = uVar5;
        *(undefined2 *)((int)puVar14 + 0x7a) = 0;
        *(undefined2 *)(puVar14 + 0x1f) = 0;
      }
      else {
        if (uVar10 < 2) {
          uVar5 = 0x1000;
          if (uVar10 != 0) {
            uVar3 = 0xf;
            goto LAB_8004f498;
          }
          goto LAB_8004f3b0;
        }
        uVar6 = 0x1000;
        if (uVar10 == 2) {
          *(undefined2 *)(puVar14 + 0x1e) = 0x1000;
          *(undefined2 *)((int)puVar14 + 0x7a) = 0;
        }
        else {
          if (uVar10 != 3) {
            uVar3 = 0xf;
            goto LAB_8004f498;
          }
          uVar6 = *(ushort *)(iVar12 + 0xc);
          *(undefined2 *)((int)puVar14 + 0x7a) = 0;
          *(ushort *)(puVar14 + 0x1e) = (uVar6 & 0x1fff) + 0x2000;
          uVar6 = *(ushort *)(iVar12 + 0x10) & 0x1fff;
        }
        *(ushort *)(puVar14 + 0x1f) = uVar6;
      }
      uVar3 = 0xf;
      goto LAB_8004f498;
    }
    if ((*pbVar13 != 0) && ((*(uint *)(iGp000002e0 + 0xc) & 7) == 1)) {
      uVar10 = *(uint *)(iVar12 + 8) & 3;
      if (uVar10 == 1) {
        uVar3 = 0xb;
      }
      else if (uVar10 < 2) {
        uVar3 = 10;
        if (uVar10 != 0) {
          *(undefined *)((int)puVar14 + 0x61) = 0;
          return;
        }
      }
      else if (uVar10 == 2) {
        uVar3 = 0xd;
      }
      else {
        uVar3 = 0xe;
        if (uVar10 != 3) {
          *(undefined *)((int)puVar14 + 0x61) = 0;
          return;
        }
      }
      goto LAB_8004f498;
    }
    *(undefined2 *)(puVar14 + 0x1e) = 0x2000;
    *(undefined2 *)((int)puVar14 + 0x7a) = 0;
    iVar7 = rand();
    sVar4 = ((ushort)iVar7 & 0x3fff) + 0xe000;
  }
  *(short *)(puVar14 + 0x1f) = sVar4;
  uVar3 = 0xc;
LAB_8004f498:
  *(undefined *)((int)puVar14 + 99) = uVar3;
  *(undefined *)((int)puVar14 + 0x61) = 0;
  return;
}



/* 8004f4d8 */
/* upstream candidate. Purpose unresolved */


void resident_beh_patrol_8004f4d8(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(iGp0000034c + param_1 * 0xb8);
  if (*(char *)((int)puVar1 + 0x3e) == '\0') {
    *(undefined *)((int)puVar1 + 0x3e) = 1;
    puVar1[0x1a] = puVar1[0x11];
    puVar1[0x1b] = puVar1[0x12];
    puVar1[0x1c] = puVar1[0x13];
    puVar1[0x1d] = puVar1[0x14];
    resident_goal_clamp_800505dc(param_1,puVar1 + 0x1a);
    *(undefined *)((int)puVar1 + 0x61) = 0;
  }
  if ((*puVar1 & 0x2000000) == 0) {
    *(undefined *)((int)puVar1 + 99) = 0;
  }
  else {
    *(undefined *)((int)puVar1 + 99) = 5;
  }
  return;
}



/* 8004f570 */
/* upstream candidate. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool resident_beh_evade_8004f570(int param_1)

{
  byte bVar1;
  bool bVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  char *pcVar13;
  uint uVar14;
  int *piVar15;
  int iVar16;
  
  iVar7 = param_1 * 0x40 + iGp00000384;
  pcVar13 = *(char **)(iVar7 + 0x18);
  piVar15 = *(int **)(iVar7 + 0x14);
  iVar7 = iGp0000034c + param_1 * 0xb8;
  iVar16 = _DAT_800bd080 + (uint)*(byte *)(_DAT_800bd080 + param_1 + 8) * 0xa4;
  iVar12 = piGp000002e8[param_1];
  if (*(char *)(iVar7 + 0x3e) == '\0') {
    iVar5 = *piVar15;
    if ((((iVar5 != 0) && (iVar5 != 5)) && (iVar5 != 2)) && (iVar5 != 1)) {
      *(undefined *)(iVar7 + 0x3d) = 0xff;
    }
    *(undefined *)(iVar7 + 0x3e) = 1;
    *(ushort *)(iVar7 + 0x40) =
         *(short *)(pcVar13 + 0x12) + (*(short *)(pcVar13 + 0x10) - ((byte)pcVar13[1] - 0x16));
    if ((((~*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x800000) != 0) &&
        (uVar6 = *(uint *)(_DAT_800bd080 + (uint)*(byte *)(_DAT_800bd080 + param_1 + 8) * 0xa4 +
                          0x134), (uVar6 & 0x3f) != 0)) && ((uVar6 & 0x40) != 0)) {
      *(undefined *)(iVar7 + 0x3e) = 0x10;
    }
    if ((*(char *)(iVar7 + 0x1c) == '\n') && ((*(uint *)(iGp000002e0 + 0xc) & 3) != 0)) {
      *(undefined *)(iVar7 + 0x3e) = 7;
    }
  }
  uVar3 = *(short *)(iVar7 + 0x40) - 1;
  *(ushort *)(iVar7 + 0x40) = uVar3;
  if ((int)((uint)uVar3 << 0x10) < 1) {
    *(undefined *)(iVar7 + 0x3d) = 0xff;
  }
  if (*(char *)(iVar7 + 0x3e) == '\x10') {
    *(byte *)(iVar12 + 5) = *(byte *)(iVar12 + 5) | 8;
    *(undefined *)(iVar7 + 99) = 0;
    *(undefined *)(iVar7 + 0x61) = 0;
    return false;
  }
  if (*(short *)(pcVar13 + 0x12) < *(short *)(iVar7 + 0x40)) {
    return false;
  }
  *(byte *)(iVar12 + 5) = *(byte *)(iVar12 + 5) | 8;
  if (*(char *)(iVar7 + 0x3e) == '\a') {
    iVar12 = *piGp000002e8;
    uVar9 = *(undefined4 *)(iVar12 + 0xc);
    uVar10 = *(undefined4 *)(iVar12 + 0x10);
    uVar11 = *(undefined4 *)(iVar12 + 0x14);
    *(undefined4 *)(iVar7 + 0x68) = *(undefined4 *)(iVar12 + 8);
    *(undefined4 *)(iVar7 + 0x6c) = uVar9;
    *(undefined4 *)(iVar7 + 0x70) = uVar10;
    *(undefined4 *)(iVar7 + 0x74) = uVar11;
    uVar9 = *(undefined4 *)(iVar12 + 0x1c);
    *(undefined4 *)(iVar7 + 0x78) = *(undefined4 *)(iVar12 + 0x18);
    *(undefined4 *)(iVar7 + 0x7c) = uVar9;
    *(undefined *)(iVar7 + 99) = 4;
    *(undefined *)(iVar7 + 0x61) = 6;
    return false;
  }
  if (*(char *)(iVar7 + 0x3e) == '\x03') {
    iVar5 = *(int *)(iGp000002ec + 0x394);
    if (iVar5 == 3) {
LAB_8004f820:
      *(undefined *)(iVar7 + 0x3e) = 1;
    }
    else if (iVar5 == 2) {
      *(undefined *)(iVar7 + 99) = 0;
      if (*(short *)(iVar7 + 0x66) == 0x3c) goto LAB_8004f820;
    }
    else if (iVar5 == 1) {
      *(undefined *)(iVar7 + 99) = 0;
      if (*(short *)(iVar7 + 0x66) == 0x5a) {
        *(undefined *)(iVar7 + 0x3e) = 1;
      }
    }
    else if (iVar5 == 0) {
      *(undefined *)(iVar7 + 99) = 0;
    }
  }
  if ((*(char *)(iVar7 + 0x3e) == '\x02') && (*(char *)(iVar7 + 99) == -1)) {
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
    *(undefined *)(iVar7 + 99) = 0x32;
    if (*(char *)(iVar7 + 0x1c) == '\n') {
      *(undefined *)(iVar7 + 0x61) = 1;
    }
    else {
      *(undefined *)(iVar7 + 0x61) = 0;
    }
    *(undefined *)(iVar7 + 0x3e) = 3;
  }
  if (*(char *)(iVar7 + 0x3e) != '\x01') {
    return true;
  }
  bVar2 = *(short *)(pcVar13 + 0x12) < *(short *)(iVar7 + 0x40);
  if (bVar2) {
    return bVar2;
  }
  *(undefined *)(iVar7 + 0x3e) = 2;
  uVar14 = *(uint *)(iGp000002ec + 0x394) & 3;
  uVar6 = rand();
  iVar5 = (uVar6 & 0x3fff) - 0x2000;
  sVar8 = (short)iVar5;
  if (*piVar15 == 1) {
    sVar8 = *(short *)(piVar15 + 5);
    if (sVar8 == 0) {
      sVar8 = 0x1000;
    }
    if ((*(uint *)(iGp000002e0 + 0xc) & 1) == 0) {
      sVar8 = -sVar8;
    }
    *(short *)(iVar7 + 0x7c) = sVar8;
    *(undefined2 *)(iVar7 + 0x78) = 0x800;
    *(undefined *)(iVar7 + 99) = 0xc;
    *(undefined2 *)(iVar7 + 0x7a) = 0;
    if (*(char *)(iVar7 + 0x1c) == '\n') {
      *(undefined *)(iVar7 + 0x61) = 1;
    }
    else {
      *(undefined *)(iVar7 + 0x61) = 0;
    }
    return false;
  }
  sVar4 = *(short *)(iGp000002ec + 0x38c);
  if (((sVar4 == 0x20) || (sVar4 == 0x2f)) || (sVar4 == 0x35)) {
    if ((*(uint *)(iGp000002e0 + 0xc) & 1) != 0) {
      sVar8 = -0x1000 - *(short *)(iVar12 + 0x1c);
      goto LAB_8004faa4;
    }
    sVar4 = *(short *)(iVar12 + 0x1c);
    sVar8 = 0x1000;
  }
  else {
    if (uVar14 == 3) {
      iVar12 = *(int *)(iVar16 + 0x130);
      if (iVar12 < 0x400) {
        sVar8 = (short)(iVar5 * 0x10000 >> 0x13);
      }
      else if (iVar12 < 0x800) {
        sVar8 = (short)(iVar5 * 0x10000 >> 0x12);
      }
      else if (iVar12 < 0x1000) {
        sVar8 = (short)(iVar5 * 0x10000 >> 0x11);
      }
      goto LAB_8004faa4;
    }
    if (((uVar14 != 0) || (*pcVar13 == '\x03')) && (*pcVar13 != '\0')) goto LAB_8004faa4;
    iVar5 = (int)*(short *)(iVar12 + 0x1c);
    sVar4 = *(short *)(iVar12 + 0x1c);
    iVar16 = iVar5;
    if (iVar5 < 0) {
      iVar16 = -iVar5;
    }
    if (0x1000 < iVar16) {
      *(undefined2 *)(iVar7 + 0x78) = 0;
      *(undefined2 *)(iVar7 + 0x7a) = 0;
      sVar8 = *(short *)(iVar12 + 0x1c);
      *(undefined *)(iVar7 + 99) = 0xc;
      *(short *)(iVar7 + 0x7c) = -sVar8;
      if (*(char *)(iVar7 + 0x1c) == '\n') {
        *(undefined *)(iVar7 + 0x61) = 1;
        return false;
      }
      *(undefined *)(iVar7 + 0x61) = 0;
      return false;
    }
    sVar8 = -0x1000;
    if (iVar5 < 1) {
      sVar8 = 0x1000;
    }
  }
  sVar8 = sVar8 - sVar4;
LAB_8004faa4:
  bVar1 = pcVar13[1];
  uVar6 = *(uint *)(&LAB_800b2038 + uVar14 * 4);
  sVar4 = *(short *)(&DAT_800b2028 + uVar14 * 4);
  *(undefined *)(iVar7 + 99) = 0xc;
  *(ushort *)(iVar7 + 0x78) = sVar4 + ((ushort)bVar1 << (uVar6 & 0x1f));
  *(undefined2 *)(iVar7 + 0x7a) = 0;
  *(short *)(iVar7 + 0x7c) = sVar8;
  if (*(char *)(iVar7 + 0x1c) != '\n') {
    *(undefined *)(iVar7 + 0x61) = 0;
    return (bool)10;
  }
  *(undefined *)(iVar7 + 0x61) = 1;
  return true;
}



/* 8004fb28 */
/* upstream candidate. Purpose unresolved */


void resident_beh_level_out_8004fb28(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(iGp0000034c + param_1 * 0xb8);
  if (*(char *)((int)puVar1 + 0x3e) == '\0') {
    *(undefined *)((int)puVar1 + 0x3e) = 1;
    *(undefined *)((int)puVar1 + 99) = 0x1e;
  }
  else if ((*puVar1 & 0x400000) != 0) {
    *(undefined *)((int)puVar1 + 0x3d) = 0xff;
  }
  if (*(char *)(puVar1 + 0x19) == '\0') {
    *(undefined *)((int)puVar1 + 0x61) = 2;
    return;
  }
  *(undefined *)((int)puVar1 + 0x61) = 0;
  return;
}



/* 8004fba4 */
/* upstream candidate. Purpose unresolved */


void resident_beh_return_8004fba4(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(iGp0000034c + param_1 * 0xb8);
  if (*(char *)((int)puVar1 + 0x3e) == '\0') {
    *(undefined *)((int)puVar1 + 0x3e) = 1;
    *(undefined *)((int)puVar1 + 99) = 0x1f;
    return;
  }
  if ((*puVar1 & 0x400000) != 0) {
    *(undefined *)((int)puVar1 + 0x3d) = 0xff;
  }
  return;
}



/* 8004fc04 */
/* upstream candidate. invokes rand */


void resident_beh_leave_8004fc04(int param_1)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  if (*(char *)(iVar4 + 0x3e) == '\0') {
    iVar3 = **(int **)(param_1 * 0x40 + iGp00000384 + 0x14);
    if ((iVar3 == 1) || (iVar3 == 3)) {
      cVar2 = '+';
    }
    else {
      sVar1 = *(short *)(*(int *)(param_1 * 4 + iGp000002e8) + 0x48);
      if (sVar1 == 0x1a) {
        cVar2 = '*';
      }
      else {
        cVar2 = '(';
        if (sVar1 != 0x2c) {
          iVar3 = rand();
          cVar2 = (char)iVar3 + (char)(iVar3 / 3) * -3 + '(';
        }
      }
    }
    *(char *)(iVar4 + 99) = cVar2;
    *(undefined *)(iVar4 + 0x3e) = 1;
  }
  *(undefined *)(iVar4 + 0x61) = 9;
  return;
}



/* 8004fcf0 */
/* upstream candidate. Purpose unresolved */


void resident_beh_dive_8004fcf0(int param_1)

{
  int iVar1;
  
  iVar1 = iGp0000034c + param_1 * 0xb8;
  if (*(char *)(iVar1 + 0x3e) == '\0') {
    *(undefined *)(iVar1 + 0x3e) = 1;
    *(undefined *)(iVar1 + 99) = 0x19;
  }
  *(undefined *)(iVar1 + 0x61) = 9;
  return;
}



/* 8004fd38 */
/* upstream candidate. Purpose unresolved */


void resident_beh_drop_8004fd38(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = iGp0000034c + param_1 * 0xb8;
  iVar1 = *(int *)(param_1 * 4 + iGp000002e8);
  if (*(char *)(iVar2 + 0x3e) == '\0') {
    *(undefined *)(iVar2 + 0x3e) = 1;
    *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + -0x1000000;
    *(undefined *)(iVar2 + 99) = 0x1a;
  }
  *(undefined *)(iVar2 + 0x61) = 9;
  return;
}



/* 8004fd9c */
/* upstream candidate. invokes rand */


void resident_beh_arrive_8004fd9c(int param_1)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar6 = *(int *)(param_1 * 4 + iGp000002e8);
  if (*(char *)(iVar4 + 0x3e) == '\0') {
    iVar5 = 0;
    iVar1 = resident_last_wave_slot_80048a80();
    if ((iVar1 != -1) && (*(int *)(*(int *)(iVar1 * 4 + iGp000002e8) + 8) < 0)) {
      iVar5 = 3;
    }
    iVar1 = rand();
    iVar1 = (iVar5 + iVar1 % 3) * 4;
    *(undefined4 *)(iVar6 + 8) = *(undefined4 *)(&DAT_800b2048 + iVar1);
    uVar3 = *(undefined4 *)(&DAT_800b2060 + iVar1);
    *(undefined2 *)(iVar6 + 0x18) = 0x1000;
    *(undefined2 *)(iVar6 + 0x1a) = 0x2000;
    *(undefined2 *)(iVar6 + 0x1c) = 0;
    *(undefined4 *)(iVar6 + 0x10) = uVar3;
    *(undefined *)(iVar4 + 0x3e) = 1;
  }
  cVar2 = *(char *)(iVar4 + 0x3e);
  if (cVar2 == '\x01') {
    *(undefined *)(iVar4 + 0x61) = 9;
    *(undefined *)(iVar4 + 99) = 0x1a;
    if (*(int *)(iVar6 + 0xc) < -0x1400000) {
      *(undefined *)(iVar4 + 0x3e) = 2;
    }
    cVar2 = *(char *)(iVar4 + 0x3e);
  }
  if (cVar2 == '\x02') {
    *(undefined *)(iVar4 + 0x61) = 0;
    *(undefined *)(iVar4 + 99) = 0;
    if (*(int *)(iVar6 + 0x10) < -0x20000000) {
      *(undefined *)(iVar4 + 0x3e) = 3;
      uVar3 = *(undefined4 *)(iVar6 + 8);
      *(undefined4 *)(iVar4 + 0x6c) = 0xe7000000;
      *(undefined4 *)(iVar4 + 0x70) = 0xc7000000;
      *(undefined4 *)(iVar4 + 0x68) = uVar3;
    }
  }
  if (*(char *)(iVar4 + 0x3e) == '\x03') {
    *(undefined *)(iVar4 + 0x61) = 0;
    *(undefined *)(iVar4 + 99) = 5;
    if (*(int *)(iVar6 + 0xc) < -0x19000000) {
      *(undefined *)(iVar4 + 0x3e) = 4;
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
    }
  }
  return;
}



/* 8004ff88 */
/* upstream candidate. Purpose unresolved */


void resident_beh_close_in_8004ff88(int param_1)

{
  short sVar1;
  short sVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  iVar5 = iGp0000034c + param_1 * 0xb8;
  iVar6 = *(int *)(param_1 * 4 + iGp000002e8);
  cVar3 = *(char *)(iVar5 + 0x3e);
  iVar4 = *(int *)((uint)*(byte *)(iVar5 + 0x3f) * 4 + iGp000002e8);
  if (cVar3 == '\0') {
    *(undefined *)(iVar5 + 0x3e) = 1;
    *(undefined *)(iVar5 + 99) = 4;
    *(undefined *)(iVar5 + 0x61) = 0;
    cVar3 = *(char *)(iVar5 + 0x3e);
  }
  if (cVar3 == '\x01') {
    uVar7 = *(undefined4 *)(iVar4 + 0xc);
    uVar8 = *(undefined4 *)(iVar4 + 0x10);
    uVar9 = *(undefined4 *)(iVar4 + 0x14);
    *(undefined4 *)(iVar5 + 0x68) = *(undefined4 *)(iVar4 + 8);
    *(undefined4 *)(iVar5 + 0x6c) = uVar7;
    *(undefined4 *)(iVar5 + 0x70) = uVar8;
    *(undefined4 *)(iVar5 + 0x74) = uVar9;
    if (0x2000 < *(int *)(iVar5 + 0x88)) {
      sVar1 = (&DAT_800104ac)[(*(uint *)(iGp000002e0 + 0xc) & 0x7f) * 0x80];
      sVar2 = (&DAT_800104ac)[(*(ushort *)(iVar6 + 0x1a) & 0x3fff) + 0x1000];
      *(int *)(iVar6 + 8) =
           *(int *)(iVar6 + 8) +
           ((int)(short)(&DAT_800104ac)[*(ushort *)(iVar6 + 0x1a) & 0x3fff] * (int)sVar1 >> 0xe);
      *(int *)(iVar6 + 0x10) = *(int *)(iVar6 + 0x10) + ((int)sVar2 * (int)sVar1 >> 0xe);
    }
    if (*(int *)(iVar5 + 0x88) < 0x200) {
      resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x148));
    }
  }
  return;
}


