/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800ec11c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_debug_palette_export_800ec11c(int param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined2 local_7c;
  undefined2 local_7a;
  undefined2 local_78;
  undefined2 local_76;
  undefined4 local_70;
  undefined2 local_6c;
  undefined2 local_6a;
  undefined2 local_68;
  undefined2 local_66;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined2 local_48;
  char local_46;
  
  local_88 = 0x10;
  local_84 = 9;
  local_70 = 0x20c;
  local_6c = 0x300;
  local_6a = 5;
  local_66 = 1;
  local_80 = 0x4c;
  local_7c = 0x380;
  local_78 = 4;
  local_76 = 8;
  local_68 = 0x100;
  local_7a = 0x100;
  local_60 = s_sim__usr_makepack_pta_tim__800cce9c._0_4_;
  local_5c = s_sim__usr_makepack_pta_tim__800cce9c._4_4_;
  local_58 = s_sim__usr_makepack_pta_tim__800cce9c._8_4_;
  local_54 = s_sim__usr_makepack_pta_tim__800cce9c._12_4_;
  local_50 = s_sim__usr_makepack_pta_tim__800cce9c._16_4_;
  local_4c = s_sim__usr_makepack_pta_tim__800cce9c._20_4_;
  local_48 = s_sim__usr_makepack_pta_tim__800cce9c._24_2_;
  local_46 = s_sim__usr_makepack_pta_tim__800cce9c[26];
  iVar3 = func_0x800adef8(&local_60);
  cVar1 = (char)(param_1 / 1000);
  *(char *)((int)&local_60 + iVar3) = cVar1 + '0';
  cVar2 = (char)(param_1 / 100);
  *(char *)((int)&local_60 + iVar3 + 1) = cVar2 + cVar1 * -10 + '0';
  cVar1 = (char)(param_1 / 10);
  *(char *)((int)&local_60 + iVar3 + 2) = cVar1 + cVar2 * -10 + '0';
  *(char *)((int)&local_60 + iVar3 + 3) = (char)param_1 + cVar1 * -10 + '0';
  *(undefined *)((int)&local_5c + iVar3) = 0;
  func_0x800add88(&local_60,&DAT_800cceb8);
  uVar4 = func_0x800af3d8(&local_60,0x202);
  func_0x800af408(uVar4,&local_88,8);
  func_0x800af408(uVar4,&local_70,0xc);
  func_0x800af408(uVar4,*(int *)(DAT_80112dfc + 0x1ac) + 4,0x200);
  func_0x800af408(uVar4,&local_80,0xc);
  func_0x800af408(uVar4,*(undefined4 *)(*(int *)(DAT_80112dfc + 0x1ac) + param_1 * 4 + 0x204),0x40);
  func_0x800af418(uVar4);
  return;
}



/* 800ec340 */
/* upstream candidate. loop */


void overlay_2_o2_image_quads_init_800ec340(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  ushort *puVar4;
  char *pcVar5;
  ushort *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar11 = 0;
  iVar10 = 0xc;
  do {
    iVar7 = 0;
    if (0 < *(int *)(DAT_80112dfc + 0x1a0)) {
      iVar9 = 0x180;
      iVar8 = 0x160;
      puVar6 = (ushort *)(DAT_80112dfc + iVar10 + 0xe);
      do {
        iVar3 = DAT_80112dfc;
        *(undefined *)((int)puVar6 + -0xb) = 9;
                    /* Possible PsyQ macro: setPolyFT4() */
        *(undefined *)((int)puVar6 + -7) = 0x2c;
        puVar4 = (ushort *)(iVar3 + iVar9);
        puVar6[-3] = *puVar4;
        puVar6[-2] = puVar4[1];
        puVar6[1] = *puVar4 + puVar4[2];
        puVar6[2] = puVar4[1];
        puVar6[5] = *puVar4;
        puVar6[6] = puVar4[1] + puVar4[3];
        puVar6[9] = *puVar4 + puVar4[2];
        pcVar5 = (char *)(iVar3 + iVar8);
        puVar6[10] = puVar4[1] + puVar4[3];
        *(char *)(puVar6 + -1) = *pcVar5;
        *(char *)((int)puVar6 + -1) = pcVar5[2];
        *(char *)(puVar6 + 3) = *pcVar5 + pcVar5[4];
        *(char *)((int)puVar6 + 7) = pcVar5[2];
        *(char *)(puVar6 + 7) = *pcVar5;
        iVar7 = iVar7 + 1;
        *(char *)((int)puVar6 + 0xf) = pcVar5[2] + pcVar5[6];
        iVar9 = iVar9 + 8;
        *(char *)(puVar6 + 0xb) = *pcVar5 + pcVar5[4];
        cVar1 = pcVar5[2];
        cVar2 = pcVar5[6];
        iVar8 = iVar8 + 8;
        *(undefined *)(puVar6 + -5) = 0x80;
        *(undefined *)((int)puVar6 + -9) = 0x80;
        *(undefined *)(puVar6 + -4) = 0x80;
        *(char *)((int)puVar6 + 0x17) = cVar1 + cVar2;
        iVar3 = DAT_80112dfc;
        puVar6[4] = 0x9e;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
        *puVar6 = *(short *)(iVar3 + 0x152) << 6 | *(ushort *)(iVar3 + 0x150) >> 4 & 0x3f;
        puVar6 = puVar6 + 0x14;
      } while (iVar7 < *(int *)(iVar3 + 0x1a0));
    }
    iVar11 = iVar11 + 1;
    iVar10 = iVar10 + 0xa0;
  } while (iVar11 < 2);
  return;
}



/* 800ec4ec */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_image_layout_800ec4ec(uint param_1,uint param_2,uint param_3,uint param_4,int param_5)

