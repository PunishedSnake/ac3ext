/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800f4124 */
/* upstream candidate. visible returns 0 / invokes trap */


int overlay_2_o2_text_glyph_800f4124(int param_1)

{
  undefined uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  int iVar9;
  
  iVar3 = DAT_80112e00;
  iVar4 = (int)*(short *)(DAT_80112e00 + 0xa8f0);
  uVar8 = param_1 - (uint)*(byte *)(DAT_80112e00 + 0xa902);
  uVar2 = uVar8 & 0xff;
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (uVar2 == 0x80000000)) {
    trap(0x1800);
  }
  puVar7 = *(uint **)(DAT_80112e00 + 24000);
  uVar6 = (int)(((uint)*(ushort *)(DAT_80112e00 + 0xa8f8) +
                ((int)uVar2 % iVar4) * (uint)*(byte *)(DAT_80112e00 + 0xa900)) * 0x10000) >> 0x10;
  iVar4 = (int)(((uint)*(ushort *)(DAT_80112e00 + 0xa8fa) +
                ((int)uVar2 / iVar4) * (uint)*(byte *)(DAT_80112e00 + 0xa901)) * 0x10000) >> 0x10;
  uVar2 = iVar4 << 8;
  puVar7[3] = uVar6 | uVar2 | (int)*(short *)(DAT_80112e00 + 0xa8ee) << 0x10;
  puVar7[5] = (uVar6 - 1) + (uint)*(byte *)(iVar3 + 0xa900) | uVar2 |
              (int)*(short *)(iVar3 + 0xa8ec) << 0x10;
  iVar4 = iVar4 + -1;
  puVar7[7] = uVar6 | (iVar4 + (uint)*(byte *)(iVar3 + 0xa901)) * 0x100;
  puVar7[9] = (uVar6 - 1) + (uint)*(byte *)(iVar3 + 0xa900) |
              (iVar4 + (uint)*(byte *)(iVar3 + 0xa901)) * 0x100;
  puVar7[1] = (uint)*(uint3 *)(iVar3 + 0xa8cc);
  if (*(char *)(iVar3 + 0xa90b) == '\x01') {
    iVar4 = (int)*(short *)(iVar3 + 0xa910);
    if (iVar4 < *(short *)(iVar3 + 0xa90c)) {
      return 0;
    }
    iVar5 = (int)*(short *)(iVar3 + 0xa90e);
    if (iVar4 < iVar5) {
      iVar4 = ((int)((uint)*(byte *)(iVar3 + 0xa901) * (int)*(short *)(iVar3 + 0xa8f2)) / 2) *
              (iVar5 - iVar4);
      iVar5 = iVar5 - *(short *)(iVar3 + 0xa90c);
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar4 == -0x80000000)) {
        trap(0x1800);
      }
      puVar7[2] = ((int)*(short *)(iVar3 + 0xa8e6) + iVar4 / iVar5) * 0x10000 |
                  (uint)*(ushort *)(iVar3 + 0xa8e4);
      iVar5 = ((int)((uint)*(byte *)(iVar3 + 0xa901) * (int)*(short *)(iVar3 + 0xa8f2)) / 2) *
              ((int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa910));
      iVar4 = (int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa90c);
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      puVar7[4] = ((int)*(short *)(iVar3 + 0xa8e6) + iVar5 / iVar4) * 0x10000 |
                  *(short *)(iVar3 + 0xa8e4) + -1 + (uint)*(byte *)(iVar3 + 0xa900) & 0xffff;
      iVar5 = ((int)((uint)*(byte *)(iVar3 + 0xa901) * (int)*(short *)(iVar3 + 0xa8f2)) / 2) *
              ((int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa910));
      iVar4 = (int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa90c);
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = (*(byte *)(iVar3 + 0xa901) - 1) * (int)*(short *)(iVar3 + 0xa8f2) *
              ((int)*(short *)(iVar3 + 0xa910) - (int)*(short *)(iVar3 + 0xa90c));
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      puVar7[6] = ((int)*(short *)(iVar3 + 0xa8e6) + iVar5 / iVar4 + iVar9 / iVar4) * 0x10000 |
                  (uint)*(ushort *)(iVar3 + 0xa8e4);
      iVar5 = ((int)((uint)*(byte *)(iVar3 + 0xa901) * (int)*(short *)(iVar3 + 0xa8f2)) / 2) *
              ((int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa910));
      iVar4 = (int)*(short *)(iVar3 + 0xa90e) - (int)*(short *)(iVar3 + 0xa90c);
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
        trap(0x1800);
      }
      iVar9 = (*(byte *)(iVar3 + 0xa901) - 1) * (int)*(short *)(iVar3 + 0xa8f2) *
              ((int)*(short *)(iVar3 + 0xa910) - (int)*(short *)(iVar3 + 0xa90c));
      if (iVar4 == 0) {
        trap(0x1c00);
      }
      if ((iVar4 == -1) && (iVar9 == -0x80000000)) {
        trap(0x1800);
      }
      iVar4 = (int)*(short *)(iVar3 + 0xa8e6) + iVar5 / iVar4 + iVar9 / iVar4;
      uVar2 = *(short *)(iVar3 + 0xa8e4) + -1 + (uint)*(byte *)(iVar3 + 0xa900);
      goto LAB_800f45f0;
    }
  }
  puVar7[2] = *(uint *)(iVar3 + 0xa8e4);
  puVar7[4] = (int)*(short *)(iVar3 + 0xa8e6) << 0x10 |
              *(short *)(iVar3 + 0xa8e4) + -1 + (uint)*(byte *)(iVar3 + 0xa900) & 0xffff;
  puVar7[6] = ((int)*(short *)(iVar3 + 0xa8e6) +
              (*(byte *)(iVar3 + 0xa901) - 1) * (int)*(short *)(iVar3 + 0xa8f2)) * 0x10000 |
              (uint)*(ushort *)(iVar3 + 0xa8e4);
  uVar2 = *(short *)(iVar3 + 0xa8e4) + -1 + (uint)*(byte *)(iVar3 + 0xa900);
  iVar4 = (int)*(short *)(iVar3 + 0xa8e6) +
          (*(byte *)(iVar3 + 0xa901) - 1) * (int)*(short *)(iVar3 + 0xa8f2);
LAB_800f45f0:
  puVar7[8] = iVar4 * 0x10000 | uVar2 & 0xffff;
  *(undefined *)((int)puVar7 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)puVar7 + 7) = 0x2c;
  uVar1 = 0x2e;
  if (*(char *)(DAT_80112e00 + 0xa908) == '\0') {
    uVar1 = 0x2c;
  }
  *(undefined *)((int)puVar7 + 7) = uVar1;
  iVar3 = DAT_80112e00;
  *puVar7 = **(uint **)(DAT_80112e00 + 0xa8dc) | 0x9000000;
  **(uint **)(iVar3 + 0xa8dc) = (uint)puVar7 & 0xffffff;
  if (*(char *)(DAT_80112e00 + 0xa903) == '\0') {
    *(ushort *)(DAT_80112e00 + 0xa8e4) =
         *(short *)(DAT_80112e00 + 0xa8e4) + *(byte *)(DAT_80112e00 + 0xa900) + 1;
  }
  else {
    *(ushort *)(DAT_80112e00 + 0xa8e4) =
         *(short *)(DAT_80112e00 + 0xa8e4) +
         (ushort)*(byte *)(*(int *)(DAT_80112e00 + 0xa904) + (uVar8 & 0xff));
  }
  iVar3 = *(int *)(DAT_80112e00 + 24000) + 0x28;
  *(int *)(DAT_80112e00 + 24000) = iVar3;
  return iVar3;
}



/* 800f46e4 */
/* upstream candidate. loop */


void overlay_2_o2_text_sprite_string_800f46e4(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte *pbVar1;
  short *psVar2;
  short *psVar3;
  char cVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  
  func_0x800ac7f8(*(undefined4 *)(DAT_80112e00 + 0xa8c8),0,0,0,0);
  iVar5 = DAT_80112e00;
  iVar7 = 0;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_80112e00 + 0xa8c8) =
       **(uint **)(DAT_80112e00 + 0xa8c8) & 0xff000000 |
       **(uint **)(DAT_80112e00 + 0xa8dc) & 0xffffff;
  **(uint **)(iVar5 + 0xa8dc) =
       **(uint **)(iVar5 + 0xa8dc) & 0xff000000 | *(uint *)(iVar5 + 0xa8c8) & 0xffffff;
  *(int *)(iVar5 + 0xa8c8) = *(int *)(iVar5 + 0xa8c8) + 0xc;
  pcVar6 = param_3;
  if (0 < *(int *)(iVar5 + 0xa8d0)) {
    do {
      iVar5 = DAT_80112e00;
      cVar4 = *pcVar6;
      if (cVar4 == '\n') {
        pbVar1 = (byte *)(DAT_80112e00 + 0xa901);
        psVar2 = (short *)(DAT_80112e00 + 0xa8f2);
        psVar3 = (short *)(DAT_80112e00 + 0xa8e6);
        *(undefined2 *)(DAT_80112e00 + 0xa8e4) = *(undefined2 *)(DAT_80112e00 + 0xa8e8);
        *(ushort *)(iVar5 + 0xa8e6) = *psVar3 + (ushort)*pbVar1 * *psVar2;
      }
      else if (cVar4 == '\t') {
        *(undefined2 *)(DAT_80112e00 + 0xa8e4) = *(undefined2 *)(DAT_80112e00 + 0xa8e8);
      }
      else if (cVar4 == ' ') {
        if (*(char *)(DAT_80112e00 + 0xa903) == '\0') {
          *(ushort *)(DAT_80112e00 + 0xa8e4) =
               *(short *)(DAT_80112e00 + 0xa8e4) + *(byte *)(DAT_80112e00 + 0xa900) + 1;
        }
        else {
          *(ushort *)(DAT_80112e00 + 0xa8e4) =
               *(short *)(DAT_80112e00 + 0xa8e4) + (ushort)*(byte *)(DAT_80112e00 + 0xa90a);
        }
      }
      else {
        overlay_2_o2_text_sprite_glyph_800f3f2c(*pcVar6);
      }
      iVar7 = iVar7 + 1;
      pcVar6 = param_3 + iVar7;
    } while (iVar7 < *(int *)(DAT_80112e00 + 0xa8d0));
  }
  func_0x800ac7f8(*(undefined4 *)(DAT_80112e00 + 0xa8c8),0,0,(int)*(short *)(DAT_80112e00 + 0xa8ec),
                  0);
  iVar5 = DAT_80112e00;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_80112e00 + 0xa8c8) =
       **(uint **)(DAT_80112e00 + 0xa8c8) & 0xff000000 |
       **(uint **)(DAT_80112e00 + 0xa8dc) & 0xffffff;
  **(uint **)(iVar5 + 0xa8dc) =
       **(uint **)(iVar5 + 0xa8dc) & 0xff000000 | *(uint *)(iVar5 + 0xa8c8) & 0xffffff;
  *(int *)(iVar5 + 0xa8c8) = *(int *)(iVar5 + 0xa8c8) + 0xc;
  return;
}



/* 800f4928 */
/* upstream candidate. loop */


void overlay_2_o2_text_string_800f4928(undefined4 param_1,undefined4 param_2,char *param_3)

{
  byte *pbVar1;
  short *psVar2;
  short *psVar3;
  char cVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  
  iVar7 = 0;
  pcVar6 = param_3;
  if (0 < *(int *)(DAT_80112e00 + 0xa8d0)) {
    do {
      iVar5 = DAT_80112e00;
      cVar4 = *pcVar6;
      if (cVar4 == '\n') {
        pbVar1 = (byte *)(DAT_80112e00 + 0xa901);
        psVar2 = (short *)(DAT_80112e00 + 0xa8f2);
        psVar3 = (short *)(DAT_80112e00 + 0xa8e6);
        *(undefined2 *)(DAT_80112e00 + 0xa8e4) = *(undefined2 *)(DAT_80112e00 + 0xa8e8);
        *(ushort *)(iVar5 + 0xa8e6) = *psVar3 + (ushort)*pbVar1 * *psVar2;
      }
      else if (cVar4 == '\t') {
        *(undefined2 *)(DAT_80112e00 + 0xa8e4) = *(undefined2 *)(DAT_80112e00 + 0xa8e8);
      }
      else if (cVar4 == ' ') {
        if (*(char *)(DAT_80112e00 + 0xa903) == '\0') {
          *(ushort *)(DAT_80112e00 + 0xa8e4) =
               *(short *)(DAT_80112e00 + 0xa8e4) + *(byte *)(DAT_80112e00 + 0xa900) + 1;
        }
        else {
          *(ushort *)(DAT_80112e00 + 0xa8e4) =
               *(short *)(DAT_80112e00 + 0xa8e4) + (ushort)*(byte *)(DAT_80112e00 + 0xa90a);
        }
      }
      else {
        overlay_2_o2_text_glyph_800f4124(*pcVar6);
      }
      iVar7 = iVar7 + 1;
      pcVar6 = param_3 + iVar7;
    } while (iVar7 < *(int *)(DAT_80112e00 + 0xa8d0));
  }
  return;
}



/* 800f4a78 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_sprite_label_800f4a78(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_80112e00;
  uVar3 = func_0x800adef8();
  iVar2 = DAT_80112e00;
  *(undefined4 *)(iVar1 + 0xa8d0) = uVar3;
  overlay_2_o2_text_sprite_string_800f46e4((int)*(short *)(iVar2 + 0xa8e4),(int)*(short *)(iVar2 + 0xa8e6),param_1);
  return;
}



/* 800f4ae0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_text_printf_800f4ae0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short *psVar1;
  short *psVar2;
  undefined4 uVar3;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  undefined auStack_208 [512];
  
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  uVar3 = func_0x8002877c(auStack_208,param_1,&local_res4);
  psVar1 = (short *)(DAT_80112e00 + 0xa8e4);
  psVar2 = (short *)(DAT_80112e00 + 0xa8e6);
  *(undefined4 *)(DAT_80112e00 + 0xa8d0) = uVar3;
  overlay_2_o2_text_string_800f4928((int)*psVar1,(int)*psVar2,auStack_208);
  return;
}



/* 800f4af0 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800f4af0(undefined4 param_1)

{
  short *psVar1;
  short *psVar2;
  undefined4 uVar3;
  undefined auStackX_4 [12];
  undefined auStack_208 [512];
  
  uVar3 = func_0x8002877c(auStack_208,param_1,auStackX_4);
  psVar1 = (short *)(DAT_80112e00 + 0xa8e4);
  psVar2 = (short *)(DAT_80112e00 + 0xa8e6);
  *(undefined4 *)(DAT_80112e00 + 0xa8d0) = uVar3;
  overlay_2_o2_text_string_800f4928((int)*psVar1,(int)*psVar2,auStack_208);
  return;
}



/* 800f4b40 */
/* upstream candidate. loop */


void overlay_2_o2_text_printf_zero_800f4b40(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  char acStack_208 [512];
  
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  iVar1 = func_0x8002877c(acStack_208,param_1,&local_res4);
  iVar3 = 0;
  *(int *)(DAT_80112e00 + 0xa8d0) = iVar1;
  if (0 < iVar1) {
    pcVar2 = acStack_208;
    do {
      if (*pcVar2 == ' ') {
        *pcVar2 = '0';
      }
      iVar3 = iVar3 + 1;
      pcVar2 = acStack_208 + iVar3;
    } while (iVar3 < *(int *)(DAT_80112e00 + 0xa8d0));
  }
  overlay_2_o2_text_string_800f4928((int)*(short *)(DAT_80112e00 + 0xa8e4),(int)*(short *)(DAT_80112e00 + 0xa8e6),
               acStack_208);
  return;
}



