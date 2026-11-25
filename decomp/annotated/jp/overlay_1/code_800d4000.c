/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800d4060 */
/* unresolved. visible returns 0xffffffff */


undefined4 overlay_1_entry_800d4060(int param_1,undefined param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x14));
  uVar2 = 0;
  if (iVar1 == 1) {
    param_1 = DAT_800dda48 + param_1;
  }
  else {
    iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x18));
    uVar2 = 1;
    if (iVar1 == 1) {
      param_1 = DAT_800dda48 + param_1;
    }
    else {
      iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x1c));
      uVar2 = 2;
      if (iVar1 == 1) {
        param_1 = DAT_800dda48 + param_1;
      }
      else {
        iVar1 = func_0x800af358(*(undefined4 *)(DAT_800dda48 + 0x20));
        if (iVar1 != 1) {
          return 0xffffffff;
        }
        uVar2 = 3;
        param_1 = DAT_800dda48 + param_1;
      }
    }
  }
  *(undefined *)(param_1 + 0x34c) = param_2;
  return uVar2;
}



/* 800d4140 */
/* upstream candidate. body: return *(undefined4 *)(_DAT_800bce60 + 0x20); */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 overlay_1_t1_clock_800d4140(void)

{
  return *(undefined4 *)(_DAT_800bce60 + 0x20);
}



/* 800d4158 */
/* unresolved. body: func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_800dda48 + 0x2f8) + 8); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_entry_800d4158(void)

{
  func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_800dda48 + 0x2f8) + 8);
  return;
}



/* 800d4168 */
/* unresolved. body: int in_v0; func_0x800adea8(param_1 + 0x948,*(int *)(in_v0 + 0x2f8) + 8); return; */


void overlay_1_entry_800d4168(int param_1)

{
  int in_v0;
  
  func_0x800adea8(param_1 + 0x948,*(int *)(in_v0 + 0x2f8) + 8);
  return;
}



/* 800d4190 */
/* upstream candidate. body: func_0x800adea8(*(int *)(DAT_800dda48 + 0x2f8) + 8,_DAT_800bce60 + 0x948); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_save_scene_name_800d4190(void)

{
  func_0x800adea8(*(int *)(DAT_800dda48 + 0x2f8) + 8,_DAT_800bce60 + 0x948);
  return;
}



/* 800d41a0 */
/* unresolved. body: int in_v0; func_0x800adea8(*(int *)(in_v0 + 0x2f8) + 8,param_2 + 0x948); return; */


void overlay_1_entry_800d41a0(undefined4 param_1,int param_2)

{
  int in_v0;
  
  func_0x800adea8(*(int *)(in_v0 + 0x2f8) + 8,param_2 + 0x948);
  return;
}



/* 800d41c8 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_pilot_serialise_800d41c8(void)

{
  undefined2 *puVar1;
  byte *pbVar2;
  byte bVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint in_t7;
  uint uVar19;
  uint unaff_s0;
  uint uVar20;
  uint in_t8;
  uint in_t9;
  
  iVar12 = _DAT_800bce60;
  iVar9 = 0;
  iVar15 = 0;
  iVar18 = 0x2c4;
  iVar16 = *(int *)(DAT_800dda48 + 0x2f8);
  iVar17 = _DAT_800bce60 + 0x95c;
  *(undefined4 *)(iVar16 + 4) = *(undefined4 *)(_DAT_800bce60 + 0x968);
  do {
    iVar6 = _DAT_800bce60;
    iVar14 = iVar16 + iVar18;
    iVar13 = 0xb;
    iVar8 = iVar15 + 0x16;
    iVar7 = 0;
    do {
      iVar5 = iVar6 + iVar8;
      iVar8 = iVar8 + 2;
      iVar13 = iVar13 + 1;
      *(undefined2 *)(iVar14 + iVar7) = *(undefined2 *)(iVar5 + 0x15c);
      iVar5 = _DAT_800bce60;
      iVar7 = iVar7 + 2;
    } while (iVar13 < 0x1f);
    iVar6 = _DAT_800bce60 + iVar15;
    uVar10 = iVar6 + 0x19fU & 3;
    uVar11 = iVar6 + 0x19cU & 3;
    uVar19 = (*(int *)((iVar6 + 0x19fU) - uVar10) << (3 - uVar10) * 8 |
             in_t7 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
             *(uint *)((iVar6 + 0x19cU) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1a3U & 3;
    uVar11 = iVar6 + 0x1a0U & 3;
    uVar20 = (*(int *)((iVar6 + 0x1a3U) - uVar10) << (3 - uVar10) * 8 |
             unaff_s0 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
             *(uint *)((iVar6 + 0x1a0U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1a7U & 3;
    uVar11 = iVar6 + 0x1a4U & 3;
    in_t8 = (*(int *)((iVar6 + 0x1a7U) - uVar10) << (3 - uVar10) * 8 |
            in_t8 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1a4U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1abU & 3;
    uVar11 = iVar6 + 0x1a8U & 3;
    in_t9 = (*(int *)((iVar6 + 0x1abU) - uVar10) << (3 - uVar10) * 8 |
            in_t9 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1a8U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar14 + 0x2bU & 3;
    puVar4 = (uint *)((iVar14 + 0x2bU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar19 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x28U & 3;
    puVar4 = (uint *)((iVar14 + 0x28U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | uVar19 << uVar10 * 8;
    uVar10 = iVar14 + 0x2fU & 3;
    puVar4 = (uint *)((iVar14 + 0x2fU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | uVar20 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x2cU & 3;
    puVar4 = (uint *)((iVar14 + 0x2cU) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | uVar20 << uVar10 * 8;
    uVar10 = iVar14 + 0x33U & 3;
    puVar4 = (uint *)((iVar14 + 0x33U) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t8 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x30U & 3;
    puVar4 = (uint *)((iVar14 + 0x30U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t8 << uVar10 * 8;
    uVar10 = iVar14 + 0x37U & 3;
    puVar4 = (uint *)((iVar14 + 0x37U) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t9 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x34U & 3;
    puVar4 = (uint *)((iVar14 + 0x34U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t9 << uVar10 * 8;
    uVar10 = iVar6 + 0x1afU & 3;
    uVar11 = iVar6 + 0x1acU & 3;
    in_t7 = (*(int *)((iVar6 + 0x1afU) - uVar10) << (3 - uVar10) * 8 |
            uVar19 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
            *(uint *)((iVar6 + 0x1acU) - uVar11) >> uVar11 * 8;
    uVar10 = iVar6 + 0x1b3U & 3;
    uVar11 = iVar6 + 0x1b0U & 3;
    unaff_s0 = (*(int *)((iVar6 + 0x1b3U) - uVar10) << (3 - uVar10) * 8 |
               uVar20 & 0xffffffffU >> (uVar10 + 1) * 8) & -1 << (4 - uVar11) * 8 |
               *(uint *)((iVar6 + 0x1b0U) - uVar11) >> uVar11 * 8;
    uVar10 = iVar14 + 0x3bU & 3;
    puVar4 = (uint *)((iVar14 + 0x3bU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | in_t7 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x38U & 3;
    puVar4 = (uint *)((iVar14 + 0x38U) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | in_t7 << uVar10 * 8;
    uVar10 = iVar14 + 0x3fU & 3;
    puVar4 = (uint *)((iVar14 + 0x3fU) - uVar10);
    *puVar4 = *puVar4 & -1 << (uVar10 + 1) * 8 | unaff_s0 >> (3 - uVar10) * 8;
    uVar10 = iVar14 + 0x3cU & 3;
    puVar4 = (uint *)((iVar14 + 0x3cU) - uVar10);
    *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar10) * 8 | unaff_s0 << uVar10 * 8;
    *(undefined4 *)(iVar14 + 0x40) = *(undefined4 *)(iVar5 + iVar15 + 0x1b4);
    if ((*(uint *)(iVar5 + 0x120) & 4) == 0) {
      *(undefined *)(iVar16 + 0x464) = 1;
    }
    else {
      *(undefined *)(iVar16 + 0x464) = 0;
    }
    iVar15 = iVar15 + 0x5c;
    iVar9 = iVar9 + 1;
    iVar18 = iVar18 + 0x44;
  } while (iVar9 < 6);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x1a) = 0;
    uVar10 = 0;
    do {
      iVar18 = iVar15 * 8 + uVar10;
      uVar11 = uVar10 & 0x1f;
      uVar10 = uVar10 + 1;
      *(byte *)(iVar9 + 0x1a) =
           *(byte *)(iVar9 + 0x1a) | (byte)((*(byte *)(iVar17 + iVar18 + 0x18) & 1) << uVar11);
    } while ((int)uVar10 < 8);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 8);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x18) = 0;
    uVar10 = 0;
    do {
      iVar18 = iVar15 * 8 + uVar10;
      uVar11 = uVar10 & 0x1f;
      uVar10 = uVar10 + 1;
      *(byte *)(iVar9 + 0x18) =
           *(byte *)(iVar9 + 0x18) | (byte)((*(byte *)(iVar17 + iVar18 + 0x58) & 1) << uVar11);
    } while ((int)uVar10 < 8);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 2);
  iVar18 = 0;
  iVar9 = iVar16;
  iVar15 = iVar17;
  do {
    *(undefined2 *)(iVar9 + 0x22) = *(undefined2 *)(iVar15 + 0x68);
    *(undefined2 *)(iVar9 + 0x9a) = *(undefined2 *)(iVar15 + 0xe0);
    iVar18 = iVar18 + 1;
    *(undefined2 *)(iVar9 + 0x112) = *(undefined2 *)(iVar15 + 0x158);
    puVar1 = (undefined2 *)(iVar15 + 0x1d0);
    iVar15 = iVar15 + 2;
    *(undefined2 *)(iVar9 + 0x18a) = *puVar1;
    iVar9 = iVar9 + 2;
  } while (iVar18 < 0x3c);
  iVar15 = 0;
  iVar18 = 1;
  iVar9 = iVar17;
  do {
    iVar6 = iVar17 + iVar18;
    iVar18 = iVar18 + 2;
    iVar7 = iVar16 + iVar15;
    iVar15 = iVar15 + 1;
    *(byte *)(iVar7 + 0x202) =
         *(byte *)(iVar9 + 0x2c0) & 0xf | (byte)((*(byte *)(iVar6 + 0x2c0) & 0xf) << 4);
    *(byte *)(iVar7 + 0x220) =
         *(byte *)(iVar9 + 0x2fc) & 0xf | (byte)((*(byte *)(iVar6 + 0x2fc) & 0xf) << 4);
    *(byte *)(iVar7 + 0x23e) =
         *(byte *)(iVar9 + 0x338) & 0xf | (byte)((*(byte *)(iVar6 + 0x338) & 0xf) << 4);
    pbVar2 = (byte *)(iVar9 + 0x374);
    iVar9 = iVar9 + 2;
    *(byte *)(iVar7 + 0x25c) = *pbVar2 & 0xf | (byte)((*(byte *)(iVar6 + 0x374) & 0xf) << 4);
  } while (iVar15 < 0x1e);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x27a) = 0;
    uVar10 = 0;
    do {
      uVar11 = uVar10 + 1;
      *(byte *)(iVar9 + 0x27a) =
           *(byte *)(iVar9 + 0x27a) |
           (byte)((*(byte *)(iVar17 + iVar15 * 4 + uVar10 + 0x3ec) & 3) << ((uVar10 & 0xf) << 1));
      uVar10 = uVar11;
    } while ((int)uVar11 < 4);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 0x14);
  iVar15 = 0;
  iVar9 = iVar16;
  do {
    *(undefined *)(iVar9 + 0x28e) = 0;
    uVar10 = 0;
    do {
      uVar11 = uVar10 + 1;
      *(byte *)(iVar9 + 0x28e) =
           *(byte *)(iVar9 + 0x28e) |
           (byte)((*(byte *)(iVar17 + iVar15 * 4 + uVar10 + 0x43c) & 3) << ((uVar10 & 0xf) << 1));
      iVar18 = _DAT_800bce48;
      uVar10 = uVar11;
    } while ((int)uVar11 < 4);
    iVar15 = iVar15 + 1;
    iVar9 = iVar9 + 1;
  } while (iVar15 < 0x2d);
  *(undefined2 *)(iVar16 + 0x460) = *(undefined2 *)(_DAT_800bce48 + 8);
  iVar9 = _DAT_800bce60;
  *(undefined2 *)(iVar16 + 0x462) = *(undefined2 *)(iVar18 + 0xc);
  *(undefined *)(iVar16 + 0x45d) = *(undefined *)(iVar9 + 0x398);
  *(undefined *)(iVar16 + 0x45e) = *(undefined *)(_DAT_800bce60 + 0x399);
  *(undefined *)(iVar16 + 0x45c) = *(undefined *)(_DAT_800bce60 + 0x39a);
  iVar9 = _DAT_800bce60;
  *(undefined2 *)(iVar16 + 0x2c0) = *(undefined2 *)(iVar12 + 0x1030);
  *(undefined2 *)(iVar16 + 0x2c2) = *(undefined2 *)(iVar12 + 0x1034);
  bVar3 = *(byte *)(iVar12 + 0x95d);
  *(undefined4 *)(iVar16 + 0x468) = 0;
  *(ushort *)(iVar16 + 0x14) = (ushort)bVar3;
  if ((*(byte *)(iVar9 + 0x39c) & 1) != 0) {
    *(undefined4 *)(iVar16 + 0x468) = 1;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) != 0) {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 2;
  }
  if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) != 0) {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 4;
  }
  iVar12 = 0x10;
  if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
    *(uint *)(iVar16 + 0x468) = *(uint *)(iVar16 + 0x468) | 8;
  }
  iVar16 = iVar16 + 0x10;
  do {
    *(undefined *)(iVar16 + 0x46c) = 0;
    iVar12 = iVar12 + -1;
    iVar16 = iVar16 + -1;
  } while (-1 < iVar12);
  return;
}



/* 800d4658 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_profile_pack_800d4658(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar2 = _DAT_800bce60;
  iVar8 = _DAT_800bce60 + 0x95c;
  iVar7 = *(int *)(DAT_800dda48 + 0x314);
  func_0x800adfb8(s_pMcrd_>my_data____8x_800cc470,iVar7);
  iVar5 = _DAT_800bce60;
  iVar4 = 0;
  *(undefined4 *)(iVar7 + 0x114) = *(undefined4 *)(iVar2 + 0x102c);
  *(undefined *)(iVar7 + 0x113) = *(undefined *)(iVar5 + 0x38c);
  *(undefined *)(iVar7 + 0x112) = *(undefined *)(_DAT_800bce60 + 0x394);
  iVar2 = iVar8;
  iVar5 = iVar7;
  iVar6 = iVar8;
  do {
    *(undefined2 *)(iVar5 + 4) = *(undefined2 *)(iVar6 + 0x248);
    *(undefined *)(iVar7 + iVar4 + 0x9a) = *(undefined *)(iVar2 + 0x4f0);
    *(undefined *)(iVar7 + iVar4 + 0xd6) = *(undefined *)(iVar2 + 0x5e0);
    *(undefined *)(iVar7 + 0x118) = *(undefined *)(_DAT_800bce60 + 0x38e);
    *(undefined *)(iVar7 + 0x119) = *(undefined *)(_DAT_800bce60 + 0x3a9);
    iVar6 = iVar6 + 2;
    iVar4 = iVar4 + 1;
    *(undefined *)(iVar7 + 0x11a) = *(undefined *)(_DAT_800bce60 + 0x3aa);
    iVar5 = iVar5 + 2;
    *(undefined *)(iVar7 + 0x11b) = *(undefined *)(_DAT_800bce60 + 0x3ab);
    iVar2 = iVar2 + 4;
  } while (iVar4 < 0x3c);
  iVar5 = 0;
  iVar6 = 1;
  iVar2 = iVar8;
  do {
    iVar4 = iVar8 + iVar6;
    iVar6 = iVar6 + 2;
    pbVar1 = (byte *)(iVar2 + 0x3b0);
    iVar2 = iVar2 + 2;
    iVar3 = iVar7 + iVar5;
    iVar5 = iVar5 + 1;
    *(byte *)(iVar3 + 0x7c) = *pbVar1 & 0xf | (byte)((*(byte *)(iVar4 + 0x3b0) & 0xf) << 4);
  } while (iVar5 < 0x1e);
  iVar2 = 99;
  iVar7 = iVar7 + 99;
  do {
    *(undefined *)(iVar7 + 0x11c) = 0;
    iVar2 = iVar2 + -1;
    iVar7 = iVar7 + -1;
  } while (-1 < iVar2);
  return;
}



/* 800d47b8 */
/* upstream candidate. loop */