{
  int *piVar1;
  bool bVar2;
  uint uVar3;
  uint *puVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint in_t2;
  uint uVar9;
  uint in_t3;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  
  puVar5 = DAT_80112dfc;
  uVar3 = param_3 + 3 & 3;
  uVar11 = param_3 & 3;
  uVar9 = (*(int *)((param_3 + 3) - uVar3) << (3 - uVar3) * 8 |
          in_t2 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
          *(uint *)(param_3 - uVar11) >> uVar11 * 8;
  uVar3 = param_3 + 7 & 3;
  uVar11 = param_3 + 4 & 3;
  uVar10 = (*(int *)((param_3 + 7) - uVar3) << (3 - uVar3) * 8 |
           in_t3 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
           *(uint *)((param_3 + 4) - uVar11) >> uVar11 * 8;
  uVar3 = (int)DAT_80112dfc + 0x153U & 3;
  puVar4 = (uint *)(((int)DAT_80112dfc + 0x153U) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar9 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar5 + 0x54) & 3;
  puVar4 = (uint *)((int)(puVar5 + 0x54) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar9 << uVar3 * 8;
  uVar3 = (int)puVar5 + 0x157U & 3;
  puVar4 = (uint *)(((int)puVar5 + 0x157U) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar10 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar5 + 0x55) & 3;
  puVar4 = (uint *)((int)(puVar5 + 0x55) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar10 << uVar3 * 8;
  uVar3 = param_1 + 3 & 3;
  uVar11 = param_1 & 3;
  uVar9 = (*(int *)((param_1 + 3) - uVar3) << (3 - uVar3) * 8 |
          uVar9 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
          *(uint *)(param_1 - uVar11) >> uVar11 * 8;
  uVar3 = param_1 + 7 & 3;
  uVar11 = param_1 + 4 & 3;
  uVar11 = (*(int *)((param_1 + 7) - uVar3) << (3 - uVar3) * 8 |
           uVar10 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
           *(uint *)((param_1 + 4) - uVar11) >> uVar11 * 8;
  uVar3 = (int)puVar5 + 0x15bU & 3;
  puVar4 = (uint *)(((int)puVar5 + 0x15bU) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar9 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar5 + 0x56) & 3;
  puVar4 = (uint *)((int)(puVar5 + 0x56) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar9 << uVar3 * 8;
  uVar3 = (int)puVar5 + 0x15fU & 3;
  puVar4 = (uint *)(((int)puVar5 + 0x15fU) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | uVar11 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar5 + 0x57) & 3;
  puVar4 = (uint *)((int)(puVar5 + 0x57) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar11 << uVar3 * 8;
  puVar5[0x68] = param_5;
  iVar8 = 0;
  if (0 < param_5) {
    do {
      puVar5 = DAT_80112dfc;
      iVar6 = iVar8 * 8;
      iVar7 = iVar8 + 1;
      uVar3 = param_2 + 3 & 3;
      uVar10 = param_2 & 3;
      uVar10 = (*(int *)((param_2 + 3) - uVar3) << (3 - uVar3) * 8 |
               uVar9 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar10) * 8 |
               *(uint *)(param_2 - uVar10) >> uVar10 * 8;
      uVar3 = param_2 + 7 & 3;
      uVar9 = param_2 + 4 & 3;
      uVar12 = (*(int *)((param_2 + 7) - uVar3) << (3 - uVar3) * 8 |
               uVar11 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar9) * 8 |
               *(uint *)((param_2 + 4) - uVar9) >> uVar9 * 8;
      uVar3 = (int)DAT_80112dfc + iVar6 + 0x163;
      uVar11 = uVar3 & 3;
      puVar4 = (uint *)(uVar3 - uVar11);
      *puVar4 = *puVar4 & -1 << (uVar11 + 1) * 8 | uVar10 >> (3 - uVar11) * 8;
      uVar3 = (uint)(puVar5 + iVar8 * 2 + 0x58) & 3;
      puVar4 = (uint *)((int)(puVar5 + iVar8 * 2 + 0x58) - uVar3);
      *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar10 << uVar3 * 8;
      uVar3 = (int)puVar5 + iVar6 + 0x167;
      uVar11 = uVar3 & 3;
      puVar4 = (uint *)(uVar3 - uVar11);
      *puVar4 = *puVar4 & -1 << (uVar11 + 1) * 8 | uVar12 >> (3 - uVar11) * 8;
      uVar3 = (uint)(puVar5 + iVar8 * 2 + 0x59) & 3;
      puVar4 = (uint *)((int)(puVar5 + iVar8 * 2 + 0x59) - uVar3);
      *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar12 << uVar3 * 8;
      uVar3 = param_4 + 3 & 3;
      uVar11 = param_4 & 3;
      uVar9 = (*(int *)((param_4 + 3) - uVar3) << (3 - uVar3) * 8 |
              uVar10 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
              *(uint *)(param_4 - uVar11) >> uVar11 * 8;
      uVar3 = param_4 + 7 & 3;
      uVar11 = param_4 + 4 & 3;
      uVar11 = (*(int *)((param_4 + 7) - uVar3) << (3 - uVar3) * 8 |
               uVar12 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar11) * 8 |
               *(uint *)((param_4 + 4) - uVar11) >> uVar11 * 8;
      uVar3 = (int)puVar5 + iVar6 + 0x183;
      uVar10 = uVar3 & 3;
      puVar4 = (uint *)(uVar3 - uVar10);
      *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar9 >> (3 - uVar10) * 8;
      uVar3 = (uint)(puVar5 + iVar8 * 2 + 0x60) & 3;
      puVar4 = (uint *)((int)(puVar5 + iVar8 * 2 + 0x60) - uVar3);
      *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar9 << uVar3 * 8;
      uVar3 = (int)puVar5 + iVar6 + 0x187;
      uVar10 = uVar3 & 3;
      puVar4 = (uint *)(uVar3 - uVar10);
      *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar11 >> (3 - uVar10) * 8;
      uVar3 = (uint)(puVar5 + iVar8 * 2 + 0x61) & 3;
      puVar4 = (uint *)((int)(puVar5 + iVar8 * 2 + 0x61) - uVar3);
      *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar11 << uVar3 * 8;
      param_4 = param_4 + 8;
      param_2 = param_2 + 8;
      iVar8 = iVar7;
    } while (iVar7 < param_5);
  }
  puVar5 = DAT_80112dfc;
  piVar1 = DAT_80112dfc + 0x69;
  *DAT_80112dfc = *(undefined4 *)(_DAT_800bce60 + 4);
  puVar5[0x6a] = *piVar1 + 4;
  func_0x800a8318(param_1,0,0,0);
  iVar8 = 0xfe;
  do {
    bVar2 = -1 < iVar8;
    iVar8 = iVar8 + -1;
  } while (bVar2);
  func_0x800a8440(param_3,DAT_80112dfc[0x6b] + 4);
  puVar5 = DAT_80112dfc;
  iVar8 = (int)*(short *)(param_1 + 4);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 7;
  }
  *(short *)(DAT_80112dfc + 0x6c) = (short)(iVar8 >> 3);
  iVar8 = (int)*(short *)(param_1 + 6);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 7;
  }
  *(short *)((int)puVar5 + 0x1b2) = (short)(iVar8 >> 3);
  *(undefined2 *)(puVar5 + 0x6d) = 4;
  *(undefined2 *)((int)puVar5 + 0x1b6) = 4;
  puVar5[0x6e] = 0;
  *(undefined2 *)(puVar5 + 2) = 4;
  *(undefined2 *)((int)puVar5 + 10) = 0;
  overlay_2_o2_image_quads_init_800ec340();
  puVar5 = DAT_80112dfc;
  DAT_80112dfc[0x3371] = 0;
  puVar5[0x3372] = 0;
  return;
}



/* 800ec6b4 */
/* upstream candidate. loop */


undefined4
overlay_2_o2_image_open_800ec6b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_80112dfc = func_0x80027410(0xcdcc);
  puVar2 = (undefined4 *)func_0x80027338(param_5);
  iVar1 = DAT_80112dfc;
  *(undefined4 *)(DAT_80112dfc + 0x1a4) = *puVar2;
  *(undefined4 *)(iVar1 + 0x1ac) = puVar2[2];
  iVar4 = 0;
  if (0 < **(int **)(iVar1 + 0x1a4)) {
    iVar5 = 0;
    do {
      iVar3 = *(int *)(iVar1 + 0x1a4) + iVar5;
      *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + puVar2[1];
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0xc;
    } while (iVar4 < **(int **)(iVar1 + 0x1a4));
  }
  iVar1 = DAT_80112dfc;
  iVar4 = 0;
  if (0 < **(int **)(DAT_80112dfc + 0x1ac)) {
    do {
      iVar5 = *(int *)(iVar1 + 0x1ac) + iVar4 * 4;
      *(int *)(iVar5 + 0x204) = *(int *)(iVar5 + 0x204) + puVar2[3];
      iVar4 = iVar4 + 1;
    } while (iVar4 < **(int **)(iVar1 + 0x1ac));
  }
  overlay_2_o2_image_layout_800ec4ec(param_1,param_2,param_3,param_4,param_6);
  return **(undefined4 **)(DAT_80112dfc + 0x1a4);
}



/* 800ec824 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_image_buffers_800ec824(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_80112dfc;
  iVar1 = _DAT_800bce60;
  *(int *)(DAT_80112dfc + 0x14c) = DAT_80112dfc + *(int *)(_DAT_800bce60 + 4) * 0xa0 + 0xc;
  *(int *)(iVar2 + 0xcdc0) = iVar2 + *(int *)(iVar1 + 4) * 0x6600 + 0x1c0;
  return;
}



/* 800ec880 */
/* upstream candidate. loop / visible returns 1 / invokes trap */


undefined4 overlay_2_o2_image_upload_due_800ec880(int param_1)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  short sVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint *puVar11;
  short sVar12;
  int iVar13;
  uint *puVar14;
  int *piVar15;
  uint *puVar16;
  int iVar17;
  uint *puVar18;
  short *psVar19;
  int iVar20;
  
  piVar3 = DAT_80112dfc;
  if ((*(int *)DAT_80112dfc[0x69] != 0) || (uVar5 = 1, *(int *)DAT_80112dfc[0x3371] < 0x1f)) {
    uVar5 = 1;
    if ((int)*(short *)((int)DAT_80112dfc + 10) < *(int *)DAT_80112dfc[0x69]) {
      iVar13 = (int)*(short *)(DAT_80112dfc + 2);
      iVar6 = DAT_80112dfc[0x6e];
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar6 == -0x80000000)) {
        trap(0x1800);
      }
      piVar7 = (int *)DAT_80112dfc[0x69] + *(short *)((int)DAT_80112dfc + 10) * 3 + 1;
      piVar15 = DAT_80112dfc + 0x2000;
      DAT_80112dfc[0x6a] = (int)piVar7;
      puVar18 = (uint *)piVar3[0x3370];
      iVar8 = piVar7[1];
      piVar7 = DAT_80112dfc;
      while (DAT_80112dfc = piVar7, iVar8 <= iVar6 / iVar13) {
        sVar4 = *(short *)(piVar3 + 0x56);
        sVar1 = *(short *)((int)piVar3 + 0x15a);
        iVar20 = *(int *)piVar3[0x6a];
        psVar19 = (short *)((int *)piVar3[0x6a])[2];
        iVar8 = 0;
        if (0 < iVar20) {
          puVar11 = puVar18 + 0xc;
          uVar9 = (int)puVar18 * 0x100;
          do {
            sVar2 = psVar19[1];
            sVar12 = *(short *)(piVar3 + 0x6c);
            if (sVar12 == 0) {
              trap(0x1c00);
            }
            if ((sVar12 == -1) && (sVar2 == -0x80000000)) {
              trap(0x1800);
            }
            sVar12 = sVar4 + (sVar2 % sVar12) * 4;
            *(short *)(puVar11 + 3) = sVar12;
            *(short *)(puVar11 + -10) = sVar12;
            sVar12 = *(short *)(piVar3 + 0x6c);
            if (sVar12 == 0) {
              trap(0x1c00);
            }
            if ((sVar12 == -1) && (sVar2 == -0x80000000)) {
              trap(0x1800);
            }
            iVar17 = 0;
            sVar2 = sVar1 + (sVar2 / sVar12) * 8;
            *(short *)((int)puVar11 + -0x26) = sVar2;
            *(short *)((int)puVar11 + 0xe) = sVar2 + 4;
            puVar14 = *(uint **)(piVar7[0x6b] + *psVar19 * 4 + 0x204);
            *puVar18 = uVar9 + 0x3400 >> 8 | 0xc000000;
            puVar11[-0xb] = 0xa0000000;
            puVar11[-9] = 0x40004;
            *puVar11 = 0x1000000;
            puVar16 = puVar18;
            do {
              iVar17 = iVar17 + 1;
              uVar10 = *puVar14;
              puVar14 = puVar14 + 1;
              puVar16[4] = uVar10;
              puVar16 = puVar16 + 1;
            } while (iVar17 < 8);
            uVar9 = uVar9 + 0x6800;
            puVar16 = puVar18 + 0xd;
            iVar17 = 0;
            *puVar16 = uVar9 >> 8 | 0xc000000;
            puVar11[2] = 0xa0000000;
            puVar11[4] = 0x40004;
            puVar11[0xd] = 0x1000000;
            do {
              iVar17 = iVar17 + 1;
              uVar10 = *puVar14;
              puVar14 = puVar14 + 1;
              puVar16[4] = uVar10;
              puVar16 = puVar16 + 1;
            } while (iVar17 < 8);
            puVar11 = puVar11 + 0x1a;
            puVar18 = puVar18 + 0x1a;
            iVar8 = iVar8 + 1;
            psVar19 = psVar19 + 2;
          } while (iVar8 < iVar20);
        }
        sVar4 = *(short *)((int)piVar3 + 10) + 1;
        *(short *)((int)piVar3 + 10) = sVar4;
        piVar3[0x6a] = piVar3[0x69] + sVar4 * 0xc + 4;
        *piVar3 = 1 - *piVar3;
        piVar15 = *(int **)piVar3[0x69];
        if ((int)piVar15 <= (int)*(short *)((int)piVar3 + 10)) {
          puVar11 = (uint *)piVar3[0x3370];
          if (puVar18 != puVar11) {
            uVar9 = param_1 + 2U & 3;
            uVar10 = (int)puVar18 - 0x32U & 3;
            puVar16 = (uint *)(((int)puVar18 - 0x32U) - uVar10);
            *puVar16 = *puVar16 & -1 << (uVar10 + 1) * 8 |
                       (*(int *)((param_1 + 2U) - uVar9) << (3 - uVar9) * 8 |
                       (uint)piVar15 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar10) * 8;
            uVar9 = param_1 + 2U & 3;
            puVar16 = (uint *)((param_1 + 2U) - uVar9);
            *puVar16 = *puVar16 & -1 << (uVar9 + 1) * 8 |
                       (uint)((int)puVar11 << 8) >> (3 - uVar9) * 8;
            piVar3[0x3370] = (int)puVar18;
          }
          return 1;
        }
        piVar7 = DAT_80112dfc;
        iVar8 = *(int *)(piVar3[0x6a] + 4);
      }
      puVar11 = (uint *)piVar3[0x3370];
      if (puVar18 != puVar11) {
        uVar9 = param_1 + 2U & 3;
        uVar10 = (int)puVar18 - 0x32U & 3;
        puVar16 = (uint *)(((int)puVar18 - 0x32U) - uVar10);
        *puVar16 = *puVar16 & -1 << (uVar10 + 1) * 8 |
                   (*(int *)((param_1 + 2U) - uVar9) << (3 - uVar9) * 8 |
                   (uint)piVar15 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar10) * 8;
        uVar9 = param_1 + 2U & 3;
        puVar16 = (uint *)((param_1 + 2U) - uVar9);
        *puVar16 = *puVar16 & -1 << (uVar9 + 1) * 8 | (uint)((int)puVar11 << 8) >> (3 - uVar9) * 8;
        piVar3[0x3370] = (int)puVar18;
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}



/* 800ec888 */
/* unresolved. loop / visible returns 1 / invokes trap */


undefined4 overlay_2_entry_800ec888(int param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint *puVar11;
  short sVar12;
  int iVar13;
  uint *puVar14;
  int *piVar15;
  uint *puVar16;
  int iVar17;
  uint *puVar18;
  int *in_t1;
  short *psVar19;
  int iVar20;
  
  if ((*(int *)in_t1[0x69] != 0) || (uVar5 = 1, *(int *)in_t1[0x3371] < 0x1f)) {
    uVar5 = 1;
    if ((int)*(short *)((int)in_t1 + 10) < *(int *)in_t1[0x69]) {
      iVar13 = (int)*(short *)(in_t1 + 2);
      iVar6 = in_t1[0x6e];
      if (iVar13 == 0) {
        trap(0x1c00);
      }
      if ((iVar13 == -1) && (iVar6 == -0x80000000)) {
        trap(0x1800);
      }
      piVar7 = (int *)in_t1[0x69] + *(short *)((int)in_t1 + 10) * 3 + 1;
      piVar15 = in_t1 + 0x2000;
      in_t1[0x6a] = (int)piVar7;
      puVar18 = (uint *)in_t1[0x3370];
      iVar8 = piVar7[1];
      iVar3 = DAT_80112dfc;
      while (DAT_80112dfc = iVar3, iVar8 <= iVar6 / iVar13) {
        sVar4 = *(short *)(in_t1 + 0x56);
        sVar1 = *(short *)((int)in_t1 + 0x15a);
        iVar20 = *(int *)in_t1[0x6a];
        psVar19 = (short *)((int *)in_t1[0x6a])[2];
        iVar8 = 0;
        if (0 < iVar20) {
          puVar11 = puVar18 + 0xc;
          uVar9 = (int)puVar18 * 0x100;
          do {
            sVar2 = psVar19[1];
            sVar12 = *(short *)(in_t1 + 0x6c);
            if (sVar12 == 0) {
              trap(0x1c00);
            }
            if ((sVar12 == -1) && (sVar2 == -0x80000000)) {
              trap(0x1800);
            }
            sVar12 = sVar4 + (sVar2 % sVar12) * 4;
            *(short *)(puVar11 + 3) = sVar12;
            *(short *)(puVar11 + -10) = sVar12;
            sVar12 = *(short *)(in_t1 + 0x6c);
            if (sVar12 == 0) {
              trap(0x1c00);
            }
            if ((sVar12 == -1) && (sVar2 == -0x80000000)) {
              trap(0x1800);
            }
            iVar17 = 0;
            sVar2 = sVar1 + (sVar2 / sVar12) * 8;
            *(short *)((int)puVar11 + -0x26) = sVar2;
            *(short *)((int)puVar11 + 0xe) = sVar2 + 4;
            puVar14 = *(uint **)(*(int *)(iVar3 + 0x1ac) + *psVar19 * 4 + 0x204);
            *puVar18 = uVar9 + 0x3400 >> 8 | 0xc000000;
            puVar11[-0xb] = 0xa0000000;
            puVar11[-9] = 0x40004;
            *puVar11 = 0x1000000;
            puVar16 = puVar18;
            do {
              iVar17 = iVar17 + 1;
              uVar10 = *puVar14;
              puVar14 = puVar14 + 1;
              puVar16[4] = uVar10;
              puVar16 = puVar16 + 1;
            } while (iVar17 < 8);
            uVar9 = uVar9 + 0x6800;
            puVar16 = puVar18 + 0xd;
            iVar17 = 0;
            *puVar16 = uVar9 >> 8 | 0xc000000;
            puVar11[2] = 0xa0000000;
            puVar11[4] = 0x40004;
            puVar11[0xd] = 0x1000000;
            do {
              iVar17 = iVar17 + 1;
              uVar10 = *puVar14;
              puVar14 = puVar14 + 1;
              puVar16[4] = uVar10;
              puVar16 = puVar16 + 1;
            } while (iVar17 < 8);
            puVar11 = puVar11 + 0x1a;
            puVar18 = puVar18 + 0x1a;
            iVar8 = iVar8 + 1;
            psVar19 = psVar19 + 2;
          } while (iVar8 < iVar20);
        }
        sVar4 = *(short *)((int)in_t1 + 10) + 1;
        *(short *)((int)in_t1 + 10) = sVar4;
        in_t1[0x6a] = in_t1[0x69] + sVar4 * 0xc + 4;
        *in_t1 = 1 - *in_t1;
        piVar15 = *(int **)in_t1[0x69];
        if ((int)piVar15 <= (int)*(short *)((int)in_t1 + 10)) {
          puVar11 = (uint *)in_t1[0x3370];
          if (puVar18 != puVar11) {
            uVar9 = param_1 + 2U & 3;
            uVar10 = (int)puVar18 - 0x32U & 3;
            puVar16 = (uint *)(((int)puVar18 - 0x32U) - uVar10);
            *puVar16 = *puVar16 & -1 << (uVar10 + 1) * 8 |
                       (*(int *)((param_1 + 2U) - uVar9) << (3 - uVar9) * 8 |
                       (uint)piVar15 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar10) * 8;
            uVar9 = param_1 + 2U & 3;
            puVar16 = (uint *)((param_1 + 2U) - uVar9);
            *puVar16 = *puVar16 & -1 << (uVar9 + 1) * 8 |
                       (uint)((int)puVar11 << 8) >> (3 - uVar9) * 8;
            in_t1[0x3370] = (int)puVar18;
          }
          return 1;
        }
        iVar3 = DAT_80112dfc;
        iVar8 = *(int *)(in_t1[0x6a] + 4);
      }
      puVar11 = (uint *)in_t1[0x3370];
      if (puVar18 != puVar11) {
        uVar9 = param_1 + 2U & 3;
        uVar10 = (int)puVar18 - 0x32U & 3;
        puVar16 = (uint *)(((int)puVar18 - 0x32U) - uVar10);
        *puVar16 = *puVar16 & -1 << (uVar10 + 1) * 8 |
                   (*(int *)((param_1 + 2U) - uVar9) << (3 - uVar9) * 8 |
                   (uint)piVar15 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar10) * 8;
        uVar9 = param_1 + 2U & 3;
        puVar16 = (uint *)((param_1 + 2U) - uVar9);
        *puVar16 = *puVar16 & -1 << (uVar9 + 1) * 8 | (uint)((int)puVar11 << 8) >> (3 - uVar9) * 8;
        in_t1[0x3370] = (int)puVar18;
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}



/* 800ecbec */
/* upstream candidate. loop */


void overlay_2_o2_image_draw_800ecbec(uint *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_80112dfc;
  iVar2 = 0;
  if (0 < *(int *)(DAT_80112dfc + 0x1a0)) {
    do {
      iVar2 = iVar2 + 1;
      **(uint **)(iVar1 + 0x14c) = **(uint **)(iVar1 + 0x14c) & 0xff000000 | *param_1 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
      *param_1 = *param_1 & 0xff000000 | *(uint *)(iVar1 + 0x14c) & 0xffffff;
      *(int *)(iVar1 + 0x14c) = *(int *)(iVar1 + 0x14c) + 0x28;
    } while (iVar2 < *(int *)(iVar1 + 0x1a0));
  }
  return;
}



/* 800ecc70 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_image_frame_800ecc70(undefined4 param_1,int *param_2)

{
  short *psVar1;
  undefined4 uVar2;
  
  *(int *)(DAT_80112dfc + 0x14c) = DAT_80112dfc + *(int *)(_DAT_800bce60 + 4) * 0xa0 + 0xc;
  overlay_2_o2_image_buffers_800ec824();
  uVar2 = overlay_2_o2_image_upload_due_800ec880(param_1);
  overlay_2_o2_image_draw_800ecbec(param_1);
  psVar1 = (short *)(DAT_80112dfc + 10);
  *(int *)(DAT_80112dfc + 0x1b8) = *(int *)(DAT_80112dfc + 0x1b8) + 1;
  *param_2 = (int)*psVar1;
  *(int *)(DAT_80112dfc + 0xcdc8) = *(int *)(DAT_80112dfc + 0xcdc8) + 1;
  return uVar2;
}



/* 800ecc78 */
/* unresolved. Purpose unresolved */


undefined4 overlay_2_entry_800ecc78(undefined4 param_1,int *param_2)

{
  short *psVar1;
  int in_v0;
  undefined4 uVar2;
  
  *(int *)(DAT_80112dfc + 0x14c) = DAT_80112dfc + *(int *)(in_v0 + 4) * 0xa0 + 0xc;
  overlay_2_o2_image_buffers_800ec824();
  uVar2 = overlay_2_o2_image_upload_due_800ec880(param_1);
  overlay_2_o2_image_draw_800ecbec(param_1);
  psVar1 = (short *)(DAT_80112dfc + 10);
  *(int *)(DAT_80112dfc + 0x1b8) = *(int *)(DAT_80112dfc + 0x1b8) + 1;
  *param_2 = (int)*psVar1;
  *(int *)(DAT_80112dfc + 0xcdc8) = *(int *)(DAT_80112dfc + 0xcdc8) + 1;
  return uVar2;
}



/* 800ecd20 */
/* upstream candidate. body: func_0x80027538(*(undefined4 *)(_DAT_800bce50 + 0x60)); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_restore_frontend_heap_800ecd20(void)

{
  func_0x80027538(*(undefined4 *)(_DAT_800bce50 + 0x60));
  return;
}



/* 800ecd28 */
/* unresolved. body: int in_v0; func_0x80027538(*(undefined4 *)(in_v0 + 0x60)); return; */


void overlay_2_entry_800ecd28(void)

{
  int in_v0;
  
  func_0x80027538(*(undefined4 *)(in_v0 + 0x60));
  return;
}



/* 800ecd4c */
/* upstream candidate. loop */


int overlay_2_o2_dir_entries_800ecd4c(int **param_1,int **param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  piVar3 = *param_1;
  iVar5 = *piVar3;
  iVar2 = 0;
  piVar4 = piVar3;
  if (0 < iVar5) {
    do {
      iVar1 = piVar4[1];
      if (iVar1 < 0) {
        iVar1 = iVar1 + 3;
      }
      *param_2 = piVar3 + (iVar1 >> 2);
      param_2 = param_2 + 1;
      iVar2 = iVar2 + 1;
      piVar4 = piVar4 + 1;
    } while (iVar2 < iVar5);
  }
  return iVar5;
}



/* 800ecda8 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_upload_pack_800ecda8(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)func_0x80027410(0x30000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    uVar2 = func_0x80027338(piVar1);
    iVar3 = *piVar1;
  }
  else {
    uVar2 = func_0x80027338(param_1);
    iVar3 = *param_1;
  }
  func_0x8002722c(uVar2,iVar3);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return 1;
}



/* 800ece38 */
/* upstream candidate. visible returns 1 */


undefined4 overlay_2_o2_upload_pack_sized_800ece38(int *param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = (int *)func_0x80027410(param_2);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    uVar2 = func_0x80027338(piVar1);
    iVar3 = *piVar1;
  }
  else {
    uVar2 = func_0x80027338(param_1);
    iVar3 = *param_1;
  }
  func_0x8002722c(uVar2,iVar3);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return 1;
}



/* 800ecec8 */
/* upstream candidate. loop / visible returns 1 */


undefined4 overlay_2_o2_upload_packed_tims_800ecec8(int *param_1)

{
  int *piVar1;
  int **ppiVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = *param_1;
  piVar1 = (int *)func_0x80027410(0x9000);
  iVar4 = 0;
  ppiVar2 = (int **)func_0x80027338(param_1,*param_1);
  if (0 < iVar5) {
    do {
      piVar3 = *ppiVar2;
      if (*piVar3 == 0x1a7a6c55) {
        func_0x800afd08(piVar3,piVar1);
        piVar3 = piVar1;
      }
      ppiVar2 = ppiVar2 + 1;
      func_0x800271a0(piVar3);
      func_0x800a8194(0);
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar5);
  }
  func_0x80027538(piVar1);
  return 1;
}



/* 800ecf88 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_upload_tim_800ecf88(int *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)func_0x80027410(0x9000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    param_1 = piVar1;
  }
  func_0x800271a0(param_1);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return;
}



/* 800ed000 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_upload_tim_positioned_800ed000(int *param_1,short param_2,short param_3,short param_4,short param_5)

{
  int *piVar1;
  
  piVar1 = (int *)func_0x80027410(0x9000);
  if (*param_1 == 0x1a7a6c55) {
    func_0x800afd08(param_1,piVar1);
    param_1 = piVar1;
  }
  func_0x80027084(param_1,(int)param_2,(int)param_3,(int)param_4,(int)param_5);
  func_0x800a8194(0);
  func_0x80027538(piVar1);
  return;
}



/* 800ed0d4 */
/* upstream candidate. loop */


void overlay_2_o2_upload_menu_palette_800ed0d4(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  overlay_2_o2_upload_pack_sized_800ece38(param_1,0x10000);
  func_0x800a84a0(DAT_80112dc4 + 0xd8,*(undefined4 *)(DAT_80112dc4 + 0xd0));
  func_0x800a8194(0);
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 4;
    iVar2 = iVar2 + 1;
    *(undefined4 *)(iVar1 + *(int *)(DAT_80112dc4 + 0xd4)) = 0xce73ce73;
  } while (iVar2 < 0x40);
  func_0x800a8440(DAT_80112dc4 + 0xd8,*(undefined4 *)(DAT_80112dc4 + 0xd4));
  return;
}



/* 800ed15c */
/* upstream candidate. body: *(undefined2 *)(DAT_80112db0 + 2) = 0; return; */


void overlay_2_o2_brief_animation_reset_800ed15c(void)

{
  *(undefined2 *)(DAT_80112db0 + 2) = 0;
  return;
}



/* 800ed16c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_image_command_800ed16c(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = DAT_80112db0;
  piVar1 = (int *)(DAT_80112db0 + 0x14);
  *(undefined4 *)(DAT_80112db0 + 0xf38) = 1;
  *(int *)(iVar2 + 0x14) = *piVar1 + 4;
  return;
}



/* 800ed190 */
/* upstream candidate. loop */


void overlay_2_o2_brief_image_style_command_800ed190(void)

{
  undefined uVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  
  iVar3 = DAT_80112db0;
  psVar6 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar6 + 8;
  iVar3 = iVar3 + *psVar6 * 0x20 + 0x1450;
  *(short *)(iVar3 + 0x18) = psVar6[4];
  *(short *)(iVar3 + 0x1a) = psVar6[5];
  *(short *)(iVar3 + 0x1c) = psVar6[6];
  *(short *)(iVar3 + 0x1e) = psVar6[7];
  bVar2 = true;
  if ((int)psVar6[1] == 0xffffffff) {
    bVar2 = false;
    uVar4 = 0;
  }
  else {
    uVar4 = 0;
    if ((ushort)psVar6[1] < 4) {
      uVar4 = (int)psVar6[1];
    }
  }
  iVar7 = 0;
  iVar3 = 0xf4c;
  do {
    iVar5 = DAT_80112db0 + iVar3 + *psVar6 * 0x28;
    *(undefined *)(iVar5 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
    *(undefined *)(iVar5 + 7) = 0x2c;
    if (bVar2) {
                    /* Probable PsyQ macro: setPolyFT4() + setSemiTrans(polyFT4, 1) */
      *(undefined *)(iVar5 + 7) = 0x2e;
    }
    else {
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)(iVar5 + 7) = 0x2c;
    }
    *(undefined *)(iVar5 + 4) = *(undefined *)(psVar6 + 2);
    *(undefined *)(iVar5 + 5) = *(undefined *)((int)psVar6 + 5);
    uVar1 = *(undefined *)(psVar6 + 3);
    iVar7 = iVar7 + 1;
    *(ushort *)(iVar5 + 0x16) = (ushort)((uVar4 & 3) << 5) | 0x11d;
    *(undefined2 *)(iVar5 + 0xe) = 0;
    *(undefined *)(iVar5 + 6) = uVar1;
    iVar3 = iVar3 + 0x280;
  } while (iVar7 < 2);
  return;
}



/* 800ed2b4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_image_expand_command_800ed2b4(void)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  
  iVar3 = DAT_80112db0;
  psVar5 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar5 + 8;
  puVar4 = (undefined2 *)(iVar3 + *psVar5 * 0x20 + 0x1450);
  *puVar4 = 1;
  puVar4[1] = psVar5[1];
  puVar4[2] = psVar5[2];
  puVar4[3] = psVar5[3];
  puVar4[4] = psVar5[4] +
              (short)(((int)((uint)(ushort)psVar5[6] << 0x10) >> 0x10) -
                      ((int)((uint)(ushort)psVar5[6] << 0x10) >> 0x1f) >> 1);
  uVar1 = psVar5[7];
  sVar2 = psVar5[5];
  puVar4[6] = 1;
  puVar4[7] = 2;
  puVar4[5] = sVar2 + (short)(((int)((uint)uVar1 << 0x10) >> 0x10) -
                              ((int)((uint)uVar1 << 0x10) >> 0x1f) >> 1) + -1;
  puVar4[8] = psVar5[4];
  puVar4[9] = psVar5[5];
  puVar4[10] = psVar5[6];
  puVar4[0xb] = psVar5[7];
  return;
}



/* 800ed398 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_image_collapse_command_800ed398(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  undefined2 *puVar6;
  
  iVar3 = DAT_80112db0;
  psVar4 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar4 + 8;
  puVar6 = (undefined2 *)(iVar3 + *psVar4 * 0x20 + 0x1450);
  *puVar6 = 4;
  puVar6[1] = psVar4[1];
  puVar6[2] = psVar4[2];
  sVar1 = psVar4[3];
  uVar2 = puVar6[10];
  puVar6[7] = puVar6[0xb];
  iVar5 = (uint)(ushort)puVar6[0xb] << 0x10;
  puVar6[4] = puVar6[8];
  puVar6[5] = puVar6[9];
  puVar6[6] = uVar2;
  puVar6[10] = 1;
  iVar3 = (uint)uVar2 << 0x10;
  puVar6[0xb] = 2;
  puVar6[8] = puVar6[8] + (short)((iVar3 >> 0x10) - (iVar3 >> 0x1f) >> 1);
  puVar6[3] = sVar1;
  puVar6[9] = puVar6[5] + (short)((iVar5 >> 0x10) - (iVar5 >> 0x1f) >> 1) + -1;
  return;
}



/* 800ed468 */
/* upstream candidate. body: FUN_800ecd20(); *(undefined4 *)(DAT_80112db0 + 0xf38) = 0; return; */


void overlay_2_o2_brief_image_close_800ed468(void)

{
  overlay_2_o2_restore_frontend_heap_800ecd20();
  *(undefined4 *)(DAT_80112db0 + 0xf38) = 0;
  return;
}



/* 800ed498 */
/* upstream candidate. loop */


void overlay_2_o2_brief_panel_texture_command_800ed498(undefined4 param_1,short param_2)

{
  char cVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  short *psVar8;
  int iVar9;
  
  iVar4 = DAT_80112db0;
  psVar8 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar8 + 0xc;
  iVar4 = iVar4 + *psVar8 * 0xa0 + 0x52c;
  *(short *)(iVar4 + 0x18) = psVar8[8];
  cVar1 = *(char *)((int)psVar8 + 0x17);
  pcVar7 = (char *)(iVar4 + 0x20);
  if (cVar1 == '\0') {
    param_2 = 4;
  }
  if (cVar1 == '\x01') {
    param_2 = 2;
  }
  if (cVar1 == '\x02') {
    param_2 = 1;
  }
  sVar2 = psVar8[1];
  *(ushort *)(iVar4 + 0x20) = (psVar8[2] & 0x3fU) * param_2;
  *(ushort *)(iVar4 + 0x22) = (ushort)*(byte *)(psVar8 + 3);
  *(short *)(iVar4 + 0x24) = psVar8[4] * param_2;
  iVar9 = 0;
  *(short *)(iVar4 + 0x26) = psVar8[5];
  *(ushort *)(iVar4 + 0x28) =
       (ushort)((*(byte *)((int)psVar8 + 0x17) & 3) << 7) | (ushort)(((ushort)psVar8[1] & 3) << 5) |
       (short)(psVar8[3] & 0x100U) >> 4 | (ushort)(((ushort)psVar8[2] & 0x3ff) >> 6) |
       (ushort)(((ushort)psVar8[3] & 0x200) << 2);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)(iVar4 + 0x2a) = psVar8[7] << 6 | (ushort)psVar8[6] >> 4 & 0x3f;
  *(undefined *)(iVar4 + 0x2c) = *(undefined *)(psVar8 + 10);
  *(undefined *)(iVar4 + 0x2d) = *(undefined *)((int)psVar8 + 0x15);
  iVar6 = 0x2c;
  *(undefined *)(iVar4 + 0x2e) = *(undefined *)(psVar8 + 0xb);
  do {
    iVar5 = DAT_80112db0 + iVar6 + *psVar8 * 0x28;
    *(undefined *)(iVar5 + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
    *(undefined *)(iVar5 + 7) = 0x2c;
    uVar3 = 0x2c;
    if (sVar2 != -1) {
      uVar3 = 0x2e;
    }
    *(undefined *)(iVar5 + 7) = uVar3;
    *(undefined *)(iVar5 + 4) = *(undefined *)(psVar8 + 10);
    *(undefined *)(iVar5 + 5) = *(undefined *)((int)psVar8 + 0x15);
    *(undefined *)(iVar5 + 6) = *(undefined *)(psVar8 + 0xb);
    *(undefined2 *)(iVar5 + 0x16) = *(undefined2 *)(iVar4 + 0x28);
    *(undefined2 *)(iVar5 + 0xe) = *(undefined2 *)(iVar4 + 0x2a);
    *(char *)(iVar5 + 0xc) = *pcVar7;
    *(undefined *)(iVar5 + 0xd) = *(undefined *)(iVar4 + 0x22);
    *(char *)(iVar5 + 0x14) = *pcVar7 + *(char *)(iVar4 + 0x24) + -1;
    iVar6 = iVar6 + 0x280;
    *(undefined *)(iVar5 + 0x15) = *(undefined *)(iVar4 + 0x22);
    iVar9 = iVar9 + 1;
    *(char *)(iVar5 + 0x1c) = *pcVar7;
    *(char *)(iVar5 + 0x1d) = *(char *)(iVar4 + 0x22) + *(char *)(iVar4 + 0x26) + -1;
    *(char *)(iVar5 + 0x24) = *pcVar7 + *(char *)(iVar4 + 0x24) + -1;
    *(char *)(iVar5 + 0x25) = *(char *)(iVar4 + 0x22) + *(char *)(iVar4 + 0x26) + -1;
  } while (iVar9 < 2);
  return;
}



/* 800ed6e8 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_panel_expand_command_800ed6e8(void)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  
  iVar3 = DAT_80112db0;
  psVar5 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar5 + 8;
  puVar4 = (undefined2 *)(iVar3 + *psVar5 * 0xa0 + 0x52c);
  *puVar4 = 1;
  puVar4[1] = psVar5[1];
  puVar4[2] = psVar5[2];
  puVar4[3] = psVar5[3];
  puVar4[4] = psVar5[4] +
              (short)(((int)((uint)(ushort)psVar5[6] << 0x10) >> 0x10) -
                      ((int)((uint)(ushort)psVar5[6] << 0x10) >> 0x1f) >> 1);
  uVar1 = psVar5[7];
  sVar2 = psVar5[5];
  puVar4[6] = 1;
  puVar4[7] = 2;
  puVar4[5] = sVar2 + (short)(((int)((uint)uVar1 << 0x10) >> 0x10) -
                              ((int)((uint)uVar1 << 0x10) >> 0x1f) >> 1) + -1;
  puVar4[8] = psVar5[4];
  puVar4[9] = psVar5[5];
  puVar4[10] = psVar5[6];
  puVar4[0xb] = psVar5[7];
  return;
}



/* 800ed7d4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_panel_move_command_800ed7d4(void)

{
  short sVar1;
  int iVar2;
  undefined2 *puVar3;
  short *psVar4;
  
  iVar2 = DAT_80112db0;
  psVar4 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar4 + 8;
  puVar3 = (undefined2 *)(iVar2 + *psVar4 * 0xa0 + 0x52c);
  *puVar3 = 3;
  puVar3[1] = psVar4[1];
  puVar3[2] = psVar4[2];
  sVar1 = psVar4[3];
  puVar3[4] = puVar3[8];
  puVar3[6] = puVar3[10];
  puVar3[7] = puVar3[0xb];
  puVar3[5] = puVar3[9];
  puVar3[3] = sVar1;
  puVar3[8] = psVar4[4];
  puVar3[9] = psVar4[5];
  puVar3[10] = psVar4[6];
  puVar3[0xb] = psVar4[7];
  return;
}



/* 800ed880 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_panel_collapse_command_800ed880(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  undefined2 *puVar7;
  
  iVar4 = DAT_80112db0;
  psVar5 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar5 + 8;
  puVar7 = (undefined2 *)(iVar4 + *psVar5 * 0xa0 + 0x52c);
  *puVar7 = 4;
  uVar1 = puVar7[10];
  puVar7[1] = psVar5[1];
  puVar7[2] = psVar5[2];
  sVar2 = psVar5[3];
  uVar3 = puVar7[0xb];
  puVar7[4] = puVar7[8];
  puVar7[6] = uVar1;
  puVar7[5] = puVar7[9];
  puVar7[10] = 1;
  iVar4 = (uint)uVar1 << 0x10;
  puVar7[0xb] = 2;
  puVar7[7] = uVar3;
  iVar6 = (uint)uVar3 << 0x10;
  puVar7[8] = puVar7[8] + (short)((iVar4 >> 0x10) - (iVar4 >> 0x1f) >> 1);
  puVar7[3] = sVar2;
  puVar7[9] = puVar7[5] + (short)((iVar6 >> 0x10) - (iVar6 >> 0x1f) >> 1) + -1;
  return;
}



/* 800ed958 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_panel_cel_command_800ed958(void)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  undefined2 *puVar4;
  
  iVar2 = DAT_80112db0;
  psVar3 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar3 + 0xc;
  puVar4 = (undefined2 *)(iVar2 + *psVar3 * 0xa0 + psVar3[8] * 0x10 + 0x54c);
  sVar1 = psVar3[1];
  *puVar4 = (short)(((ushort)psVar3[2] & 0x3f) << 2);
  puVar4[1] = (ushort)*(byte *)(psVar3 + 3);
  puVar4[2] = (short)((int)psVar3[4] << 2);
  puVar4[3] = psVar3[5];
  puVar4[4] = (ushort)((*(byte *)((int)psVar3 + 0x17) & 3) << 7) | (ushort)(sVar1 != -1) << 5 |
              (short)(psVar3[3] & 0x100U) >> 4 | (ushort)(((ushort)psVar3[2] & 0x3ff) >> 6) |
              (ushort)(((ushort)psVar3[3] & 0x200) << 2);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  puVar4[5] = psVar3[7] << 6 | (ushort)psVar3[6] >> 4 & 0x3f;
  *(undefined *)(puVar4 + 6) = *(undefined *)(psVar3 + 10);
  *(undefined *)((int)puVar4 + 0xd) = *(undefined *)((int)psVar3 + 0x15);
  *(undefined *)(puVar4 + 7) = *(undefined *)(psVar3 + 0xb);
  return;
}



/* 800eda60 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_panel_flipbook_command_800eda60(void)

{
  short sVar1;
  int iVar2;
  undefined2 *puVar3;
  short *psVar4;
  
  iVar2 = DAT_80112db0;
  psVar4 = *(short **)(DAT_80112db0 + 0x14);
  *(short **)(DAT_80112db0 + 0x14) = psVar4 + 2;
  puVar3 = (undefined2 *)(iVar2 + *psVar4 * 0xa0 + 0x52c);
  *puVar3 = 5;
  sVar1 = psVar4[1];
  puVar3[0xe] = 0;
  puVar3[0xf] = 0;
  puVar3[0xd] = sVar1;
  puVar3[4] = puVar3[8];
  puVar3[5] = puVar3[9];
  puVar3[6] = puVar3[10];
  puVar3[7] = puVar3[0xb];
  return;
}



/* 800edad4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_brief_image_layout_command_800edad4(void)

{
  int iVar1;
  undefined2 *puVar2;
  undefined2 uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  undefined2 uStack_22;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined2 uStack_1a;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined2 uStack_e;
  undefined2 uStack_c;
  undefined2 uStack_a;
  
  iVar1 = DAT_80112db0;
  puVar2 = *(undefined2 **)(DAT_80112db0 + 0x14);
  *(undefined2 **)(DAT_80112db0 + 0x14) = puVar2 + 10;
  uStack_28 = *puVar2;
  uStack_26 = puVar2[1];
  uStack_24 = puVar2[2];
  uStack_22 = puVar2[3];
  uStack_20 = *puVar2;
  uStack_1e = puVar2[1];
  uStack_1c = puVar2[2];
  uStack_1a = puVar2[3];
  uStack_18 = puVar2[6];
  uStack_16 = puVar2[7];
  uStack_14 = 0x100;
  uStack_12 = 1;
  uStack_10 = puVar2[8];
  uStack_e = puVar2[9];
  uStack_c = puVar2[2];
  uStack_a = (undefined2)((int)(short)puVar2[3] << 1);
  overlay_2_o2_image_open_800ec6b4(&uStack_28,&uStack_20,&uStack_18,&uStack_10,*(undefined4 *)(iVar1 + 0xf34));
  return;
}



/* 800edadc */
/* unresolved. Purpose unresolved */


void overlay_2_entry_800edadc(undefined4 param_1,int param_2)

{
  undefined2 *puVar1;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  puVar1 = *(undefined2 **)(param_2 + 0x14);
  *(undefined2 **)(param_2 + 0x14) = puVar1 + 10;
  local_28 = *puVar1;
  local_26 = puVar1[1];
  local_24 = puVar1[2];
  local_22 = puVar1[3];
  local_20 = *puVar1;
  local_1e = puVar1[1];
  local_1c = puVar1[2];
  local_1a = puVar1[3];
  local_18 = puVar1[6];
  local_16 = puVar1[7];
  local_14 = 0x100;
  local_12 = 1;
  local_10 = puVar1[8];
  local_e = puVar1[9];
  local_c = puVar1[2];
  local_a = (undefined2)((int)(short)puVar1[3] << 1);
  overlay_2_o2_image_open_800ec6b4(&local_28,&local_20,&local_18,&local_10,*(undefined4 *)(param_2 + 0xf34));
  return;
}



/* 800edbcc */
/* upstream candidate. loop */


void overlay_2_o2_brief_script_tick_800edbcc(void)

{
  short sVar1;
  
  sVar1 = **(short **)(DAT_80112db0 + 0x14);
  if ((int)(*(short **)(DAT_80112db0 + 0x14))[1] <= *(int *)(DAT_80112db0 + 0x10)) {
    do {
      *(int *)(DAT_80112db0 + 0x14) = *(int *)(DAT_80112db0 + 0x14) + 4;
      (*(code *)(&PTR_FUN_8010b980)[sVar1])();
      if (sVar1 == 0) {
        return;
      }
      sVar1 = **(short **)(DAT_80112db0 + 0x14);
    } while ((int)(*(short **)(DAT_80112db0 + 0x14))[1] <= *(int *)(DAT_80112db0 + 0x10));
  }
  return;
}



/* 800edbd4 */
/* unresolved. loop */


void overlay_2_entry_800edbd4(undefined4 param_1,int param_2)

{
  short sVar1;
  int in_v0;
  short *psVar2;
  
  sVar1 = **(short **)(in_v0 + 0x14);
  if ((int)(*(short **)(in_v0 + 0x14))[1] <= *(int *)(in_v0 + 0x10)) {
    do {
      *(int *)(*(int *)(param_2 + 0x2db0) + 0x14) = *(int *)(*(int *)(param_2 + 0x2db0) + 0x14) + 4;
      (*(code *)(&PTR_FUN_8010b980)[sVar1])();
      if (sVar1 == 0) {
        return;
      }
      psVar2 = *(short **)(*(int *)(param_2 + 0x2db0) + 0x14);
      sVar1 = *psVar2;
    } while ((int)psVar2[1] <= *(int *)(*(int *)(param_2 + 0x2db0) + 0x10));
  }
  return;
}



/* 800edc80 */
/* upstream candidate. loop / visible returns 0 */


int overlay_2_o2_find_halfword_800edc80(short *param_1,short param_2,int param_3)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < param_3) {
    do {
      if (*param_1 == param_2) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      param_1 = param_1 + 1;
    } while (iVar1 < param_3);
  }
  return 0;
}



/* 800edcc0 */
/* upstream candidate. switch dispatch */


void overlay_2_o2_brief_image_open_800edcc0(undefined4 param_1)

{
  undefined4 uVar1;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  switch(param_1) {
  case 0:
  case 1:
  case 6:
    local_2a = 0x50;
    local_2c = 0x50;
    break;
  case 2:
    local_2c = 0xa0;
    local_2a = 0x50;
    break;
  case 3:
    local_2c = 0x90;
    local_2a = 0x40;
    break;
  case 4:
  case 9:
    local_2c = 0x80;
    local_2a = 0x60;
    break;
  case 5:
    local_2c = 0xa0;
    local_2a = 0x40;
  }
  local_18 = 0x380;
  local_16 = 0x100;
  local_14 = local_2c;
  local_12 = local_2a;
  local_10 = 0x300;
  local_c = 0x100;
  local_a = 1;
  local_e = 1;
  uVar1 = overlay_2_o2_image_open_800ec6b4(&local_18,DAT_80112db0 + 0x1674,&local_10,DAT_80112db0 + 0x1654,
                       *(undefined4 *)(DAT_80112db0 + 0xf34),*(undefined4 *)(DAT_80112db0 + 0x1650))
  ;
  *(undefined4 *)(DAT_80112db0 + 0xf3c) = uVar1;
  return;
}



/* 800eddf4 */
/* upstream candidate. loop */


void overlay_2_o2_brief_choices_init_800eddf4(void)

{
  undefined uVar1;
  short sVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar7 = DAT_80112db0;
  iVar9 = 0;
  iVar8 = 0x186c;
  *(undefined2 *)(DAT_80112db0 + 0x16b2) = 0xffff;
  *(undefined *)(iVar7 + 0x16b1) = 0;
  overlay_2_o2_flag_800def94(1);
  overlay_2_o2_flag_800def94(2,0);
  overlay_2_o2_fade_set_800dee08(3,0,0,0);
  overlay_2_o2_fade_set_800dee08(4,0,0,0);
  uVar1 = overlay_2_o2_find_halfword_800edc80(&DAT_8010b37c,
                       (int)*(short *)(&DAT_8010b400 + **(short **)(DAT_80112db0 + 0x189c) * 8),6);
  iVar7 = 0x16b4;
  *(undefined *)(DAT_80112db0 + 0x16b0) = uVar1;
  do {
    iVar5 = DAT_80112db0 + iVar7;
    func_0x800ac7f8(DAT_80112db0 + iVar8,0,0,0,0);
    iVar4 = 0;
    cVar3 = '\0';
    sVar2 = 0x58;
    pcVar6 = (char *)(iVar5 + 0xd);
    do {
      pcVar6[-10] = '\x04';
      pcVar6[-6] = 'd';
      pcVar6[-9] = -0x80;
      pcVar6[-8] = -0x80;
      pcVar6[-7] = -0x80;
      *(undefined2 *)(pcVar6 + -5) = 0x70;
      *(short *)(pcVar6 + -3) = sVar2;
      *(undefined2 *)(pcVar6 + 3) = 0x87;
      *(undefined2 *)(pcVar6 + 5) = 0x12;
      pcVar6[-1] = '\0';
      *pcVar6 = cVar3;
      pcVar6 = pcVar6 + 0x14;
      cVar3 = cVar3 + '\x12';
      iVar4 = iVar4 + 1;
      sVar2 = sVar2 + 0x18;
    } while (iVar4 < 0xb);
    iVar8 = iVar8 + 0x18;
    iVar9 = iVar9 + 1;
    iVar7 = iVar7 + 0xdc;
  } while (iVar9 < 2);
  func_0x8002db4c(0x3e);
  return;
}



/* 800edf84 */
/* upstream candidate. invokes trap */


void overlay_2_o2_brief_progress_draw_800edf84(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  short local_1e;
  undefined2 local_1c;
  short local_1a;
  undefined local_18;
  undefined local_17;
  undefined local_16;
  undefined local_15;
  undefined local_14;
  undefined local_13;
  undefined local_12;
  undefined local_10;
  undefined local_f;
  undefined local_e;
  undefined local_c;
  undefined local_b;
  undefined local_a;
  
  local_15 = 0;
  local_28 = 0x6b;
  local_26 = 0x97;
  local_24 = 0x6d;
  local_22 = 0x97;
  local_20 = 0x6b;
  iVar1 = *(int *)(DAT_80112db0 + 0xf40) * 0x6a;
  iVar3 = *(int *)(DAT_80112db0 + 0xf3c);
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  local_1c = 0x6d;
  local_1e = (short)(iVar1 / iVar3) + 0x97;
  iVar1 = *(int *)(DAT_80112db0 + 0xf40) * 0x6a;
  iVar3 = *(int *)(DAT_80112db0 + 0xf3c);
  if (iVar3 == 0) {
    trap(0x1c00);
  }
  if ((iVar3 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  local_16 = 0xd5;
  local_12 = 0xd5;
  local_e = 0xd5;
  local_a = 0xd5;
  local_18 = 0xe5;
  local_17 = 0xe5;
  local_14 = 0xe5;
  local_13 = 0xe5;
  local_10 = 0xe5;
  local_f = 0xe5;
  local_c = 0xe5;
  local_b = 0xe5;
  local_1a = (short)(iVar1 / iVar3) + 0x97;
  uVar2 = overlay_2_o2_poly_g4_800f7244(&local_28,*(undefined4 *)(DAT_80112dc4 + 0x274),
                       *(undefined4 *)(DAT_80112dc4 + 8));
  *(undefined4 *)(DAT_80112dc4 + 0x274) = uVar2;
  return;
}



/* 800ee0d8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_choices_tick_800ee0d8(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  
  iVar3 = DAT_80112db0;
  puVar5 = (uint *)(DAT_80112db0 + *(int *)(_DAT_800bce60 + 4) * 0xdc + 0x16b4);
  puVar7 = (uint *)(DAT_80112db0 + *(int *)(_DAT_800bce60 + 4) * 0x18 + 0x186c);
  puVar6 = *(uint **)(DAT_80112dc4 + 8);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar7 = *puVar7 & 0xff000000 | *puVar6 & 0xffffff;
  *puVar6 = *puVar6 & 0xff000000 | (uint)puVar7 & 0xffffff;
  puVar7 = puVar7 + 3;
  if ((&DAT_8010b406)[**(short **)(iVar3 + 0x189c) * 8] != '\b') {
    iVar4 = 0;
    do {
      sVar1 = *(short *)(iVar3 + 0x16b2);
      iVar2 = (int)sVar1;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 3;
      }
      iVar4 = iVar4 + 1;
      *(ushort *)((int)puVar5 + 0xe) = (sVar1 + (short)(iVar2 >> 2) * -4 + 0x128) * 0x40 | 0x16;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar5 = *puVar5 & 0xff000000 | *puVar6 & 0xffffff;
      *puVar6 = *puVar6 & 0xff000000 | (uint)puVar5 & 0xffffff;
      puVar5 = puVar5 + 5;
    } while (iVar4 < 0xb);
    iVar3 = (uint)*(ushort *)(DAT_80112db0 + 0x16b2) << 0x10;
    iVar3 = ((iVar3 >> 0x10) - (iVar3 >> 0x1f) >> 1) << 0x10;
    iVar4 = iVar3 >> 0x10;
    func_0x800ac7f8(puVar7,0,0,
                    (int)(((iVar4 + (iVar4 - (iVar3 >> 0x1f) >> 1) * -2) * 0x10000 >> 10) + 0x240U &
                         0x3ff) >> 6 | 0x10,0);
                    /* Probable PsyQ macro: addPrim(). */
    *puVar7 = *puVar7 & 0xff000000 | *puVar6 & 0xffffff;
    *puVar6 = *puVar6 & 0xff000000 | (uint)puVar7 & 0xffffff;
  }
  iVar3 = overlay_2_o2_fade_state_800dee84(5);
  if (iVar3 == 0) {
    if ((int)*(short *)(DAT_80112db0 + 0x16b2) <
        *(int *)(&DAT_8010b388 + (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14) + -2) {
      *(undefined *)(DAT_80112db0 + 0x16b1) = 0;
      *(short *)(DAT_80112db0 + 0x16b2) = *(short *)(DAT_80112db0 + 0x16b2) + 1;
      overlay_2_o2_fade_set_800dee08(5,1,0,10);
    }
    else {
      *(undefined4 *)(DAT_80112dc4 + 0x128) = 1;
    }
  }
  overlay_2_o2_flag_800def94(1,(&DAT_8010b38c)
                 [*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                  (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14]);
  if (((&DAT_8010b38c)
       [*(short *)(DAT_80112db0 + 0x16b2) * 2 + (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14] !=
       '\0') && (iVar3 = overlay_2_o2_fade_state_800dee84(3), iVar3 == 0)) {
    if (*(int *)(DAT_80112dc4 + 0x128) == 0) {
      overlay_2_o2_fade_set_800dee08(3,1,0,10);
    }
    *(undefined *)(DAT_80112db0 + 0x16b1) = 1;
  }
  overlay_2_o2_flag_800def94(2,*(undefined *)
                  (*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                   (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14 + -0x7fef4c73));
  if ((*(char *)(*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                 (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14 + -0x7fef4c73) != '\0') &&
     (iVar3 = overlay_2_o2_fade_state_800dee84(4), iVar3 == 0)) {
    if (*(int *)(DAT_80112dc4 + 0x128) == 0) {
      overlay_2_o2_fade_set_800dee08(4,1,0,10);
    }
    *(undefined *)(DAT_80112db0 + 0x16b1) = 2;
  }
  overlay_2_o2_flag_800def94(3,*(undefined *)(DAT_80112db0 + 0x16b1));
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
    iVar3 = overlay_2_o2_fade_state_800dee84(3);
    if (iVar3 == 2) {
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    }
    iVar3 = overlay_2_o2_fade_state_800dee84(4);
    if (iVar3 == 2) {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
    }
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
  }
  return;
}



/* 800ee570 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_brief_choices_final_tick_800ee570(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  uint *puVar7;
  
  iVar2 = DAT_80112db0;
  iVar4 = 0;
  puVar3 = (uint *)(DAT_80112db0 + *(int *)(_DAT_800bce60 + 4) * 0xdc + 0x16b4);
  puVar6 = (uint *)(DAT_80112db0 + *(int *)(_DAT_800bce60 + 4) * 0x18 + 0x186c);
  puVar5 = *(uint **)(DAT_80112dc4 + 8);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar6 = *puVar6 & 0xff000000 | *puVar5 & 0xffffff;
  puVar7 = puVar6 + 3;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puVar6 & 0xffffff;
  do {
    iVar1 = (int)*(short *)(iVar2 + 0x16b2);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 3;
    }
    iVar4 = iVar4 + 1;
    *(ushort *)((int)puVar3 + 0xe) =
         (*(short *)(iVar2 + 0x16b2) + (short)(iVar1 >> 2) * -4 + 0x128) * 0x40 | 0x16;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar3 = *puVar3 & 0xff000000 | *puVar5 & 0xffffff;
    *puVar5 = *puVar5 & 0xff000000 | (uint)puVar3 & 0xffffff;
    puVar3 = puVar3 + 5;
  } while (iVar4 < 0xb);
  iVar2 = (uint)*(ushort *)(DAT_80112db0 + 0x16b2) << 0x10;
  iVar2 = ((iVar2 >> 0x10) - (iVar2 >> 0x1f) >> 1) << 0x10;
  iVar4 = iVar2 >> 0x10;
  func_0x800ac7f8(puVar7,0,0,
                  (int)(((iVar4 + (iVar4 - (iVar2 >> 0x1f) >> 1) * -2) * 0x10000 >> 10) + 0x240U &
                       0x3ff) >> 6 | 0x10,0);
                    /* Probable PsyQ macro: addPrim(). */
  *puVar7 = *puVar7 & 0xff000000 | *puVar5 & 0xffffff;
  *puVar5 = *puVar5 & 0xff000000 | (uint)puVar7 & 0xffffff;
  iVar2 = overlay_2_o2_fade_state_800dee84(5);
  if (iVar2 == 0) {
    if ((int)*(short *)(DAT_80112db0 + 0x16b2) <
        *(int *)(&DAT_8010b388 + (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14) + -1) {
      *(undefined *)(DAT_80112db0 + 0x16b1) = 0;
      *(short *)(DAT_80112db0 + 0x16b2) = *(short *)(DAT_80112db0 + 0x16b2) + 1;
      overlay_2_o2_fade_set_800dee08(5,1,0,10);
    }
    else {
      *(undefined4 *)(DAT_80112dc4 + 0x128) = 1;
    }
  }
  overlay_2_o2_flag_800def94(1,(&DAT_8010b38c)
                 [*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                  (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14]);
  if (((&DAT_8010b38c)
       [*(short *)(DAT_80112db0 + 0x16b2) * 2 + (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14] !=
       '\0') && (iVar2 = overlay_2_o2_fade_state_800dee84(3), iVar2 == 0)) {
    if (*(int *)(DAT_80112dc4 + 0x128) == 0) {
      overlay_2_o2_fade_set_800dee08(3,1,0,10);
    }
    *(undefined *)(DAT_80112db0 + 0x16b1) = 1;
  }
  overlay_2_o2_flag_800def94(2,*(undefined *)
                  (*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                   (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14 + -0x7fef4c73));
  if ((*(char *)(*(short *)(DAT_80112db0 + 0x16b2) * 2 +
                 (uint)*(byte *)(DAT_80112db0 + 0x16b0) * 0x14 + -0x7fef4c73) != '\0') &&
     (iVar2 = overlay_2_o2_fade_state_800dee84(4), iVar2 == 0)) {
    if (*(int *)(DAT_80112dc4 + 0x128) == 0) {
      overlay_2_o2_fade_set_800dee08(4,1,0,10);
    }
    *(undefined *)(DAT_80112db0 + 0x16b1) = 2;
  }
  overlay_2_o2_flag_800def94(3,*(undefined *)(DAT_80112db0 + 0x16b1));
  if ((*(uint *)(_DAT_800bce60 + 300) & 0x10) != 0) {
    iVar2 = overlay_2_o2_fade_state_800dee84(3);
    if (iVar2 == 2) {
      overlay_2_o2_fade_set_800dee08(3,3,0xffffffff,0xffffffff);
    }
    iVar2 = overlay_2_o2_fade_state_800dee84(4);
    if (iVar2 == 2) {
      overlay_2_o2_fade_set_800dee08(4,3,0xffffffff,0xffffffff);
    }
    overlay_2_o2_fade_set_800dee08(5,3,0xffffffff,0xffffffff);
  }
  return;
}



/* 800ee9e4 */
/* upstream candidate. loop / visible returns 0 */


uint overlay_2_o2_brief_lines_800ee9e4(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iStack_58;
  int iStack_54;
  short sStack_40;
  short sStack_38;
  short sStack_30;
  
  sVar8 = *(short *)(DAT_80112dc4 + 0x86);
  if (-1 < sVar8) {
    if (sVar8 < 3) {
      return 0;
    }
    if (sVar8 == 0xf) {
      return 0;
    }
  }
  if ((*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) || (0x16 < *(int *)(DAT_80112db0 + 0x10))) {
    overlay_2_o2_menu_tile_800e1040(0,0xf0,0xa0,2,0);
    overlay_2_o2_menu_tile_800e1040(0xa0,0xf0,0xa0,2,0);
    overlay_2_o2_menu_line_800e0f88(0xa0,0,0xa0,0xf0);
    iVar5 = 0x1e0;
  }
  else {
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0xa0) / 0x17;
    overlay_2_o2_menu_tile_800e1040(0xa0 - iVar5,0xf0,iVar5,2,0);
    overlay_2_o2_menu_tile_800e1040(0xa0,0xf0,(*(int *)(DAT_80112db0 + 0x10) * 0xa0) / 0x17,2,0);
    overlay_2_o2_menu_line_800e0f88(0xa0,0xf0 - (*(int *)(DAT_80112db0 + 0x10) * 0xf0) / 0x17,0xa0);
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0xf0) / 0x17 + 0xf0;
  }
  overlay_2_o2_menu_line_800e0f88(0xa0,0xf0,0xa0,iVar5);
  if (*(int *)(DAT_80112db0 + 0x28) == 1) {
    if (*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) {
LAB_800eef20:
      overlay_2_o2_menu_tile_800e1040(0x14,0xdc,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0x14,0x104,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x104,0x78,2,0);
      overlay_2_o2_menu_line_800e0f88(0x8c,0x3c,0x8c,0xdc);
      overlay_2_o2_menu_line_800e0f88(0xb4,0x3c,0xb4,0xdc);
      overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,0x1a4);
      overlay_2_o2_menu_line_800e0f88(0xb4,0x104,0xb4,0x1a4);
      overlay_2_o2_menu_tile_800e1040(0x14,0x3c,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x3c,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0x14,0x1a4,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x1a4,0x78,2,0);
      overlay_2_o2_menu_line_800e0f88(0x14,0x3c,0x14,0xdc);
      overlay_2_o2_menu_line_800e0f88(300,0x3c,300,0xdc);
      overlay_2_o2_menu_line_800e0f88(0x14,0x104,0x14,0x1a4);
      uVar3 = 300;
      uVar4 = 300;
      iVar5 = 0x1a4;
    }
    else {
      iVar5 = *(int *)(DAT_80112db0 + 0x10);
      if (iVar5 < 0xb) {
        iVar7 = ((iVar5 * 0x78) / 0xb) * 0x10000 >> 0x10;
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0xdc,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x104,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x104,iVar7,2,0);
        iVar5 = ((iVar5 * 0xa0) / 0xb) * 0x10000 >> 0x10;
        iVar7 = 0xdc - iVar5;
        overlay_2_o2_menu_line_800e0f88(0x8c,iVar7,0x8c,0xdc);
        overlay_2_o2_menu_line_800e0f88(0xb4,iVar7,0xb4,0xdc);
        iVar5 = iVar5 + 0x104;
        overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,iVar5);
        uVar3 = 0xb4;
        uVar4 = 0xb4;
      }
      else {
        if (0x16 < iVar5) goto LAB_800eef20;
        overlay_2_o2_menu_tile_800e1040(0x14,0xdc,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0x14,0x104,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x104,0x78,2,0);
        overlay_2_o2_menu_line_800e0f88(0x8c,0x3c,0x8c,0xdc);
        overlay_2_o2_menu_line_800e0f88(0xb4,0x3c,0xb4,0xdc);
        overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,0x1a4);
        overlay_2_o2_menu_line_800e0f88(0xb4,0x104,0xb4,0x1a4);
        iVar7 = (iVar5 + -0xb) * 0xa0000 >> 0x10;
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x3c,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x3c,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x1a4,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x1a4,iVar7,2,0);
        iVar5 = (((iVar5 + -0xb) * 0xa0) / 0xc) * 0x10000 >> 0x10;
        iVar7 = 0xdc - iVar5;
        overlay_2_o2_menu_line_800e0f88(0x14,iVar7,0x14,0xdc);
        overlay_2_o2_menu_line_800e0f88(300,iVar7,300,0xdc);
        iVar5 = iVar5 + 0x104;
        overlay_2_o2_menu_line_800e0f88(0x14,0x104,0x14,iVar5);
        uVar3 = 300;
        uVar4 = 300;
      }
    }
    overlay_2_o2_menu_line_800e0f88(uVar3,0x104,uVar4,iVar5);
  }
  if (*(uint *)(DAT_80112db0 + 0x28) != 0) {
    return *(uint *)(DAT_80112db0 + 0x28);
  }
  if ((*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) || (6 < *(int *)(DAT_80112db0 + 0x10))) {
    overlay_2_o2_menu_tile_800e1040(0x50,0x122,0x50,2,0);
    iVar5 = 0x50;
  }
  else {
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0x50) / 7;
    overlay_2_o2_menu_tile_800e1040(0xa0 - iVar5,0x122,iVar5,2,0);
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0x50) / 7;
  }
  overlay_2_o2_menu_tile_800e1040(0xa0,0x122,iVar5,2,0);
  if (*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) {
LAB_800ef26c:
    overlay_2_o2_menu_tile_800e1040(0x50,0x49,0x50,2,0);
    iVar7 = 0xa0;
    iVar5 = 0x50;
  }
  else {
    iVar5 = *(int *)(DAT_80112db0 + 0x10);
    if (iVar5 < 0x17) goto LAB_800ef2a0;
    if (0x1d < iVar5) goto LAB_800ef26c;
    overlay_2_o2_menu_tile_800e1040(0x50,0x49,((iVar5 + -0x17) * 0x50) / 7,2,0);
    iVar5 = ((*(int *)(DAT_80112db0 + 0x10) + -0x17) * 0x50) / 7;
    iVar7 = 0xf0 - iVar5;
  }
  overlay_2_o2_menu_tile_800e1040(iVar7,0x49,iVar5,2,0);
LAB_800ef2a0:
  uVar1 = (uint)(*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9);
  if (uVar1 == 0) {
    iVar5 = *(int *)(DAT_80112db0 + 0x10);
    uVar1 = (uint)(iVar5 < 7);
    if (uVar1 == 0) {
      uVar1 = (uint)(iVar5 < 0x17);
      iStack_58 = 0x10;
      if (uVar1 != 0) {
        iStack_58 = iVar5 + -7;
      }
    }
    else {
      iStack_58 = 0;
    }
  }
  else {
    iStack_58 = 0x10;
  }
  sStack_38 = 0x50;
  sStack_30 = 0x123;
  iVar5 = 0x122;
  sStack_40 = 0xf0;
  iStack_54 = 1;
  if (0 < iStack_58) {
    do {
      iVar9 = iStack_54 * -0x80 + 0xc00;
      iVar7 = func_0x800a61c8(iVar9);
      iVar7 = iVar7 * 0x36;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      iVar2 = func_0x800a60f8(iVar9);
      iVar2 = iVar2 * 0x6c;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      sVar8 = (short)(iVar7 >> 0xc);
      iVar11 = sVar8 + 0x50;
      iVar7 = 0xb6 - (short)(iVar2 >> 0xc);
      overlay_2_o2_menu_line_800e0f88((int)sStack_38,(int)(short)iVar5,iVar11,iVar7);
      iVar10 = 0xf0 - sVar8;
      overlay_2_o2_menu_line_800e0f88((int)sStack_40,(int)(short)iVar5,iVar10,iVar7);
      iVar5 = 0xb6 - (iVar2 >> 0xc);
      iVar7 = func_0x800a60f8(iVar9);
      iVar7 = iVar7 * 0x6d;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      sVar6 = (short)(iVar7 >> 0xc);
      iVar7 = 0xb6 - sVar6;
      overlay_2_o2_menu_line_800e0f88((int)sStack_38,(int)sStack_30,iVar11,iVar7);
      overlay_2_o2_menu_line_800e0f88((int)sStack_40,(int)sStack_30,iVar10,iVar7);
      sStack_30 = 0xb6 - sVar6;
      iStack_54 = iStack_54 + 1;
      uVar1 = (uint)(iStack_58 < iStack_54);
      sStack_40 = 0xf0 - sVar8;
      sStack_38 = sVar8 + 0x50;
    } while (uVar1 == 0);
  }
  return uVar1;
}



/* 800ee9ec */
/* unresolved. loop / visible returns 0 */


uint overlay_2_entry_800ee9ec(void)

{
  int in_v0;
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int local_58;
  int local_54;
  short local_40;
  short local_38;
  short local_30;
  
  sVar8 = *(short *)(in_v0 + 0x86);
  if (-1 < sVar8) {
    if (sVar8 < 3) {
      return 0;
    }
    if (sVar8 == 0xf) {
      return 0;
    }
  }
  if ((*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) || (0x16 < *(int *)(DAT_80112db0 + 0x10))) {
    overlay_2_o2_menu_tile_800e1040(0,0xf0,0xa0,2,0);
    overlay_2_o2_menu_tile_800e1040(0xa0,0xf0,0xa0,2,0);
    overlay_2_o2_menu_line_800e0f88(0xa0,0,0xa0,0xf0);
    iVar5 = 0x1e0;
  }
  else {
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0xa0) / 0x17;
    overlay_2_o2_menu_tile_800e1040(0xa0 - iVar5,0xf0,iVar5,2,0);
    overlay_2_o2_menu_tile_800e1040(0xa0,0xf0,(*(int *)(DAT_80112db0 + 0x10) * 0xa0) / 0x17,2,0);
    overlay_2_o2_menu_line_800e0f88(0xa0,0xf0 - (*(int *)(DAT_80112db0 + 0x10) * 0xf0) / 0x17,0xa0);
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0xf0) / 0x17 + 0xf0;
  }
  overlay_2_o2_menu_line_800e0f88(0xa0,0xf0,0xa0,iVar5);
  if (*(int *)(DAT_80112db0 + 0x28) == 1) {
    if (*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) {
LAB_800eef20:
      overlay_2_o2_menu_tile_800e1040(0x14,0xdc,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0x14,0x104,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x104,0x78,2,0);
      overlay_2_o2_menu_line_800e0f88(0x8c,0x3c,0x8c,0xdc);
      overlay_2_o2_menu_line_800e0f88(0xb4,0x3c,0xb4,0xdc);
      overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,0x1a4);
      overlay_2_o2_menu_line_800e0f88(0xb4,0x104,0xb4,0x1a4);
      overlay_2_o2_menu_tile_800e1040(0x14,0x3c,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x3c,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0x14,0x1a4,0x78,2,0);
      overlay_2_o2_menu_tile_800e1040(0xb4,0x1a4,0x78,2,0);
      overlay_2_o2_menu_line_800e0f88(0x14,0x3c,0x14,0xdc);
      overlay_2_o2_menu_line_800e0f88(300,0x3c,300,0xdc);
      overlay_2_o2_menu_line_800e0f88(0x14,0x104,0x14,0x1a4);
      uVar3 = 300;
      uVar4 = 300;
      iVar5 = 0x1a4;
    }
    else {
      iVar5 = *(int *)(DAT_80112db0 + 0x10);
      if (iVar5 < 0xb) {
        iVar7 = ((iVar5 * 0x78) / 0xb) * 0x10000 >> 0x10;
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0xdc,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x104,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x104,iVar7,2,0);
        iVar5 = ((iVar5 * 0xa0) / 0xb) * 0x10000 >> 0x10;
        iVar7 = 0xdc - iVar5;
        overlay_2_o2_menu_line_800e0f88(0x8c,iVar7,0x8c,0xdc);
        overlay_2_o2_menu_line_800e0f88(0xb4,iVar7,0xb4,0xdc);
        iVar5 = iVar5 + 0x104;
        overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,iVar5);
        uVar3 = 0xb4;
        uVar4 = 0xb4;
      }
      else {
        if (0x16 < iVar5) goto LAB_800eef20;
        overlay_2_o2_menu_tile_800e1040(0x14,0xdc,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0xdc,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0x14,0x104,0x78,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x104,0x78,2,0);
        overlay_2_o2_menu_line_800e0f88(0x8c,0x3c,0x8c,0xdc);
        overlay_2_o2_menu_line_800e0f88(0xb4,0x3c,0xb4,0xdc);
        overlay_2_o2_menu_line_800e0f88(0x8c,0x104,0x8c,0x1a4);
        overlay_2_o2_menu_line_800e0f88(0xb4,0x104,0xb4,0x1a4);
        iVar7 = (iVar5 + -0xb) * 0xa0000 >> 0x10;
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x3c,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x3c,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0x8c - iVar7,0x1a4,iVar7,2,0);
        overlay_2_o2_menu_tile_800e1040(0xb4,0x1a4,iVar7,2,0);
        iVar5 = (((iVar5 + -0xb) * 0xa0) / 0xc) * 0x10000 >> 0x10;
        iVar7 = 0xdc - iVar5;
        overlay_2_o2_menu_line_800e0f88(0x14,iVar7,0x14,0xdc);
        overlay_2_o2_menu_line_800e0f88(300,iVar7,300,0xdc);
        iVar5 = iVar5 + 0x104;
        overlay_2_o2_menu_line_800e0f88(0x14,0x104,0x14,iVar5);
        uVar3 = 300;
        uVar4 = 300;
      }
    }
    overlay_2_o2_menu_line_800e0f88(uVar3,0x104,uVar4,iVar5);
  }
  if (*(uint *)(DAT_80112db0 + 0x28) != 0) {
    return *(uint *)(DAT_80112db0 + 0x28);
  }
  if ((*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) || (6 < *(int *)(DAT_80112db0 + 0x10))) {
    overlay_2_o2_menu_tile_800e1040(0x50,0x122,0x50,2,0);
    iVar5 = 0x50;
  }
  else {
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0x50) / 7;
    overlay_2_o2_menu_tile_800e1040(0xa0 - iVar5,0x122,iVar5,2,0);
    iVar5 = (*(int *)(DAT_80112db0 + 0x10) * 0x50) / 7;
  }
  overlay_2_o2_menu_tile_800e1040(0xa0,0x122,iVar5,2,0);
  if (*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9) {
LAB_800ef26c:
    overlay_2_o2_menu_tile_800e1040(0x50,0x49,0x50,2,0);
    iVar7 = 0xa0;
    iVar5 = 0x50;
  }
  else {
    iVar5 = *(int *)(DAT_80112db0 + 0x10);
    if (iVar5 < 0x17) goto LAB_800ef2a0;
    if (0x1d < iVar5) goto LAB_800ef26c;
    overlay_2_o2_menu_tile_800e1040(0x50,0x49,((iVar5 + -0x17) * 0x50) / 7,2,0);
    iVar5 = ((*(int *)(DAT_80112db0 + 0x10) + -0x17) * 0x50) / 7;
    iVar7 = 0xf0 - iVar5;
  }
  overlay_2_o2_menu_tile_800e1040(iVar7,0x49,iVar5,2,0);