/* 800f4b50 */
/* unresolved. loop */


void overlay_2_entry_800f4b50(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined auStackX_4 [12];
  char local_208 [512];
  
  iVar1 = func_0x8002877c(local_208,param_1,auStackX_4);
  iVar3 = 0;
  *(int *)(DAT_80112e00 + 0xa8d0) = iVar1;
  if (0 < iVar1) {
    pcVar2 = local_208;
    do {
      if (*pcVar2 == ' ') {
        *pcVar2 = '0';
      }
      iVar3 = iVar3 + 1;
      pcVar2 = local_208 + iVar3;
    } while (iVar3 < *(int *)(DAT_80112e00 + 0xa8d0));
  }
  overlay_2_o2_text_string_800f4928((int)*(short *)(DAT_80112e00 + 0xa8e4),(int)*(short *)(DAT_80112e00 + 0xa8e6),
               local_208);
  return;
}



/* 800f4c04 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_sequence_map_800f4c04(uint *param_1)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  uint *puVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  uint *puVar9;
  
  iVar3 = (int)*(short *)(DAT_80112e04 + 2);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 3;
  }
  iVar3 = DAT_80112e08 + (iVar3 >> 2) * 2;
  bVar1 = *(byte *)(iVar3 + 0xc);
  puVar9 = param_1 + 10;
  sVar7 = 0x54 - (ushort)bVar1;
  sVar8 = 0x154 - (ushort)bVar1;
  bVar1 = *(byte *)(iVar3 + 0xd);
  *(undefined *)((int)param_1 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_1 + 7) = 0x2c;
  *(undefined *)(param_1 + 3) = 0;
  *(undefined *)((int)param_1 + 0xd) = 0;
  *(undefined *)(param_1 + 5) = 0x80;
  *(undefined *)((int)param_1 + 0x15) = 0;
  *(undefined *)(param_1 + 7) = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x1d) = 0x40;
  *(undefined *)(param_1 + 9) = 0x80;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x25) = 0x40;
  *(undefined *)(param_1 + 1) = 0x80;
  *(undefined *)((int)param_1 + 5) = 0x80;
  *(undefined *)((int)param_1 + 6) = 0x80;
  iVar3 = DAT_80112dc4;
  *(undefined2 *)((int)param_1 + 0x16) = 0x1f;
  *(undefined2 *)((int)param_1 + 0xe) = 0x603c;
  *(short *)(param_1 + 2) = sVar7;
  *(short *)(param_1 + 4) = sVar8;
  *(short *)(param_1 + 6) = sVar7;
  *(short *)(param_1 + 8) = sVar8;
  sVar5 = 0xff - (ushort)bVar1;
  sVar2 = sVar5 * -2 + 0xbe;
  sVar6 = sVar5 * -2 + 0x1be;
  *(short *)((int)param_1 + 10) = sVar2;
  *(short *)((int)param_1 + 0x12) = sVar2;
  *(short *)((int)param_1 + 0x1a) = sVar6;
  *(short *)((int)param_1 + 0x22) = sVar6;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | **(uint **)(iVar3 + 8) & 0xffffff;
  puVar4 = *(uint **)(iVar3 + 8);
  *puVar4 = *puVar4 & 0xff000000 | (uint)param_1 & 0xffffff;
  *(undefined *)((int)param_1 + 0x2b) = 9;
                    /* Possible PsyQ macro: setPolyFT4() */
  *(undefined *)((int)param_1 + 0x2f) = 0x2c;
  *(undefined *)(param_1 + 0xd) = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x35) = 0x40;
  *(undefined *)(param_1 + 0xf) = 0x80;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)((int)param_1 + 0x3d) = 0x40;
  *(undefined *)(param_1 + 0x11) = 0;
  *(undefined *)((int)param_1 + 0x45) = 0x80;
  *(undefined *)(param_1 + 0x13) = 0x80;
  *(undefined *)((int)param_1 + 0x4d) = 0x80;
  *(undefined *)(param_1 + 0xb) = 0x80;
  *(undefined *)((int)param_1 + 0x2d) = 0x80;
  *(undefined *)((int)param_1 + 0x2e) = 0x80;
  iVar3 = DAT_80112dc4;
  sVar2 = sVar5 * -2 + 0x2be;
  *(undefined2 *)((int)param_1 + 0x3e) = 0x1f;
  *(undefined2 *)((int)param_1 + 0x36) = 0x603c;
  *(short *)(param_1 + 0xc) = sVar7;
  *(short *)((int)param_1 + 0x32) = sVar6;
  *(short *)(param_1 + 0xe) = sVar8;
  *(short *)((int)param_1 + 0x3a) = sVar6;
  *(short *)(param_1 + 0x10) = sVar7;
  *(short *)((int)param_1 + 0x42) = sVar2;
  *(short *)(param_1 + 0x12) = sVar8;
  *(short *)((int)param_1 + 0x4a) = sVar2;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar9 = *puVar9 & 0xff000000 | **(uint **)(iVar3 + 8) & 0xffffff;
  puVar4 = *(uint **)(iVar3 + 8);
  *puVar4 = *puVar4 & 0xff000000 | (uint)puVar9 & 0xffffff;
  return param_1 + 0x14;
}



/* 800f4df0 */
/* upstream candidate. loop */


uint * overlay_2_o2_sequence_trace_800f4df0(uint *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  char cVar13;
  char cVar14;
  uint *puVar15;
  
  iVar8 = (int)*(short *)(DAT_80112e04 + 2);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 3;
  }
  iVar8 = DAT_80112e08 + (iVar8 >> 2) * 2;
  bVar1 = *(byte *)(iVar8 + 0xc);
  iVar12 = 0;
  bVar2 = *(byte *)(iVar8 + 0xd);
  cVar14 = '\x02';
  cVar13 = -0x80;
  puVar10 = param_1 + -5;
  do {
    iVar8 = (int)*(short *)(DAT_80112e04 + 2);
    if (iVar8 < 0) {
      iVar8 = iVar8 + 3;
    }
    iVar8 = (iVar8 >> 2) - iVar12;
    puVar11 = puVar10;
    puVar15 = param_1;
    if (0 < iVar8) {
      if (iVar8 < *(short *)(DAT_80112e08 + 8)) {
        iVar9 = DAT_80112e08 + iVar8 * 2;
        bVar3 = *(byte *)(iVar9 + 0xc);
        bVar4 = *(byte *)(iVar9 + 0xd);
        iVar8 = DAT_80112e08 + (iVar8 + -1) * 2;
        bVar5 = *(byte *)(iVar8 + 0xc);
        puVar11 = puVar10 + 5;
        cVar7 = -0x80 - cVar14;
        bVar6 = *(byte *)(iVar8 + 0xd);
        *(undefined *)((int)puVar10 + 0x17) = 4;
        *(undefined *)((int)puVar10 + 0x1b) = 0x52;
        *(char *)(puVar10 + 6) = cVar13;
        *(char *)((int)puVar10 + 0x19) = cVar13;
        *(char *)((int)puVar10 + 0x1a) = cVar13;
        *(char *)(puVar10 + 8) = cVar7;
        *(char *)((int)puVar10 + 0x21) = cVar7;
        *(char *)((int)puVar10 + 0x22) = cVar7;
        iVar8 = DAT_80112dc4;
        *(ushort *)(puVar10 + 7) = ((ushort)bVar3 - (ushort)bVar1) + 0x53;
        *(ushort *)((int)puVar10 + 0x1e) = ((ushort)bVar2 - (ushort)bVar4) * 2 + 0xc0;
        *(ushort *)(puVar10 + 9) = ((ushort)bVar5 - (ushort)bVar1) + 0x53;
        *(ushort *)((int)puVar10 + 0x26) = ((ushort)bVar2 - (ushort)bVar6) * 2 + 0xc0;
        *puVar11 = *puVar11 & 0xff000000 | **(uint **)(iVar8 + 8) & 0xffffff;
        puVar10 = *(uint **)(iVar8 + 8);
        puVar15 = param_1 + 5;
        *puVar10 = *puVar10 & 0xff000000 | (uint)param_1 & 0xffffff;
      }
    }
    cVar14 = cVar14 + '\x02';
    iVar12 = iVar12 + 1;
    cVar13 = cVar13 + -2;
    puVar10 = puVar11;
    param_1 = puVar15;
  } while (iVar12 < 0x28);
  func_0x800ac7f8(puVar15,0,0,0x20,0);
  iVar8 = DAT_80112dc4;
  *puVar15 = *puVar15 & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar8 + 8) = **(uint **)(iVar8 + 8) & 0xff000000 | (uint)puVar15 & 0xffffff;
  return puVar15 + 3;
}



/* 800f4df8 */
/* unresolved. loop */


uint * overlay_2_entry_800f4df8(uint *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  int in_v0;
  char cVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  char cVar13;
  char cVar14;
  uint *puVar15;
  
  iVar8 = (int)*(short *)(in_v0 + 2);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 3;
  }
  iVar8 = DAT_80112e08 + (iVar8 >> 2) * 2;
  bVar1 = *(byte *)(iVar8 + 0xc);
  iVar12 = 0;
  bVar2 = *(byte *)(iVar8 + 0xd);
  cVar14 = '\x02';
  cVar13 = -0x80;
  puVar10 = param_1 + -5;
  do {
    iVar8 = (int)*(short *)(DAT_80112e04 + 2);
    if (iVar8 < 0) {
      iVar8 = iVar8 + 3;
    }
    iVar8 = (iVar8 >> 2) - iVar12;
    puVar11 = puVar10;
    puVar15 = param_1;
    if (0 < iVar8) {
      if (iVar8 < *(short *)(DAT_80112e08 + 8)) {
        iVar9 = DAT_80112e08 + iVar8 * 2;
        bVar3 = *(byte *)(iVar9 + 0xc);
        bVar4 = *(byte *)(iVar9 + 0xd);
        iVar8 = DAT_80112e08 + (iVar8 + -1) * 2;
        bVar5 = *(byte *)(iVar8 + 0xc);
        puVar11 = puVar10 + 5;
        cVar7 = -0x80 - cVar14;
        bVar6 = *(byte *)(iVar8 + 0xd);
        *(undefined *)((int)puVar10 + 0x17) = 4;
                    /* Possible PsyQ macro: setLineG2() + setSemiTrans(lineG2, 1) */
        *(undefined *)((int)puVar10 + 0x1b) = 0x52;
        *(char *)(puVar10 + 6) = cVar13;
        *(char *)((int)puVar10 + 0x19) = cVar13;
        *(char *)((int)puVar10 + 0x1a) = cVar13;
        *(char *)(puVar10 + 8) = cVar7;
        *(char *)((int)puVar10 + 0x21) = cVar7;
        *(char *)((int)puVar10 + 0x22) = cVar7;
        iVar8 = DAT_80112dc4;
        *(ushort *)(puVar10 + 7) = ((ushort)bVar3 - (ushort)bVar1) + 0x53;
        *(ushort *)((int)puVar10 + 0x1e) = ((ushort)bVar2 - (ushort)bVar4) * 2 + 0xc0;
        *(ushort *)(puVar10 + 9) = ((ushort)bVar5 - (ushort)bVar1) + 0x53;
        *(ushort *)((int)puVar10 + 0x26) = ((ushort)bVar2 - (ushort)bVar6) * 2 + 0xc0;
                    /* Probable PsyQ macro: addPrim(). */
        *puVar11 = *puVar11 & 0xff000000 | **(uint **)(iVar8 + 8) & 0xffffff;
        puVar10 = *(uint **)(iVar8 + 8);
        puVar15 = param_1 + 5;
        *puVar10 = *puVar10 & 0xff000000 | (uint)param_1 & 0xffffff;
      }
    }
    cVar14 = cVar14 + '\x02';
    iVar12 = iVar12 + 1;
    cVar13 = cVar13 + -2;
    puVar10 = puVar11;
    param_1 = puVar15;
  } while (iVar12 < 0x28);
  func_0x800ac7f8(puVar15,0,0,0x20,0);
  iVar8 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar15 = *puVar15 & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar8 + 8) = **(uint **)(iVar8 + 8) & 0xff000000 | (uint)puVar15 & 0xffffff;
  return puVar15 + 3;
}



/* 800f5018 */
/* upstream candidate. loop / visible returns 1 */