void overlay_1_o1_save_slot_load_800d47b8(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  puVar2 = *(undefined4 **)(DAT_800dda48 + param_1 * 4 + 0x2ec);
  puVar1 = *(undefined4 **)(DAT_800dda48 + 0x2f8);
  puVar3 = puVar2 + 0x120;
  do {
    uVar4 = puVar2[1];
    uVar5 = puVar2[2];
    uVar6 = puVar2[3];
    *puVar1 = *puVar2;
    puVar1[1] = uVar4;
    puVar1[2] = uVar5;
    puVar1[3] = uVar6;
    puVar2 = puVar2 + 4;
    puVar1 = puVar1 + 4;
  } while (puVar2 != puVar3);
  return;
}



/* 800d4808 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_pilot_load_800d4808(undefined *param_1)

{
  uint *puVar1;
  byte bVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint in_t5;
  uint uVar14;
  uint in_t6;
  uint uVar15;
  uint in_t7;
  int iVar16;
  int iVar17;
  uint in_t8;
  
  iVar4 = _DAT_800bce60;
  iVar16 = *(int *)(DAT_800dda48 + 0x2f8);
  iVar17 = _DAT_800bce60 + 0x95c;
  *param_1 = *(undefined *)(iVar16 + 0x14);
  func_0x800adea8(_DAT_800bce60 + 0x948,*(int *)(DAT_800dda48 + 0x2f8) + 8);
  iVar9 = 0;
  *(undefined4 *)(_DAT_800bce60 + 0x968) = *(undefined4 *)(*(int *)(DAT_800dda48 + 0x2f8) + 4);
  iVar5 = iVar17;
  iVar7 = iVar16;
  do {
    *(undefined2 *)(iVar5 + 0x68) = *(undefined2 *)(iVar7 + 0x22);
    *(undefined2 *)(iVar5 + 0xe0) = *(undefined2 *)(iVar7 + 0x9a);
    iVar9 = iVar9 + 1;
    *(undefined2 *)(iVar5 + 0x158) = *(undefined2 *)(iVar7 + 0x112);
    puVar3 = (undefined2 *)(iVar7 + 0x18a);
    iVar7 = iVar7 + 2;
    *(undefined2 *)(iVar5 + 0x1d0) = *puVar3;
    iVar5 = iVar5 + 2;
  } while (iVar9 < 0x3c);
  iVar5 = 0;
  do {
    iVar9 = 0;
    iVar11 = iVar16 + iVar5;
    iVar7 = iVar5 * 2;
    do {
      iVar7 = iVar17 + iVar7;
      uVar6 = iVar9 << 2;
      *(byte *)(iVar7 + 0x2c0) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x202) >> (uVar6 & 0x1f)) & 0xf;
      *(byte *)(iVar7 + 0x2fc) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x220) >> (uVar6 & 0x1f)) & 0xf;
      *(byte *)(iVar7 + 0x338) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x23e) >> (uVar6 & 0x1f)) & 0xf;
      iVar9 = iVar9 + 1;
      *(byte *)(iVar7 + 0x374) =
           (byte)((int)(uint)*(byte *)(iVar11 + 0x25c) >> (uVar6 & 0x1f)) & 0xf;
      iVar7 = iVar5 * 2 + iVar9;
    } while (iVar9 < 2);
    iVar5 = iVar5 + 1;
    iVar7 = 0;
  } while (iVar5 < 0x1e);
  *(int *)(iVar4 + 0x1030) = (int)*(short *)(iVar16 + 0x2c0);
  iVar5 = 0;
  *(int *)(iVar4 + 0x1034) = (int)*(short *)(iVar16 + 0x2c2);
  iVar9 = 0x2c4;
  *(undefined *)(iVar4 + 0x95d) = *(undefined *)(iVar16 + 0x14);
  do {
    iVar4 = _DAT_800bce60;
    iVar13 = iVar16 + iVar9;
    iVar10 = 0xb;
    iVar12 = 0;
    iVar11 = iVar5 + 0x16;
    do {
      puVar3 = (undefined2 *)(iVar13 + iVar12);
      iVar12 = iVar12 + 2;
      iVar10 = iVar10 + 1;
      *(undefined2 *)(iVar4 + iVar11 + 0x15c) = *puVar3;
      iVar11 = iVar11 + 2;
    } while (iVar10 < 0x1f);
    iVar9 = iVar9 + 0x44;
    iVar7 = iVar7 + 1;
    iVar4 = _DAT_800bce60 + iVar5;
    iVar11 = _DAT_800bce60 + iVar5;
    uVar6 = iVar13 + 0x2bU & 3;
    uVar8 = iVar13 + 0x28U & 3;
    uVar14 = (*(int *)((iVar13 + 0x2bU) - uVar6) << (3 - uVar6) * 8 |
             in_t5 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
             *(uint *)((iVar13 + 0x28U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x2fU & 3;
    uVar8 = iVar13 + 0x2cU & 3;
    uVar15 = (*(int *)((iVar13 + 0x2fU) - uVar6) << (3 - uVar6) * 8 |
             in_t6 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
             *(uint *)((iVar13 + 0x2cU) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x33U & 3;
    uVar8 = iVar13 + 0x30U & 3;
    in_t7 = (*(int *)((iVar13 + 0x33U) - uVar6) << (3 - uVar6) * 8 |
            in_t7 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x30U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x37U & 3;
    uVar8 = iVar13 + 0x34U & 3;
    in_t8 = (*(int *)((iVar13 + 0x37U) - uVar6) << (3 - uVar6) * 8 |
            in_t8 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x34U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar4 + 0x19fU & 3;
    puVar1 = (uint *)((iVar4 + 0x19fU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | uVar14 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x19cU & 3;
    puVar1 = (uint *)((iVar4 + 0x19cU) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | uVar14 << uVar6 * 8;
    uVar6 = iVar4 + 0x1a3U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a3U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | uVar15 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a0U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a0U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | uVar15 << uVar6 * 8;
    uVar6 = iVar4 + 0x1a7U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a7U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t7 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a4U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a4U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t7 << uVar6 * 8;
    uVar6 = iVar4 + 0x1abU & 3;
    puVar1 = (uint *)((iVar4 + 0x1abU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t8 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1a8U & 3;
    puVar1 = (uint *)((iVar4 + 0x1a8U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t8 << uVar6 * 8;
    uVar6 = iVar13 + 0x3bU & 3;
    uVar8 = iVar13 + 0x38U & 3;
    in_t5 = (*(int *)((iVar13 + 0x3bU) - uVar6) << (3 - uVar6) * 8 |
            uVar14 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x38U) - uVar8) >> uVar8 * 8;
    uVar6 = iVar13 + 0x3fU & 3;
    uVar8 = iVar13 + 0x3cU & 3;
    in_t6 = (*(int *)((iVar13 + 0x3fU) - uVar6) << (3 - uVar6) * 8 |
            uVar15 & 0xffffffffU >> (uVar6 + 1) * 8) & -1 << (4 - uVar8) * 8 |
            *(uint *)((iVar13 + 0x3cU) - uVar8) >> uVar8 * 8;
    uVar6 = iVar4 + 0x1afU & 3;
    puVar1 = (uint *)((iVar4 + 0x1afU) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t5 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1acU & 3;
    puVar1 = (uint *)((iVar4 + 0x1acU) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t5 << uVar6 * 8;
    uVar6 = iVar4 + 0x1b3U & 3;
    puVar1 = (uint *)((iVar4 + 0x1b3U) - uVar6);
    *puVar1 = *puVar1 & -1 << (uVar6 + 1) * 8 | in_t6 >> (3 - uVar6) * 8;
    uVar6 = iVar4 + 0x1b0U & 3;
    puVar1 = (uint *)((iVar4 + 0x1b0U) - uVar6);
    *puVar1 = *puVar1 & 0xffffffffU >> (4 - uVar6) * 8 | in_t6 << uVar6 * 8;
    *(undefined4 *)(iVar11 + 0x1b4) = *(undefined4 *)(iVar13 + 0x40);
    iVar5 = iVar5 + 0x5c;
  } while (iVar7 < 6);
  if (*(char *)(iVar16 + 0x464) == '\0') {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 4;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffb;
  }
  iVar4 = DAT_800dda48;
  puVar1 = _DAT_800bce48;
  _DAT_800bce48[2] = (int)*(short *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x460);
  puVar1[3] = (int)*(short *)(*(int *)(iVar4 + 0x2f8) + 0x462);
  *(undefined *)(_DAT_800bce60 + 0x398) = *(undefined *)(iVar16 + 0x45d);
  *(undefined *)(_DAT_800bce60 + 0x399) = *(undefined *)(iVar16 + 0x45e);
  *(undefined *)(_DAT_800bce60 + 0x39a) = *(undefined *)(iVar16 + 0x45c);
  func_0x8002bd28((*(byte *)(_DAT_800bce60 + 0x39a) & 1) != 0);
  func_0x8002bd5c();
  iVar4 = 0;
  do {
    uVar6 = 0;
    iVar5 = iVar4 * 8;
    do {
      uVar8 = uVar6 & 0x1f;
      uVar6 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x18) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x1a) >> uVar8) & 1;
      iVar5 = iVar4 * 8 + uVar6;
    } while ((int)uVar6 < 8);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 8);
  iVar4 = 0;
  do {
    uVar6 = 0;
    iVar5 = iVar4 * 8;
    do {
      uVar8 = uVar6 & 0x1f;
      uVar6 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x58) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x18) >> uVar8) & 1;
      iVar5 = iVar4 * 8 + uVar6;
    } while ((int)uVar6 < 8);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 2);
  iVar4 = 0;
  do {
    iVar5 = iVar4 * 4;
    uVar6 = 0;
    do {
      uVar8 = uVar6 + 1;
      *(byte *)(iVar17 + iVar5 + 0x3ec) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x27a) >> ((uVar6 & 0xf) << 1)) & 3;
      iVar5 = iVar4 * 4 + uVar8;
      uVar6 = uVar8;
    } while ((int)uVar8 < 4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x14);
  iVar4 = 0;
  do {
    uVar6 = 0;
    do {
      uVar8 = uVar6 + 1;
      *(byte *)(iVar17 + iVar4 * 4 + uVar6 + 0x43c) =
           (byte)((int)(uint)*(byte *)(iVar16 + iVar4 + 0x28e) >> ((uVar6 & 0xf) << 1)) & 3;
      uVar6 = uVar8;
    } while ((int)uVar8 < 4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x2d);
  if ((*(uint *)(iVar16 + 0x468) & 1) == 0) {
    bVar2 = *(byte *)(_DAT_800bce60 + 0x39c) & 0xfe;
  }
  else {
    bVar2 = *(byte *)(_DAT_800bce60 + 0x39c) | 1;
  }
  *(byte *)(_DAT_800bce60 + 0x39c) = bVar2;
  if ((*(uint *)(iVar16 + 0x468) & 2) == 0) {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffe;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 1;
  }
  if ((*(uint *)(iVar16 + 0x468) & 4) == 0) {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) & 0xfffffffd;
  }
  else {
    *(uint *)(_DAT_800bce60 + 0x120) = *(uint *)(_DAT_800bce60 + 0x120) | 2;
  }
  if ((*(uint *)(iVar16 + 0x468) & 8) == 0) {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 0;
  }
  else {
    *(undefined *)(_DAT_800bce60 + 0x95a) = 1;
  }
  *_DAT_800bce48 = *_DAT_800bce48 | 2;
  return;
}



/* 800d4d54 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) = 0; return; */


void overlay_1_o1_card_operation_clear_800d4d54(void)

{
  *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) = 0;
  return;
}