LAB_800ef2a0:
  uVar1 = (uint)(*(ushort *)(DAT_80112dc4 + 0x86) - 5 < 9);
  if (uVar1 == 0) {
    iVar5 = *(int *)(DAT_80112db0 + 0x10);
    uVar1 = (uint)(iVar5 < 7);
    if (uVar1 == 0) {
      uVar1 = (uint)(iVar5 < 0x17);
      local_58 = 0x10;
      if (uVar1 != 0) {
        local_58 = iVar5 + -7;
      }
    }
    else {
      local_58 = 0;
    }
  }
  else {
    local_58 = 0x10;
  }
  local_38 = 0x50;
  local_30 = 0x123;
  iVar5 = 0x122;
  local_40 = 0xf0;
  local_54 = 1;
  if (0 < local_58) {
    do {
      iVar9 = local_54 * -0x80 + 0xc00;
      iVar7 = func_0x800a61c8(iVar9);
      iVar7 = iVar7 * 0x36;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      iVar2 = func_0x800a60f8(iVar9);
      iVar2 = iVar2 * 0x6c;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      sVar8 = (short)(iVar7 >> 0xc);
      iVar11 = sVar8 + 0x50;
      iVar7 = 0xb6 - (short)(iVar2 >> 0xc);
      overlay_2_o2_menu_line_800e0f88((int)local_38,(int)(short)iVar5,iVar11,iVar7);
      iVar10 = 0xf0 - sVar8;
      overlay_2_o2_menu_line_800e0f88((int)local_40,(int)(short)iVar5,iVar10,iVar7);
      iVar5 = 0xb6 - (iVar2 >> 0xc);
      iVar7 = func_0x800a60f8(iVar9);
      iVar7 = iVar7 * 0x6d;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      sVar6 = (short)(iVar7 >> 0xc);
      iVar7 = 0xb6 - sVar6;
      overlay_2_o2_menu_line_800e0f88((int)local_38,(int)local_30,iVar11,iVar7);
      overlay_2_o2_menu_line_800e0f88((int)local_40,(int)local_30,iVar10,iVar7);
      local_30 = 0xb6 - sVar6;
      local_54 = local_54 + 1;
      uVar1 = (uint)(local_58 < local_54);
      local_40 = 0xf0 - sVar8;
      local_38 = sVar8 + 0x50;
    } while (uVar1 == 0);
  }
  return uVar1;
}