undefined4 overlay_2_o2_sequence_events_800f5018(void)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  
  uVar2 = 0;
  if (*(byte *)(DAT_80112e04 + 1) < *(byte *)(DAT_80112e08 + 10)) {
    pbVar7 = (byte *)(DAT_80112e08 + (uint)*(byte *)(DAT_80112e04 + 1) * 8 + 0x390);
    pbVar4 = (byte *)(DAT_80112e04 + (uint)*(byte *)(DAT_80112e04 + 1) * 4 + 0x10);
    iVar6 = 1;
    if (0x2f < *pbVar7) {
      iVar6 = (uint)(*pbVar7 - 0x70 < 5) << 1;
    }
    uVar2 = 1;
    if (*(short *)(pbVar7 + 2) <= *(short *)(DAT_80112e04 + 2)) {
      do {
        if (*(byte *)(DAT_80112e08 + 10) <= *(byte *)(DAT_80112e04 + 1)) {
          return 1;
        }
        pbVar4[3] = 1;
        *pbVar4 = pbVar7[4];
        pbVar4[1] = pbVar7[5];
        pbVar4[2] = pbVar7[1];
        *(char *)(DAT_80112e04 + 1) = *(char *)(DAT_80112e04 + 1) + '\x01';
        bVar1 = false;
        if (iVar6 == 1) {
          iVar6 = 0;
          if (*(byte *)(DAT_80112e04 + 0x3d0) != 0) {
            iVar5 = DAT_80112e04;
            do {
              if (*(byte *)(iVar5 + 0x138) == *pbVar7) {
                bVar1 = true;
                *(char *)(iVar5 + 0x139) = *(char *)(iVar5 + 0x139) + '\x01';
                break;
              }
              iVar6 = iVar6 + 1;
              iVar5 = iVar5 + 0x2c;
            } while (iVar6 < (int)(uint)*(byte *)(DAT_80112e04 + 0x3d0));
          }
          if (!bVar1) {
            iVar6 = iVar6 * 0x2c;
            *(byte *)(DAT_80112e04 + iVar6 + 0x138) = *pbVar7;
            func_0x800adea8(DAT_80112e04 + iVar6 + 0x110,(&PTR_DAT_8010e560)[*pbVar7]);
            *(undefined *)(DAT_80112e04 + iVar6 + 0x139) = 1;
            *(char *)(DAT_80112e04 + 0x3d0) = *(char *)(DAT_80112e04 + 0x3d0) + '\x01';
          }
          uVar2 = 0x2e;
LAB_800f52ec:
          func_0x8002db4c(uVar2);
        }
        else if (iVar6 == 2) {
          iVar6 = 0;
          if (*(byte *)(DAT_80112e04 + 0x3d1) != 0) {
            iVar5 = DAT_80112e04;
            do {
              if (*(byte *)(iVar5 + 0x298) == *pbVar7) {
                bVar1 = true;
                *(char *)(iVar5 + 0x299) = *(char *)(iVar5 + 0x299) + '\x01';
                break;
              }
              iVar6 = iVar6 + 1;
              iVar5 = iVar5 + 0x2c;
            } while (iVar6 < (int)(uint)*(byte *)(DAT_80112e04 + 0x3d1));
          }
          if (!bVar1) {
            iVar6 = iVar6 * 0x2c;
            *(byte *)(DAT_80112e04 + iVar6 + 0x298) = *pbVar7;
            func_0x800adea8(DAT_80112e04 + iVar6 + 0x270,(&PTR_s_AIR_TGT_8010e620)[*pbVar7 - 0x70]);
            *(undefined *)(DAT_80112e04 + iVar6 + 0x299) = 1;
            *(char *)(DAT_80112e04 + 0x3d1) = *(char *)(DAT_80112e04 + 0x3d1) + '\x01';
          }
          uVar2 = 0x2f;
          goto LAB_800f52ec;
        }
        uVar3 = (uint)*(byte *)(DAT_80112e04 + 1);
        if (uVar3 == *(byte *)(DAT_80112e08 + 10)) break;
        pbVar7 = (byte *)(DAT_80112e08 + uVar3 * 8 + 0x390);
        pbVar4 = (byte *)(DAT_80112e04 + uVar3 * 4 + 0x10);
        iVar6 = 1;
        if (0x2f < *pbVar7) {
          iVar6 = (uint)(*pbVar7 - 0x70 < 5) << 1;
        }
      } while (*(short *)(pbVar7 + 2) <= *(short *)(DAT_80112e04 + 2));
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* 800f5028 */
/* unresolved. loop / visible returns 1 */


undefined4 overlay_2_entry_800f5028(int param_1,int param_2)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  
  uVar2 = 0;
  if (*(byte *)(param_1 + 1) < *(byte *)(param_2 + 10)) {
    pbVar7 = (byte *)(param_2 + (uint)*(byte *)(param_1 + 1) * 8 + 0x390);
    pbVar4 = (byte *)(param_1 + (uint)*(byte *)(param_1 + 1) * 4 + 0x10);
    iVar6 = 1;
    if (0x2f < *pbVar7) {
      iVar6 = (uint)(*pbVar7 - 0x70 < 5) << 1;
    }
    uVar2 = 1;
    if (*(short *)(pbVar7 + 2) <= *(short *)(DAT_80112e04 + 2)) {
      do {
        if (*(byte *)(DAT_80112e08 + 10) <= *(byte *)(DAT_80112e04 + 1)) {
          return 1;
        }
        pbVar4[3] = 1;
        *pbVar4 = pbVar7[4];
        pbVar4[1] = pbVar7[5];
        pbVar4[2] = pbVar7[1];
        *(char *)(DAT_80112e04 + 1) = *(char *)(DAT_80112e04 + 1) + '\x01';
        bVar1 = false;
        if (iVar6 == 1) {
          iVar6 = 0;
          if (*(byte *)(DAT_80112e04 + 0x3d0) != 0) {
            iVar5 = DAT_80112e04;
            do {
              if (*(byte *)(iVar5 + 0x138) == *pbVar7) {
                bVar1 = true;
                *(char *)(iVar5 + 0x139) = *(char *)(iVar5 + 0x139) + '\x01';
                break;
              }
              iVar6 = iVar6 + 1;
              iVar5 = iVar5 + 0x2c;
            } while (iVar6 < (int)(uint)*(byte *)(DAT_80112e04 + 0x3d0));
          }
          if (!bVar1) {
            iVar6 = iVar6 * 0x2c;
            *(byte *)(DAT_80112e04 + iVar6 + 0x138) = *pbVar7;
            func_0x800adea8(DAT_80112e04 + iVar6 + 0x110,(&PTR_DAT_8010e560)[*pbVar7]);
            *(undefined *)(DAT_80112e04 + iVar6 + 0x139) = 1;
            *(char *)(DAT_80112e04 + 0x3d0) = *(char *)(DAT_80112e04 + 0x3d0) + '\x01';
          }
          uVar2 = 0x2e;
LAB_800f52ec:
          func_0x8002db4c(uVar2);
        }
        else if (iVar6 == 2) {
          iVar6 = 0;
          if (*(byte *)(DAT_80112e04 + 0x3d1) != 0) {
            iVar5 = DAT_80112e04;
            do {
              if (*(byte *)(iVar5 + 0x298) == *pbVar7) {
                bVar1 = true;
                *(char *)(iVar5 + 0x299) = *(char *)(iVar5 + 0x299) + '\x01';
                break;
              }
              iVar6 = iVar6 + 1;
              iVar5 = iVar5 + 0x2c;
            } while (iVar6 < (int)(uint)*(byte *)(DAT_80112e04 + 0x3d1));
          }
          if (!bVar1) {
            iVar6 = iVar6 * 0x2c;
            *(byte *)(DAT_80112e04 + iVar6 + 0x298) = *pbVar7;
            func_0x800adea8(DAT_80112e04 + iVar6 + 0x270,(&PTR_s_AIR_TGT_8010e620)[*pbVar7 - 0x70]);
            *(undefined *)(DAT_80112e04 + iVar6 + 0x299) = 1;
            *(char *)(DAT_80112e04 + 0x3d1) = *(char *)(DAT_80112e04 + 0x3d1) + '\x01';
          }
          uVar2 = 0x2f;
          goto LAB_800f52ec;
        }
        uVar3 = (uint)*(byte *)(DAT_80112e04 + 1);
        if (uVar3 == *(byte *)(DAT_80112e08 + 10)) break;
        pbVar7 = (byte *)(DAT_80112e08 + uVar3 * 8 + 0x390);
        pbVar4 = (byte *)(DAT_80112e04 + uVar3 * 4 + 0x10);
        iVar6 = 1;
        if (0x2f < *pbVar7) {
          iVar6 = (uint)(*pbVar7 - 0x70 < 5) << 1;
        }
      } while (*(short *)(pbVar7 + 2) <= *(short *)(DAT_80112e04 + 2));
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* 800f5388 */
/* upstream candidate. loop / visible returns param_1 */


undefined4 overlay_2_o2_sequence_markers_800f5388(undefined4 param_1)

{
  undefined4 uVar1;
  byte bVar2;
  int iVar3;
  short sVar4;
  byte *pbVar5;
  short sVar6;
  short sVar7;
  short local_58;
  short local_56;
  short local_54;
  short local_52;
  byte local_50;
  byte local_4f;
  byte local_4e;
  undefined local_4d;
  undefined local_48;
  undefined local_47;
  undefined local_46;
  undefined local_45;
  undefined2 local_44;
  undefined2 local_42;
  int local_40;
  ushort local_38;
  int local_30;
  undefined *local_2c;
  
  iVar3 = (int)*(short *)(DAT_80112e04 + 2);
  if (iVar3 < 0) {
    iVar3 = iVar3 + 3;
  }
  iVar3 = DAT_80112e08 + (iVar3 >> 2) * 2;
  local_38 = (ushort)*(byte *)(iVar3 + 0xc);
  local_2c = &local_48;
  local_40 = 0;
  local_30 = 0xff - (0xff - (uint)*(byte *)(iVar3 + 0xd));
  do {
    pbVar5 = (byte *)(DAT_80112e04 + local_40 * 4 + 0x10);
    if (pbVar5[3] == 0) {
      return param_1;
    }
    local_48 = 0;
    local_47 = 0;
    local_46 = 0;
    local_45 = 0;
    local_44 = 0;
    local_42 = 0;
    sVar7 = *pbVar5 - local_38;
    sVar4 = ((short)local_30 - (ushort)pbVar5[1]) * 2;
    uVar1 = overlay_2_o2_draw_mode_packet_800f6cbc(local_2c,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
    if (pbVar5[2] == 0) {
      local_50 = -1;
      local_4f = -1;
      local_4e = -1;
    }
    if (pbVar5[2] == 1) {
      local_50 = '\0';
      local_4f = '\0';
      local_4e = -1;
    }
    bVar2 = pbVar5[2];
    if (bVar2 == 2) {
      local_50 = '\0';
      local_4f = '\0';
      local_4e = '\0';
      bVar2 = pbVar5[2];
    }
    if (bVar2 == 3) {
      local_50 = -1;
      local_4f = -1;
      local_4e = '\0';
    }
    if (pbVar5[2] == 4) {
      local_50 = -1;
      local_4f = '\0';
      local_4e = '\0';
    }
    sVar6 = sVar4 + 0xb8;
    local_4d = 1;
    sVar4 = sVar4 + 200;
    local_40 = local_40 + 1;
    local_58 = sVar7 + 0x50;
    local_56 = sVar6;
    local_54 = sVar7 + 0x58;
    local_52 = sVar4;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_58 = sVar7 + 0x4e;
    local_54 = sVar7 + 0x56;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_50 = local_50 << 1;
    local_4f = local_4f << 1;
    local_4e = local_4e << 1;
    local_58 = sVar7 + 0x4f;
    local_54 = sVar7 + 0x57;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_4d = 1;
    local_50 = local_50 >> 1;
    local_4f = local_4f >> 1;
    local_4e = local_4e >> 1;
    local_58 = sVar7 + 0x50;
    local_56 = sVar4;
    local_54 = sVar7 + 0x58;
    local_52 = sVar6;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_58 = sVar7 + 0x4e;
    local_54 = sVar7 + 0x56;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_4d = 1;
    local_50 = local_50 << 1;
    local_4f = local_4f << 1;
    local_4e = local_4e << 1;
    local_58 = sVar7 + 0x4f;
    local_54 = sVar7 + 0x57;
    uVar1 = overlay_2_o2_line_flat_800f6da4(&local_58,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_45 = 0;
    param_1 = overlay_2_o2_draw_mode_packet_800f6cbc(local_2c,uVar1,*(undefined4 *)(DAT_80112dc4 + 8));
  } while (local_40 < 0x40);
  return param_1;
}



/* 800f56d8 */
/* upstream candidate. loop */


void overlay_2_o2_sequence_labels_800f56d8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = 0;
  iVar6 = 0x3b;
  iVar5 = 0x110;
  iVar4 = 0x36;
  iVar2 = 0;
  do {
    if (*(char *)(DAT_80112e04 + iVar2 + 0x139) == '\0') break;
    overlay_2_o2_text_at_800f33a8(0xb2,iVar4);
    iVar4 = iVar4 + 0x16;
    iVar3 = iVar3 + 1;
    overlay_2_o2_text_printf_800f4ae0(DAT_80112e04 + iVar5);
    overlay_2_o2_text_at_800f33a8(0x10e,iVar6);
    iVar6 = iVar6 + 0x16;
    iVar5 = iVar5 + 0x2c;
    iVar1 = DAT_80112e04 + iVar2;
    iVar2 = iVar2 + 0x2c;
    overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd14c,*(undefined *)(iVar1 + 0x139));
  } while (iVar3 < 8);
  iVar3 = 0;
  iVar6 = 0xdf;
  iVar5 = 0x270;
  iVar4 = 0xd8;
  iVar2 = 0;
  do {
    if (*(char *)(DAT_80112e04 + iVar2 + 0x299) == '\0') {
      return;
    }
    overlay_2_o2_text_at_800f33a8(0xb2,iVar4);
    iVar4 = iVar4 + 0x16;
    iVar3 = iVar3 + 1;
    overlay_2_o2_text_printf_800f4ae0(DAT_80112e04 + iVar5);
    overlay_2_o2_text_at_800f33a8(0x10e,iVar6);
    iVar6 = iVar6 + 0x16;
    iVar5 = iVar5 + 0x2c;
    iVar1 = DAT_80112e04 + iVar2;
    iVar2 = iVar2 + 0x2c;
    overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd14c,*(undefined *)(iVar1 + 0x299));
  } while (iVar3 < 8);
  return;
}



/* 800f5834 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_sequence_clock_draw_800f5834(void)

{
  int iVar1;
  uint uVar2;
  
  if (*DAT_80112e04 == '\0') {
    uVar2 = 0;
  }
  else if ((int)*(short *)(DAT_80112e04 + 2) < (int)(*(ushort *)(_DAT_800bce60 + 0x3ba) / 0x1e)) {
    iVar1 = func_0x800add48();
    uVar2 = iVar1 % 0x1e + 0x1e;
  }
  else {
    uVar2 = (((uint)*(ushort *)(_DAT_800bce60 + 0x3ba) % 0x1e) * 100) / 0x1e;
  }
  overlay_2_o2_text_at_800f33a8(0x1e,0x153);
  overlay_2_o2_text_printf_zero_800f4b40(s__2d__2d__2d_800cd154,
               ((((int)*(short *)(DAT_80112e04 + 2) / 0x3c) * 0x10000 >> 0x10) % 0x3c) * 0x10000 >>
               0x10,((int)*(short *)(DAT_80112e04 + 2) % 0x3c) * 0x10000 >> 0x10,uVar2 & 0xff);
  return;
}



/* 800f5844 */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800f5844(char *param_1)

{
  int in_v0;
  int iVar1;
  uint uVar2;
  
  if (*param_1 == '\0') {
    uVar2 = 0;
  }
  else if ((int)*(short *)(param_1 + 2) < (int)(*(ushort *)(in_v0 + 0x3ba) / 0x1e)) {
    iVar1 = func_0x800add48();
    uVar2 = iVar1 % 0x1e + 0x1e;
  }
  else {
    uVar2 = (((uint)*(ushort *)(in_v0 + 0x3ba) % 0x1e) * 100) / 0x1e;
  }
  overlay_2_o2_text_at_800f33a8(0x1e,0x153);
  overlay_2_o2_text_printf_zero_800f4b40(s__2d__2d__2d_800cd154,
               ((((int)*(short *)(DAT_80112e04 + 2) / 0x3c) * 0x10000 >> 0x10) % 0x3c) * 0x10000 >>
               0x10,((int)*(short *)(DAT_80112e04 + 2) % 0x3c) * 0x10000 >> 0x10,uVar2 & 0xff);
  return;
}



/* 800f59b4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_sequence_tick_800f59b4(void)

{
  byte bVar1;
  short sVar2;
  byte *pbVar3;
  
  pbVar3 = DAT_80112e04;
  sVar2 = *(short *)(DAT_80112e04 + 0x3d4);
  bVar1 = *DAT_80112e04;
  *(short *)(DAT_80112e04 + 0x3d4) = sVar2 + 1;
  if (*(short *)(&DAT_8010e634 + (uint)bVar1 * 2) <= (short)(sVar2 + 1)) {
    if (bVar1 == 0) {
      *pbVar3 = bVar1 + 1;
    }
    else {
      pbVar3[0x3d2] = 1;
    }
    *(undefined2 *)(DAT_80112e04 + 0x3d4) = 0;
  }
  return;
}



/* 800f5a24 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int overlay_2_o2_sequence_seconds_800f5a24(void)

{
  ushort uVar1;
  
  if ((*DAT_80112e04 != '\0') &&
     (uVar1 = *(ushort *)(DAT_80112e04 + 2),
     (int)*(short *)(DAT_80112e04 + 2) < (int)(*(ushort *)(_DAT_800bce60 + 0x3ba) / 0x1e))) {
    *(short *)(DAT_80112e04 + 2) = (short)(uVar1 + 1);
    return uVar1 + 1;
  }
  return 0;
}



/* 800f5a88 */
/* upstream candidate. body: FUN_800f33a8(10,0x14a); FUN_800f4ae0(s_RMODE____d_800cd160,*DAT_80112e04); return; */


void overlay_2_o2_sequence_stage_label_800f5a88(void)

{
  overlay_2_o2_text_at_800f33a8(10,0x14a);
  overlay_2_o2_text_printf_800f4ae0(s_RMODE____d_800cd160,*DAT_80112e04);
  return;
}



/* 800f5ac4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_sequence_reset_800f5ac4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  DAT_80112e08 = _DAT_800bce60 + 0x3b8;
  do {
    iVar1 = iVar2 * 4;
    iVar2 = iVar2 + 1;
    *(undefined *)(DAT_80112e04 + iVar1 + 0x13) = 0;
  } while (iVar2 < 0x40);
  return;
}



/* 800f5b04 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_campaign_milestones_800f5b04(int param_1)

{
  undefined4 uVar1;
  
  if (((*(short *)(_DAT_800bce60 + 0x954) == 1) &&
      ((((*(char *)(_DAT_800bce60 + 0xc3e) != '\0' || (*(char *)(_DAT_800bce60 + 0xc7a) != '\0')) ||
        (*(char *)(_DAT_800bce60 + 0xcb6) != '\0')) ||
       ((*(char *)(_DAT_800bce60 + 0xcf2) != '\0' || (param_1 == 0x22)))))) &&
     ((((((*(char *)(_DAT_800bce60 + 0xc43) != '\0' ||
          ((*(char *)(_DAT_800bce60 + 0xc7f) != '\0' || (*(char *)(_DAT_800bce60 + 0xcbb) != '\0')))
          ) || (*(char *)(_DAT_800bce60 + 0xcf7) != '\0')) || (param_1 == 0x27)) &&
       ((((*(char *)(_DAT_800bce60 + 0xc2e) != '\0' || (*(char *)(_DAT_800bce60 + 0xc6a) != '\0'))
         || (*(char *)(_DAT_800bce60 + 0xca6) != '\0')) ||
        ((*(char *)(_DAT_800bce60 + 0xce2) != '\0' || (param_1 == 0x12)))))) &&
      (((*(char *)(_DAT_800bce60 + 0xc51) != '\0' ||
        ((*(char *)(_DAT_800bce60 + 0xc8d) != '\0' || (*(char *)(_DAT_800bce60 + 0xcc9) != '\0'))))
       || ((*(char *)(_DAT_800bce60 + 0xd05) != '\0' || (param_1 == 0x35)))))))) {
    uVar1 = 1;
    if ((((*(char *)(_DAT_800bce60 + 0xc4c) == '\0') &&
         (uVar1 = 1, *(char *)(_DAT_800bce60 + 0xc88) == '\0')) &&
        (uVar1 = 1, *(char *)(_DAT_800bce60 + 0xcc4) == '\0')) &&
       ((uVar1 = 1, *(char *)(_DAT_800bce60 + 0xd00) == '\0' && (uVar1 = 0, param_1 == 0x30)))) {
      uVar1 = 1;
    }
    return uVar1;
  }
  return 0;
}



/* 800f5ca4 */
/* upstream candidate. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_mission_result_store_800f5ca4(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  int iVar5;
  undefined uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  
  iVar5 = _DAT_800bce60;
  iVar9 = _DAT_800bce60 + 0x95c;
  uVar11 = (uint)*(byte *)(_DAT_800bce60 + 0x3bc);
  iVar10 = *(int *)(_DAT_800bce60 + 0x394);
  bVar1 = *(byte *)(_DAT_800bce60 + 0x3c3);
  sVar3 = *(short *)(_DAT_800bce60 + 0x3ba);
  uVar4 = *(ushort *)(_DAT_800bce60 + 0x3ba);
  if (sVar3 != 0) {
    iVar7 = iVar9 + uVar11 * 2;
    *(ushort *)(iVar7 + 0x248) = uVar4;
    if ((iVar10 == 0) && ((int)sVar3 < (int)(uint)*(ushort *)(iVar7 + 0x68))) {
      *(ushort *)(iVar7 + 0x68) = uVar4;
    }
    if ((iVar10 == 1) &&
       (iVar7 = iVar9 + uVar11 * 2, (int)(short)uVar4 < (int)(uint)*(ushort *)(iVar7 + 0xe0))) {
      *(ushort *)(iVar7 + 0xe0) = uVar4;
    }
    if ((iVar10 == 2) &&
       (iVar7 = iVar9 + uVar11 * 2, (int)(short)uVar4 < (int)(uint)*(ushort *)(iVar7 + 0x158))) {
      *(ushort *)(iVar7 + 0x158) = uVar4;
    }
    iVar7 = (uint)uVar4 << 0x10;
    if (iVar10 == 3) {
      iVar8 = iVar9 + uVar11 * 2;
      iVar7 = (uint)uVar4 << 0x10;
      if ((int)(short)uVar4 < (int)(uint)*(ushort *)(iVar8 + 0x1d0)) {
        *(ushort *)(iVar8 + 0x1d0) = uVar4;
      }
    }
    *(int *)(iVar5 + 0x102c) = *(int *)(iVar5 + 0x102c) + (iVar7 >> 0x10);
  }
  overlay_2_o2_aircraft_unlock_mission_800fe950((int)*(short *)(_DAT_800bce60 + 0x38c));
  overlay_2_o2_aircraft_unlock_variants_800fec84((int)*(short *)(_DAT_800bce60 + 0x38c));
  iVar7 = iVar9 + uVar11;
  *(byte *)(iVar7 + 0x3b0) = bVar1;
  if ((iVar10 == 0) && ((*(byte *)(iVar7 + 0x2c0) == 0 || (bVar1 < *(byte *)(iVar7 + 0x2c0))))) {
    *(byte *)(iVar7 + 0x2c0) = bVar1;
  }
  if (iVar10 == 1) {
    bVar2 = *(byte *)(iVar9 + uVar11 + 0x2fc);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar9 + uVar11 + 0x2fc) = bVar1;
    }
  }
  if (iVar10 == 2) {
    bVar2 = *(byte *)(iVar9 + uVar11 + 0x338);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar9 + uVar11 + 0x338) = bVar1;
    }
  }
  if (iVar10 == 3) {
    bVar2 = *(byte *)(iVar9 + uVar11 + 0x374);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar9 + uVar11 + 0x374) = bVar1;
    }
  }
  switch(bVar1) {
  case 0:
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0;
    goto switchD_800f5ed4_caseD_6;
  case 1:
    iVar9 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar6 = 1;
    break;
  case 2:
    iVar9 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar6 = 2;
    break;
  case 3:
    iVar9 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar6 = 3;
    break;
  case 4:
    iVar9 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar6 = 4;
    break;
  case 5:
    iVar9 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar6 = 5;
    break;
  default:
    goto switchD_800f5ed4_caseD_6;
  }
  *(undefined *)(iVar9 + 1) = uVar6;
switchD_800f5ed4_caseD_6:
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = bVar1;
  iVar9 = _DAT_800bce60;
  iVar10 = _DAT_800bce60 + uVar11 * 4;
  *(uint *)(iVar10 + 0xe4c) = (uint)*(byte *)(iVar5 + 0x3c2);
  *(uint *)(iVar9 + 0x1030) = *(int *)(iVar9 + 0x1030) + (uint)*(byte *)(iVar5 + 0x3c2);
  *(int *)(iVar10 + 0xf3c) = *(int *)(iVar10 + 0xf3c) + (int)*(short *)(iVar9 + 0x958);
  *(int *)(iVar9 + 0x1034) = *(int *)(iVar9 + 0x1034) + (int)*(short *)(iVar9 + 0x958);
  return;
}



/* 800f5cac */
/* unresolved. switch dispatch */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_entry_800f5cac(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  undefined uVar5;
  int in_v0;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  
  iVar8 = in_v0 + 0x95c;
  uVar10 = (uint)*(byte *)(in_v0 + 0x3bc);
  iVar9 = *(int *)(in_v0 + 0x394);
  bVar1 = *(byte *)(in_v0 + 0x3c3);
  sVar3 = *(short *)(in_v0 + 0x3ba);
  uVar4 = *(ushort *)(in_v0 + 0x3ba);
  if (sVar3 != 0) {
    iVar6 = iVar8 + uVar10 * 2;
    *(ushort *)(iVar6 + 0x248) = uVar4;
    if ((iVar9 == 0) && ((int)sVar3 < (int)(uint)*(ushort *)(iVar6 + 0x68))) {
      *(ushort *)(iVar6 + 0x68) = uVar4;
    }
    if ((iVar9 == 1) &&
       (iVar6 = iVar8 + uVar10 * 2, (int)(short)uVar4 < (int)(uint)*(ushort *)(iVar6 + 0xe0))) {
      *(ushort *)(iVar6 + 0xe0) = uVar4;
    }
    if ((iVar9 == 2) &&
       (iVar6 = iVar8 + uVar10 * 2, (int)(short)uVar4 < (int)(uint)*(ushort *)(iVar6 + 0x158))) {
      *(ushort *)(iVar6 + 0x158) = uVar4;
    }
    iVar6 = (uint)uVar4 << 0x10;
    if (iVar9 == 3) {
      iVar7 = iVar8 + uVar10 * 2;
      iVar6 = (uint)uVar4 << 0x10;
      if ((int)(short)uVar4 < (int)(uint)*(ushort *)(iVar7 + 0x1d0)) {
        *(ushort *)(iVar7 + 0x1d0) = uVar4;
      }
    }
    *(int *)(in_v0 + 0x102c) = *(int *)(in_v0 + 0x102c) + (iVar6 >> 0x10);
  }
  overlay_2_o2_aircraft_unlock_mission_800fe950((int)*(short *)(_DAT_800bce60 + 0x38c));
  overlay_2_o2_aircraft_unlock_variants_800fec84((int)*(short *)(_DAT_800bce60 + 0x38c));
  iVar6 = iVar8 + uVar10;
  *(byte *)(iVar6 + 0x3b0) = bVar1;
  if ((iVar9 == 0) && ((*(byte *)(iVar6 + 0x2c0) == 0 || (bVar1 < *(byte *)(iVar6 + 0x2c0))))) {
    *(byte *)(iVar6 + 0x2c0) = bVar1;
  }
  if (iVar9 == 1) {
    bVar2 = *(byte *)(iVar8 + uVar10 + 0x2fc);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar8 + uVar10 + 0x2fc) = bVar1;
    }
  }
  if (iVar9 == 2) {
    bVar2 = *(byte *)(iVar8 + uVar10 + 0x338);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar8 + uVar10 + 0x338) = bVar1;
    }
  }
  if (iVar9 == 3) {
    bVar2 = *(byte *)(iVar8 + uVar10 + 0x374);
    if ((bVar2 == 0) || (bVar1 < bVar2)) {
      *(byte *)(iVar8 + uVar10 + 0x374) = bVar1;
    }
  }
  switch(bVar1) {
  case 0:
    *(undefined *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = 0;
    goto switchD_800f5ed4_caseD_6;
  case 1:
    iVar8 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar5 = 1;
    break;
  case 2:
    iVar8 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar5 = 2;
    break;
  case 3:
    iVar8 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar5 = 3;
    break;
  case 4:
    iVar8 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar5 = 4;
    break;
  case 5:
    iVar8 = *(int *)(DAT_80112dc0 + 0x5c);
    uVar5 = 5;
    break;
  default:
    goto switchD_800f5ed4_caseD_6;
  }
  *(undefined *)(iVar8 + 1) = uVar5;
switchD_800f5ed4_caseD_6:
  *(byte *)(*(int *)(DAT_80112dc0 + 0x5c) + 1) = bVar1;
  iVar8 = _DAT_800bce60;
  iVar9 = _DAT_800bce60 + uVar10 * 4;
  *(uint *)(iVar9 + 0xe4c) = (uint)*(byte *)(in_v0 + 0x3c2);
  *(uint *)(iVar8 + 0x1030) = *(int *)(iVar8 + 0x1030) + (uint)*(byte *)(in_v0 + 0x3c2);
  *(int *)(iVar9 + 0xf3c) = *(int *)(iVar9 + 0xf3c) + (int)*(short *)(iVar8 + 0x958);
  *(int *)(iVar8 + 0x1034) = *(int *)(iVar8 + 0x1034) + (int)*(short *)(iVar8 + 0x958);
  return;
}