/* 800d4d6c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_card_save_name_commit_800d4d6c(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_800dda48;
  if (param_1 == -1) {
    *(undefined2 *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x16) = 0;
    iVar1 = *(int *)(iVar1 + 0x2f8);
  }
  else {
    if (2 < param_1) {
      return;
    }
    iVar1 = DAT_800dda48 + param_1 * 4;
    *(undefined2 *)(*(int *)(iVar1 + 0x2ec) + 0x16) = 0;
    iVar1 = *(int *)(iVar1 + 0x2ec);
  }
  func_0x800adea8(iVar1 + 8,_DAT_800bce60 + 0x948);
  return;
}



/* 800d4df4 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_profile_unpack_800d4df4(byte param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar5 = _DAT_800bce60;
  iVar3 = 0;
  iVar4 = *(int *)(DAT_800dda48 + (uint)param_1 * 4 + 0x2fc);
  iVar7 = _DAT_800bce60 + 0x95c;
  *(byte *)(_DAT_800bce60 + 0x95d) = param_1;
  iVar6 = _DAT_800bce60;
  *(undefined4 *)(iVar5 + 0x102c) = *(undefined4 *)(iVar4 + 0x114);
  *(ushort *)(iVar6 + 0x38c) = (ushort)*(byte *)(iVar4 + 0x113);
  *(uint *)(iVar6 + 0x394) = (uint)*(byte *)(iVar4 + 0x112);
  iVar5 = iVar7;
  iVar6 = iVar4;
  iVar8 = iVar7;
  do {
    iVar1 = iVar4 + iVar3;
    *(undefined2 *)(iVar8 + 0x248) = *(undefined2 *)(iVar6 + 4);
    *(undefined *)(iVar7 + iVar3 + 0x3b0) = *(undefined *)(iVar1 + 0x7c);
    *(uint *)(iVar5 + 0x4f0) = (uint)*(byte *)(iVar1 + 0x9a);
    iVar2 = _DAT_800bce60;
    *(uint *)(iVar5 + 0x5e0) = (uint)*(byte *)(iVar1 + 0xd6);
    iVar6 = iVar6 + 2;
    *(ushort *)(iVar2 + 0x38e) = (ushort)*(byte *)(iVar4 + 0x118);
    iVar3 = iVar3 + 1;
    *(undefined *)(iVar2 + 0x3a9) = *(undefined *)(iVar4 + 0x119);
    iVar8 = iVar8 + 2;
    *(undefined *)(_DAT_800bce60 + 0x3aa) = *(undefined *)(iVar4 + 0x11a);
    *(undefined *)(_DAT_800bce60 + 0x3ab) = *(undefined *)(iVar4 + 0x11b);
    iVar5 = iVar5 + 4;
  } while (iVar3 < 0x3c);
  iVar6 = 0;
  iVar8 = 1;
  iVar5 = iVar7;
  do {
    iVar2 = iVar7 + iVar8;
    iVar8 = iVar8 + 2;
    iVar3 = iVar4 + iVar6;
    iVar6 = iVar6 + 1;
    *(byte *)(iVar5 + 0x3b0) = *(byte *)(iVar3 + 0x7c) & 0xf;
    *(byte *)(iVar2 + 0x3b0) = *(byte *)(iVar3 + 0x7c) >> 4;
    iVar5 = iVar5 + 2;
  } while (iVar6 < 0x1e);
  return;
}



/* 800d4f0c */
/* upstream candidate. loop */


void overlay_1_t1_cards_alloc_800d4f0c(void)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  
  DAT_800dda48 = func_0x80027410(0x360);
  uVar2 = func_0x80027410(0x80);
  iVar3 = 0;
  *(undefined4 *)(DAT_800dda48 + 0x2e8) = uVar2;
  bVar1 = true;
  do {
    if (bVar1) {
      uVar2 = func_0x80027410(0x480);
      *(undefined4 *)(DAT_800dda48 + iVar3 * 4 + 0x2ec) = uVar2;
    }
    else {
      uVar2 = func_0x80027410(0x480);
      *(undefined4 *)(DAT_800dda48 + 0x2f8) = uVar2;
    }
    iVar3 = iVar3 + 1;
    bVar1 = iVar3 < 3;
  } while (iVar3 < 4);
  iVar3 = 0;
  do {
    uVar2 = func_0x80027410(0x180);
    if (iVar3 < 6) {
      *(undefined4 *)(DAT_800dda48 + iVar3 * 4 + 0x2fc) = uVar2;
    }
    else {
      *(undefined4 *)(DAT_800dda48 + 0x314) = uVar2;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 7);
  return;
}



/* 800d4ff0 */
/* upstream candidate. loop */


void overlay_1_t1_account_setup_800d4ff0(undefined4 param_1,undefined4 *param_2)

{
  undefined uVar1;
  undefined2 uVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  undefined2 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined2 *puVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 *puVar15;
  int *piVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  int local_20 [4];
  
  puVar9 = (undefined2 *)func_0x80027410(0x280);
  uVar1 = DAT_800cc48a;
  DAT_800dda44 = puVar9;
  *puVar9 = DAT_800cc488;
  *(undefined *)(puVar9 + 1) = uVar1;
  *(undefined *)(DAT_800dda44 + 1) = 0x13;
  *(undefined *)((int)DAT_800dda44 + 3) = 2;
  puVar7 = (undefined4 *)(DAT_800dda44 + 2);
  puVar8 = &DAT_800cc48c;
  do {
    puVar15 = puVar8;
    puVar11 = puVar7;
    uVar17 = puVar15[1];
    uVar18 = puVar15[2];
    uVar19 = puVar15[3];
    *puVar11 = *puVar15;
    puVar11[1] = uVar17;
    puVar11[2] = uVar18;
    puVar11[3] = uVar19;
    puVar9 = DAT_800dda44;
    puVar7 = puVar11 + 4;
    puVar8 = puVar15 + 4;
  } while (puVar15 + 4 != (undefined4 *)0x800cc4ac);
  iVar12 = 2;
  uVar2 = *(undefined2 *)(puVar15 + 5);
  uVar1 = *(undefined *)((int)puVar15 + 0x16);
  puVar11[4] = uRam800cc4ac;
  *(undefined2 *)(puVar11 + 5) = uVar2;
  *(undefined *)((int)puVar11 + 0x16) = uVar1;
  puVar9 = puVar9 + 4;
  do {
    *(undefined4 *)(puVar9 + 0x22) = 0;
    puVar6 = DAT_800dda44;
    iVar12 = iVar12 + -1;
    puVar9 = puVar9 + -2;
  } while (-1 < iVar12);
  DAT_800dda44[0x28] = 1;
  uVar1 = DAT_800cc4b8;
  uVar5 = DAT_800cc4b4;
  uVar3 = (int)puVar6 + 0x55U & 3;
  puVar4 = (uint *)(((int)puVar6 + 0x55U) - uVar3);
  *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | DAT_800cc4b4 >> (3 - uVar3) * 8;
  uVar3 = (uint)(puVar6 + 0x29) & 3;
  puVar4 = (uint *)((int)(puVar6 + 0x29) - uVar3);
  *puVar4 = *puVar4 & 0xffffffffU >> (4 - uVar3) * 8 | uVar5 << uVar3 * 8;
  *(undefined *)(puVar6 + 0x2b) = uVar1;
  *(undefined *)(puVar6 + 0x2b) = 0;
  *(undefined *)((int)DAT_800dda44 + 0x57) = 0;
  puVar9 = DAT_800dda44;
  *(undefined4 *)(DAT_800dda44 + 0x2c) = 0;
  *(undefined4 *)(puVar9 + 0x2e) = 0;
  iVar10 = overlay_1_dir_pointers_800cce38(param_1,local_20);
  *(char *)(DAT_800dda44 + 1) = (char)iVar10 + '\x10';
  iVar12 = 0;
  do {
    iVar13 = iVar12 + 1;
    *(undefined4 *)(DAT_800dda44 + iVar12 * 2 + 0x30) =
         *(undefined4 *)(iVar12 * 4 + local_20[0] + 0x14);
    iVar12 = iVar13;
  } while (iVar13 < 8);
  iVar12 = 0;
  if (0 < iVar10) {
    piVar16 = local_20;
    do {
      iVar13 = 0;
      do {
        iVar14 = iVar13 + 1;
        *(undefined4 *)(DAT_800dda44 + iVar12 * 0x40 + iVar13 * 2 + 0x40) =
             *(undefined4 *)(iVar13 * 4 + *piVar16 + 0x40);
        iVar13 = iVar14;
      } while (iVar14 < 0x20);
      iVar12 = iVar12 + 1;
      piVar16 = piVar16 + 1;
    } while (iVar12 < iVar10);
  }
  iVar12 = 0;
  puVar9 = DAT_800dda44;
  do {
    uVar17 = *param_2;
    param_2 = param_2 + 1;
    iVar12 = iVar12 + 1;
    *(undefined4 *)(puVar9 + 0x100) = uVar17;
    puVar9 = puVar9 + 2;
  } while (iVar12 < 0x20);
  return;
}



/* 800d51fc */
/* unresolved. loop */


void overlay_1_entry_800d51fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_800dda48;
  *(undefined4 *)(*(int *)(DAT_800dda48 + 0x2e8) + 4) = 0x990426;
  *(undefined *)(*(int *)(iVar2 + 0x2e8) + 8) = 0;
  iVar2 = 0;
  *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 9) = 0;
  do {
    iVar1 = *(int *)(DAT_800dda48 + 0x2e8) + iVar2;
    iVar2 = iVar2 + 1;
    *(undefined *)(iVar1 + 0x10) = 0;
  } while (iVar2 < 0x70);
  *(undefined4 *)(*(int *)(DAT_800dda48 + 0x2e8) + 0xc) = 0;
  return;
}



/* 800d5270 */
/* upstream candidate. body: FUN_800d51fc(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_1_o1_card_directory_reset_callback_800d5270(void)

{
  overlay_1_entry_800d51fc();
  return;
}



/* 800d5290 */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_t1_card_states_reset_800d5290(void)

{
  uint uVar1;
  uint *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined2 *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined2 *puVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint in_t8;
  undefined4 *puVar19;
  
  iVar14 = 0;
  do {
    cVar3 = DAT_800cc4c0;
    uVar16 = DAT_800cc4bc;
    iVar10 = 0;
    if (iVar14 < 3) {
      iVar12 = *(int *)(DAT_800dda48 + iVar14 * 4 + 0x2ec);
    }
    else {
      iVar12 = *(int *)(DAT_800dda48 + 0x2f8);
    }
    puVar19 = &DAT_800cc4bc;
    uVar17 = (uint)DAT_800cc4c0;
    *(uint *)(iVar12 + 8) = DAT_800cc4bc;
    *(char *)(iVar12 + 0xc) = cVar3;
    *(undefined2 *)(iVar12 + 0x14) = 0;
    *(undefined2 *)(iVar12 + 0x16) = 0;
    iVar7 = iVar12;
    do {
      *(undefined2 *)(iVar7 + 0x18a) = 0;
      *(undefined2 *)(iVar7 + 0x112) = 0;
      *(undefined2 *)(iVar7 + 0x9a) = 0;
      *(undefined2 *)(iVar7 + 0x22) = 0;
      iVar4 = iVar12 + iVar10;
      iVar10 = iVar10 + 1;
      *(undefined *)(iVar4 + 0x202) = 0;
      *(undefined *)(iVar4 + 0x220) = 0;
      *(undefined *)(iVar4 + 0x23e) = 0;
      *(undefined *)(iVar4 + 0x25c) = 0;
      iVar7 = iVar7 + 2;
    } while (iVar10 < 0x3c);
    iVar10 = 0;
    iVar7 = 0;
    iVar4 = 0x2c4;
    *(undefined2 *)(iVar12 + 0x2c0) = 0;
    *(undefined2 *)(iVar12 + 0x2c2) = 0;
    do {
      iVar6 = _DAT_800bce60;
      iVar11 = 0;
      puVar13 = (undefined2 *)(iVar12 + iVar4);
      iVar8 = 0x16;
      puVar9 = puVar13;
      do {
        iVar5 = iVar8 + iVar7;
        iVar8 = iVar8 + 2;
        iVar11 = iVar11 + 1;
        *puVar9 = *(undefined2 *)(iVar6 + iVar5 + 0x15c);
        puVar9 = puVar9 + 1;
      } while (iVar11 < 0x14);
      iVar4 = iVar4 + 0x44;
      iVar10 = iVar10 + 1;
      iVar6 = _DAT_800bce60 + iVar7;
      iVar8 = _DAT_800bce60 + iVar7;
      uVar1 = iVar6 + 0x19fU & 3;
      uVar15 = iVar6 + 0x19cU & 3;
      uVar15 = (*(int *)((iVar6 + 0x19fU) - uVar1) << (3 - uVar1) * 8 |
               uVar16 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar15) * 8 |
               *(uint *)((iVar6 + 0x19cU) - uVar15) >> uVar15 * 8;
      uVar16 = iVar6 + 0x1a3U & 3;
      uVar1 = iVar6 + 0x1a0U & 3;
      uVar18 = (*(int *)((iVar6 + 0x1a3U) - uVar16) << (3 - uVar16) * 8 |
               uVar17 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar1) * 8 |
               *(uint *)((iVar6 + 0x1a0U) - uVar1) >> uVar1 * 8;
      uVar16 = iVar6 + 0x1a7U & 3;
      uVar17 = iVar6 + 0x1a4U & 3;
      in_t8 = (*(int *)((iVar6 + 0x1a7U) - uVar16) << (3 - uVar16) * 8 |
              in_t8 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
              *(uint *)((iVar6 + 0x1a4U) - uVar17) >> uVar17 * 8;
      uVar16 = iVar6 + 0x1abU & 3;
      uVar17 = iVar6 + 0x1a8U & 3;
      puVar19 = (undefined4 *)
                ((*(int *)((iVar6 + 0x1abU) - uVar16) << (3 - uVar16) * 8 |
                 (uint)puVar19 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
                *(uint *)((iVar6 + 0x1a8U) - uVar17) >> uVar17 * 8);
      uVar16 = (int)puVar13 + 0x2bU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x2bU) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | uVar15 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x14) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x14) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | uVar15 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x2fU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x2fU) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | uVar18 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x16) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x16) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | uVar18 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x33U & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x33U) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | in_t8 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x18) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x18) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | in_t8 << uVar16 * 8;
      uVar16 = (int)puVar13 + 0x37U & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x37U) - uVar16);
      *puVar2 = *puVar2 & -1 << (uVar16 + 1) * 8 | (uint)puVar19 >> (3 - uVar16) * 8;
      uVar16 = (uint)(puVar13 + 0x1a) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1a) - uVar16);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar16) * 8 | (int)puVar19 << uVar16 * 8;
      uVar16 = iVar6 + 0x1afU & 3;
      uVar17 = iVar6 + 0x1acU & 3;
      uVar16 = (*(int *)((iVar6 + 0x1afU) - uVar16) << (3 - uVar16) * 8 |
               uVar15 & 0xffffffffU >> (uVar16 + 1) * 8) & -1 << (4 - uVar17) * 8 |
               *(uint *)((iVar6 + 0x1acU) - uVar17) >> uVar17 * 8;
      uVar17 = iVar6 + 0x1b3U & 3;
      uVar1 = iVar6 + 0x1b0U & 3;
      uVar17 = (*(int *)((iVar6 + 0x1b3U) - uVar17) << (3 - uVar17) * 8 |
               uVar18 & 0xffffffffU >> (uVar17 + 1) * 8) & -1 << (4 - uVar1) * 8 |
               *(uint *)((iVar6 + 0x1b0U) - uVar1) >> uVar1 * 8;
      uVar1 = (int)puVar13 + 0x3bU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x3bU) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar16 >> (3 - uVar1) * 8;
      uVar1 = (uint)(puVar13 + 0x1c) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1c) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar16 << uVar1 * 8;
      uVar1 = (int)puVar13 + 0x3fU & 3;
      puVar2 = (uint *)(((int)puVar13 + 0x3fU) - uVar1);
      *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar17 >> (3 - uVar1) * 8;
      uVar1 = (uint)(puVar13 + 0x1e) & 3;
      puVar2 = (uint *)((int)(puVar13 + 0x1e) - uVar1);
      *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar17 << uVar1 * 8;
      *(undefined4 *)(puVar13 + 0x20) = *(undefined4 *)(iVar8 + 0x1b4);
      iVar7 = iVar7 + 0x5c;
    } while (iVar10 < 6);
    *(undefined *)(iVar12 + 0x45c) = 0;
    *(undefined *)(iVar12 + 0x45d) = 0xcc;
    *(undefined *)(iVar12 + 0x45e) = 0xcc;
    iVar10 = _DAT_800bce60;
    *(undefined2 *)(iVar12 + 0x462) = 0;
    *(undefined2 *)(iVar12 + 0x460) = 0;
    *(undefined2 *)(iVar12 + 0x16) = 0;
    if ((*(uint *)(iVar10 + 0x120) & 4) == 0) {
      *(undefined *)(iVar12 + 0x464) = 1;
    }
    else {
      *(undefined *)(iVar12 + 0x464) = 0;
    }
    iVar10 = _DAT_800bce60;
    *(undefined4 *)(iVar12 + 0x468) = 0;
    if ((*(byte *)(iVar10 + 0x39c) & 1) != 0) {
      *(undefined4 *)(iVar12 + 0x468) = 1;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 1) != 0) {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 2;
    }
    if ((*(uint *)(_DAT_800bce60 + 0x120) & 2) != 0) {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 4;
    }
    iVar10 = 0x10;
    if (*(char *)(_DAT_800bce60 + 0x95a) == '\x01') {
      *(uint *)(iVar12 + 0x468) = *(uint *)(iVar12 + 0x468) | 8;
    }
    iVar12 = iVar12 + 0x10;
    do {
      *(undefined *)(iVar12 + 0x46c) = 0;
      iVar10 = iVar10 + -1;
      iVar12 = iVar12 + -1;
    } while (-1 < iVar10);
    iVar14 = iVar14 + 1;
  } while (iVar14 < 4);
  return;
}