/* 800ef4f4 */
/* upstream candidate. switch dispatch / loop / invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_2_o2_brief_panels_800ef4f4(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  undefined4 unaff_s1;
  int iVar15;
  int iVar16;
  short sVar17;
  int iVar18;
  int iVar19;
  
  iVar16 = 0;
  iVar15 = 0x52c;
  iVar13 = 0;
  iVar14 = 0;
  puVar12 = *(uint **)(DAT_80112dc4 + 8);
  do {
    puVar11 = (uint *)(DAT_80112db0 + *(int *)(_DAT_800bce60 + 4) * 0x280 + 0x2c + iVar14 * 8);
    switch(*(undefined2 *)(DAT_80112db0 + iVar13 + 0x52c)) {
    case 1:
      iVar10 = DAT_80112db0 + iVar13;
      iVar9 = (int)*(short *)(iVar10 + 0x52e);
      iVar6 = *(int *)(DAT_80112db0 + 0x10);
      if (iVar9 <= iVar6) {
        iVar7 = (int)*(short *)(iVar10 + 0x530);
        if (iVar6 < iVar7) {
          iVar19 = ((int)*(short *)(iVar10 + 0x53c) - (int)*(short *)(iVar10 + 0x534)) *
                   (iVar6 - iVar9);
          iVar7 = iVar7 - iVar9;
          sVar2 = (short)(iVar19 / iVar7);
          if (iVar7 == 0) {
            trap(0x1c00);
          }
          if ((iVar7 == -1) && (iVar19 == -0x80000000)) {
            trap(0x1800);
          }
          iVar6 = ((int)*(short *)(iVar10 + 0x540) - (int)*(short *)(iVar10 + 0x538)) *
                  (iVar6 - iVar9);
          if (iVar7 == 0) {
            trap(0x1c00);
          }
          if ((iVar7 == -1) && (iVar6 == -0x80000000)) {
            trap(0x1800);
          }
          sVar17 = (short)(iVar6 / iVar7);
          sVar5 = *(short *)(iVar10 + 0x534);
          sVar1 = *(short *)(iVar10 + 0x536);
          sVar3 = *(short *)(iVar10 + 0x538);
          *(short *)((int)puVar11 + 10) = sVar1;
LAB_800efd04:
          *(short *)((int)puVar11 + 0x12) = sVar1;
          *(short *)((int)puVar11 + 0x1a) = sVar1 + 2;
          *(short *)((int)puVar11 + 0x22) = sVar1 + 2;
          sVar5 = sVar5 + sVar2;
          *(short *)(puVar11 + 2) = sVar5;
          *(short *)(puVar11 + 6) = sVar5;
          sVar5 = sVar5 + sVar3 + sVar17;
          *(short *)(puVar11 + 4) = sVar5;
          *(short *)(puVar11 + 8) = sVar5;
          uVar4 = *puVar11;
        }
        else {
          if (*(short *)(iVar10 + 0x532) <= iVar6) {
            *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(iVar10 + 0x53c);
            *(undefined2 *)((int)puVar11 + 10) = *(undefined2 *)(iVar10 + 0x53e);
            *(short *)(puVar11 + 4) = *(short *)(iVar10 + 0x53c) + *(short *)(iVar10 + 0x540);
            *(undefined2 *)((int)puVar11 + 0x12) = *(undefined2 *)(iVar10 + 0x53e);
            *(undefined2 *)(puVar11 + 6) = *(undefined2 *)(iVar10 + 0x53c);
            *(short *)((int)puVar11 + 0x1a) =
                 *(short *)(iVar10 + 0x53e) + *(short *)(iVar10 + 0x542);
            *(short *)(puVar11 + 8) = *(short *)(iVar10 + 0x53c) + *(short *)(iVar10 + 0x540);
            *(short *)((int)puVar11 + 0x22) =
                 *(short *)(iVar10 + 0x53e) + *(short *)(iVar10 + 0x542);
                    /* Probable PsyQ macro: addPrim(). */
            *puVar11 = *puVar11 & 0xff000000 | *puVar12 & 0xffffff;
            *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
            *(undefined2 *)(iVar10 + 0x52c) = 2;
            break;
          }
          iVar19 = ((int)*(short *)(iVar10 + 0x53e) - (int)*(short *)(iVar10 + 0x536)) *
                   (iVar6 - iVar7);
          iVar9 = *(short *)(iVar10 + 0x532) - iVar7;
          if (iVar9 == 0) {
            trap(0x1c00);
          }
          if ((iVar9 == -1) && (iVar19 == -0x80000000)) {
            trap(0x1800);
          }
          iVar6 = ((int)*(short *)(iVar10 + 0x542) - (int)*(short *)(iVar10 + 0x53a)) *
                  (iVar6 - iVar7);
          if (iVar9 == 0) {
            trap(0x1c00);
          }
          if ((iVar9 == -1) && (iVar6 == -0x80000000)) {
            trap(0x1800);
          }
          sVar2 = *(short *)(iVar10 + 0x53c);
          sVar17 = *(short *)(iVar10 + 0x53a);
          sVar1 = *(short *)(iVar10 + 0x540);
          sVar3 = *(short *)(iVar10 + 0x536);
          *(short *)(puVar11 + 2) = sVar2;
          *(short *)(puVar11 + 6) = sVar2;
          sVar2 = sVar2 + sVar1;
          *(short *)(puVar11 + 4) = sVar2;
          *(short *)(puVar11 + 8) = sVar2;
          uVar4 = *puVar11;
          sVar3 = sVar3 + (short)(iVar19 / iVar9);
          *(short *)((int)puVar11 + 10) = sVar3;
          *(short *)((int)puVar11 + 0x12) = sVar3;
          sVar3 = sVar3 + sVar17 + (short)(iVar6 / iVar9);
          *(short *)((int)puVar11 + 0x1a) = sVar3;
          *(short *)((int)puVar11 + 0x22) = sVar3;
        }