/* 800f5ff8 */
/* upstream candidate. loop */


void overlay_2_o2_sequence_clear_banks_800f5ff8(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    *(undefined *)(DAT_80112e04 + iVar1 + 0x139) = 0;
    *(undefined *)(DAT_80112e04 + iVar1 + 0x138) = 0;
    iVar2 = iVar2 + 1;
    *(undefined *)(DAT_80112e04 + iVar1 + 0x110) = 0;
    iVar1 = iVar1 + 0x2c;
  } while (iVar2 < 8);
  iVar2 = 0;
  iVar1 = 0;
  do {
    *(undefined *)(DAT_80112e04 + iVar1 + 0x299) = 0;
    *(undefined *)(DAT_80112e04 + iVar1 + 0x298) = 0;
    iVar2 = iVar2 + 1;
    *(undefined *)(DAT_80112e04 + iVar1 + 0x270) = 0;
    iVar1 = iVar1 + 0x2c;
  } while (iVar2 < 8);
  *(undefined *)(DAT_80112e04 + 0x3d0) = 0;
  *(undefined *)(DAT_80112e04 + 0x3d1) = 0;
  return;
}



/* 800f60a4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_pilot_progress_clear_800f60a4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = _DAT_800bce60;
  iVar3 = 0xb3;
  iVar1 = _DAT_800bce60 + 0xa0f;
  do {
    *(undefined *)(iVar1 + 0x43c) = 0;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + -1;
  } while (-1 < iVar3);
  iVar1 = 0x4f;
  iVar2 = iVar2 + 0x9ab;
  do {
    *(undefined *)(iVar2 + 0x3ec) = 0;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar1);
  return;
}



/* 800f60e8 */
/* upstream candidate. body: return; */


void overlay_2_o2_sequence_idle_800f60e8(void)

{
  return;
}