/* 800d5528 */
/* upstream candidate. body: FUN_800d5290(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_1_o1_card_saves_reset_callback_800d5528(void)

{
  overlay_1_t1_card_states_reset_800d5290();
  return;
}



/* 800d5548 */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_5548_800d5548(void)

{
  return;
}



/* 800d5550 */
/* upstream candidate. loop */


void overlay_1_t1_cards_reset_800d5550(void)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar7 = DAT_800dda48;
  *(undefined2 *)(DAT_800dda48 + 0x358) = 0;
  *(undefined2 *)(iVar7 + 0x35a) = 0;
  *(undefined2 *)(iVar7 + 0x35c) = 0;
  overlay_1_entry_800d51fc();
  overlay_1_t1_card_states_reset_800d5290();
  overlay_1_o1_empty_5548_800d5548();
  overlay_1_t1_card_flags_reset_800d3ce8();
  iVar7 = DAT_800dda48;
  iVar9 = 0;
  *(undefined *)(DAT_800dda48 + 0x336) = 0;
  iVar8 = DAT_800dda48;
  *(undefined4 *)(iVar7 + 800) = 0;
  *(undefined2 *)(iVar7 + 0x4c) = 0;
  *(undefined2 *)(iVar7 + 0x4e) = 0;
  *(undefined2 *)(iVar7 + 0x50) = 0;
  *(undefined2 *)(iVar7 + 0x52) = 0;
  *(undefined *)(iVar8 + 0x334) = 0;
  iVar7 = DAT_800dda48;
  uVar4 = s_empty_account_800cc4c4._8_4_;
  uVar3 = s_empty_account_800cc4c4._4_4_;
  *(undefined4 *)(DAT_800dda48 + 0x338) = s_empty_account_800cc4c4._0_4_;
  *(undefined4 *)(iVar7 + 0x33c) = uVar3;
  *(undefined4 *)(iVar7 + 0x340) = uVar4;
  *(undefined2 *)(iVar7 + 0x344) = s_empty_account_800cc4c4._12_2_;
  iVar8 = DAT_800dda48;
  uVar4 = s_bu00_BISLPSP02020AC3ES_800cc4d4._8_4_;
  uVar3 = s_bu00_BISLPSP02020AC3ES_800cc4d4._4_4_;
  *(undefined4 *)(DAT_800dda48 + 0x2b4) = s_bu00_BISLPSP02020AC3ES_800cc4d4._0_4_;
  *(undefined4 *)(iVar8 + 0x2b8) = uVar3;
  *(undefined4 *)(iVar8 + 700) = uVar4;
  uVar5 = s_bu00_BISLPSP02020AC3ES_800cc4d4._20_2_;
  uVar3 = s_bu00_BISLPSP02020AC3ES_800cc4d4._16_4_;
  *(undefined4 *)(iVar8 + 0x2c0) = s_bu00_BISLPSP02020AC3ES_800cc4d4._12_4_;
  *(undefined4 *)(iVar8 + 0x2c4) = uVar3;
  *(undefined2 *)(iVar8 + 0x2c8) = uVar5;
  *(char *)(iVar8 + 0x2ca) = s_bu00_BISLPSP02020AC3ES_800cc4d4[22];
  iVar8 = DAT_800dda48;
  uVar6 = s_bu10_BISLPSP02020AC3ES_800cc4ec._8_4_;
  uVar4 = s_bu10_BISLPSP02020AC3ES_800cc4ec._4_4_;
  uVar3 = s_bu10_BISLPSP02020AC3ES_800cc4ec._0_4_;
  uVar1 = DAT_800dda48 + 0x2d1U & 3;
  puVar2 = (uint *)((DAT_800dda48 + 0x2d1U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_bu10_BISLPSP02020AC3ES_800cc4ec._0_4_ >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2ceU & 3;
  puVar2 = (uint *)((iVar8 + 0x2ceU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = iVar8 + 0x2d5U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d5U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar4 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2d2U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d2U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  uVar1 = iVar8 + 0x2d9U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d9U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar6 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2d6U & 3;
  puVar2 = (uint *)((iVar8 + 0x2d6U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar5 = s_bu10_BISLPSP02020AC3ES_800cc4ec._20_2_;
  uVar4 = s_bu10_BISLPSP02020AC3ES_800cc4ec._16_4_;
  uVar3 = s_bu10_BISLPSP02020AC3ES_800cc4ec._12_4_;
  uVar1 = iVar8 + 0x2ddU & 3;
  puVar2 = (uint *)((iVar8 + 0x2ddU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
            (uint)s_bu10_BISLPSP02020AC3ES_800cc4ec._12_4_ >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2daU & 3;
  puVar2 = (uint *)((iVar8 + 0x2daU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar3 << uVar1 * 8;
  uVar1 = iVar8 + 0x2e1U & 3;
  puVar2 = (uint *)((iVar8 + 0x2e1U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | (uint)uVar4 >> (3 - uVar1) * 8;
  uVar1 = iVar8 + 0x2deU & 3;
  puVar2 = (uint *)((iVar8 + 0x2deU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  *(undefined2 *)(iVar8 + 0x2e2) = uVar5;
  *(char *)(iVar8 + 0x2e4) = s_bu10_BISLPSP02020AC3ES_800cc4ec[22];
  do {
    iVar8 = iVar9 << 0x10;
    iVar9 = iVar9 + 1;
    iVar8 = iVar7 + (iVar8 >> 0xf);
    *(undefined2 *)(iVar8 + 0x2c) = 2;
    *(undefined2 *)(iVar8 + 0x30) = 2;
  } while (iVar9 * 0x10000 >> 0x10 < 2);
  return;
}



/* 800d56e0 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d56e0(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  func_0x800af3b8();
  uVar2 = func_0x800af328(0xf4000001,4,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 4) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x8000,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 8) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x100,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 0xc) = uVar2;
  uVar2 = func_0x800af328(0xf4000001,0x2000,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 0x10) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,4,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 0x14) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,0x8000,0x2000,0);
  *(undefined4 *)(DAT_800dda48 + 0x18) = uVar2;
  uVar2 = func_0x800af328(0xf0000011,0x100,0x2000,0);
  puVar1 = (undefined4 *)(DAT_800dda48 + 4);
  *(undefined4 *)(DAT_800dda48 + 0x1c) = uVar2;
  func_0x800af368(*puVar1);
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 8));
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 0xc));
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 0x10));
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 0x14));
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 0x18));
  func_0x800af368(*(undefined4 *)(DAT_800dda48 + 0x1c));
  func_0x800af3c8();
  return;
}



/* 800d5870 */
/* upstream candidate. body: *(undefined4 *)(DAT_800dda48 + 0x28) = 0; return; */


void overlay_1_o1_card_callback_clear_800d5870(void)

{
  *(undefined4 *)(DAT_800dda48 + 0x28) = 0;
  return;
}



/* 800d5880 */
/* upstream candidate. Purpose unresolved */


void overlay_1_o1_cards_initialise_800d5880(void)

{
  overlay_1_t1_cards_alloc_800d4f0c();
  overlay_1_entry_800d56e0();
  overlay_1_t1_cards_reset_800d5550();
  return;
}



/* 800d58b0 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d58b0(void)

{
  func_0x800af3b8();
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 4));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 8));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 0xc));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 0x10));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 0x14));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 0x18));
  func_0x800af338(*(undefined4 *)(DAT_800dda48 + 0x1c));
  func_0x800af3c8();
  return;
}



/* 800d5968 */
/* upstream candidate. body: return; */


void overlay_1_o1_empty_5968_800d5968(void)

{
  return;
}



/* 800d5970 */
/* unresolved. Purpose unresolved */


undefined * overlay_1_entry_800d5970(int param_1)

{
  if (param_1 == 0) {
    return (undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 8);
  }
  if (param_1 < 4) {
    return (undefined *)(*(int *)(DAT_800dda48 + (param_1 + -1) * 4 + 0x2ec) + 8);
  }
  return &DAT_800cc504;
}



/* 800d59c0 */
/* upstream candidate. Purpose unresolved */


uint overlay_1_o1_save_flag_test_800d59c0(int param_1,uint param_2)

{
  if (param_1 != -1) {
    return (int)*(short *)(*(int *)(DAT_800dda48 + param_1 * 4 + 0x2ec) + 0x16) >> (param_2 & 0x1f)
           & 1;
  }
  return (int)*(short *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x16) >> (param_2 & 0x1f) & 1;
}



/* 800d5a20 */
/* upstream candidate. body: return (int)*(short *)(DAT_800dda48 + 0x4e); */


int overlay_1_o1_card_cursor_800d5a20(void)

{
  return (int)*(short *)(DAT_800dda48 + 0x4e);
}



/* 800d5a38 */
/* unresolved. visible returns 0xffffffff */


uint overlay_1_entry_800d5a38(uint param_1)

{
  if (param_1 < 3) {
    return (int)(uint)*(byte *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) >> (param_1 & 0x1f) & 1;
  }
  return 0xffffffff;
}



/* 800d5a70 */
/* upstream candidate. body: return (&PTR_DAT_800dd7f0) [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x112)]; */


undefined * overlay_1_o1_card_account_type_800d5a70(uint param_1)

{
  return (&PTR_DAT_800dd7f0)
         [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x112)];
}



/* 800d5aa8 */
/* upstream candidate. body: return *(undefined *)(*(int *)(DAT_800dda48 + 0x314) + 0x112); */


undefined overlay_1_o1_account_byte_800d5aa8(void)

{
  return *(undefined *)(*(int *)(DAT_800dda48 + 0x314) + 0x112);
}



/* 800d5ac8 */
/* upstream candidate. loop */


undefined1 * overlay_1_o1_profile_time_text_800d5ac8(uint param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x114);
  if (107999999 < iVar3) {
    iVar3 = 107999999;
  }
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  func_0x800ae8f8(&DAT_800dda38,s__3d__2d__2d_800cc52c,iVar3 / 0x1a5e0,
                  iVar3 / 0x708 + (iVar3 / 0x1a5e0) * -0x3c,iVar3 / 0x1e + (iVar3 / 0x708) * -0x3c);
  pcVar1 = &DAT_800dda38;
  iVar3 = 0;
  do {
    if (*pcVar1 == ' ') {
      *pcVar1 = '0';
    }
    iVar2 = iVar3 + 1;
    pcVar1 = &DAT_800dda39 + iVar3;
    iVar3 = iVar2;
  } while (iVar2 < 0xc);
  return &DAT_800dda38;
}



/* 800d5bf4 */
/* upstream candidate. body: return (&PTR_s_test_map_800dd6a4) [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]; */


undefined * overlay_1_o1_card_secondary_type_800d5bf4(uint param_1)

{
  return (&PTR_s_test_map_800dd6a4)
         [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)];
}



/* 800d5c2c */
/* upstream candidate. body: return (&PTR_DAT_800dd798) [(byte)(&DAT_800dd7b0) [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]]; */


undefined * overlay_1_o1_card_profile_type_800d5c2c(uint param_1)

{
  return (&PTR_DAT_800dd798)
         [(byte)(&DAT_800dd7b0)
                [*(byte *)(*(int *)(DAT_800dda48 + (param_1 & 0xff) * 4 + 0x2fc) + 0x113)]];
}



/* 800d5c74 */
/* upstream candidate. body: return &DAT_800cc504; */


undefined * overlay_1_o1_save_pointer_address_800d5c74(void)

{
  return &DAT_800cc504;
}



/* 800d5c80 */
/* unresolved. body: return *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 8); */


undefined overlay_1_entry_800d5c80(void)

{
  return *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 8);
}



/* 800d5ca0 */
/* upstream candidate. body: return (int)*(short *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x16); */


int overlay_1_o1_save_flags_800d5ca0(void)

{
  return (int)*(short *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x16);
}



/* 800d5cc0 */
/* upstream candidate. body: return (&PTR_DAT_800dd800)[*(byte *)(*(int *)(DAT_800dda48 + param_1 * 4 + 0x2ec) + 0x464)]; */


undefined * overlay_1_o1_save_route_800d5cc0(int param_1)

{
  return (&PTR_DAT_800dd800)[*(byte *)(*(int *)(DAT_800dda48 + param_1 * 4 + 0x2ec) + 0x464)];
}



/* 800d5cf4 */
/* upstream candidate. body: return *(int *)(DAT_800dda48 + 0x2f8) + 0x45c; */


int overlay_1_o1_save_byte_45c_800d5cf4(void)

{
  return *(int *)(DAT_800dda48 + 0x2f8) + 0x45c;
}



/* 800d5d0c */
/* upstream candidate. body: return *(int *)(DAT_800dda48 + 0x2f8) + 0x45d; */


int overlay_1_o1_save_byte_45d_800d5d0c(void)

{
  return *(int *)(DAT_800dda48 + 0x2f8) + 0x45d;
}



/* 800d5d24 */
/* upstream candidate. body: return *(int *)(DAT_800dda48 + 0x2f8) + 0x45e; */


int overlay_1_o1_save_byte_45e_800d5d24(void)

{
  return *(int *)(DAT_800dda48 + 0x2f8) + 0x45e;
}



/* 800d5d3c */
/* upstream candidate. body: return *(int *)(DAT_800dda48 + 0x2f8) + 0x460; */


int overlay_1_o1_save_byte_460_800d5d3c(void)

{
  return *(int *)(DAT_800dda48 + 0x2f8) + 0x460;
}



/* 800d5d54 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_800dda48 + 0x314) + 0x112) = param_1; return; */


void overlay_1_o1_account_byte_set_800d5d54(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_800dda48 + 0x314) + 0x112) = param_1;
  return;
}



/* 800d5d6c */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45c) = param_1; return; */


void overlay_1_o1_save_byte_45c_set_800d5d6c(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45c) = param_1;
  return;
}



/* 800d5d84 */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45d) = param_1; return; */


void overlay_1_o1_save_byte_45d_set_800d5d84(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45d) = param_1;
  return;
}



/* 800d5d9c */
/* upstream candidate. body: *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45e) = param_1; return; */


void overlay_1_o1_save_byte_45e_set_800d5d9c(undefined param_1)

{
  *(undefined *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x45e) = param_1;
  return;
}



/* 800d5db4 */
/* upstream candidate. loop / visible returns 0xffffffff */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint overlay_1_o1_card_matching_slot_800d5db4(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  while (((((int)(uint)*(byte *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) >> (uVar2 & 0x1f) & 1U) == 0 ||
          (iVar1 = func_0x800ade38(*(int *)(DAT_800dda48 + uVar2 * 4 + 0x2ec) + 8,
                                   _DAT_800bce60 + 0x948), iVar1 != 0)) ||
         (*(int *)(*(int *)(DAT_800dda48 + uVar2 * 4 + 0x2ec) + 4) !=
          *(int *)(_DAT_800bce60 + 0x968)))) {
    uVar2 = uVar2 + 1;
    if (2 < (int)uVar2) {
      return 0xffffffff;
    }
  }
  return uVar2;
}



/* 800d5e74 */
/* unresolved. Purpose unresolved */


undefined4 overlay_1_entry_800d5e74(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = func_0x800ad808(param_1 << 4);
    overlay_1_t1_card_flags_reset_800d3ce8();
    uVar2 = 1;
    if (iVar1 != 1) {
      uVar2 = 0xffffffff;
    }
  }
  return uVar2;
}



/* 800d5ec4 */
/* unresolved. Purpose unresolved */


undefined4 overlay_1_entry_800d5ec4(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = func_0x800af3d8(DAT_800dda48 + param_1 * 0x1a + 0x2b4,0x20200);
    *(int *)(DAT_800dda48 + 0x3c) = iVar1;
    if (iVar1 == -1) {
      func_0x800af418(0xffffffff);
      overlay_1_t1_card_flags_reset_800d3ce8();
      uVar2 = 0xffffffff;
    }
    else {
      func_0x800af418();
      overlay_1_t1_card_flags_reset_800d3ce8();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* 800d5f6c */
/* upstream candidate. switch dispatch / loop */


void overlay_1_t1_card_poll_800d5f6c(void)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_800dda48;
  iVar7 = *(int *)(DAT_800dda48 + 0x354);
  switch(*(undefined *)(DAT_800dda48 + iVar7 + 0x34c)) {
  case 0:
    goto code_r0x800d649c;
  case 1:
    overlay_1_o1_card_software_events_drain_800d3f88();
    func_0x800ad3b8(iVar7 << 4);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 2;
    *(undefined4 *)(DAT_800dda48 + 0x318) = 300;
    break;
  case 2:
    uVar3 = overlay_1_entry_800d3ea8(iVar7,3);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    if (*(int *)(DAT_800dda48 + 0x318) < 0) {
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    }
    else {
      *(int *)(DAT_800dda48 + 0x318) = *(int *)(DAT_800dda48 + 0x318) + -1;
    }
    break;
  case 3:
    iVar4 = DAT_800dda48 + iVar7;
    bVar1 = *(byte *)(iVar4 + 0x34e);
    iVar6 = DAT_800dda48 + iVar7 * 2;
    *(ushort *)(iVar6 + 0x2c) = (ushort)bVar1;
    if (bVar1 == 1) {
      if (*(byte *)(iVar4 + 0x350) < 0x11) {
        *(undefined *)(iVar4 + 0x348) = 0;
        *(char *)(DAT_800dda48 + iVar7 + 0x350) = *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar4 + 0x348) = 1;
      }
      if (*(int *)(DAT_800dda48 + 0x28) == 1) {
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
      }
      else {
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 0;
      }
    }
    else {
      if (bVar1 < 2) {
        if (bVar1 == 0) {
          if (*(char *)(iVar4 + 0x348) != '\x01') {
            overlay_1_o1_card_hardware_events_drain_800d3ff4();
            func_0x800ad3d8(iVar7 << 4);
            uVar3 = 4;
            goto LAB_800d63ec;
          }
          if (*(int *)(iVar5 + 0x28) == 0) {
            *(undefined *)(iVar4 + 0x34c) = 0;
          }
          else {
            *(undefined *)(iVar4 + 0x34c) = 1;
          }
          goto code_r0x800d649c;
        }
      }
      else {
        if (bVar1 == 2) {
          if (*(byte *)(iVar4 + 0x350) < 0x11) {
            *(undefined *)(iVar4 + 0x348) = 0;
            *(char *)(DAT_800dda48 + iVar7 + 0x350) =
                 *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
          }
          else {
            *(undefined *)(iVar4 + 0x348) = 1;
          }
          if (*(int *)(DAT_800dda48 + 0x28) == 0) {
            *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 0;
          }
          else {
            *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
          }
          iVar5 = DAT_800dda48;
          *(int *)(DAT_800dda48 + 0x354) = 1 - *(int *)(DAT_800dda48 + 0x354);
          *(undefined *)(iVar5 + iVar7 + 0x34a) = 0;
          return;
        }
        if (bVar1 == 3) {
          *(undefined2 *)(iVar6 + 0x2c) = 0;
          overlay_1_o1_card_hardware_events_drain_800d3ff4();
          func_0x800ad3d8(iVar7 << 4);
          *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 4;
          *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 0;
          *(undefined *)(DAT_800dda48 + iVar7 + 0x350) = 0;
          return;
        }
      }
      *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    }
    goto code_r0x800d649c;
  case 4:
    do {
      uVar3 = overlay_1_entry_800d4060(iVar7,5);
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    } while (*(char *)(DAT_800dda48 + iVar7 + 0x34e) == -1);
    break;
  case 5:
    *(ushort *)(DAT_800dda48 + iVar7 * 2 + 0x2c) = (ushort)*(byte *)(DAT_800dda48 + iVar7 + 0x34e);
    overlay_1_o1_card_software_events_drain_800d3f88();
    func_0x800ad3c8(iVar7 << 4);
    uVar3 = 6;
LAB_800d63ec:
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = uVar3;
    break;
  case 6:
    uVar3 = overlay_1_entry_800d3ea8(iVar7,7);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    break;
  case 7:
    iVar5 = DAT_800dda48 + iVar7;
    *(ushort *)(DAT_800dda48 + iVar7 * 2 + 0x30) = (ushort)*(byte *)(iVar5 + 0x34e);
    *(undefined *)(iVar5 + 0x348) = 1;
    sVar2 = *(short *)(DAT_800dda48 + iVar7 * 2 + 0x30);
    if (sVar2 < 3) {
      if (sVar2 < 1) {
        if (sVar2 != 0) {
          return;
        }
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 8;
        return;
      }
      iVar5 = DAT_800dda48 + iVar7;
      if (*(byte *)(iVar5 + 0x350) < 0x11) {
        *(undefined *)(iVar5 + 0x348) = 0;
        *(char *)(DAT_800dda48 + iVar7 + 0x350) = *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar5 + 0x348) = 1;
      }
      uVar3 = 1;
      goto LAB_800d63ec;
    }
    if (sVar2 != 3) {
      return;
    }
    *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    goto code_r0x800d649c;
  case 8:
    iVar4 = func_0x800af3d8(DAT_800dda48 + iVar7 * 0x1a + 0x2b4,0x8001);
    iVar5 = DAT_800dda48;
    *(int *)(DAT_800dda48 + 0x3c) = iVar4;
    if (iVar4 != -1) {
      *(undefined *)(iVar5 + iVar7 + 0x34a) = 1;
    }
    func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
code_r0x800d649c:
    *(int *)(DAT_800dda48 + 0x354) = 1 - *(int *)(DAT_800dda48 + 0x354);
  }
  return;
}



/* 800d5f74 */
/* unresolved. switch dispatch / loop */


void overlay_1_entry_800d5f74(void)

{
  byte bVar1;
  short sVar2;
  undefined uVar3;
  int in_v0;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_800dda48;
  iVar7 = *(int *)(in_v0 + 0x354);
  switch(*(undefined *)(in_v0 + iVar7 + 0x34c)) {
  case 0:
    goto code_r0x800d649c;
  case 1:
    overlay_1_o1_card_software_events_drain_800d3f88();
    func_0x800ad3b8(iVar7 << 4);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 2;
    *(undefined4 *)(DAT_800dda48 + 0x318) = 300;
    break;
  case 2:
    uVar3 = overlay_1_entry_800d3ea8(iVar7,3);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    if (*(int *)(DAT_800dda48 + 0x318) < 0) {
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    }
    else {
      *(int *)(DAT_800dda48 + 0x318) = *(int *)(DAT_800dda48 + 0x318) + -1;
    }
    break;
  case 3:
    iVar4 = DAT_800dda48 + iVar7;
    bVar1 = *(byte *)(iVar4 + 0x34e);
    iVar6 = DAT_800dda48 + iVar7 * 2;
    *(ushort *)(iVar6 + 0x2c) = (ushort)bVar1;
    if (bVar1 == 1) {
      if (*(byte *)(iVar4 + 0x350) < 0x11) {
        *(undefined *)(iVar4 + 0x348) = 0;
        *(char *)(DAT_800dda48 + iVar7 + 0x350) = *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar4 + 0x348) = 1;
      }
      if (*(int *)(DAT_800dda48 + 0x28) == 1) {
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
      }
      else {
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 0;
      }
    }
    else {
      if (bVar1 < 2) {
        if (bVar1 == 0) {
          if (*(char *)(iVar4 + 0x348) != '\x01') {
            overlay_1_o1_card_hardware_events_drain_800d3ff4();
            func_0x800ad3d8(iVar7 << 4);
            uVar3 = 4;
            goto LAB_800d63ec;
          }
          if (*(int *)(iVar5 + 0x28) == 0) {
            *(undefined *)(iVar4 + 0x34c) = 0;
          }
          else {
            *(undefined *)(iVar4 + 0x34c) = 1;
          }
          goto code_r0x800d649c;
        }
      }
      else {
        if (bVar1 == 2) {
          if (*(byte *)(iVar4 + 0x350) < 0x11) {
            *(undefined *)(iVar4 + 0x348) = 0;
            *(char *)(DAT_800dda48 + iVar7 + 0x350) =
                 *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
          }
          else {
            *(undefined *)(iVar4 + 0x348) = 1;
          }
          if (*(int *)(DAT_800dda48 + 0x28) == 0) {
            *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 0;
          }
          else {
            *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
          }
          iVar5 = DAT_800dda48;
          *(int *)(DAT_800dda48 + 0x354) = 1 - *(int *)(DAT_800dda48 + 0x354);
          *(undefined *)(iVar5 + iVar7 + 0x34a) = 0;
          return;
        }
        if (bVar1 == 3) {
          *(undefined2 *)(iVar6 + 0x2c) = 0;
          overlay_1_o1_card_hardware_events_drain_800d3ff4();
          func_0x800ad3d8(iVar7 << 4);
          *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 4;
          *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 0;
          *(undefined *)(DAT_800dda48 + iVar7 + 0x350) = 0;
          return;
        }
      }
      *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    }
    goto code_r0x800d649c;
  case 4:
    do {
      uVar3 = overlay_1_entry_800d4060(iVar7,5);
      *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    } while (*(char *)(DAT_800dda48 + iVar7 + 0x34e) == -1);
    break;
  case 5:
    *(ushort *)(DAT_800dda48 + iVar7 * 2 + 0x2c) = (ushort)*(byte *)(DAT_800dda48 + iVar7 + 0x34e);
    overlay_1_o1_card_software_events_drain_800d3f88();
    func_0x800ad3c8(iVar7 << 4);
    uVar3 = 6;
LAB_800d63ec:
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = uVar3;
    break;
  case 6:
    uVar3 = overlay_1_entry_800d3ea8(iVar7,7);
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34e) = uVar3;
    break;
  case 7:
    iVar5 = DAT_800dda48 + iVar7;
    *(ushort *)(DAT_800dda48 + iVar7 * 2 + 0x30) = (ushort)*(byte *)(iVar5 + 0x34e);
    *(undefined *)(iVar5 + 0x348) = 1;
    sVar2 = *(short *)(DAT_800dda48 + iVar7 * 2 + 0x30);
    if (sVar2 < 3) {
      if (sVar2 < 1) {
        if (sVar2 != 0) {
          return;
        }
        *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 8;
        return;
      }
      iVar5 = DAT_800dda48 + iVar7;
      if (*(byte *)(iVar5 + 0x350) < 0x11) {
        *(undefined *)(iVar5 + 0x348) = 0;
        *(char *)(DAT_800dda48 + iVar7 + 0x350) = *(char *)(DAT_800dda48 + iVar7 + 0x350) + '\x01';
      }
      else {
        *(undefined *)(iVar5 + 0x348) = 1;
      }
      uVar3 = 1;
      goto LAB_800d63ec;
    }
    if (sVar2 != 3) {
      return;
    }
    *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    goto code_r0x800d649c;
  case 8:
    iVar4 = func_0x800af3d8(DAT_800dda48 + iVar7 * 0x1a + 0x2b4,0x8001);
    iVar5 = DAT_800dda48;
    *(int *)(DAT_800dda48 + 0x3c) = iVar4;
    if (iVar4 != -1) {
      *(undefined *)(iVar5 + iVar7 + 0x34a) = 1;
    }
    func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
    *(undefined *)(DAT_800dda48 + iVar7 + 0x34c) = 1;
    *(undefined *)(DAT_800dda48 + iVar7 + 0x348) = 1;
code_r0x800d649c:
    *(int *)(DAT_800dda48 + 0x354) = 1 - *(int *)(DAT_800dda48 + 0x354);
  }
  return;
}