LAB_800efd34:
                    /* Probable PsyQ macro: addPrim(). */
        *puVar11 = uVar4 & 0xff000000 | *puVar12 & 0xffffff;
        *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
      }
      break;
    case 2:
      iVar6 = DAT_80112db0 + iVar13;
      *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(iVar6 + 0x53c);
      *(undefined2 *)((int)puVar11 + 10) = *(undefined2 *)(iVar6 + 0x53e);
      *(short *)(puVar11 + 4) = *(short *)(iVar6 + 0x53c) + *(short *)(iVar6 + 0x540);
      *(undefined2 *)((int)puVar11 + 0x12) = *(undefined2 *)(iVar6 + 0x53e);
      *(undefined2 *)(puVar11 + 6) = *(undefined2 *)(iVar6 + 0x53c);
      *(short *)((int)puVar11 + 0x1a) = *(short *)(iVar6 + 0x53e) + *(short *)(iVar6 + 0x542);
      *(short *)(puVar11 + 8) = *(short *)(iVar6 + 0x53c) + *(short *)(iVar6 + 0x540);
      uVar4 = *puVar11;
      *(short *)((int)puVar11 + 0x22) = *(short *)(iVar6 + 0x53e) + *(short *)(iVar6 + 0x542);
      goto LAB_800effc8;
    case 3:
      iVar9 = DAT_80112db0 + iVar13;
      iVar10 = (int)*(short *)(iVar9 + 0x52e);
      iVar6 = *(int *)(DAT_80112db0 + 0x10);
      if (iVar10 <= iVar6) {
        iVar7 = iVar6 - iVar10;
        if (iVar6 < *(short *)(iVar9 + 0x532)) {
          iVar6 = ((int)*(short *)(iVar9 + 0x53c) - (int)*(short *)(iVar9 + 0x534)) * iVar7;
          iVar10 = *(short *)(iVar9 + 0x532) - iVar10;
          if (iVar10 == 0) {
            trap(0x1c00);
          }
          if ((iVar10 == -1) && (iVar6 == -0x80000000)) {
            trap(0x1800);
          }
          iVar19 = ((int)*(short *)(iVar9 + 0x53e) - (int)*(short *)(iVar9 + 0x536)) * iVar7;
          if (iVar10 == 0) {
            trap(0x1c00);
          }
          if ((iVar10 == -1) && (iVar19 == -0x80000000)) {
            trap(0x1800);
          }
          iVar18 = ((int)*(short *)(iVar9 + 0x540) - (int)*(short *)(iVar9 + 0x538)) * iVar7;
          if (iVar10 == 0) {
            trap(0x1c00);
          }
          if ((iVar10 == -1) && (iVar18 == -0x80000000)) {
            trap(0x1800);
          }
          iVar7 = ((int)*(short *)(iVar9 + 0x542) - (int)*(short *)(iVar9 + 0x53a)) * iVar7;
          if (iVar10 == 0) {
            trap(0x1c00);
          }
          if ((iVar10 == -1) && (iVar7 == -0x80000000)) {
            trap(0x1800);
          }
          sVar2 = *(short *)(iVar9 + 0x536);
          sVar17 = *(short *)(iVar9 + 0x538);
          sVar1 = *(short *)(iVar9 + 0x53a);
          sVar3 = *(short *)(iVar9 + 0x534) + (short)(iVar6 / iVar10);
          *(short *)(puVar11 + 2) = sVar3;
          *(short *)(puVar11 + 6) = sVar3;
          sVar2 = sVar2 + (short)(iVar19 / iVar10);
          *(short *)((int)puVar11 + 10) = sVar2;
          *(short *)((int)puVar11 + 0x12) = sVar2;
          sVar3 = sVar3 + sVar17 + (short)(iVar18 / iVar10);
          *(short *)(puVar11 + 4) = sVar3;
          *(short *)(puVar11 + 8) = sVar3;
          uVar4 = *puVar11;
          sVar2 = sVar2 + sVar1 + (short)(iVar7 / iVar10);
          *(short *)((int)puVar11 + 0x1a) = sVar2;
          *(short *)((int)puVar11 + 0x22) = sVar2;
          goto LAB_800efd34;
        }
        *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(iVar9 + 0x53c);
        *(undefined2 *)((int)puVar11 + 10) = *(undefined2 *)(iVar9 + 0x53e);
        *(short *)(puVar11 + 4) = *(short *)(iVar9 + 0x53c) + *(short *)(iVar9 + 0x540);
        *(undefined2 *)((int)puVar11 + 0x12) = *(undefined2 *)(iVar9 + 0x53e);
        *(undefined2 *)(puVar11 + 6) = *(undefined2 *)(iVar9 + 0x53c);
        *(short *)((int)puVar11 + 0x1a) = *(short *)(iVar9 + 0x53e) + *(short *)(iVar9 + 0x542);
        *(short *)(puVar11 + 8) = *(short *)(iVar9 + 0x53c) + *(short *)(iVar9 + 0x540);
        *(short *)((int)puVar11 + 0x22) = *(short *)(iVar9 + 0x53e) + *(short *)(iVar9 + 0x542);
                    /* Probable PsyQ macro: addPrim(). */
        *puVar11 = *puVar11 & 0xff000000 | *puVar12 & 0xffffff;
        *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
        *(undefined2 *)(iVar9 + 0x52c) = 2;
      }
      break;
    case 4:
      iVar10 = DAT_80112db0 + iVar13;
      iVar9 = (int)*(short *)(iVar10 + 0x52e);
      iVar6 = *(int *)(DAT_80112db0 + 0x10);
      if (iVar9 <= iVar6) {
        iVar7 = (int)*(short *)(iVar10 + 0x530);
        if (iVar6 < iVar7) {
          iVar19 = ((int)*(short *)(iVar10 + 0x53e) - (int)*(short *)(iVar10 + 0x536)) *
                   (iVar6 - iVar9);
          iVar7 = iVar7 - iVar9;
          if (iVar7 == 0) {
            trap(0x1c00);
          }
          if ((iVar7 == -1) && (iVar19 == -0x80000000)) {
            trap(0x1800);
          }
          iVar6 = ((int)*(short *)(iVar10 + 0x542) - (int)*(short *)(iVar10 + 0x53a)) *
                  (iVar6 - iVar9);
          if (iVar7 == 0) {
            trap(0x1c00);
          }
          if ((iVar7 == -1) && (iVar6 == -0x80000000)) {
            trap(0x1800);
          }
          sVar2 = *(short *)(iVar10 + 0x534);
          sVar17 = *(short *)(iVar10 + 0x53a);
          sVar1 = *(short *)(iVar10 + 0x538);
          sVar3 = *(short *)(iVar10 + 0x536);
          *(short *)(puVar11 + 2) = sVar2;
          *(short *)(puVar11 + 6) = sVar2;
          sVar2 = sVar2 + sVar1;
          *(short *)(puVar11 + 4) = sVar2;
          *(short *)(puVar11 + 8) = sVar2;
          uVar4 = *puVar11;
          sVar3 = sVar3 + (short)(iVar19 / iVar7);
          *(short *)((int)puVar11 + 10) = sVar3;
          *(short *)((int)puVar11 + 0x12) = sVar3;
          sVar3 = sVar3 + sVar17 + (short)(iVar6 / iVar7);
          *(short *)((int)puVar11 + 0x1a) = sVar3;
          *(short *)((int)puVar11 + 0x22) = sVar3;
          goto LAB_800efd34;
        }
        if (iVar6 < *(short *)(iVar10 + 0x532)) {
          iVar19 = ((int)*(short *)(iVar10 + 0x53c) - (int)*(short *)(iVar10 + 0x534)) *
                   (iVar6 - iVar7);
          iVar9 = *(short *)(iVar10 + 0x532) - iVar7;
          sVar2 = (short)(iVar19 / iVar9);
          if (iVar9 == 0) {
            trap(0x1c00);
          }
          if ((iVar9 == -1) && (iVar19 == -0x80000000)) {
            trap(0x1800);
          }
          iVar6 = ((int)*(short *)(iVar10 + 0x540) - (int)*(short *)(iVar10 + 0x538)) *
                  (iVar6 - iVar7);
          sVar17 = (short)(iVar6 / iVar9);
          if (iVar9 == 0) {
            trap(0x1c00);
          }
          if ((iVar9 == -1) && (iVar6 == -0x80000000)) {
            trap(0x1800);
          }
          sVar5 = *(short *)(iVar10 + 0x534);
          sVar1 = *(short *)(iVar10 + 0x53e);
          sVar3 = *(short *)(iVar10 + 0x538);
          *(short *)((int)puVar11 + 10) = sVar1;
          goto LAB_800efd04;
        }
        *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(iVar10 + 0x53c);
        *(undefined2 *)((int)puVar11 + 10) = *(undefined2 *)(iVar10 + 0x53e);
        *(short *)(puVar11 + 4) = *(short *)(iVar10 + 0x53c) + *(short *)(iVar10 + 0x540);
        *(undefined2 *)((int)puVar11 + 0x12) = *(undefined2 *)(iVar10 + 0x53e);
        *(undefined2 *)(puVar11 + 6) = *(undefined2 *)(iVar10 + 0x53c);
        *(short *)((int)puVar11 + 0x1a) = *(short *)(iVar10 + 0x53e) + *(short *)(iVar10 + 0x542);
        *(short *)(puVar11 + 8) = *(short *)(iVar10 + 0x53c) + *(short *)(iVar10 + 0x540);
        *(short *)((int)puVar11 + 0x22) = *(short *)(iVar10 + 0x53e) + *(short *)(iVar10 + 0x542);
                    /* Probable PsyQ macro: addPrim(). */
        *puVar11 = *puVar11 & 0xff000000 | *puVar12 & 0xffffff;
        *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
        *(undefined2 *)(iVar10 + 0x52c) = 0;
      }
      break;
    case 5:
      iVar6 = DAT_80112db0 + iVar13;
      if (*(short *)(iVar6 + 0x54a) < *(short *)(iVar6 + 0x546)) {
        *(short *)(iVar6 + 0x54a) = *(short *)(iVar6 + 0x54a) + 1;
      }
      else {
        *(short *)(iVar6 + 0x548) = *(short *)(iVar6 + 0x548) + 1;
        *(undefined2 *)(iVar6 + 0x54a) = 0;
        if (*(short *)(iVar6 + 0x544) <= *(short *)(iVar6 + 0x548)) {
          *(undefined2 *)(iVar6 + 0x548) = 0;
        }
      }
      iVar6 = DAT_80112db0 + iVar13;
      pcVar8 = (char *)(DAT_80112db0 + iVar15 + *(short *)(iVar6 + 0x548) * 0x10 + 0x20);
      *(undefined2 *)((int)puVar11 + 0x16) = *(undefined2 *)(pcVar8 + 8);
      *(undefined2 *)((int)puVar11 + 0xe) = *(undefined2 *)(pcVar8 + 10);
      *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(iVar6 + 0x534);
      *(undefined2 *)((int)puVar11 + 10) = *(undefined2 *)(iVar6 + 0x536);
      *(short *)(puVar11 + 4) = *(short *)(iVar6 + 0x534) + *(short *)(iVar6 + 0x538);
      *(undefined2 *)((int)puVar11 + 0x12) = *(undefined2 *)(iVar6 + 0x536);
      *(undefined2 *)(puVar11 + 6) = *(undefined2 *)(iVar6 + 0x534);
      *(short *)((int)puVar11 + 0x1a) = *(short *)(iVar6 + 0x536) + *(short *)(iVar6 + 0x53a);
      *(short *)(puVar11 + 8) = *(short *)(iVar6 + 0x534) + *(short *)(iVar6 + 0x538);
      *(short *)((int)puVar11 + 0x22) = *(short *)(iVar6 + 0x536) + *(short *)(iVar6 + 0x53a);
      *(char *)(puVar11 + 3) = *pcVar8;
      *(char *)((int)puVar11 + 0xd) = pcVar8[2];
      *(char *)(puVar11 + 5) = *pcVar8 + pcVar8[4] + -1;
      *(char *)((int)puVar11 + 0x15) = pcVar8[2];
      *(char *)(puVar11 + 7) = *pcVar8;
      *(char *)((int)puVar11 + 0x1d) = pcVar8[2] + pcVar8[6] + -1;
      *(char *)(puVar11 + 9) = *pcVar8 + pcVar8[4] + -1;
      *(char *)((int)puVar11 + 0x25) = pcVar8[2] + pcVar8[6] + -1;
      uVar4 = *puVar11;
      *(char *)(puVar11 + 1) = pcVar8[0xc];
      *(char *)((int)puVar11 + 5) = pcVar8[0xd];
      *(char *)((int)puVar11 + 6) = pcVar8[0xe];
LAB_800effc8:
                    /* Probable PsyQ macro: addPrim(). */
      *puVar11 = uVar4 & 0xff000000 | *puVar12 & 0xffffff;
      *puVar12 = *puVar12 & 0xff000000 | (uint)puVar11 & 0xffffff;
    }
    iVar15 = iVar15 + 0xa0;
    iVar13 = iVar13 + 0xa0;
    iVar16 = iVar16 + 1;
    iVar14 = iVar14 + 5;
    if (0xf < iVar16) {
      if (*(int *)(DAT_80112db0 + 0xf38) == 1) {
        unaff_s1 = overlay_2_o2_image_frame_800ecc70(*(int *)(DAT_80112dc4 + 8) + 8,DAT_80112db0 + 0xf40);
        if ((&DAT_8010b406)[**(short **)(DAT_80112db0 + 0x189c) * 8] == '\0') {
          overlay_2_o2_brief_progress_draw_800edf84();
        }
      }
      else if (*(int *)(DAT_80112db0 + 0xf38) == 2) {
        unaff_s1 = 2;
      }
      return unaff_s1;
    }
  } while( true );
}