/* 800f60f0 */
/* upstream candidate. switch dispatch / loop / visible returns 0x4000000 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase0_800f60f0(void)

{
  undefined *puVar1;
  byte bVar2;
  short sVar3;
  uint *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  char cVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined auStack_30 [4];
  undefined auStack_2c [4];
  undefined auStack_28 [4];
  undefined4 uStack_24;
  
  *(undefined *)(_DAT_800bce48 + 0x11) = 1;
  puVar4 = _DAT_800bce48;
  uVar8 = *_DAT_800bce48;
  _DAT_800bce48[1] = 1;
  puVar4[5] = 0;
  *puVar4 = uVar8 | 9;
  func_0x8002c6a8(0,0);
  *(undefined *)(_DAT_800bce48 + 4) = 0;
  iVar12 = 0;
  *(undefined *)((int)_DAT_800bce48 + 0x11) = 0;
  *(undefined *)((int)_DAT_800bce48 + 0x12) = 0;
  func_0x8002cbcc();
  DAT_80112dc4 = func_0x80027410(0x284);
  do {
    uVar6 = func_0x80027410(0x8000);
    iVar9 = iVar12 * 4;
    iVar12 = iVar12 + 1;
    *(undefined4 *)(DAT_80112dc4 + iVar9 + 0x278) = uVar6;
  } while (iVar12 < 2);
  cVar7 = *(char *)(_DAT_800bce60 + 0x3bc);
  if (cVar7 == '6') {
    *(undefined *)(_DAT_800bce60 + 0x3bc) = 0x22;
    cVar7 = *(char *)(_DAT_800bce60 + 0x3bc);
  }
  if (cVar7 == ':') {
    *(undefined *)(_DAT_800bce60 + 0x3bc) = 0x27;
  }
  cVar7 = *(char *)(_DAT_800bce60 + 0x3bd);
  if (cVar7 == '8') {
                    /* Possible PsyQ macro: setPolyF4() + setSemiTrans(polyF4, 1) */
    *(undefined *)(_DAT_800bce60 + 0x3bd) = 0x2a;
    cVar7 = *(char *)(_DAT_800bce60 + 0x3bd);
  }
  if (cVar7 == '9') {
                    /* Possible PsyQ macro: setPolyFT3() + setShadeTex(polyFT3, 1) */
    *(undefined *)(_DAT_800bce60 + 0x3bd) = 0x25;
  }
  iVar12 = _DAT_800bce60;
  if (*(char *)(_DAT_800bce60 + 0x957) == '\x01') {
    bVar2 = (&DAT_8010e638)[*(short *)(_DAT_800bce60 + 0x38c)];
    *(undefined2 *)(_DAT_800bce60 + 0x954) = 0;
    *(ushort *)(iVar12 + 0x38c) = (ushort)bVar2;
  }
  iVar12 = 0;
  iVar9 = 0;
  uVar6 = overlay_2_o2_brief_kind_800fb2a0((int)*(short *)(_DAT_800bce60 + 0x38c));
  *(undefined4 *)(DAT_80112dc4 + 0x80) = uVar6;
  do {
    uVar6 = func_0x80027410(0x180);
    iVar11 = 0;
    *(undefined4 *)(DAT_80112dc4 + iVar9 + 0x16c) = uVar6;
    iVar13 = 0;
    do {
      iVar10 = DAT_80112dc4 + iVar9;
      *(undefined2 *)(iVar11 + *(int *)(iVar10 + 0x16c)) = 0;
      iVar14 = iVar13 + 1;
      *(undefined2 *)(iVar11 + *(int *)(iVar10 + 0x16c) + 2) = 0;
      overlay_2_o2_entry_reset_800deca8(iVar12,iVar13);
      iVar11 = iVar11 + 0xc;
      iVar13 = iVar14;
    } while (iVar14 < 0x20);
    iVar12 = iVar12 + 1;
    iVar9 = iVar9 + 4;
  } while (iVar12 < 3);
  iVar12 = func_0x80027410(0x10);
  iVar9 = 0;
  *(int *)(DAT_80112dc4 + 0x1ac) = iVar12;
  *(undefined2 *)(iVar12 + 10) = 0xffff;
  do {
    uVar6 = func_0x80027410(0x40);
    iVar12 = iVar9 * 4;
    *(undefined4 *)(DAT_80112dc4 + iVar12) = uVar6;
    uVar6 = func_0x80027410(0x400);
    iVar9 = iVar9 + 1;
    *(undefined4 *)(DAT_80112dc4 + iVar12 + 0xc) = uVar6;
  } while (iVar9 < 2);
  iVar12 = 0;
  do {
    uVar6 = func_0x80027410(0x129c);
    iVar9 = iVar12 * 4;
    iVar12 = iVar12 + 1;
    *(undefined4 *)(DAT_80112dc4 + iVar9 + 0x38) = uVar6;
  } while (iVar12 < 2);
  overlay_2_o2_screens_setup_800de924();
  uVar6 = func_0x80027338(&LAB_8010bbf0);
  overlay_2_o2_set_scripts_800de908(uVar6,1,2);
  overlay_2_o2_group_set_800dedf0(0,0);
  overlay_2_o2_group_set_800dedf0(1,0);
  overlay_2_o2_group_set_800dedf0(2,1);
  overlay_2_o2_text_setup_800f3c14();
  _DAT_800bce54 = func_0x80027410(700);
  overlay_2_o2_pilots_alloc_800e37f8();
  overlay_2_o2_voice_alloc_800f74c8();
  overlay_2_o2_voice_script_800f7514(&DAT_8010e854);
  *(undefined2 *)(DAT_80112dc4 + 0x1c6) = 0;
  func_0x8002da94();
  iVar12 = _DAT_800bce60;
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
    *(undefined4 *)(DAT_80112dc4 + 0xc4) = 0;
    if (*(short *)(iVar12 + 0x954) == 1) {
      *(undefined2 *)(iVar12 + 0x954) = 3;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
      *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x3b;
    }
  }
  iVar9 = DAT_80112dc4;
  iVar12 = _DAT_800bce60;
  if (*(short *)(_DAT_800bce60 + 0x954) == 1) {
    switch(*(undefined *)(_DAT_800bce60 + 0x3bc)) {
    case 0x12:
    case 0x22:
    case 0x27:
    case 0x30:
    case 0x35:
      *(uint *)(_DAT_800bce60 + 0x96c) = *(uint *)(_DAT_800bce60 + 0x96c) | 8;
      *(undefined4 *)(iVar9 + 0xe0) = 2;
      iVar9 = overlay_2_o2_campaign_milestones_800f5b04(*(undefined *)(iVar12 + 0x3bc));
      iVar12 = DAT_80112dc4;
      if (iVar9 != 0) {
        uVar8 = *(uint *)(_DAT_800bce60 + 0x96c);
        if ((uVar8 & 0x20) == 0) {
          uVar8 = uVar8 | 0x20;
          goto LAB_800f652c;
        }
        *(uint *)(_DAT_800bce60 + 0x96c) = uVar8 & 0xffffffdf;
        *(undefined4 *)(iVar12 + 0xe0) = 3;
      }
      break;
    default:
      uVar8 = *(uint *)(_DAT_800bce60 + 0x96c) & 0xfffffff7;
LAB_800f652c:
      *(uint *)(_DAT_800bce60 + 0x96c) = uVar8;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 8) != 0) {
      overlay_2_o2_mission_result_store_800f5ca4();
      return 0x4000000;
    }
  }
  iVar12 = _DAT_800bce60;
  if (*(char *)(_DAT_800bce60 + 0x95f) == '\x01') {
    return 0x4000000;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x96c) & 1) != 0) {
    return 0x4000000;
  }
  if (*(char *)(_DAT_800bce60 + 0x957) == '\x01') {
    return 0x4000000;
  }
  sVar3 = *(short *)(_DAT_800bce60 + 0x954);
  if (sVar3 == 1) {
    puVar4 = (uint *)(_DAT_800bce60 + 0x96c);
    *(ushort *)(_DAT_800bce60 + 0x38c) = (ushort)*(byte *)(_DAT_800bce60 + 0x3bd);
    if ((*puVar4 & 0x10) != 0) {
LAB_800f661c:
      *(undefined2 *)(iVar12 + 0x38c) = 0x3b;
    }
LAB_800f6620:
    iVar9 = 0;
    overlay_2_o2_mission_result_store_800f5ca4();
    DAT_80112e04 = (undefined *)func_0x80027410(0x3d8);
    *DAT_80112e04 = 0;
    puVar1 = DAT_80112e04;
    DAT_80112e04[1] = 0;
    puVar5 = DAT_80112e04;
    *(undefined2 *)(puVar1 + 2) = 0;
    *puVar5 = 0;
    iVar12 = DAT_80112dc4;
    *(undefined2 *)(DAT_80112e04 + 0x3d4) = 0;
    *(undefined4 *)(iVar12 + 0x268) = 0;
    do {
      uVar6 = func_0x80027410(0x1000);
      iVar12 = iVar9 * 4;
      iVar9 = iVar9 + 1;
      *(undefined4 *)(DAT_80112e04 + iVar12 + 4) = uVar6;
    } while (iVar9 < 2);
    overlay_2_o2_sequence_reset_800f5ac4();
    overlay_2_o2_sequence_clear_banks_800f5ff8();
    overlay_2_o2_text_font_800f35b8(7);
    overlay_2_o2_text_semi_800f33f8(1);
    overlay_2_o2_text_fold_800f34c8(1,1,1);
    overlay_2_o2_text_frame_mode_800f34b0(1);
    puVar1 = auStack_30 + 3;
    uVar8 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar8) =
         *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_800cd184 >> (3 - uVar8) * 8;
    auStack_30 = (undefined  [4])DAT_800cd184;
    puVar1 = auStack_2c + 3;
    uVar8 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar8) =
         *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_800cd188 >> (3 - uVar8) * 8;
    auStack_2c = (undefined  [4])DAT_800cd188;
    puVar1 = auStack_28 + 3;
    uVar8 = (uint)puVar1 & 3;
    *(uint *)(puVar1 + -uVar8) =
         *(uint *)(puVar1 + -uVar8) & -1 << (uVar8 + 1) * 8 | DAT_800cd18c >> (3 - uVar8) * 8;
    auStack_28 = (undefined  [4])DAT_800cd18c;
    uVar8 = (int)&uStack_24 + 3U & 3;
    puVar4 = (uint *)(((int)&uStack_24 + 3U) - uVar8);
    *puVar4 = *puVar4 & -1 << (uVar8 + 1) * 8 | DAT_800cd190 >> (3 - uVar8) * 8;
    uStack_24 = DAT_800cd190;
    func_0x800a8500(auStack_30,0x3c0,0x100);
    func_0x800a8194(0);
    func_0x800a8500(auStack_28,0x3c0,0x180);
    func_0x800a8194(0);
  }
  else {
    if (sVar3 < 2) {
      if (sVar3 != 0) goto LAB_800f6620;
    }
    else if (sVar3 != 2) {
      if (sVar3 == 3) goto LAB_800f661c;
      goto LAB_800f6620;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x96c) & 0x10) != 0) {
      *(undefined2 *)(_DAT_800bce60 + 0x38c) = 0x3b;
    }
  }
  return 0x4000000;
}



/* 800f6774 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_menu_draw_area_800f6774(uint *param_1,int param_2)

{
  int iVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  if (param_2 == 0) {
    local_14 = 0x140;
    local_12 = 0x1e0;
    local_18 = 0;
    local_16 = 0;
  }
  else if (param_2 == 1) {
    local_18 = 0x14;
    local_16 = 0x46;
    local_14 = 0x80;
    local_12 = 0xf0;
  }
  func_0x800a8f20(param_1,&local_18);
  iVar1 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
  *param_1 = *param_1 & 0xff000000 | **(uint **)(DAT_80112dc4 + 8) & 0xffffff;
  **(uint **)(iVar1 + 8) = **(uint **)(iVar1 + 8) & 0xff000000 | (uint)param_1 & 0xffffff;
  return param_1 + 3;
}



/* 800f6848 */
/* upstream candidate. visible returns 0x4000000, 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_phase1_800f6848(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  undefined4 uVar5;
  
  uVar5 = *(undefined4 *)(DAT_80112dc4 + *(int *)(_DAT_800bce60 + 4) * 4);
  *(undefined4 *)(DAT_80112dc4 + 8) = uVar5;
  func_0x800a8680(uVar5,0x10);
  iVar2 = DAT_80112dc4;
  iVar3 = _DAT_800bce60;
                    /* Probable PsyQ macro: addPrim(). */
  **(uint **)(DAT_80112dc4 + 8) =
       **(uint **)(DAT_80112dc4 + 8) & 0xff000000 | **(uint **)(_DAT_800bce60 + 8) & 0xffffff;
  **(uint **)(iVar3 + 8) =
       **(uint **)(iVar3 + 8) & 0xff000000 | *(int *)(iVar2 + 8) + 0x3cU & 0xffffff;
  *(undefined4 *)(iVar2 + 0x274) = *(undefined4 *)(iVar2 + *(int *)(iVar3 + 4) * 4 + 0x278);
  if ((*(uint *)(iVar3 + 0x96c) & 1) != 0) {
    return 0x4000000;
  }
  if ((*(uint *)(iVar3 + 0x96c) & 8) == 0) {
    if (*(char *)(iVar3 + 0x95f) == '\x01') {
      return 0x4000000;
    }
    if ((*(short *)(iVar3 + 0x954) != 1) && (*(short *)(iVar3 + 0x954) != 3)) {
      return 0x4000000;
    }
    if (*(char *)(_DAT_800bce60 + 0x957) != '\x01') {
      overlay_2_o2_text_rgb_800f33d0(5,0x32,0x35);
      overlay_2_o2_text_frame_800f3db4(*(undefined4 *)(DAT_80112dc4 + 8));
      iVar2 = (*(code *)(&PTR_FUN_80111710)[*(short *)(DAT_80112dc4 + 0x1c6)])();
      iVar3 = _DAT_800bce60;
      cVar1 = (&DAT_8010e674)
              [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2]
      ;
      if (((iVar2 - 1U < 2) &&
          (sVar4 = *(short *)(DAT_80112dc4 + 0x1c6) + 1, *(short *)(DAT_80112dc4 + 0x1c6) = sVar4,
          sVar4 == 7)) && (cVar1 != '\0')) {
        overlay_2_o2_voice_control_800f7524(1,(&DAT_8010e674)
                       [(*(short *)(iVar3 + 0x38c) * 4 + (uint)*(byte *)(iVar3 + 0x956)) * 2]);
        iVar2 = DAT_80112dc4;
        iVar3 = _DAT_800bce60;
        *(undefined4 *)(DAT_80112dc4 + 0x268) = 1;
        if ((&DAT_8010e675)[(*(short *)(iVar3 + 0x38c) * 4 + (uint)*(byte *)(iVar3 + 0x956)) * 2] ==
            '\0') {
          overlay_2_o2_upload_packed_tims_800ecec8(*(undefined4 *)(*(int *)(iVar2 + 0x20) + 0x10));
        }
        if ((&DAT_8010e675)
            [(*(short *)(_DAT_800bce60 + 0x38c) * 4 + (uint)*(byte *)(_DAT_800bce60 + 0x956)) * 2]
            == '\x01') {
          overlay_2_o2_upload_packed_tims_800ecec8(*(undefined4 *)(*(int *)(DAT_80112dc4 + 0x20) + 0x14));
        }
      }
      if (*(int *)(DAT_80112dc4 + 0x268) == 1) {
        iVar3 = func_0x8002b59c();
        if (iVar3 != 0) {
          func_0x8002cc44(3,0,0);
          *(undefined4 *)(DAT_80112dc4 + 0x268) = 2;
        }
      }
      else if (*(int *)(DAT_80112dc4 + 0x268) == 2) {
        uVar5 = func_0x8002d3f4(*(undefined4 *)(DAT_80112dc4 + 8),
                                *(undefined4 *)(DAT_80112dc4 + 0x274));
        *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      }
      uVar5 = overlay_2_o2_screens_frame_800e2494(*(undefined4 *)(DAT_80112dc4 + 0x274));
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      overlay_2_o2_sequence_events_800f5018();
      overlay_2_o2_sequence_labels_800f56d8();
      overlay_2_o2_sequence_clock_draw_800f5834();
      uVar5 = overlay_2_o2_menu_draw_area_800f6774(*(undefined4 *)(DAT_80112dc4 + 0x274),0);
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      uVar5 = overlay_2_o2_sequence_markers_800f5388();
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      uVar5 = overlay_2_o2_sequence_trace_800f4df0();
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      uVar5 = overlay_2_o2_sequence_map_800f4c04();
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      uVar5 = overlay_2_o2_menu_draw_area_800f6774(uVar5,1);
      *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar5;
      overlay_2_o2_text_at_800f33a8(0x14,0x29);
      overlay_2_o2_text_printf_800f4ae0(s_DEBRIEFING_800cd224);
      overlay_2_o2_text_at_800f33a8(0x8b,0x157);
      overlay_2_o2_text_printf_800f4ae0(s_PERFORMANCE_RATING_800cd230);
      overlay_2_o2_sequence_tick_800f59b4();
      if (((*(int *)(_DAT_800bce60 + 300) != 0) && ((*(uint *)(_DAT_800bce60 + 0x128) & 0xf) == 0))
         && (*(short *)(DAT_80112dc4 + 0x1c6) == 7)) {
        overlay_2_o2_group_set_800dedf0(2,0);
        overlay_2_o2_fade_set_800dee08(1,0,0,0);
        func_0x8002c6a8(0,0);
        return 0x4000000;
      }
      overlay_2_o2_sequence_seconds_800f5a24();
      return 0;
    }
  }
  return 0x4000000;
}