/* 800d64c4 */
/* upstream candidate. loop */


int overlay_1_t1_card_free_800d64c4(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  undefined auStack_58 [16];
  undefined auStack_48 [24];
  int local_30;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  sVar4 = 0;
  if (iVar1 == 0) {
    iVar1 = -1;
  }
  else {
    *(undefined2 *)(DAT_800dda48 + param_1 * 2 + 0x54) = 0xf;
    func_0x800ae8f8(auStack_58,s_bu_1d0_____800cc55c,param_1);
    iVar1 = func_0x800af5f8(auStack_58,auStack_48);
    if (iVar1 != 0) {
      iVar1 = 0;
      sVar4 = 0;
      do {
        func_0x800adea8(DAT_800dda48 + param_1 * 300 + 0x5c + iVar1,auStack_48);
        iVar2 = local_30 + 0x1fff;
        iVar3 = DAT_800dda48 + param_1 * 2;
        if (iVar2 < 0) {
          iVar2 = local_30 + 0x3ffe;
        }
        iVar1 = iVar1 + 0x14;
        sVar4 = sVar4 + 1;
        *(short *)(iVar3 + 0x54) = *(short *)(iVar3 + 0x54) - (short)(iVar2 >> 0xd);
        iVar2 = func_0x800af428(auStack_48);
      } while (iVar2 != 0);
    }
    *(short *)(DAT_800dda48 + param_1 * 2 + 0x58) = sVar4;
    overlay_1_t1_card_flags_reset_800d3ce8();
    iVar1 = (int)*(short *)(DAT_800dda48 + param_1 * 2 + 0x54);
  }
  return iVar1;
}