/* 800f6cb4 */
/* upstream candidate. body: return; */


void overlay_2_o2_primitive_idle_800f6cb4(void)

{
  return;
}



/* 800f6cbc */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_draw_mode_packet_800f6cbc(undefined *param_1,uint *param_2,uint *param_3)

{
  func_0x800ac7f8(param_2,*param_1,param_1[1],
                  ((byte)param_1[2] & 3) << 7 | ((byte)param_1[3] & 3) << 5 |
                  (int)((short)(*(ushort *)(param_1 + 6) & 0x100) >> 4) |
                  (*(ushort *)(param_1 + 4) & 0x3ff) >> 6 |
                  (int)(short)(*(ushort *)(param_1 + 6) & 0x200) << 2,0);
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 3;
}



/* 800f6da4 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_line_flat_800f6da4(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 3;
                    /* Probable PsyQ macro: setLineF2() */
  *(undefined *)((int)param_2 + 7) = 0x40;
  if (*(char *)((int)param_1 + 0xb) == '\0') {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0x42;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 9);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 5);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 4;
}



/* 800f6e68 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_line_double_800f6e68(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_2_o2_line_flat_800f6da4();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_2_o2_line_flat_800f6da4(param_1,uVar1,param_3);
  return;
}



/* 800f6ec0 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_polyline3_800f6ec0(undefined2 *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  
  *(undefined *)((int)param_2 + 3) = 5;
                    /* Probable PsyQ macro: setLineF3() */
  *(undefined *)((int)param_2 + 7) = 0x48;
  param_2[5] = 0x55555555;
  if (*(char *)((int)param_1 + 0xf) == '\0') {
    bVar1 = *(byte *)((int)param_2 + 7) & 0xfd;
  }
  else {
    bVar1 = *(byte *)((int)param_2 + 7) | 2;
  }
  *(byte *)((int)param_2 + 7) = bVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 6);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0xd);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 7);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
  *(undefined2 *)(param_2 + 4) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[5];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 6;
}



/* 800f6fb0 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_polyline3_double_800f6fb0(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_2_o2_polyline3_800f6ec0();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_2_o2_polyline3_800f6ec0(param_1,uVar1,param_3);
  return;
}



/* 800f7014 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_polyline4_800f7014(undefined2 *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  
  *(undefined *)((int)param_2 + 3) = 6;
                    /* Probable PsyQ macro: setLineF4() */
  *(undefined *)((int)param_2 + 7) = 0x4c;
  param_2[6] = 0x55555555;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    bVar1 = *(byte *)((int)param_2 + 7) & 0xfd;
  }
  else {
    bVar1 = *(byte *)((int)param_2 + 7) | 2;
  }
  *(byte *)((int)param_2 + 7) = bVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
  *(undefined2 *)(param_2 + 4) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[5];
  *(undefined2 *)(param_2 + 5) = param_1[6];
  *(undefined2 *)((int)param_2 + 0x16) = param_1[7];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 7;
}



/* 800f711c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_polyline4_double_800f711c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = overlay_2_o2_polyline4_800f7014();
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 1;
  *(short *)(param_1 + 6) = *(short *)(param_1 + 6) + 1;
  overlay_2_o2_polyline4_800f7014(param_1,uVar1,param_3);
  return;
}



/* 800f7180 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_rectangle_flat_800f7180(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 3;
                    /* Probable PsyQ macro: setTile() */
  *(undefined *)((int)param_2 + 7) = 0x60;
  if (*(char *)((int)param_1 + 0xb) == '\0') {
    uVar1 = 0x60;
  }
  else {
    uVar1 = 0x62;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 4);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 9);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 5);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 3) = param_1[2];
  *(undefined2 *)((int)param_2 + 0xe) = param_1[3];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 4;
}



/* 800f7244 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_poly_g4_800f7244(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 8;
                    /* Probable PsyQ macro: setPolyG4() */
  *(undefined *)((int)param_2 + 7) = 0x38;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    uVar1 = 0x38;
  }
  else {
    uVar1 = 0x3a;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 10);
  *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x15);
  *(undefined *)((int)param_2 + 0xe) = *(undefined *)(param_1 + 0xb);
  *(undefined *)(param_2 + 5) = *(undefined *)(param_1 + 0xc);
  *(undefined *)((int)param_2 + 0x15) = *(undefined *)((int)param_1 + 0x19);
  *(undefined *)((int)param_2 + 0x16) = *(undefined *)(param_1 + 0xd);
  *(undefined *)(param_2 + 7) = *(undefined *)(param_1 + 0xe);
  *(undefined *)((int)param_2 + 0x1d) = *(undefined *)((int)param_1 + 0x1d);
  *(undefined *)((int)param_2 + 0x1e) = *(undefined *)(param_1 + 0xf);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 4) = param_1[2];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[3];
  *(undefined2 *)(param_2 + 6) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x1a) = param_1[5];
  *(undefined2 *)(param_2 + 8) = param_1[6];
  *(undefined2 *)((int)param_2 + 0x22) = param_1[7];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 9;
}



/* 800f73a4 */
/* upstream candidate. Purpose unresolved */


uint * overlay_2_o2_triangle_gouraud_800f73a4(undefined2 *param_1,uint *param_2,uint *param_3)

{
  undefined uVar1;
  
  *(undefined *)((int)param_2 + 3) = 6;
                    /* Probable PsyQ macro: setPolyG3() */
  *(undefined *)((int)param_2 + 7) = 0x30;
  if (*(char *)((int)param_1 + 0x13) == '\0') {
    uVar1 = 0x30;
  }
  else {
    uVar1 = 0x32;
  }
  *(undefined *)((int)param_2 + 7) = uVar1;
  *(undefined *)(param_2 + 1) = *(undefined *)(param_1 + 8);
  *(undefined *)((int)param_2 + 5) = *(undefined *)((int)param_1 + 0x11);
  *(undefined *)((int)param_2 + 6) = *(undefined *)(param_1 + 9);
  *(undefined *)(param_2 + 3) = *(undefined *)(param_1 + 10);
  *(undefined *)((int)param_2 + 0xd) = *(undefined *)((int)param_1 + 0x15);
  *(undefined *)((int)param_2 + 0xe) = *(undefined *)(param_1 + 0xb);
  *(undefined *)(param_2 + 5) = *(undefined *)(param_1 + 0xc);
  *(undefined *)((int)param_2 + 0x15) = *(undefined *)((int)param_1 + 0x19);
  *(undefined *)((int)param_2 + 0x16) = *(undefined *)(param_1 + 0xd);
  *(undefined2 *)(param_2 + 2) = *param_1;
  *(undefined2 *)((int)param_2 + 10) = param_1[1];
  *(undefined2 *)(param_2 + 4) = param_1[2];
  *(undefined2 *)((int)param_2 + 0x12) = param_1[3];
  *(undefined2 *)(param_2 + 6) = param_1[4];
  *(undefined2 *)((int)param_2 + 0x1a) = param_1[5];
                    /* Probable PsyQ macro: addPrim(). */
  *param_2 = *param_2 & 0xff000000 | *param_3 & 0xffffff;
  *param_3 = *param_3 & 0xff000000 | (uint)param_2 & 0xffffff;
  return param_2 + 7;
}



/* 800f74c8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_voice_alloc_800f74c8(void)

{
  DAT_80112e0c = (undefined4 *)func_0x80027410(0x101c);
  DAT_80112e0c[3] = 0x3fff;
  DAT_80112e0c[1] = 0;
  DAT_80112e0c[2] = 0;
  *DAT_80112e0c = 0;
  DAT_80112e0c[4] = 0xff;
  DAT_80112e0c[5] = 0;
  return;
}



/* 800f7514 */
/* upstream candidate. body: *(undefined4 *)(DAT_80112e0c + 0x1018) = param_1; return; */


void overlay_2_o2_voice_script_800f7514(undefined4 param_1)

{
  *(undefined4 *)(DAT_80112e0c + 0x1018) = param_1;
  return;
}



/* 800f7524 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_voice_control_800f7524(int param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = func_0x8002c580(1);
  puVar1 = DAT_80112e0c;
  DAT_80112e0c[2] = param_2;
  if (param_1 == 2) {
    if ((*puVar1 & 2) == 0) {
      func_0x8002c6f4(1);
    }
    else {
      func_0x8002c6f4(0);
    }
  }
  else if (param_1 < 3) {
    if ((param_1 == 1) && (iVar2 == 0)) {
      func_0x8002c8d8(puVar1[0x406] + param_2 * 0xc,1,0);
      puVar1 = DAT_80112e0c;
      uVar3 = *DAT_80112e0c;
      DAT_80112e0c[1] = DAT_80112e0c[2];
      *puVar1 = uVar3 | 1;
    }
  }
  else if (param_1 == 3) {
    func_0x8002c71c(0);
    *DAT_80112e0c = *DAT_80112e0c & 0xfffffffc;
  }
  if ((((DAT_80112e0c[1] != DAT_80112e0c[2]) || ((iVar2 == 0 && ((*DAT_80112e0c & 1) != 0)))) &&
      (iVar2 < 2)) && (((*(uint *)(_DAT_800bce60 + 0x128) & 0xc) == 0 && (param_1 == 0)))) {
    func_0x8002c71c(0);
    func_0x8002c8d8(DAT_80112e0c[0x406] + DAT_80112e0c[2] * 0xc,1,0);
    puVar1 = DAT_80112e0c;
    uVar3 = *DAT_80112e0c;
    DAT_80112e0c[1] = DAT_80112e0c[2];
    *puVar1 = uVar3 & 0xfffffffd | 1;
  }
  return;
}



/* 800f770c */
/* upstream candidate. Purpose unresolved */


int overlay_2_o2_voice_samples_800f770c(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = func_0x800a0e88(DAT_80112e0c + 0x18,5);
  func_0x800a1308(1);
  if (iVar1 == 0) {
    iVar1 = DAT_80112e0c + 0xe0;
    iVar2 = DAT_80112e0c + 0x4e0;
  }
  else {
    iVar1 = DAT_80112e0c + 0x18;
    iVar2 = DAT_80112e0c + 0x418;
  }
  if ((param_1 != 0) && (iVar1 = 1, param_1 == 1)) {
    iVar1 = iVar2;
  }
  return iVar1;
}



/* 800f77a4 */
/* upstream candidate. loop */


int overlay_2_o2_voice_amplitude_800f77a4(void)

{
  short *psVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = 0;
  iVar6 = 0;
  psVar1 = (short *)overlay_2_o2_voice_samples_800f770c(0);
  psVar2 = (short *)overlay_2_o2_voice_samples_800f770c(1);
  iVar5 = 0;
  do {
    iVar3 = (int)*psVar1;
    psVar1 = psVar1 + 1;
    iVar4 = (int)*psVar2;
    psVar2 = psVar2 + 1;
    iVar5 = iVar5 + 1;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    iVar7 = iVar7 + iVar3;
    if (iVar4 < 0) {
      iVar4 = -iVar4;
    }
    iVar6 = iVar6 + iVar4;
  } while (iVar5 < 100);
  iVar5 = iVar7 / 100 + iVar6 / 100;
  return (iVar5 - (iVar5 >> 0x1f)) * 0x8000 >> 0x10;
}



/* 800f787c */
/* upstream candidate. body: return (int)*(short *)(*(int *)(DAT_80112e0c + 4) * 0xc + *(int *)(DAT_80112e0c + 0x1018)); */


int overlay_2_o2_selected_id_800f787c(void)

{
  return (int)*(short *)(*(int *)(DAT_80112e0c + 4) * 0xc + *(int *)(DAT_80112e0c + 0x1018));
}



/* 800f78b0 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_2_o2_campaign_rank_mask_800f78b0(void)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  
  uVar5 = 0xf;
  iVar6 = 1;
  iVar2 = _DAT_800bce60;
  do {
    if (((iVar6 != 0x13) && (iVar6 != 0x31)) && (iVar6 != 0x36)) {
      bVar3 = 5;
      if (*(byte *)(iVar2 + 0xc1d) != 0) {
        bVar3 = *(byte *)(iVar2 + 0xc1d);
      }
      bVar1 = *(byte *)(iVar2 + 0xc59);
      if ((bVar1 != 0) && (bVar1 < bVar3)) {
        bVar3 = bVar1;
      }
      bVar1 = *(byte *)(iVar2 + 0xc95);
      bVar4 = bVar3;
      if ((bVar1 == 0) || (bVar4 = bVar1, bVar1 < bVar3)) {
        bVar3 = bVar4;
      }
      if (bVar3 == 5) {
        return 0;
      }
      if (1 < bVar3) {
        uVar5 = uVar5 & 0xfffffff7;
      }
      if (2 < bVar3) {
        uVar5 = uVar5 & 0xfffffffb;
      }
      if (3 < bVar3) {
        uVar5 = uVar5 & 0xfffffffd;
      }
    }
    iVar6 = iVar6 + 1;
    iVar2 = iVar2 + 1;
    if (0x37 < iVar6) {
      return uVar5;
    }
  } while( true );
}



/* 800f7994 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_selector_model_stage_800f7994(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(2);
  iVar5 = DAT_80112e10;
  if ((iVar1 == 0) || (param_1 != 1)) {
    if (*(short *)(DAT_80112dc4 + 0x1c6) == 3) {
      iVar1 = overlay_2_o2_mission_aircraft_group_index_800fe864((int)*(short *)(_DAT_800bce60 + 0x38c),
                           *(undefined4 *)(DAT_80112dc4 + 0xc0),*(undefined4 *)(DAT_80112dc4 + 0x80)
                          );
      puVar3 = (undefined4 *)
               func_0x80027338(*(undefined4 *)(iVar1 * 4 + *(int *)(DAT_80112dc4 + 0xf4)));
      overlay_2_o2_upload_menu_palette_800ed0d4(*puVar3,*(undefined4 *)(DAT_80112dc4 + 0xd0),*(undefined4 *)(DAT_80112dc4 + 0xd4)
                  );
      func_0x800afd08(puVar3[1],*(undefined4 *)(DAT_80112e10 + 4));
      iVar5 = _DAT_800bce54;
      *(undefined4 *)(*(int *)(_DAT_800bce54 + 0x250) + 0x20) = *(undefined4 *)(DAT_80112e10 + 4);
      iVar5 = *(int *)(*(int *)(iVar5 + 0x250) + 0x20);
      func_0x80027380(iVar5,iVar5 + 4,6);
      puVar3 = _DAT_800bce5c;
      *(undefined4 *)*_DAT_800bce5c = 0;
      *(uint *)puVar3[2] = *(uint *)puVar3[2] | 0x1c000;
      overlay_2_o2_fade_set_800dee08(2,1,0,0x19);
      overlay_2_o2_fade_set_800dee08(8,1,0,0x19);
      iVar5 = DAT_80112e10;
      iVar4 = DAT_80112e10 + 0x124;
      if (*(int *)(DAT_80112e10 + 0x120) == 0) {
        *(undefined4 *)(DAT_80112e10 + 0xc) = *(undefined4 *)(DAT_80112e10 + 8);
      }
      else {
        *(int *)(DAT_80112e10 + 0xc) = iVar4;
        *(int *)(iVar5 + 8) = iVar4;
        *(undefined4 *)(iVar5 + 0x120) = 0;
      }
      uVar2 = 1;
      *(int *)(DAT_80112e10 + 8) = *(int *)(DAT_80112dc4 + 0xb8) + iVar1 * 0x18;
    }
    else {
      if (*(short *)(DAT_80112dc4 + 0x1c6) == 0) {
        puVar3 = *(undefined4 **)(DAT_80112e10 + 8);
        uVar2 = puVar3[1];
        uVar6 = puVar3[2];
        uVar7 = puVar3[3];
        *(undefined4 *)(DAT_80112e10 + 0x124) = *puVar3;
        *(undefined4 *)(iVar5 + 0x128) = uVar2;
        *(undefined4 *)(iVar5 + 300) = uVar6;
        *(undefined4 *)(iVar5 + 0x130) = uVar7;
        uVar2 = puVar3[5];
        *(undefined4 *)(iVar5 + 0x134) = puVar3[4];
        *(undefined4 *)(iVar5 + 0x138) = uVar2;
        *(undefined4 *)(DAT_80112e10 + 0x120) = 1;
      }
      *(int *)(DAT_80112e10 + 8) = DAT_80112e10 + 0x124;
      (*(code *)(&PTR_FUN_8010984c)[*(short *)(DAT_80112dc4 + 0x1c6)])(1);
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



/* 800f7be8 */
/* upstream candidate. Purpose unresolved */


bool overlay_2_o2_selector_model_tick_800f7be8(void)

{
  int iVar1;
  
  iVar1 = overlay_2_o2_fade_state_800dee84(2);
  if (iVar1 != 0) {
    overlay_2_o2_selector_model_view_801085f8(2);
    overlay_2_o2_selector_model_draw_80108874(1);
  }
  return iVar1 != 0;
}



/* 800f7c24 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_selector_palette_draw_800f7c24(int param_1)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint in_t7;
  uint *puVar11;
  uint unaff_s6;
  uint local_228 [128];
  undefined auStack_28 [4];
  undefined4 uStack_24;
  
  iVar10 = 0;
  if (0 < (int)*(short *)(DAT_80112dc4 + 0xde) << 4) {
    iVar9 = 0;
    do {
      uVar5 = (uint)*(ushort *)(iVar9 + *(int *)(DAT_80112dc4 + 0xd4));
      uVar2 = (uint)*(ushort *)(iVar9 + *(int *)(DAT_80112dc4 + 0xd0));
      uVar8 = uVar5 & 0x1f;
      iVar6 = uVar5 << 0x10;
      uVar7 = iVar6 >> 0x15 & 0x1f;
      iVar3 = uVar2 << 0x10;
      uVar5 = iVar6 >> 0x1a & 0x1f;
      *(short *)((int)local_228 + iVar9) =
           (short)uVar8 + (short)((int)(((uVar2 & 0x1f) - uVar8) * param_1) / 0x19) |
           ((short)uVar7 + (short)((int)(((iVar3 >> 0x15 & 0x1fU) - uVar7) * param_1) / 0x19)) *
           0x20 | ((short)uVar5 + (short)((int)(((iVar3 >> 0x1a & 0x1fU) - uVar5) * param_1) / 0x19)
                  ) * 0x400;
      iVar10 = iVar10 + 1;
      iVar9 = iVar10 * 2;
    } while (iVar10 < (int)*(short *)(DAT_80112dc4 + 0xde) << 4);
  }
  uVar2 = DAT_80112dc4 + 0xdbU & 3;
  uVar5 = DAT_80112dc4 + 0xd8U & 3;
  auStack_28 = (undefined  [4])
               ((*(int *)((DAT_80112dc4 + 0xdbU) - uVar2) << (3 - uVar2) * 8 |
                in_t7 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
               *(uint *)((DAT_80112dc4 + 0xd8U) - uVar5) >> uVar5 * 8);
  uVar2 = DAT_80112dc4 + 0xdfU & 3;
  uVar5 = DAT_80112dc4 + 0xdcU & 3;
  uVar5 = (*(int *)((DAT_80112dc4 + 0xdfU) - uVar2) << (3 - uVar2) * 8 |
          unaff_s6 & 0xffffffffU >> (uVar2 + 1) * 8) & -1 << (4 - uVar5) * 8 |
          *(uint *)((DAT_80112dc4 + 0xdcU) - uVar5) >> uVar5 * 8;
  puVar1 = auStack_28 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & -1 << (uVar2 + 1) * 8 | (uint)auStack_28 >> (3 - uVar2) * 8;
  uVar2 = (int)&uStack_24 + 3U & 3;
  puVar4 = (uint *)(((int)&uStack_24 + 3U) - uVar2);
  *puVar4 = *puVar4 & -1 << (uVar2 + 1) * 8 | uVar5 >> (3 - uVar2) * 8;
  uStack_24 = CONCAT22(1,(short)uVar5);
  iVar10 = 0;
  if (0 < *(short *)(DAT_80112dc4 + 0xde)) {
    do {
      iVar9 = DAT_80112dc4;
      puVar11 = *(uint **)(_DAT_800bce54 + 0x14);
      *(uint **)(_DAT_800bce54 + 0x14) = puVar11 + 0x11;
      auStack_28 = (undefined  [4])
                   CONCAT22(*(short *)(iVar9 + 0xda) + (short)iVar10,auStack_28._0_2_);
      func_0x800ac788(puVar11,auStack_28);
      iVar3 = 0;
      iVar9 = iVar10 << 4;
      puVar4 = puVar11;
      do {
        iVar6 = iVar9 * 2;
        iVar9 = iVar9 + 2;
        iVar3 = iVar3 + 1;
        puVar4[4] = *(uint *)((int)local_228 + iVar6);
        iVar6 = _DAT_800bce54;
        puVar4 = puVar4 + 1;
      } while (iVar3 < 8);
                    /* Probable PsyQ macro: addPrim(). */
      *puVar11 = *puVar11 & 0xff000000 | **(uint **)(_DAT_800bce54 + 0x10) & 0xffffff;
      iVar9 = DAT_80112dc4;
      **(uint **)(iVar6 + 0x10) = **(uint **)(iVar6 + 0x10) & 0xff000000 | (uint)puVar11 & 0xffffff;
      iVar10 = iVar10 + 1;
    } while (iVar10 < *(short *)(iVar9 + 0xde));
  }
  return;
}



/* 800f7ea4 */
/* upstream candidate. loop / visible returns param_1 */


undefined4 overlay_2_o2_selector_chart_800f7ea4(undefined4 param_1)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  short sVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  short sVar18;
  int iVar19;
  short sVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  short sStack_a0;
  short sStack_9e;
  short sStack_9c;
  short sStack_9a;
  undefined uStack_98;
  undefined uStack_97;
  undefined uStack_96;
  undefined uStack_95;
  short sStack_90;
  short sStack_8e;
  short sStack_8c;
  short sStack_8a;
  short sStack_88;
  short sStack_86;
  undefined uStack_80;
  undefined uStack_7f;
  undefined uStack_7e;
  undefined uStack_7d;
  undefined uStack_7c;
  undefined uStack_7b;
  undefined uStack_7a;
  undefined uStack_78;
  undefined uStack_77;
  undefined uStack_76;
  int iStack_70;
  int iStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_38;
  undefined4 uStack_34;
  int iStack_30;
  
  if (*(int *)(DAT_80112e10 + 0x10) == 0) {
    return param_1;
  }
  iVar21 = *(int *)(DAT_80112e10 + 8);
  iVar19 = *(int *)(DAT_80112e10 + 0xc);
  iVar12 = overlay_2_o2_fade_value_800deea8(6);
  if (0x14 < iVar12) {
    iVar12 = 0x14;
  }
  iVar13 = overlay_2_o2_fade_state_800dee84(2);
  if (iVar13 == 1) {
    iVar13 = overlay_2_o2_fade_value_800deea8(2);
    iStack_30 = ((uint)*(byte *)(iVar21 + 1) - (uint)*(byte *)(iVar19 + 1)) * iVar13;
    iStack_50 = ((uint)*(byte *)(iVar21 + 4) - (uint)*(byte *)(iVar19 + 4)) * iVar13;
    iStack_70 = (uint)*(byte *)(iVar19 + 1) * 0x19 + iStack_30;
    iStack_6c = (uint)*(byte *)(iVar19 + 2) * 0x19 +
                ((uint)*(byte *)(iVar21 + 2) - (uint)*(byte *)(iVar19 + 2)) * iVar13;
    sVar20 = (ushort)*(byte *)(iVar19 + 3) * 0x19 +
             ((ushort)*(byte *)(iVar21 + 3) - (ushort)*(byte *)(iVar19 + 3)) * (short)iVar13;
    sVar18 = (ushort)*(byte *)(iVar19 + 4) * 0x19 + (short)iStack_50;
    iStack_68 = (uint)*(byte *)(iVar19 + 5) * 0x19 +
                ((uint)*(byte *)(iVar21 + 5) - (uint)*(byte *)(iVar19 + 5)) * iVar13;
    iStack_64 = (int)*(short *)(iVar19 + 6) +
                (((int)*(short *)(iVar21 + 6) - (int)*(short *)(iVar19 + 6)) * iVar13) / 0x19;
    iStack_60 = (int)*(short *)(iVar19 + 8) +
                (((int)*(short *)(iVar21 + 8) - (int)*(short *)(iVar19 + 8)) * iVar13) / 0x19;
    iStack_5c = (int)*(short *)(iVar19 + 10) +
                (((int)*(short *)(iVar21 + 10) - (int)*(short *)(iVar19 + 10)) * iVar13) / 0x19;
    iStack_58 = *(int *)(iVar19 + 0xc) +
                ((*(int *)(iVar21 + 0xc) - *(int *)(iVar19 + 0xc)) * iVar13) / 0x19;
    iStack_54 = (int)*(short *)(iVar19 + 0x10) +
                (((int)*(short *)(iVar21 + 0x10) - (int)*(short *)(iVar19 + 0x10)) * iVar13) / 0x19;
  }
  else {
    iStack_64 = (int)*(short *)(iVar21 + 6);
    iStack_60 = (int)*(short *)(iVar21 + 8);
    iStack_5c = (int)*(short *)(iVar21 + 10);
    iStack_58 = *(int *)(iVar21 + 0xc);
    iStack_54 = (int)*(short *)(iVar21 + 0x10);
    iStack_70 = (uint)*(byte *)(iVar21 + 1) * 0x19;
    iStack_6c = (uint)*(byte *)(iVar21 + 2) * 0x19;
    sVar20 = (ushort)*(byte *)(iVar21 + 3) * 0x19;
    sVar18 = (ushort)*(byte *)(iVar21 + 4) * 0x19;
    iStack_68 = (uint)*(byte *)(iVar21 + 5) * 0x19;
  }
  iVar13 = (int)(short)iStack_70 * (int)DAT_8010eb28;
  uStack_34 = (undefined4)((ulonglong)((longlong)iVar13 * 0x57619f1) >> 0x20);
  iVar22 = (int)(short)iStack_6c * (int)DAT_8010eb2e;
  iVar23 = (int)sVar20 * (int)DAT_8010eb34;
  uStack_38 = (undefined4)((ulonglong)((longlong)iVar22 * 0x57619f1) >> 0x20);
  uStack_4c = (undefined4)((ulonglong)((longlong)iVar23 * 0x57619f1) >> 0x20);
  iVar24 = (int)sVar20 * (int)DAT_8010eb36;
  iVar25 = (int)sVar18 * (int)DAT_8010eb38;
  uStack_48 = (undefined4)((ulonglong)((longlong)iVar24 * 0x57619f1) >> 0x20);
  uStack_44 = (undefined4)((ulonglong)((longlong)iVar25 * 0x57619f1) >> 0x20);
  iVar26 = (int)sVar18 * (int)DAT_8010eb3a;
  uStack_40 = (undefined4)((ulonglong)((longlong)iVar26 * 0x57619f1) >> 0x20);
  iVar19 = 1;
  sVar20 = (short)(((0x14 - iVar12) * (0x14 - iVar12) * 0x145) / 400);
  sVar18 = DAT_8010eb24 + 0xec;
  sVar15 = DAT_8010eb26 + 0x134;
  sVar2 = (short)(iVar13 / 0x177) + 0xec;
  sVar3 = (short)(((int)(short)iStack_70 * (int)DAT_8010eb2a) / 0x177) + 0x134;
  sVar4 = (short)(((int)(short)iStack_6c * (int)DAT_8010eb2c) / 0x177) + 0xec;
  sVar5 = (short)(iVar22 / 0x177) + 0x134;
  sVar6 = (short)(iVar23 / 0x177) + 0xec;
  sVar7 = (short)(iVar24 / 0x177) + 0x134;
  sVar8 = (short)(iVar25 / 0x177) + 0xec;
  sVar9 = (short)(iVar26 / 0x177) + 0x134;
  sVar10 = (short)(((int)(short)iStack_68 * (int)DAT_8010eb30) / 0x177) + 0xec;
  sVar11 = (short)(((int)(short)iStack_68 * (int)DAT_8010eb32) / 0x177) + 0x134;
  psVar1 = &DAT_8010eb24;
  do {
    uStack_98 = 0x40;
    uStack_97 = 0x40;
    uStack_96 = 0x40;
    uStack_95 = 0;
    sStack_a0 = DAT_8010eb24 + sVar20 + 0xec;
    iVar19 = iVar19 + 1;
    sStack_9e = DAT_8010eb26 + 0x134;
    sStack_9c = psVar1[2] + sVar20 + 0xec;
    sStack_9a = psVar1[3] + 0x134;
    param_1 = overlay_2_o2_line_double_800f6e68(&sStack_a0,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
    psVar1 = psVar1 + 2;
  } while (iVar19 < 6);
  iVar12 = 0;
  do {
    iVar12 = iVar12 + 1;
    sStack_a0 = (&DAT_8010eb24)[iVar12 * 2] + sVar20 + 0xec;
    sStack_9e = (&DAT_8010eb26)[iVar12 * 2] + 0x134;
    iVar19 = iVar12 % 5 + 1;
    sStack_9c = (&DAT_8010eb24)[iVar19 * 2] + sVar20 + 0xec;
    sStack_9a = (&DAT_8010eb26)[iVar19 * 2] + 0x134;
    param_1 = overlay_2_o2_line_double_800f6e68(&sStack_a0,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
  } while (iVar12 < 5);
  if ((*(uint *)(DAT_80112e10 + 0x10) & 2) != 0) {
    uStack_80 = 0xcf;
    uStack_7f = 0x8b;
    uStack_7e = 0x17;
    uStack_7c = 0xcf;
    uStack_7b = 0x8b;
    uStack_7a = 0x17;
    uStack_78 = 0xcf;
    uStack_77 = 0x8b;
    uStack_76 = 0x17;
    uStack_7d = 0;
    sStack_90 = sVar18 + sVar20;
    sStack_8c = sVar2 + sVar20;
    sStack_88 = sVar4 + sVar20;
    sStack_8e = sVar15;
    sStack_8a = sVar3;
    sStack_86 = sVar5;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&sStack_90,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
    sStack_90 = sVar18 + sVar20;
    sStack_8c = sVar4 + sVar20;
    sStack_88 = sVar10 + sVar20;
    sStack_8e = sVar15;
    sStack_8a = sVar5;
    sStack_86 = sVar11;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&sStack_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    sStack_90 = sVar18 + sVar20;
    sStack_8c = sVar10 + sVar20;
    sStack_88 = sVar6 + sVar20;
    sStack_8e = sVar15;
    sStack_8a = sVar11;
    sStack_86 = sVar7;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&sStack_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    sStack_90 = sVar18 + sVar20;
    sStack_8c = sVar6 + sVar20;
    sStack_88 = sVar8 + sVar20;
    sStack_8e = sVar15;
    sStack_8a = sVar7;
    sStack_86 = sVar9;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&sStack_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    sStack_90 = sVar18 + sVar20;
    sStack_8c = sVar8 + sVar20;
    sStack_88 = sVar2 + sVar20;
    sStack_8e = sVar15;
    sStack_8a = sVar9;
    sStack_86 = sVar3;
    param_1 = overlay_2_o2_triangle_gouraud_800f73a4(&sStack_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
  }
  if ((*(uint *)(DAT_80112e10 + 0x10) & 1) == 0) goto LAB_800f8a54;
  iVar12 = overlay_2_o2_fade_value_800deea8(1);
  iVar12 = ((0x19 - iVar12) * (0x19 - iVar12) * -0x145) / 0x271;
  overlay_2_o2_text_font_800f35b8(7);
  overlay_2_o2_text_semi_800f33f8(0xffffffff);
  overlay_2_o2_text_fold_800f34c8(1,0,1);
  overlay_2_o2_text_frame_mode_800f34b0(1);
  iVar19 = overlay_2_o2_flag_value_800dee60(1);
  uVar14 = 0xe1;
  if (iVar19 == 1) {
    uVar16 = 0x5f;
    uVar17 = 10;
LAB_800f88c4:
    overlay_2_o2_text_rgb_800f33d0(uVar14,uVar16,uVar17);
  }
  else {
    iVar19 = overlay_2_o2_flag_value_800dee60(1);
    if (iVar19 == 0) {
      uVar14 = 0xe5;
      uVar16 = 0xe5;
      uVar17 = 0xd5;
      goto LAB_800f88c4;
    }
  }
  iVar22 = iVar12 + 0x46;
  overlay_2_o2_text_at_800f33a8(iVar22,0x102);
  iVar19 = iStack_60 / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  iVar13 = iVar12 + 0x5b;
  overlay_2_o2_text_at_800f33a8(iVar13,0x102);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,iStack_60 + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x10d);
  iVar19 = iStack_64 / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  overlay_2_o2_text_at_800f33a8(iVar13,0x10d);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,iStack_64 + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x118);
  iVar19 = iStack_5c / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  overlay_2_o2_text_at_800f33a8(iVar13,0x118);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,iStack_5c + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x123);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd390,iStack_58);
  overlay_2_o2_text_at_800f33a8(iVar12 + 0x3c,0x12e);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd390,iStack_54);