/* 800d6604 */
/* upstream candidate. loop / visible returns 0, 0xffffffff, 2, 1 */


undefined4 overlay_1_t1_save_read_dir_800d6604(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  iVar2 = DAT_800dda48;
  if (iVar1 != 0) {
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar2 + 0x358) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      iVar1 = func_0x800af3d8(DAT_800dda48 + param_1 * 0x1a + 0x2b4,0x8001);
      iVar2 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar2 + 0x358) < 3) {
          *(short *)(iVar2 + 0x358) = *(short *)(iVar2 + 0x358) + 1;
          return 0;
        }
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af3e8(iVar1,0x280,0);
      func_0x800af3f8(*(undefined4 *)(DAT_800dda48 + 0x3c),*(undefined4 *)(DAT_800dda48 + 0x2e8),
                      0x80);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar2 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar2 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
      *(undefined *)(DAT_800dda48 + 0x336) = 0;
      uVar4 = 0x41434533;
      puVar3 = *(uint **)(DAT_800dda48 + 0x2e8);
      iVar1 = 0x1e;
      do {
        puVar3 = puVar3 + 1;
        iVar1 = iVar1 + -1;
        uVar4 = uVar4 ^ *puVar3;
      } while (-1 < iVar1);
      if ((**(uint **)(DAT_800dda48 + 0x2e8) != uVar4) ||
         ((*(uint **)(DAT_800dda48 + 0x2e8))[1] != 0x990426)) {
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 2;
      }
      if (iVar2 == 0) {
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        if (param_2 == 1) {
          overlay_1_t1_card_flags_reset_800d3ce8();
        }
        return 1;
      }
      if (2 < *(short *)(DAT_800dda48 + 0x358)) {
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        overlay_1_t1_card_flags_reset_800d3ce8();
        return 0xffffffff;
      }
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800d6814 */
/* upstream candidate. loop / visible returns 0, 1 */


undefined4 overlay_1_t1_save_read_pilots_800d6814(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  if (iVar1 == 0) {
    return 0;
  }
  if (((int)(uint)*(byte *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) >>
       ((int)*(short *)(DAT_800dda48 + 0x50) & 0x1fU) & 1U) == 0) {
LAB_800d6a60:
    if (*(short *)(DAT_800dda48 + 0x50) < 2) {
      *(short *)(DAT_800dda48 + 0x50) = *(short *)(DAT_800dda48 + 0x50) + 1;
      return 0;
    }
    *(undefined2 *)(DAT_800dda48 + 0x50) = 0;
    if (param_2 == 1) {
      overlay_1_t1_card_flags_reset_800d3ce8();
      return 1;
    }
    return 1;
  }
  iVar2 = overlay_1_t1_cards_idle_800d3d60();
  iVar1 = DAT_800dda48;
  if (iVar2 == 0) {
    return 0;
  }
  if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
    *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
    *(undefined2 *)(iVar1 + 0x358) = 0;
  }
  if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
    iVar2 = func_0x800af3d8(DAT_800dda48 + param_1 * 0x1a + 0x2b4,0x8001);
    iVar1 = DAT_800dda48;
    *(int *)(DAT_800dda48 + 0x3c) = iVar2;
    if (iVar2 == -1) {
      if (*(short *)(iVar1 + 0x358) < 3) {
        *(short *)(iVar1 + 0x358) = *(short *)(iVar1 + 0x358) + 1;
        return 0;
      }
      overlay_1_t1_card_flags_reset_800d3ce8();
      uVar3 = 0xffffffff;
      goto LAB_800d6a54;
    }
    func_0x800af3e8(iVar2,*(short *)(iVar1 + 0x50) * 0x480 + 0x300,0);
    func_0x800af3f8(*(undefined4 *)(DAT_800dda48 + 0x3c),
                    *(undefined4 *)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2ec),
                    0x480);
    *(undefined *)(DAT_800dda48 + 0x336) = 1;
  }
  iVar1 = overlay_1_entry_800d3ea8(param_1,0);
  if (iVar1 == -1) {
    return 0;
  }
  func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
  *(undefined *)(DAT_800dda48 + 0x336) = 0;
  if (iVar1 == 0) {
    uVar5 = 0x41434533;
    puVar4 = *(uint **)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2ec);
    iVar1 = 0x11e;
    do {
      puVar4 = puVar4 + 1;
      iVar1 = iVar1 + -1;
      uVar5 = uVar5 ^ *puVar4;
    } while (-1 < iVar1);
    if (**(uint **)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2ec) == uVar5)
    goto LAB_800d6a60;
    overlay_1_t1_card_flags_reset_800d3ce8();
    uVar3 = 2;
  }
  else {
    if (*(short *)(DAT_800dda48 + 0x358) < 3) {
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
      return 0;
    }
    overlay_1_t1_card_flags_reset_800d3ce8();
    uVar3 = 0xffffffff;
  }
LAB_800d6a54:
  iVar1 = DAT_800dda48;
  *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
  *(undefined2 *)(iVar1 + 0x50) = 0;
  return uVar3;
}



/* 800d6ab4 */
/* upstream candidate. loop / visible returns 0 */


undefined4 overlay_1_o1_card_profiles_read_800d6ab4(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  if (iVar1 == 0) {
    return 0;
  }
  if (((int)*(short *)(*(int *)(DAT_800dda48 + param_2 * 4 + 0x2ec) + 0x16) >>
       ((int)*(short *)(DAT_800dda48 + 0x50) & 0x1fU) & 1U) == 0) {
LAB_800d6d14:
    if (*(short *)(DAT_800dda48 + 0x50) < 6) {
      *(short *)(DAT_800dda48 + 0x50) = *(short *)(DAT_800dda48 + 0x50) + 1;
      return 0;
    }
    if (param_3 == 1) {
      overlay_1_t1_card_flags_reset_800d3ce8();
    }
    uVar3 = 1;
  }
  else {
    iVar2 = overlay_1_t1_cards_idle_800d3d60();
    iVar1 = DAT_800dda48;
    if (iVar2 == 0) {
      return 0;
    }
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar1 + 0x358) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      iVar2 = func_0x800af3d8(DAT_800dda48 + param_1 * 0x1a + 0x2b4,0x8001);
      iVar1 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar2;
      if (iVar2 == -1) {
        if (*(short *)(iVar1 + 0x358) < 3) {
          *(short *)(iVar1 + 0x358) = *(short *)(iVar1 + 0x358) + 1;
          return 0;
        }
        *(undefined2 *)(iVar1 + 0x35a) = 0;
        overlay_1_t1_card_flags_reset_800d3ce8();
        uVar3 = 0xffffffff;
        iVar1 = DAT_800dda48;
        goto LAB_800d6d58;
      }
      func_0x800af3e8(iVar2,*(short *)(iVar1 + 0x50) * 0x180 + param_2 * 0x900 + 0x1080,0);
      func_0x800af3f8(*(undefined4 *)(DAT_800dda48 + 0x3c),
                      *(undefined4 *)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2fc),
                      0x180);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar1 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar1 == -1) {
      return 0;
    }
    func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
    *(undefined *)(DAT_800dda48 + 0x336) = 0;
    if (iVar1 != 0) {
      if (*(short *)(DAT_800dda48 + 0x358) < 3) {
        *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
        return 0;
      }
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
      overlay_1_t1_card_flags_reset_800d3ce8();
      uVar3 = 0xffffffff;
      iVar1 = DAT_800dda48;
      goto LAB_800d6d58;
    }
    uVar5 = 0x41434533;
    puVar4 = *(uint **)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2fc);
    iVar1 = 0x5e;
    do {
      puVar4 = puVar4 + 1;
      iVar1 = iVar1 + -1;
      uVar5 = uVar5 ^ *puVar4;
    } while (-1 < iVar1);
    if (**(uint **)(DAT_800dda48 + *(short *)(DAT_800dda48 + 0x50) * 4 + 0x2fc) == uVar5)
    goto LAB_800d6d14;
    overlay_1_t1_card_flags_reset_800d3ce8();
    uVar3 = 2;
  }
  iVar1 = DAT_800dda48;
  *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
LAB_800d6d58:
  *(undefined2 *)(iVar1 + 0x50) = 0;
  return uVar3;
}



/* 800d6d78 */
/* upstream candidate. visible returns 0, 0xffffffff, 1 */


undefined4 overlay_1_t1_save_header_800d6d78(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  iVar2 = DAT_800dda48;
  if (iVar1 != 0) {
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar2 + 0x358) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      iVar1 = func_0x800af3d8(DAT_800dda48 + param_1 * 0x1a + 0x2b4,0x8002);
      iVar2 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar2 + 0x358) < 3) {
          *(short *)(iVar2 + 0x358) = *(short *)(iVar2 + 0x358) + 1;
          return 0;
        }
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af408(iVar1,DAT_800dda44,0x280);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar2 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar2 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
      *(undefined *)(DAT_800dda48 + 0x336) = 0;
      if (iVar2 == 0) {
        if (param_2 == 1) {
          overlay_1_t1_card_flags_reset_800d3ce8();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_800dda48 + 0x358)) {
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        overlay_1_t1_card_flags_reset_800d3ce8();
        return 0xffffffff;
      }
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800d6f04 */
/* upstream candidate. loop / visible returns 0, 1, 0xffffffff */


undefined4 overlay_1_t1_save_dir_800d6f04(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  iVar3 = DAT_800dda48;
  if (iVar1 != 0) {
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      if ((int)param_2 < 0) {
        *(undefined *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) = 0;
        *(undefined4 *)(*(int *)(DAT_800dda48 + 0x2e8) + 0xc) = 0;
      }
      else {
        *(byte *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) =
             *(byte *)(*(int *)(DAT_800dda48 + 0x2e8) + 8) | (byte)(1 << (param_2 & 0x1f));
        *(int *)(*(int *)(DAT_800dda48 + 0x2e8) + 0xc) =
             *(int *)(*(int *)(DAT_800dda48 + 0x2e8) + 0xc) + 1;
      }
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_800dda48 + 0x2e8);
      iVar3 = 0x1e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_800dda48 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_800dda48 + 0x2e8) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        goto LAB_800d70f4;
      }
      func_0x800af3e8(iVar1,0x280,0);
      func_0x800af408(*(undefined4 *)(DAT_800dda48 + 0x3c),*(undefined4 *)(DAT_800dda48 + 0x2e8),
                      0x80);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar3 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
      *(undefined *)(DAT_800dda48 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_3 == 1) {
          overlay_1_t1_card_flags_reset_800d3ce8();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_800dda48 + 0x358)) {
LAB_800d70f4:
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 0xffffffff;
      }
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800d713c */
/* upstream candidate. loop / visible returns 0, 0xffffffff, 1 */


undefined4 overlay_1_t1_save_pilot_800d713c(int param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  iVar3 = DAT_800dda48;
  if (iVar1 != 0) {
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    iVar3 = DAT_800dda48;
    if (param_3 < 6) {
      *(short *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x14) = (short)param_3;
      *(undefined2 *)(*(int *)(iVar3 + 0x2f8) + 0x16) =
           *(undefined2 *)(*(int *)(iVar3 + param_2 * 4 + 0x2ec) + 0x16);
      *(ushort *)(*(int *)(iVar3 + 0x2f8) + 0x16) =
           *(ushort *)(*(int *)(iVar3 + 0x2f8) + 0x16) | (ushort)(1 << (param_3 & 0x1f));
    }
    else if (param_3 == 6) {
      *(undefined2 *)(*(int *)(DAT_800dda48 + 0x2f8) + 0x14) = 0;
      *(undefined2 *)(*(int *)(iVar3 + 0x2f8) + 0x16) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_800dda48 + 0x2f8);
      iVar3 = 0x11e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_800dda48 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_800dda48 + 0x2f8) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 0xffffffff;
      }
      func_0x800af3e8(iVar1,param_2 * 0x480 + 0x300,0);
      func_0x800af408(*(undefined4 *)(DAT_800dda48 + 0x3c),*(undefined4 *)(DAT_800dda48 + 0x2f8),
                      0x480);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar3 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
      *(undefined *)(DAT_800dda48 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_4 == 1) {
          overlay_1_t1_card_flags_reset_800d3ce8();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_800dda48 + 0x358)) {
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        overlay_1_t1_card_flags_reset_800d3ce8();
        return 0xffffffff;
      }
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800d73b8 */
/* upstream candidate. loop / visible returns 0, 1, 0xffffffff */


undefined4 overlay_1_o1_profile_write_800d73b8(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  iVar3 = DAT_800dda48;
  if (iVar1 != 0) {
    if (*(short *)(DAT_800dda48 + 0x35a) == 0) {
      *(undefined2 *)(DAT_800dda48 + 0x35a) = 1;
      *(undefined2 *)(iVar3 + 0x358) = 0;
    }
    if (*(char *)(DAT_800dda48 + 0x336) == '\0') {
      uVar4 = 0x41434533;
      puVar2 = *(uint **)(DAT_800dda48 + 0x314);
      iVar3 = 0x5e;
      do {
        puVar2 = puVar2 + 1;
        iVar3 = iVar3 + -1;
        uVar4 = uVar4 ^ *puVar2;
      } while (-1 < iVar3);
      iVar3 = DAT_800dda48 + param_1 * 0x1a + 0x2b4;
      **(uint **)(DAT_800dda48 + 0x314) = uVar4;
      iVar1 = func_0x800af3d8(iVar3,0x8002);
      iVar3 = DAT_800dda48;
      *(int *)(DAT_800dda48 + 0x3c) = iVar1;
      if (iVar1 == -1) {
        if (*(short *)(iVar3 + 0x358) < 3) {
          *(short *)(iVar3 + 0x358) = *(short *)(iVar3 + 0x358) + 1;
          return 0;
        }
        goto LAB_800d7564;
      }
      func_0x800af3e8(iVar1,param_3 * 0x180 + param_2 * 0x900 + 0x1080,0);
      func_0x800af408(*(undefined4 *)(DAT_800dda48 + 0x3c),*(undefined4 *)(DAT_800dda48 + 0x314),
                      0x180);
      *(undefined *)(DAT_800dda48 + 0x336) = 1;
    }
    iVar3 = overlay_1_entry_800d3ea8(param_1,0);
    if (iVar3 != -1) {
      func_0x800af418(*(undefined4 *)(DAT_800dda48 + 0x3c));
      *(undefined *)(DAT_800dda48 + 0x336) = 0;
      if (iVar3 == 0) {
        if (param_4 == 1) {
          overlay_1_t1_card_flags_reset_800d3ce8();
          return 1;
        }
        return 1;
      }
      if (2 < *(short *)(DAT_800dda48 + 0x358)) {
LAB_800d7564:
        overlay_1_t1_card_flags_reset_800d3ce8();
        *(undefined2 *)(DAT_800dda48 + 0x35a) = 0;
        return 0xffffffff;
      }
      *(short *)(DAT_800dda48 + 0x358) = *(short *)(DAT_800dda48 + 0x358) + 1;
    }
  }
  return 0;
}



/* 800d75b4 */
/* upstream candidate. body: func_0x800adea8(*(int *)(DAT_800dda48 + 0x2f8) + 8,param_1); return; */


void overlay_1_o1_save_name_set_800d75b4(undefined4 param_1)

{
  func_0x800adea8(*(int *)(DAT_800dda48 + 0x2f8) + 8,param_1);
  return;
}



/* 800d75e4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d75e4(void)

{
  int iVar1;
  
  iVar1 = DAT_800dd9d0;
  *(undefined4 *)(DAT_800dd9d0 + 0x48) = 0;
  *(undefined2 *)(iVar1 + 0x10) = 0;
  *(undefined2 *)(iVar1 + 0xe) = 1;
  return;
}



/* 800d7600 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7600(void)

{
  int iVar1;
  
  iVar1 = overlay_1_t1_cards_idle_800d3d60();
  if (iVar1 != 0) {
    overlay_1_entry_800d58b0();
    iVar1 = DAT_800dd9d0;
    *(undefined4 *)(DAT_800dd9d0 + 0x18) = 0;
    *(undefined *)(iVar1 + 0x58) = 1;
  }
  return;
}



/* 800d7644 */
/* upstream candidate. loop */


void overlay_1_o1_kanji_setup_800d7644(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 local_48 [16];
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  
  DAT_800dda50 = func_0x80027410(0xc);
  iVar4 = 0;
  do {
    uVar1 = func_0x80027410(4000);
    iVar3 = DAT_800dda50;
    iVar2 = 0;
    *(undefined4 *)(DAT_800dda50 + ((iVar4 << 0x10) >> 0xe)) = uVar1;
    *(undefined4 *)(iVar3 + 8) = uVar1;
    do {
      *(undefined *)(*(int *)(DAT_800dda50 + 8) + 3) = 9;
                    /* Probable PsyQ macro: setPolyFT4() */
      *(undefined *)(*(int *)(DAT_800dda50 + 8) + 7) = 0x2c;
      *(byte *)(*(int *)(DAT_800dda50 + 8) + 7) = *(byte *)(*(int *)(DAT_800dda50 + 8) + 7) & 0xfd;
      *(undefined *)(*(int *)(DAT_800dda50 + 8) + 4) = 0x80;
      *(undefined *)(*(int *)(DAT_800dda50 + 8) + 5) = 0x80;
      *(undefined *)(*(int *)(DAT_800dda50 + 8) + 6) = 0x80;
      iVar3 = DAT_800dda50;
      *(undefined2 *)(*(int *)(DAT_800dda50 + 8) + 0x16) = 0x1d;
      *(ushort *)(*(int *)(iVar3 + 8) + 0xe) =
           (ushort)(param_2 << 6) | (ushort)(param_1 >> 4) & 0x3f;
      iVar2 = iVar2 + 1;
      *(int *)(iVar3 + 8) = *(int *)(iVar3 + 8) + 0x28;
    } while (iVar2 * 0x10000 >> 0x10 < 100);
    iVar4 = iVar4 + 1;
    iVar3 = 2;
  } while (iVar4 * 0x10000 >> 0x10 < 2);
  local_24 = 0x10;
  local_22 = 1;
  local_28 = (undefined2)param_1;
  local_26 = (undefined2)param_2;
  local_48[0] = 0;
  local_48[1] = 0x7fff;
  iVar4 = 0x20000;
  do {
    *(undefined2 *)((int)local_48 + (iVar4 >> 0xf)) = 0x8000;
    iVar3 = iVar3 + 1;
    iVar4 = iVar3 * 0x10000;
  } while (iVar3 * 0x10000 >> 0x10 < 0x10);
  func_0x800aa8e0(&local_28,local_48);
  return;
}



/* 800d783c */
/* upstream candidate. body: func_0x800af438(CONCAT11(*param_1,param_1[1])); return; */


void overlay_1_o1_glyph_rom_address_800d783c(undefined *param_1)

{
  func_0x800af438(CONCAT11(*param_1,param_1[1]));
  return;
}



/* 800d7868 */
/* upstream candidate. loop */


void overlay_1_o1_kanji_upload_800d7868(char *param_1)

{
  undefined *puVar1;
  char cVar2;
  uint *puVar3;
  short sVar4;
  ushort *puVar5;
  uint uVar6;
  byte bVar7;
  uint uVar8;
  byte *pbVar9;
  byte *pbVar10;
  int iVar11;
  int iVar12;
  byte local_98 [120];
  byte local_20 [8];
  undefined local_18 [4];
  undefined4 uStack_14;
  
  puVar1 = local_18 + 3;
  uVar6 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar6) =
       *(uint *)(puVar1 + -uVar6) & -1 << (uVar6 + 1) * 8 | DAT_800cc568 >> (3 - uVar6) * 8;
  local_18 = (undefined  [4])DAT_800cc568;
  uVar6 = (int)&uStack_14 + 3U & 3;
  puVar3 = (uint *)(((int)&uStack_14 + 3U) - uVar6);
  *puVar3 = *puVar3 & -1 << (uVar6 + 1) * 8 | DAT_800cc56c >> (3 - uVar6) * 8;
  cVar2 = *param_1;
  uStack_14 = DAT_800cc56c;
  while (cVar2 != '\0') {
    puVar5 = (ushort *)overlay_1_o1_glyph_rom_address_800d783c(param_1);
    iVar11 = 0;
    if (puVar5 == (ushort *)0xffffffff) {
      pbVar10 = local_98;
      iVar11 = 0x7f;
      do {
        *pbVar10 = 0;
        iVar11 = iVar11 + -1;
        pbVar10 = pbVar10 + 1;
      } while (-1 < iVar11);
    }
    else {
      pbVar10 = local_98;
      do {
        uVar8 = 7;
        uVar6 = 0;
        do {
          if (uVar8 + ((int)(uVar8 + uVar6) >> 1) * -2 == 1) {
            *pbVar10 = (byte)((int)(uint)*puVar5 >> (uVar8 & 0x1f)) & 1;
            pbVar9 = pbVar10;
          }
          else {
            bVar7 = *pbVar10;
            pbVar9 = pbVar10 + 1;
            if (((int)(uint)*puVar5 >> (uVar8 & 0x1f) & 1U) != 0) {
              bVar7 = bVar7 | 0x10;
            }
            *pbVar10 = bVar7;
          }
          uVar8 = uVar8 - 1;
          uVar6 = uVar8 >> 0x1f;
          pbVar10 = pbVar9;
        } while (-1 < (int)uVar8);
        uVar8 = 0xf;
        uVar6 = 0;
        do {
          if (uVar8 + ((int)(uVar8 + uVar6) >> 1) * -2 == 1) {
            *pbVar9 = (byte)((int)(uint)*puVar5 >> (uVar8 & 0x1f)) & 1;
            pbVar10 = pbVar9;
          }
          else {
            bVar7 = *pbVar9;
            pbVar10 = pbVar9 + 1;
            if (((int)(uint)*puVar5 >> (uVar8 & 0x1f) & 1U) != 0) {
              bVar7 = bVar7 | 0x10;
            }
            *pbVar9 = bVar7;
          }
          uVar8 = uVar8 - 1;
          uVar6 = uVar8 >> 0x1f;
          pbVar9 = pbVar10;
        } while (7 < (int)uVar8);
        iVar11 = iVar11 + 1;
        puVar5 = puVar5 + 1;
      } while (iVar11 < 0xf);
      pbVar10 = local_20;
      iVar11 = 0x78;
      do {
        *pbVar10 = 0;
        iVar12 = iVar11 + 1;
        pbVar10 = local_98 + iVar11 + 1;
        iVar11 = iVar12;
      } while (iVar12 < 0x80);
    }
    func_0x800aa8e0(local_18,local_98);
    uVar6 = ((uint)local_18 & 0xffff) + 4;
    sVar4 = (short)uVar6;
    local_18 = (undefined  [4])CONCAT22(local_18._2_2_,sVar4);
    param_1 = param_1 + 2;
    if ((uVar6 & 0x3f) == 0) {
      local_18 = (undefined  [4])CONCAT22(local_18._2_2_ + 0x10,sVar4 + -0x40);
    }
    cVar2 = *param_1;
  }
  return;
}



/* 800d7a58 */
/* upstream candidate. loop */