LAB_800f8a54:
  iVar12 = overlay_2_o2_flag_value_800dee60(1);
  overlay_2_o2_flag_800def94(6,*(undefined *)(iVar21 + 0x13));
  overlay_2_o2_flag_800def94(1,1);
  overlay_2_o2_flag_800def94(5,(uint)*(byte *)(iVar21 + 0x12) + iVar12 * 3);
  return param_1;
}



/* 800f7eac */
/* unresolved. loop / visible returns param_1 */


undefined4 overlay_2_entry_800f7eac(undefined4 param_1)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  short sVar15;
  int in_v1;
  undefined4 uVar16;
  undefined4 uVar17;
  short sVar18;
  int iVar19;
  short sVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  short local_a0;
  short local_9e;
  short local_9c;
  short local_9a;
  undefined local_98;
  undefined local_97;
  undefined local_96;
  undefined local_95;
  short local_90;
  short local_8e;
  short local_8c;
  short local_8a;
  short local_88;
  short local_86;
  undefined local_80;
  undefined local_7f;
  undefined local_7e;
  undefined local_7d;
  undefined local_7c;
  undefined local_7b;
  undefined local_7a;
  undefined local_78;
  undefined local_77;
  undefined local_76;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  
  if (*(int *)(in_v1 + 0x10) == 0) {
    return param_1;
  }
  iVar21 = *(int *)(in_v1 + 8);
  iVar19 = *(int *)(in_v1 + 0xc);
  iVar12 = overlay_2_o2_fade_value_800deea8(6);
  if (0x14 < iVar12) {
    iVar12 = 0x14;
  }
  iVar13 = overlay_2_o2_fade_state_800dee84(2);
  if (iVar13 == 1) {
    iVar13 = overlay_2_o2_fade_value_800deea8(2);
    local_30 = ((uint)*(byte *)(iVar21 + 1) - (uint)*(byte *)(iVar19 + 1)) * iVar13;
    local_50 = ((uint)*(byte *)(iVar21 + 4) - (uint)*(byte *)(iVar19 + 4)) * iVar13;
    local_70 = (uint)*(byte *)(iVar19 + 1) * 0x19 + local_30;
    local_6c = (uint)*(byte *)(iVar19 + 2) * 0x19 +
               ((uint)*(byte *)(iVar21 + 2) - (uint)*(byte *)(iVar19 + 2)) * iVar13;
    sVar20 = (ushort)*(byte *)(iVar19 + 3) * 0x19 +
             ((ushort)*(byte *)(iVar21 + 3) - (ushort)*(byte *)(iVar19 + 3)) * (short)iVar13;
    sVar18 = (ushort)*(byte *)(iVar19 + 4) * 0x19 + (short)local_50;
    local_68 = (uint)*(byte *)(iVar19 + 5) * 0x19 +
               ((uint)*(byte *)(iVar21 + 5) - (uint)*(byte *)(iVar19 + 5)) * iVar13;
    local_64 = (int)*(short *)(iVar19 + 6) +
               (((int)*(short *)(iVar21 + 6) - (int)*(short *)(iVar19 + 6)) * iVar13) / 0x19;
    local_60 = (int)*(short *)(iVar19 + 8) +
               (((int)*(short *)(iVar21 + 8) - (int)*(short *)(iVar19 + 8)) * iVar13) / 0x19;
    local_5c = (int)*(short *)(iVar19 + 10) +
               (((int)*(short *)(iVar21 + 10) - (int)*(short *)(iVar19 + 10)) * iVar13) / 0x19;
    local_58 = *(int *)(iVar19 + 0xc) +
               ((*(int *)(iVar21 + 0xc) - *(int *)(iVar19 + 0xc)) * iVar13) / 0x19;
    local_54 = (int)*(short *)(iVar19 + 0x10) +
               (((int)*(short *)(iVar21 + 0x10) - (int)*(short *)(iVar19 + 0x10)) * iVar13) / 0x19;
  }
  else {
    local_64 = (int)*(short *)(iVar21 + 6);
    local_60 = (int)*(short *)(iVar21 + 8);
    local_5c = (int)*(short *)(iVar21 + 10);
    local_58 = *(int *)(iVar21 + 0xc);
    local_54 = (int)*(short *)(iVar21 + 0x10);
    local_70 = (uint)*(byte *)(iVar21 + 1) * 0x19;
    local_6c = (uint)*(byte *)(iVar21 + 2) * 0x19;
    sVar20 = (ushort)*(byte *)(iVar21 + 3) * 0x19;
    sVar18 = (ushort)*(byte *)(iVar21 + 4) * 0x19;
    local_68 = (uint)*(byte *)(iVar21 + 5) * 0x19;
  }
  iVar13 = (int)(short)local_70 * (int)DAT_8010eb28;
  local_34 = (undefined4)((ulonglong)((longlong)iVar13 * 0x57619f1) >> 0x20);
  iVar22 = (int)(short)local_6c * (int)DAT_8010eb2e;
  iVar23 = (int)sVar20 * (int)DAT_8010eb34;
  local_38 = (undefined4)((ulonglong)((longlong)iVar22 * 0x57619f1) >> 0x20);
  local_4c = (undefined4)((ulonglong)((longlong)iVar23 * 0x57619f1) >> 0x20);
  iVar24 = (int)sVar20 * (int)DAT_8010eb36;
  iVar25 = (int)sVar18 * (int)DAT_8010eb38;
  local_48 = (undefined4)((ulonglong)((longlong)iVar24 * 0x57619f1) >> 0x20);
  local_44 = (undefined4)((ulonglong)((longlong)iVar25 * 0x57619f1) >> 0x20);
  iVar26 = (int)sVar18 * (int)DAT_8010eb3a;
  local_40 = (undefined4)((ulonglong)((longlong)iVar26 * 0x57619f1) >> 0x20);
  iVar19 = 1;
  sVar20 = (short)(((0x14 - iVar12) * (0x14 - iVar12) * 0x145) / 400);
  sVar18 = DAT_8010eb24 + 0xec;
  sVar15 = DAT_8010eb26 + 0x134;
  sVar2 = (short)(iVar13 / 0x177) + 0xec;
  sVar3 = (short)(((int)(short)local_70 * (int)DAT_8010eb2a) / 0x177) + 0x134;
  sVar4 = (short)(((int)(short)local_6c * (int)DAT_8010eb2c) / 0x177) + 0xec;
  sVar5 = (short)(iVar22 / 0x177) + 0x134;
  sVar6 = (short)(iVar23 / 0x177) + 0xec;
  sVar7 = (short)(iVar24 / 0x177) + 0x134;
  sVar8 = (short)(iVar25 / 0x177) + 0xec;
  sVar9 = (short)(iVar26 / 0x177) + 0x134;
  sVar10 = (short)(((int)(short)local_68 * (int)DAT_8010eb30) / 0x177) + 0xec;
  sVar11 = (short)(((int)(short)local_68 * (int)DAT_8010eb32) / 0x177) + 0x134;
  psVar1 = &DAT_8010eb24;
  do {
    local_98 = 0x40;
    local_97 = 0x40;
    local_96 = 0x40;
    local_95 = 0;
    local_a0 = DAT_8010eb24 + sVar20 + 0xec;
    iVar19 = iVar19 + 1;
    local_9e = DAT_8010eb26 + 0x134;
    local_9c = psVar1[2] + sVar20 + 0xec;
    local_9a = psVar1[3] + 0x134;
    param_1 = overlay_2_o2_line_double_800f6e68(&local_a0,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
    psVar1 = psVar1 + 2;
  } while (iVar19 < 6);
  iVar12 = 0;
  do {
    iVar12 = iVar12 + 1;
    local_a0 = (&DAT_8010eb24)[iVar12 * 2] + sVar20 + 0xec;
    local_9e = (&DAT_8010eb26)[iVar12 * 2] + 0x134;
    iVar19 = iVar12 % 5 + 1;
    local_9c = (&DAT_8010eb24)[iVar19 * 2] + sVar20 + 0xec;
    local_9a = (&DAT_8010eb26)[iVar19 * 2] + 0x134;
    param_1 = overlay_2_o2_line_double_800f6e68(&local_a0,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
  } while (iVar12 < 5);
  if ((*(uint *)(DAT_80112e10 + 0x10) & 2) != 0) {
    local_80 = 0xcf;
    local_7f = 0x8b;
    local_7e = 0x17;
    local_7c = 0xcf;
    local_7b = 0x8b;
    local_7a = 0x17;
    local_78 = 0xcf;
    local_77 = 0x8b;
    local_76 = 0x17;
    local_7d = 0;
    local_90 = sVar18 + sVar20;
    local_8c = sVar2 + sVar20;
    local_88 = sVar4 + sVar20;
    local_8e = sVar15;
    local_8a = sVar3;
    local_86 = sVar5;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&local_90,param_1,*(undefined4 *)(DAT_80112dc4 + 8));
    local_90 = sVar18 + sVar20;
    local_8c = sVar4 + sVar20;
    local_88 = sVar10 + sVar20;
    local_8e = sVar15;
    local_8a = sVar5;
    local_86 = sVar11;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&local_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    local_90 = sVar18 + sVar20;
    local_8c = sVar10 + sVar20;
    local_88 = sVar6 + sVar20;
    local_8e = sVar15;
    local_8a = sVar11;
    local_86 = sVar7;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&local_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    local_90 = sVar18 + sVar20;
    local_8c = sVar6 + sVar20;
    local_88 = sVar8 + sVar20;
    local_8e = sVar15;
    local_8a = sVar7;
    local_86 = sVar9;
    uVar14 = overlay_2_o2_triangle_gouraud_800f73a4(&local_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
    local_90 = sVar18 + sVar20;
    local_8c = sVar8 + sVar20;
    local_88 = sVar2 + sVar20;
    local_8e = sVar15;
    local_8a = sVar9;
    local_86 = sVar3;
    param_1 = overlay_2_o2_triangle_gouraud_800f73a4(&local_90,uVar14,*(undefined4 *)(DAT_80112dc4 + 8));
  }
  if ((*(uint *)(DAT_80112e10 + 0x10) & 1) == 0) goto LAB_800f8a54;
  iVar12 = overlay_2_o2_fade_value_800deea8(1);
  iVar12 = ((0x19 - iVar12) * (0x19 - iVar12) * -0x145) / 0x271;
  overlay_2_o2_text_font_800f35b8(7);
  overlay_2_o2_text_semi_800f33f8(0xffffffff);
  overlay_2_o2_text_fold_800f34c8(1,0,1);
  overlay_2_o2_text_frame_mode_800f34b0(1);
  iVar19 = overlay_2_o2_flag_value_800dee60(1);
  uVar14 = 0xe1;
  if (iVar19 == 1) {
    uVar16 = 0x5f;
    uVar17 = 10;
LAB_800f88c4:
    overlay_2_o2_text_rgb_800f33d0(uVar14,uVar16,uVar17);
  }
  else {
    iVar19 = overlay_2_o2_flag_value_800dee60(1);
    if (iVar19 == 0) {
      uVar14 = 0xe5;
      uVar16 = 0xe5;
      uVar17 = 0xd5;
      goto LAB_800f88c4;
    }
  }
  iVar22 = iVar12 + 0x46;
  overlay_2_o2_text_at_800f33a8(iVar22,0x102);
  iVar19 = local_60 / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  iVar13 = iVar12 + 0x5b;
  overlay_2_o2_text_at_800f33a8(iVar13,0x102);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,local_60 + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x10d);
  iVar19 = local_64 / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  overlay_2_o2_text_at_800f33a8(iVar13,0x10d);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,local_64 + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x118);
  iVar19 = local_5c / 100;
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd384,iVar19);
  overlay_2_o2_text_at_800f33a8(iVar13,0x118);
  overlay_2_o2_text_printf_zero_800f4b40(&DAT_800cd38c,local_5c + iVar19 * -100);
  overlay_2_o2_text_at_800f33a8(iVar22,0x123);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd390,local_58);
  overlay_2_o2_text_at_800f33a8(iVar12 + 0x3c,0x12e);
  overlay_2_o2_text_printf_800f4ae0(&DAT_800cd390,local_54);
LAB_800f8a54:
  iVar12 = overlay_2_o2_flag_value_800dee60(1);
  overlay_2_o2_flag_800def94(6,*(undefined *)(iVar21 + 0x13));
  overlay_2_o2_flag_800def94(1,1);
  overlay_2_o2_flag_800def94(5,(uint)*(byte *)(iVar21 + 0x12) + iVar12 * 3);
  return param_1;
}