void overlay_1_o1_kanji_strip_800d7a58(short param_1,short param_2,short param_3,short param_4,uint *param_5)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  int iVar6;
  
  iVar6 = (int)param_3;
  iVar3 = iVar6 + param_4;
  if (iVar6 < iVar3) {
    do {
      iVar4 = iVar6;
      if (iVar6 < 0) {
        iVar4 = iVar6 + 0xf;
      }
      cVar1 = (char)(iVar4 >> 4) * '\x10';
      cVar5 = (char)iVar6 * '\x10';
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0xc) = cVar5;
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0xd) = cVar1;
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x14) = cVar5 + '\x0f';
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x15) = cVar1;
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x1c) = cVar5;
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x1d) = cVar1 + '\x0f';
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x24) = cVar5 + '\x0f';
      *(char *)(*(int *)(DAT_800dda50 + 8) + 0x25) = cVar1 + '\x0f';
      iVar4 = DAT_800dda50;
      sVar2 = param_1 + ((short)iVar6 - param_3) * 0x10;
      *(short *)(*(int *)(DAT_800dda50 + 8) + 8) = sVar2;
      *(short *)(*(int *)(iVar4 + 8) + 10) = param_2;
      *(short *)(*(int *)(iVar4 + 8) + 0x10) = sVar2 + 0x10;
      *(short *)(*(int *)(iVar4 + 8) + 0x12) = param_2;
      *(short *)(*(int *)(iVar4 + 8) + 0x18) = sVar2;
      *(short *)(*(int *)(iVar4 + 8) + 0x1a) = param_2 + 0x20;
      *(short *)(*(int *)(iVar4 + 8) + 0x20) = sVar2 + 0x10;
      *(short *)(*(int *)(iVar4 + 8) + 0x22) = param_2 + 0x20;
      **(uint **)(iVar4 + 8) = **(uint **)(iVar4 + 8) & 0xff000000 | *param_5 & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
      *param_5 = *param_5 & 0xff000000 | *(uint *)(iVar4 + 8) & 0xffffff;
      iVar6 = iVar6 + 1;
      *(int *)(iVar4 + 8) = *(int *)(iVar4 + 8) + 0x28;
    } while (iVar6 < iVar3);
  }
  return;
}



/* 800d7c18 */
/* upstream candidate. body: *(undefined4 *)(DAT_800dda50 + 8) = *(undefined4 *)(DAT_800dda50 + *(int *)(_DAT_800bce60 + 4) * 4); return; */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_1_o1_primitive_buffer_select_800d7c18(void)

{
  *(undefined4 *)(DAT_800dda50 + 8) =
       *(undefined4 *)(DAT_800dda50 + *(int *)(_DAT_800bce60 + 4) * 4);
  return;
}



/* 800d7c40 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7c40(undefined2 param_1,undefined2 param_2)

{
  int iVar1;
  
  iVar1 = DAT_800dda58;
  *(undefined2 *)(DAT_800dda58 + 0x20) = param_1;
  *(undefined2 *)(iVar1 + 0x24) = param_1;
  *(undefined2 *)(iVar1 + 0x22) = param_2;
  *(undefined2 *)(iVar1 + 0x26) = param_2;
  return;
}



/* 800d7c60 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7c60(undefined param_1,undefined param_2,undefined param_3)

{
  *(undefined *)(DAT_800dda58 + 0xc) = param_1;
  *(undefined *)(DAT_800dda58 + 0xd) = param_2;
  *(undefined *)(DAT_800dda58 + 0xe) = param_3;
  return;
}



/* 800d7c88 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7c88(short param_1)

{
  if (param_1 == -1) {
    *(undefined *)(DAT_800dda58 + 0x40) = 0;
    *(undefined *)(DAT_800dda58 + 0x41) = 0;
    return;
  }
  *(undefined *)(DAT_800dda58 + 0x40) = 1;
  *(char *)(DAT_800dda58 + 0x41) = (char)param_1;
  return;
}



/* 800d7cd4 */
/* unresolved. body: *(undefined2 *)(DAT_800dda58 + 0x48) = param_1; return; */


void overlay_1_entry_800d7cd4(undefined2 param_1)

{
  *(undefined2 *)(DAT_800dda58 + 0x48) = param_1;
  return;
}



/* 800d7ce4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7ce4(undefined param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  
  *(undefined *)(DAT_800dda58 + 0x43) = param_1;
  iVar1 = DAT_800dda58;
  *(undefined2 *)(DAT_800dda58 + 0x44) = param_2;
  *(undefined2 *)(iVar1 + 0x46) = param_3;
  return;
}



/* 800d7d08 */
/* upstream candidate. switch dispatch */


void overlay_1_t1_prim_mode_800d7d08(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  switch(param_1) {
  case 1:
    *(undefined *)(DAT_800dda58 + 0x38) = 6;
    *(undefined *)(DAT_800dda58 + 0x39) = 6;
    iVar1 = DAT_800dda58;
    *(undefined2 *)(DAT_800dda58 + 0x2c) = 0x10;
    *(undefined2 *)(iVar1 + 0x2e) = 2;
    *(undefined2 *)(iVar1 + 0x32) = 0x140;
    *(undefined2 *)(iVar1 + 0x30) = 0x140;
    *(undefined2 *)(iVar1 + 0x34) = 0x140;
    *(undefined2 *)(iVar1 + 0x36) = 0x158;
    *(undefined *)(iVar1 + 0x3a) = 0x20;
    *(ushort *)(iVar1 + 0x28) =
         (short)(*(ushort *)(iVar1 + 0x32) & 0x100) >> 4 |
         (ushort)((*(ushort *)(iVar1 + 0x30) & 0x3ff) >> 6) |
         (ushort)((*(ushort *)(iVar1 + 0x32) & 0x200) << 2);
    iVar2 = DAT_800dda58;
    *(ushort *)(iVar1 + 0x2a) =
         *(short *)(iVar1 + 0x36) << 6 | *(ushort *)(iVar1 + 0x34) >> 4 & 0x3f;
    *(undefined *)(iVar2 + 0x3b) = 0;
    return;
  case 2:
    *(undefined *)(DAT_800dda58 + 0x38) = 6;
    *(undefined *)(DAT_800dda58 + 0x39) = 6;
    iVar1 = DAT_800dda58;
    *(undefined2 *)(DAT_800dda58 + 0x2e) = 2;
    *(undefined2 *)(iVar1 + 0x30) = 0x188;
    *(undefined2 *)(iVar1 + 0x32) = 0x119;
    *(undefined2 *)(iVar1 + 0x2c) = 0x20;
    *(undefined *)(iVar1 + 0x3a) = 0x20;
    *(undefined2 *)(iVar1 + 0x34) = 0x180;
    *(undefined2 *)(iVar1 + 0x36) = 0x1fe;
    overlay_1_entry_800d7d8c(iVar1,*(undefined2 *)(iVar1 + 0x32));
    return;
  case 3:
    *(undefined *)(DAT_800dda58 + 0x38) = 0x10;
    *(undefined *)(DAT_800dda58 + 0x39) = 0x15;
    iVar1 = DAT_800dda58;
    *(undefined2 *)(DAT_800dda58 + 0x2c) = 0x10;
    *(undefined2 *)(iVar1 + 0x30) = 0x300;
    *(undefined2 *)(iVar1 + 0x32) = 0x17e;
    *(undefined2 *)(iVar1 + 0x34) = 400;
    *(undefined2 *)(iVar1 + 0x36) = 0x2d;
    *(undefined2 *)(iVar1 + 0x2e) = 1;
    *(undefined *)(iVar1 + 0x3a) = 0x21;
    *(ushort *)(iVar1 + 0x28) =
         (short)(*(ushort *)(iVar1 + 0x32) & 0x100) >> 4 |
         (ushort)((*(ushort *)(iVar1 + 0x30) & 0x3ff) >> 6) |
         (ushort)((*(ushort *)(iVar1 + 0x32) & 0x200) << 2);
    iVar2 = DAT_800dda58;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
    *(ushort *)(iVar1 + 0x2a) =
         *(short *)(iVar1 + 0x36) << 6 | *(ushort *)(iVar1 + 0x34) >> 4 & 0x3f;
    *(undefined *)(iVar2 + 0x3b) = 1;
    iVar1 = DAT_800dda58;
    *(undefined4 *)(DAT_800dda58 + 0x3c) = 0x800dd870;
    *(undefined *)(iVar1 + 0x42) = 4;
    return;
  case 4:
    *(undefined *)(DAT_800dda58 + 0x38) = 0x10;
    *(undefined *)(DAT_800dda58 + 0x39) = 0x15;
    iVar1 = DAT_800dda58;
    *(undefined2 *)(DAT_800dda58 + 0x2c) = 0x10;
    *(undefined2 *)(iVar1 + 0x30) = 0x300;
    *(undefined2 *)(iVar1 + 0x32) = 0x100;
    *(undefined2 *)(iVar1 + 0x34) = 400;
    *(undefined2 *)(iVar1 + 0x36) = 0x2d;
    *(undefined2 *)(iVar1 + 0x2e) = 1;
    *(undefined *)(iVar1 + 0x3a) = 0x21;
    *(ushort *)(iVar1 + 0x28) =
         (short)(*(ushort *)(iVar1 + 0x32) & 0x100) >> 4 |
         (ushort)((*(ushort *)(iVar1 + 0x30) & 0x3ff) >> 6) |
         (ushort)((*(ushort *)(iVar1 + 0x32) & 0x200) << 2);
    iVar2 = DAT_800dda58;
    *(ushort *)(iVar1 + 0x2a) =
         *(short *)(iVar1 + 0x36) << 6 | *(ushort *)(iVar1 + 0x34) >> 4 & 0x3f;
    *(undefined *)(iVar2 + 0x3b) = 1;
    overlay_1_entry_800d7ef4();
    return;
  case 7:
    *(undefined *)(DAT_800dda58 + 0x38) = 6;
    *(undefined *)(DAT_800dda58 + 0x39) = 10;
    iVar1 = DAT_800dda58;
    *(undefined2 *)(DAT_800dda58 + 0x2c) = 0x19;
    *(undefined2 *)(iVar1 + 0x2e) = 1;
    *(undefined2 *)(iVar1 + 0x32) = 0x180;
    *(undefined2 *)(iVar1 + 0x30) = 0x180;
    *(undefined2 *)(iVar1 + 0x34) = 400;
    *(undefined2 *)(iVar1 + 0x36) = 0x1ff;
    *(undefined *)(iVar1 + 0x3a) = 0x30;
    *(ushort *)(iVar1 + 0x28) =
         (short)(*(ushort *)(iVar1 + 0x32) & 0x100) >> 4 |
         (ushort)((*(ushort *)(iVar1 + 0x30) & 0x3ff) >> 6) |
         (ushort)((*(ushort *)(iVar1 + 0x32) & 0x200) << 2);
    iVar2 = DAT_800dda58;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
    *(ushort *)(iVar1 + 0x2a) =
         *(short *)(iVar1 + 0x36) << 6 | *(ushort *)(iVar1 + 0x34) >> 4 & 0x3f;
    *(undefined *)(iVar2 + 0x3b) = 0;
    *(undefined *)(DAT_800dda58 + 0x42) = 6;
    *(undefined *)(DAT_800dda58 + 0x40) = 0;
    *(undefined *)(DAT_800dda58 + 0x41) = 0;
  }
  return;
}



/* 800d7d8c */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7d8c(int param_1,uint param_2,int param_3)

{
  uint in_v1;
  int iVar1;
  
  *(ushort *)(param_1 + 0x28) =
       (short)((ushort)param_2 & 0x100) >> 4 | (ushort)((in_v1 & 0x3ff) >> 6) |
       (ushort)((param_2 & 0x200) << 2);
  iVar1 = *(int *)(param_3 + -0x25a8);
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)(param_1 + 0x2a) =
       *(short *)(param_1 + 0x36) << 6 | *(ushort *)(param_1 + 0x34) >> 4 & 0x3f;
  *(undefined *)(iVar1 + 0x3b) = 0;
  return;
}



/* 800d7ddc */
/* existing catalogue symbol. Purpose unresolved */


void switchD_800d7d2c::caseD_2(void)

{
  int iVar1;
  
  *(undefined *)(DAT_800dda58 + 0x38) = 6;
  *(undefined *)(DAT_800dda58 + 0x39) = 6;
  iVar1 = DAT_800dda58;
  *(undefined2 *)(DAT_800dda58 + 0x2e) = 2;
  *(undefined2 *)(iVar1 + 0x30) = 0x188;
  *(undefined2 *)(iVar1 + 0x32) = 0x119;
  *(undefined2 *)(iVar1 + 0x2c) = 0x20;
  *(undefined *)(iVar1 + 0x3a) = 0x20;
  *(undefined2 *)(iVar1 + 0x34) = 0x180;
  *(undefined2 *)(iVar1 + 0x36) = 0x1fe;
  overlay_1_entry_800d7d8c(iVar1,*(undefined2 *)(iVar1 + 0x32));
  return;
}



/* 800d7ef4 */
/* unresolved. Purpose unresolved */


void overlay_1_entry_800d7ef4(void)

{
  undefined4 in_v0;
  int in_v1;
  
  *(undefined4 *)(in_v1 + 0x3c) = in_v0;
  *(undefined *)(in_v1 + 0x42) = 4;
  return;
}



/* 800d7f04 */
/* existing catalogue symbol. Purpose unresolved */


void switchD_800d7d2c::caseD_4(void)

{
  int iVar1;
  int iVar2;
  
  *(undefined *)(DAT_800dda58 + 0x38) = 0x10;
  *(undefined *)(DAT_800dda58 + 0x39) = 0x15;
  iVar1 = DAT_800dda58;
  *(undefined2 *)(DAT_800dda58 + 0x2c) = 0x10;
  *(undefined2 *)(iVar1 + 0x30) = 0x300;
  *(undefined2 *)(iVar1 + 0x32) = 0x100;
  *(undefined2 *)(iVar1 + 0x34) = 400;
  *(undefined2 *)(iVar1 + 0x36) = 0x2d;
  *(undefined2 *)(iVar1 + 0x2e) = 1;
  *(undefined *)(iVar1 + 0x3a) = 0x21;
  *(ushort *)(iVar1 + 0x28) =
       (short)(*(ushort *)(iVar1 + 0x32) & 0x100) >> 4 |
       (ushort)((*(ushort *)(iVar1 + 0x30) & 0x3ff) >> 6) |
       (ushort)((*(ushort *)(iVar1 + 0x32) & 0x200) << 2);
  iVar2 = DAT_800dda58;
                    /* Probable PsyQ macro: get/setClut(), with pattern: y << 6 | x >> 4 & 0x3f. */
  *(ushort *)(iVar1 + 0x2a) = *(short *)(iVar1 + 0x36) << 6 | *(ushort *)(iVar1 + 0x34) >> 4 & 0x3f;
  *(undefined *)(iVar2 + 0x3b) = 1;
  overlay_1_entry_800d7ef4();
  return;
}


