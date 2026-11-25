/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8009423c */
/* upstream candidate. switch dispatch / loop / invokes rand */


void resident_scenery_fires_8009423c(undefined4 param_1)

{
  short *psVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  
  switch(param_1) {
  case 0:
    puVar6 = (undefined4 *)0x800b445c;
    iVar7 = 7;
    break;
  case 1:
    puVar6 = (undefined4 *)0x800b445c;
    iVar7 = 5;
    break;
  case 2:
    puVar6 = (undefined4 *)0x800b44b0;
    iVar7 = 5;
    break;
  case 3:
    puVar6 = (undefined4 *)0x800b44ec;
    iVar7 = 0xc;
    break;
  case 4:
    puVar6 = &DAT_800b457c;
    iVar7 = 10;
    break;
  default:
    goto switchD_80094280_caseD_5;
  }
  iVar5 = 0;
  if (iVar7 != 0) {
    puVar4 = puVar6 + 2;
    do {
      psVar1 = (short *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
      if (psVar1 == (short *)0x0) {
        return;
      }
      iVar2 = rand();
      *psVar1 = (short)iVar5 * 2 + ((ushort)iVar2 & 1);
      psVar1[1] = 0x7fff;
      iVar5 = iVar5 + 1;
      *(undefined4 *)(psVar1 + 2) = *puVar6;
      puVar6 = puVar6 + 3;
      *(undefined4 *)(psVar1 + 4) = puVar4[-1];
      uVar3 = *puVar4;
      *(code **)(psVar1 + 8) = resident_entry_80089cd8;
      *(undefined4 *)(psVar1 + 6) = uVar3;
      puVar4 = puVar4 + 3;
    } while (iVar5 < iVar7);
  }
switchD_80094280_caseD_5:
  return;
}



/* 80094380 */
/* upstream candidate. Purpose unresolved */


void resident_scenery_fire_trigger_80094380(int param_1)

{
  if (param_1 == 500) {
    resident_scenery_fires_8009423c(0);
  }
  return;
}



/* 800943a8 */
/* upstream candidate. loop */


uint * resident_sky_copy_strips_800943a8(uint *param_1,uint *param_2,int *param_3,uint *param_4)

{
  short sVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  short *psVar12;
  
  psVar12 = *(short **)(iGp000002e0 + 0x288);
  uVar11 = 0xe6000000;
  if ((*(uint *)(iGp0000041c + 0x5c8) & 4) != 0) {
    uVar11 = 0xe6000001;
  }
  uVar9 = 0;
  puVar3 = param_1;
  puVar4 = param_2 + -2;
  do {
    iVar6 = (int)*psVar12;
    if ((uVar9 & 1) == 0) {
      puVar5 = puVar4 + 8;
      puVar3 = param_1 + iVar6;
      *param_2 = *puVar3 | 0x7000000;
      puVar10 = param_2 + 8;
      *puVar3 = (uint)param_2 & 0xffffff;
      puVar4[3] = 0xe6000000;
      puVar4[9] = uVar11;
      puVar4[4] = 0x1000000;
      puVar4[5] = 0x80000000;
      puVar4[6] = (uVar9 & 6) * 8 + 0x140 | ((uVar9 & 8) * 8 + 0x180) * 0x10000;
      puVar4[7] = 0x1000140;
      *puVar5 = 0x400010;
    }
    else {
      *param_2 = (uint)(param_2 + 0xd) & 0xffffff | 0xc000000;
      puVar4[0xf] = 0xc000000;
      uVar7 = (int)param_1 + iVar6 * 4 + 2;
      uVar8 = uVar7 & 3;
      uVar2 = (int)param_2 + 0x36U & 3;
      puVar5 = (uint *)(((int)param_2 + 0x36U) - uVar2);
      *puVar5 = *puVar5 & -1 << (uVar2 + 1) * 8 |
                (*(int *)(uVar7 - uVar8) << (3 - uVar8) * 8 |
                (uint)puVar3 & 0xffffffffU >> (uVar8 + 1) * 8) >> (3 - uVar2) * 8;
      uVar7 = (int)param_1 + iVar6 * 4 + 2;
      uVar8 = uVar7 & 3;
      puVar3 = (uint *)(uVar7 - uVar8);
      *puVar3 = *puVar3 & -1 << (uVar8 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar8) * 8;
      puVar5 = puVar4 + 0x1a;
      puVar10 = param_2 + 0x1a;
      uVar7 = (uVar9 & 6) * 0x20;
      uVar8 = ((uVar9 & 8) * 0x20 + 0xf0) * 0x10000;
      puVar3 = (uint *)0x1200140;
      puVar4[6] = uVar7 | uVar8;
      puVar4[0xb] = uVar7 + 0x10 | uVar8;
      puVar4[0x13] = uVar7 + 0x20 | uVar8;
      puVar4[0x10] = 0xe6000000;
      puVar4[3] = 0xe6000000;
      puVar4[0x1b] = uVar11;
      puVar4[0xe] = uVar11;
      puVar4[0x16] = 0x1000000;
      puVar4[0x11] = 0x1000000;
      puVar4[9] = 0x1000000;
      puVar4[4] = 0x1000000;
      puVar4[0x17] = 0x80000000;
      puVar4[0x12] = 0x80000000;
      puVar4[10] = 0x80000000;
      puVar4[5] = 0x80000000;
      puVar4[0x18] = uVar7 + 0x30 | uVar8;
      puVar4[7] = 0x1000140;
      puVar4[0xc] = 0x1100140;
      puVar4[0x14] = 0x1200140;
      puVar4[0x19] = 0x1300140;
      *puVar5 = 0x100010;
      puVar4[0x15] = 0x100010;
      puVar4[0xd] = 0x100010;
      puVar4[8] = 0x100010;
    }
    uVar9 = uVar9 + 1;
    psVar12 = psVar12 + 1;
    puVar4 = puVar5;
    param_2 = puVar10;
  } while ((int)uVar9 < 0x10);
  puVar10[3] = 0xe5080140;
  puVar10[2] = 0xe404fd4f;
  *puVar10 = (uint)(puVar10 + 5) & 0xffffff | 0x4000000;
  puVar10[1] = 0xe3040140;
  puVar10[4] = 0;
  uVar9 = *(uint *)(*(int *)(iGp000002e0 + 0x244) + 8);
  puVar10[5] = (uint)(puVar10 + 0xb) & 0xffffff | 0x5000000;
  puVar10[6] = 0xe6000001;
  puVar10[8] = 0;
  puVar10[9] = 0x400010;
  puVar10[10] = uVar11;
  puVar10[7] = uVar9 & 0xffffff | 0x60000000;
  iVar6 = *param_3;
  puVar10[0xb] = 0x4000000;
  uVar11 = (uint)(short)iVar6;
  uVar9 = iVar6 >> 0x10;
  iVar6 = param_3[1];
  puVar10[0xc] = uVar11 & 0x3ff | (uVar9 & 0x3ff) << 10 | 0xe3000000;
  uVar7 = *param_4;
  puVar10[0xd] = (uVar11 + (int)(short)iVar6) - 1 & 0x3ff |
                 ((uVar9 + (iVar6 >> 0x10)) - 1 & 0x3ff) << 10 | 0xe4000000;
  sVar1 = *psVar12;
  puVar10[0xf] = 0;
  puVar10[0xe] = uVar7 & 0x7ff | (int)uVar7 >> 5 & 0x3ff800U | 0xe5000000;
  param_1 = param_1 + sVar1;
                    /* Probable PsyQ macro: addPrim(). */
  puVar10[0xb] = puVar10[0xb] & 0xff000000 | *param_1 & 0xffffff;
  *param_1 = *param_1 & 0xff000000 | (uint)puVar10 & 0xffffff;
  return puVar10 + 0x10;
}



/* 80094718 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldtr */


void resident_horizon_view_setup_80094718(int param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  
  *(int *)(param_1 + 8) = *(int *)(*(int *)(iGp000002e0 + 0x28) + 4) >> 0xc;
  *(int *)(param_1 + 0xc) = *(int *)(*(int *)(iGp000002e0 + 0x28) + 8) >> 0xc;
  *(int *)(param_1 + 0x10) = *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc) >> 0xc;
  *(undefined2 *)(param_1 + 0x14) = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x14);
  *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x16);
  *(undefined2 *)(param_1 + 0x18) = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x18);
  *(undefined2 *)(param_1 + 0x1a) = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x24);
  *param_2 = (uint)*(ushort *)(param_1 + 0x14);
  *(undefined2 *)(param_2 + 1) = *(undefined2 *)(param_1 + 0x18);
  resident_rot_matrix_yxz_t_800308f0(param_2,(MATRIX *)(param_2 + 2));
  gte_SetRotMatrix((MATRIX *)(param_2 + 2));
  gte_ldtr(0,0,0);
  param_2[10] = 0;
  iVar2 = *(int *)((int)register0x00000070 + 0x41c);
  *(undefined2 *)(param_2 + 0x3d) = 0xff60;
  *(undefined2 *)(param_2 + 0x3a) = 0xff60;
  *(undefined2 *)(param_2 + 0x3c) = 0xa0;
  *(undefined2 *)(param_2 + 0x3b) = 0xa0;
  *(undefined2 *)((int)param_2 + 0xee) = 0xff88;
  *(undefined2 *)((int)param_2 + 0xea) = 0xff88;
  *(undefined2 *)((int)param_2 + 0xf6) = 0x78;
  *(undefined2 *)((int)param_2 + 0xf2) = 0x78;
  uVar1 = *(uint *)(iVar2 + 0x5c8);
  param_2[0x5a] = uVar1;
  if (((uVar1 & 1) == 0) &&
     ((*(ushort *)(*(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x244) + 2) & 0x400) == 0))
  {
    param_2[0x5b] = 0;
  }
  else {
    param_2[0x5b] = 1;
  }
  return;
}



/* 8009471c */
/* unresolved. invokes gte_SetRotMatrix, gte_ldtr */


void resident_entry_8009471c(int param_1,uint *param_2)

{
  uint uVar1;
  int in_v1;
  int iVar2;
  
  *(int *)(param_1 + 8) = *(int *)(*(int *)(in_v1 + 0x28) + 4) >> 0xc;
  *(int *)(param_1 + 0xc) = *(int *)(*(int *)(in_v1 + 0x28) + 8) >> 0xc;
  *(int *)(param_1 + 0x10) = *(int *)(*(int *)(in_v1 + 0x28) + 0xc) >> 0xc;
  *(undefined2 *)(param_1 + 0x14) = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x14);
  *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x16);
  *(undefined2 *)(param_1 + 0x18) = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x18);
  *(undefined2 *)(param_1 + 0x1a) = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x24);
  *param_2 = (uint)*(ushort *)(param_1 + 0x14);
  *(undefined2 *)(param_2 + 1) = *(undefined2 *)(param_1 + 0x18);
  resident_rot_matrix_yxz_t_800308f0(param_2,(MATRIX *)(param_2 + 2));
  gte_SetRotMatrix((MATRIX *)(param_2 + 2));
  gte_ldtr(0,0,0);
  param_2[10] = 0;
  iVar2 = *(int *)((int)register0x00000070 + 0x41c);
  *(undefined2 *)(param_2 + 0x3d) = 0xff60;
  *(undefined2 *)(param_2 + 0x3a) = 0xff60;
  *(undefined2 *)(param_2 + 0x3c) = 0xa0;
  *(undefined2 *)(param_2 + 0x3b) = 0xa0;
  *(undefined2 *)((int)param_2 + 0xee) = 0xff88;
  *(undefined2 *)((int)param_2 + 0xea) = 0xff88;
  *(undefined2 *)((int)param_2 + 0xf6) = 0x78;
  *(undefined2 *)((int)param_2 + 0xf2) = 0x78;
  uVar1 = *(uint *)(iVar2 + 0x5c8);
  param_2[0x5a] = uVar1;
  if (((uVar1 & 1) == 0) &&
     ((*(ushort *)(*(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x244) + 2) & 0x400) == 0))
  {
    param_2[0x5b] = 0;
  }
  else {
    param_2[0x5b] = 1;
  }
  return;
}



/* 800948a0 */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_rtpt, gte_stFLAG, gte_stsxy01c */


void resident_horizon_project_800948a0(int param_1,int param_2)

{
  uint uVar1;
  long *r0;
  long *r0_00;
  uint uVar2;
  undefined4 *puVar3;
  
  gte_ldVXY2(0);
  gte_ldVZ2(0);
  r0_00 = (long *)(param_1 + 0x2c);
  r0 = (long *)(param_1 + 0x54);
  puVar3 = (undefined4 *)(param_1 + 0x7c);
  uVar1 = 1;
  uVar2 = 0;
  if (0 < param_2) {
    do {
      gte_ldVXY0(r0_00);
      gte_ldVXY1(r0_00 + 1);
      gte_ldVZ0(*puVar3);
      gte_ldVZ1(*puVar3);
      gte_rtpt();
      if (uVar1 == 0) {
        resident_clip_screen_line_8005f2b4(r0 + -2,r0 + -1,0xa0,0x78);
      }
      uVar1 = gte_stFLAG();
      uVar1 = uVar1 & 0x6000;
      if (uVar1 == 0) {
        gte_stsxy01c(r0_00);
        gte_stsxy01c(r0);
        *(ushort *)(param_1 + 0x28) = *(ushort *)(param_1 + 0x28) | (ushort)(1 << (uVar2 & 0x1f));
      }
      uVar2 = uVar2 + 1;
      r0_00 = r0_00 + 2;
      r0 = r0 + 2;
      puVar3 = puVar3 + 1;
    } while ((int)uVar2 < param_2);
  }
  if (uVar1 == 0) {
    resident_clip_screen_line_8005f2b4(r0 + -2,r0 + -1,0xa0,0x78);
  }
  return;
}



/* 800949ac */
/* upstream candidate. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip_b, gte_stopz */


void resident_horizon_clip_codes_800949ac(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int *r0;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar7 = param_1 + 0x2c;
  puVar3 = (uint *)(param_1 + 0x80);
  iVar5 = 0;
  uVar6 = (uint)*(short *)(param_1 + 0x28);
  *(undefined4 *)(param_1 + 0x7c) = 0xaaa;
  if (uVar6 != 0) {
    iVar11 = 3;
    iVar10 = 2;
    iVar9 = 1;
    iVar8 = 0x98;
    do {
      if (4 < iVar5) break;
      *puVar3 = 0;
      if ((uVar6 & 1) != 0) {
        gte_ldSXY0(iVar7);
        gte_ldSXY1(iVar7 + 4);
        iVar4 = param_1 + 0xe8;
        r0 = (int *)(param_1 + iVar8 + -4);
        uVar2 = 0;
        do {
          gte_ldSXY2(iVar4);
          iVar4 = iVar4 + 4;
          r0 = r0 + 1;
          gte_nclip_b();
          gte_stopz(r0);
          if (*r0 == 0) {
            uVar1 = *puVar3 | iVar11 << (uVar2 & 0x1f);
          }
          else if (*r0 < 1) {
            uVar1 = *puVar3 | iVar9 << (uVar2 & 0x1f);
          }
          else {
            uVar1 = *puVar3 | iVar10 << (uVar2 & 0x1f);
          }
          *puVar3 = uVar1;
          uVar2 = uVar2 + 2;
        } while ((int)uVar2 < 8);
        *puVar3 = *puVar3 | *puVar3 << 8;
      }
      uVar6 = (int)uVar6 >> 1;
      iVar8 = iVar8 + 0x10;
      iVar5 = iVar5 + 1;
      iVar7 = iVar7 + 8;
      puVar3 = puVar3 + 1;
    } while (uVar6 != 0);
  }
  iVar5 = iVar5 + 1;
  if (iVar5 < 7) {
    param_1 = iVar5 * 4 + param_1;
    do {
      *(undefined4 *)(param_1 + 0x7c) = 0x555;
      iVar5 = iVar5 + 1;
      param_1 = param_1 + 4;
    } while (iVar5 < 7);
  }
  return;
}



/* 80094ac8 */
/* upstream candidate. loop / invokes gte_ldIR1, gte_ldIR2, gte_sqr0_b, gte_stMAC1, gte_stMAC2, trap */


/* WARNING: Removing unreachable block (ram,0x80094bc0) */

undefined4 resident_horizon_boundaries_80094ac8(int param_1,int param_2)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = -*(int *)(param_1 + 0xc);
  iVar7 = 2;
  if (0x8ffe < iVar4) {
    iVar7 = 3;
  }
  *(short *)(param_2 + 0x2e) =
       (short)(iVar4 + *(short *)(*(int *)(iGp000002e0 + 0x244) + 0x22) * 2 >> iVar7);
  *(short *)(param_2 + 0x36) =
       (short)(iVar4 + *(short *)(*(int *)(iGp000002e0 + 0x244) + 0x20) * 2 >> iVar7);
  iVar5 = 0;
  *(short *)(param_2 + 0x3e) =
       (short)(iVar4 + *(short *)(*(int *)(iGp000002e0 + 0x244) + 0x10) * 2 >> iVar7);
  uVar1 = *(ushort *)(*(int *)(iGp000002e0 + 0x244) + 0x10);
  *(short *)(param_2 + 0x4e) = (short)(iVar4 >> iVar7);
  *(short *)(param_2 + 0x46) = (short)(iVar4 + ((int)((uint)uVar1 << 0x10) >> 0x11) >> iVar7);
  iVar8 = 0x3bff88 / (int)*(short *)(param_1 + 0x1a);
  iVar3 = param_2;
  if (*(short *)(param_1 + 0x1a) == 0) {
    trap(0x1c00);
  }
  do {
    *(short *)(iVar3 + 0x2c) = -(short)iVar8;
    *(short *)(iVar3 + 0x30) = (short)iVar8;
    *(undefined2 *)(iVar3 + 0x32) = *(undefined2 *)(iVar3 + 0x2e);
    if (iVar5 == 2) {
      iVar8 = iVar8 >> 1;
    }
    iVar5 = iVar5 + 1;
    iVar3 = iVar3 + 8;
  } while (iVar5 < 5);
  iVar3 = 0x7fff >> (iVar7 - 1U & 0x1f);
  *(int *)(param_2 + 0x80) = iVar3;
  *(int *)(param_2 + 0x7c) = iVar3;
  *(int *)(param_2 + 0x84) = 0x7800 >> (iVar7 - 1U & 0x1f);
  *(int *)(param_2 + 0x88) = 0x7800 >> iVar7;
  if (*(int *)(param_2 + 0x170) == 0) {
    if (*(int *)(param_2 + 0x16c) == 0) {
      *(undefined4 *)(param_2 + 0x110) = 0x6800;
    }
    else {
      iVar3 = (int)*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x28) +
              (int)*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x2a) >> 1;
      *(int *)(param_2 + 0x110) = iVar3;
      if (iVar3 < 0x3400) {
        *(short *)(param_2 + 0x4c) = *(short *)(param_2 + 0x4c) >> 1;
        *(short *)(param_2 + 0x50) = *(short *)(param_2 + 0x50) >> 1;
      }
    }
  }
  else {
    *(undefined4 *)(param_2 + 0x110) = 0x6800;
    sVar2 = *(short *)(param_2 + 0x4e) + 0xc00;
    *(short *)(param_2 + 0x52) = sVar2;
    *(short *)(param_2 + 0x4e) = sVar2;
  }
  uVar6 = 4;
  if (iVar4 < *(int *)(param_2 + 0x110)) {
    gte_ldIR1(*(undefined4 *)(param_2 + 0x110));
    gte_ldIR2(iVar4);
    uVar6 = 5;
    gte_sqr0_b(0);
    iVar3 = gte_stMAC1();
    iVar4 = gte_stMAC2();
    iVar4 = resident_isqrt_80083d88(iVar3 - iVar4);
    *(int *)(param_2 + 0x8c) = iVar4 >> iVar7;
  }
  return uVar6;
}



/* 80094d10 */
/* upstream candidate. loop / invokes gte_gpl12, gte_ldIR0, gte_ldMAC1, gte_ldMAC2, gte_ldMAC3, gte_ldRGB, gte_ldsv_, gte_stRGB2 */


void resident_horizon_colours_80094d10(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  *(uint *)(param_2 + 0xf8) = *(uint *)(*(int *)(iGp000002e0 + 0x244) + 0x1c) | 0x30303;
  if (*(int *)(param_1 + 0xc) < -33000) {
    resident_sky_altitude_colour_80094f50(param_2 + 0xf8);
  }
  uVar3 = *(short *)(*(int *)(iGp000002e0 + 0x244) + 0x3e) * 2 -
          ((int)((uint)*(ushort *)(param_1 + 0x16) << 0x10) >> 0x11) & 0x1fff;
  if (0x1000 < uVar3) {
    uVar3 = 0x2000 - uVar3;
  }
  *(undefined4 *)(param_2 + 0xfc) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x14);
  *(undefined4 *)(param_2 + 0x100) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x24);
  *(undefined4 *)(param_2 + 0x104) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x18);
  *(undefined4 *)(param_2 + 0x108) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x28);
  if ((int)uVar3 < 0x1000) {
    if (uVar3 != 0) {
      iVar4 = 1;
      iVar7 = 0xfc;
      iVar6 = 0xc;
      iVar5 = param_2 + 4;
      do {
        iVar2 = *(int *)(param_2 + iVar6 + 0xf8);
        if (*(int *)(iVar5 + 0xf8) != iVar2) {
          resident_packet_fade_80095018(param_2 + iVar7,iVar2,uVar3);
        }
        iVar7 = iVar7 + 4;
        iVar6 = iVar6 + 4;
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar4 < 3);
    }
  }
  else {
    *(undefined4 *)(param_2 + 0xfc) = *(undefined4 *)(param_2 + 0x104);
    *(undefined4 *)(param_2 + 0x100) = *(undefined4 *)(param_2 + 0x108);
  }
  uVar1 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 8);
  *(undefined4 *)(param_2 + 0x108) = uVar1;
  *(undefined4 *)(param_2 + 0x104) = uVar1;
  *(undefined4 *)(param_2 + 0x10c) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 4);
  if (((*(uint *)(param_2 + 0x168) & 2) != 0) && (*(int *)(iGp0000041c + 0x5cc) != 0)) {
    gte_ldRGB(0);
    gte_ldIR0(*(int *)(iGp0000041c + 0x5cc));
    iVar4 = 0;
    do {
      uVar3 = *(uint *)(param_2 + 0xf8);
      gte_ldsv_(0x5b0,0x5b0,0x5b0);
      gte_ldMAC1((uVar3 & 0xff) << 4);
      gte_ldMAC2(((int)uVar3 >> 8 & 0xffU) << 4);
      gte_ldMAC3((int)uVar3 >> 0xc & 0xff0);
      gte_gpl12();
      uVar1 = gte_stRGB2();
      *(undefined4 *)(param_2 + 0xf8) = uVar1;
      iVar4 = iVar4 + 1;
      param_2 = param_2 + 4;
    } while (iVar4 < 3);
  }
  return;
}



/* 80094f50 */
/* upstream candidate. invokes gte_dpcs, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldrgb, gte_strgb */


void resident_sky_altitude_colour_80094f50(CVECTOR *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < -0xa0e7) {
    gte_ldRGB(0);
    iVar1 = 0x1000 - (-0xa0e8 - param_2 >> 3);
  }
  else {
    gte_ldrgb(param_1);
    iVar1 = -33000 - param_2 >> 1;
  }
  gte_ldIR0(iVar1);
  iVar1 = param_1->r - 0x60;
  if (iVar1 < 0) {
    gte_ldRFC(0);
  }
  else {
    gte_ldRFC(iVar1 * 0x10);
  }
  iVar1 = param_1->g - 0x60;
  if (iVar1 < 0) {
    gte_ldGFC(0);
  }
  else {
    gte_ldGFC(iVar1 * 0x10);
  }
  iVar1 = param_1->b - 0x20;
  if (iVar1 < 0) {
    gte_ldBFC(0);
  }
  else {
    gte_ldBFC(iVar1 * 0x10);
  }
  gte_dpcs();
  gte_strgb(param_1);
  return;
}



/* 80095018 */
/* upstream candidate. invokes gte_DpqColor, gte_ldBFC, gte_ldGFC, gte_ldRFC */


uint resident_packet_fade_80095018(CVECTOR *param_1,CVECTOR param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = (uint)(param_3 < 0x1000);
  if (0 < param_3) {
    if (uVar1 == 0) {
      *param_1 = param_2;
      return (uint)param_2 & 0xff;
    }
    gte_ldRFC(((uint)param_2 & 0xff) << 4);
    gte_ldGFC(((int)param_2 >> 8 & 0xffU) << 4);
    uVar1 = (int)param_2 >> 0xc & 0xff0;
    gte_ldBFC(uVar1);
    gte_DpqColor(param_1,param_3,param_1);
  }
  return uVar1;
}



/* 80095074 */
/* upstream candidate. invokes ratan2 */


void resident_horizon_draw_80095074(int param_1,int param_2)

{
  ushort uVar1;
  long lVar2;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  
  if ((*(ushort *)(*(int *)(iGp000002e0 + 0x244) + 2) & 0x100) == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(byte *)(*(int *)(iGp000002e0 + 0x268) + 0x1c) + 1;
  }
  uVar1 = *(ushort *)(param_2 + 0x28);
  if (uVar1 == 0) {
    lVar2 = ratan2(*(long *)(param_1 + 0xc),0x7fff);
    if (lVar2 << 2 < (int)*(short *)(param_1 + 0x14)) {
      uVar4 = *(uint *)(param_2 + 0xf8);
    }
    else {
      iVar5 = 0;
      if (-*(int *)(param_1 + 0xc) < *(int *)(param_2 + 0x110)) {
        uVar4 = 0xffffffff;
        if (*(int *)(param_2 + 0x16c) != 0) {
          uVar4 = *(uint *)(param_2 + 0x10c);
        }
      }
      else {
        uVar4 = *(uint *)(param_2 + 0x108);
      }
    }
    if (-1 < (int)uVar4) {
      puVar3 = *(uint **)(param_1 + 4);
      *puVar3 = (uint)(puVar3 + 4) & 0xffffff | 0x3000000;
      puVar3[1] = uVar4 | 0x60000000;
      uVar4 = *(uint *)(param_2 + 0xe8);
      puVar3[3] = 0xf00140;
      puVar3[2] = uVar4;
      *(uint **)(param_1 + 4) = puVar3 + 4;
    }
    if (iVar5 != 0) {
      resident_sky_points_80095cb8(param_1,param_2,iVar5);
    }
  }
  else {
    if ((uVar1 & 1) != 0) {
      resident_horizon_flat_band_80095298(param_1,param_2,0);
    }
    if ((uVar1 & 3) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,1);
    }
    if ((uVar1 & 6) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,2);
    }
    if (iVar5 != 0) {
      resident_sky_points_80095cb8(param_1,param_2,iVar5);
    }
    if ((uVar1 & 0xc) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,3);
    }
    if ((uVar1 & 8) != 0) {
      if (*(int *)(param_2 + 0x170) == 0) {
        resident_horizon_flat_band_80095298(param_1,param_2,4);
      }
      else {
        *(undefined4 *)(param_2 + 0x108) = *(undefined4 *)(param_2 + 0x10c);
        resident_horizon_shaded_band_8009546c(param_1,param_2,4);
      }
    }
    if (((uVar1 & 0x10) != 0) && (*(int *)(param_2 + 0x16c) != 0)) {
      resident_horizon_flat_band_80095298(param_1,param_2,5);
    }
  }
  return;
}



/* 80095078 */
/* unresolved. invokes ratan2 */


void resident_entry_80095078(int param_1,int param_2)

{
  ushort uVar1;
  long lVar2;
  int in_v1;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  
  if ((*(ushort *)(*(int *)(in_v1 + 0x244) + 2) & 0x100) == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(byte *)(*(int *)(in_v1 + 0x268) + 0x1c) + 1;
  }
  uVar1 = *(ushort *)(param_2 + 0x28);
  if (uVar1 == 0) {
    lVar2 = ratan2(*(long *)(param_1 + 0xc),0x7fff);
    if (lVar2 << 2 < (int)*(short *)(param_1 + 0x14)) {
      uVar4 = *(uint *)(param_2 + 0xf8);
    }
    else {
      iVar5 = 0;
      if (-*(int *)(param_1 + 0xc) < *(int *)(param_2 + 0x110)) {
        uVar4 = 0xffffffff;
        if (*(int *)(param_2 + 0x16c) != 0) {
          uVar4 = *(uint *)(param_2 + 0x10c);
        }
      }
      else {
        uVar4 = *(uint *)(param_2 + 0x108);
      }
    }
    if (-1 < (int)uVar4) {
      puVar3 = *(uint **)(param_1 + 4);
      *puVar3 = (uint)(puVar3 + 4) & 0xffffff | 0x3000000;
      puVar3[1] = uVar4 | 0x60000000;
      uVar4 = *(uint *)(param_2 + 0xe8);
      puVar3[3] = 0xf00140;
      puVar3[2] = uVar4;
      *(uint **)(param_1 + 4) = puVar3 + 4;
    }
    if (iVar5 != 0) {
      resident_sky_points_80095cb8(param_1,param_2,iVar5);
    }
  }
  else {
    if ((uVar1 & 1) != 0) {
      resident_horizon_flat_band_80095298(param_1,param_2,0);
    }
    if ((uVar1 & 3) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,1);
    }
    if ((uVar1 & 6) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,2);
    }
    if (iVar5 != 0) {
      resident_sky_points_80095cb8(param_1,param_2,iVar5);
    }
    if ((uVar1 & 0xc) != 0) {
      resident_horizon_shaded_band_8009546c(param_1,param_2,3);
    }
    if ((uVar1 & 8) != 0) {
      if (*(int *)(param_2 + 0x170) == 0) {
        resident_horizon_flat_band_80095298(param_1,param_2,4);
      }
      else {
        *(undefined4 *)(param_2 + 0x108) = *(undefined4 *)(param_2 + 0x10c);
        resident_horizon_shaded_band_8009546c(param_1,param_2,4);
      }
    }
    if (((uVar1 & 0x10) != 0) && (*(int *)(param_2 + 0x16c) != 0)) {
      resident_horizon_flat_band_80095298(param_1,param_2,5);
    }
  }
  return;
}



/* 80095298 */
/* upstream candidate. loop */


void resident_horizon_flat_band_80095298(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar4 = 0;
  iVar9 = 0;
  iVar7 = param_3 * 8 + param_2;
  uVar6 = *(uint *)(param_2 + param_3 * 4 + 0x7c);
  uVar5 = *(uint *)(param_2 + (param_3 + 1) * 4 + 0x7c);
  iVar1 = param_2;
  iVar8 = param_2;
  do {
    if (((uVar6 | uVar5) & 3) == 3) {
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar1 + 0x114) = *(undefined4 *)(iVar8 + 0xe8);
      iVar1 = iVar1 + 4;
    }
    if ((uVar6 & 0xf) == 9) {
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar1 + 0x114) = *(undefined4 *)(iVar7 + 0x50);
      iVar1 = iVar1 + 4;
    }
    if ((uVar5 & 0xf) == 9) {
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar1 + 0x114) = *(undefined4 *)(iVar7 + 0x58);
      iVar1 = iVar1 + 4;
    }
    if ((uVar5 & 0xf) == 6) {
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar1 + 0x114) = *(undefined4 *)(iVar7 + 0x54);
      iVar1 = iVar1 + 4;
    }
    if ((uVar6 & 0xf) == 6) {
      iVar4 = iVar4 + 1;
      *(undefined4 *)(iVar1 + 0x114) = *(undefined4 *)(iVar7 + 0x4c);
      iVar1 = iVar1 + 4;
    }
    iVar8 = iVar8 + 4;
    iVar9 = iVar9 + 1;
    uVar6 = (int)uVar6 >> 2;
    uVar5 = (int)uVar5 >> 2;
  } while (iVar9 < 4);
  if (2 < iVar4) {
    uVar5 = *(uint *)(param_2 + param_3 * 4 + 0xf8);
    iVar1 = iVar4 * 4 + param_2;
    do {
      if (3 < iVar4) {
        puVar2 = *(uint **)(param_1 + 4);
        *(uint **)(param_1 + 4) = puVar2 + 6;
        *puVar2 = (uint)(puVar2 + 6) & 0xffffff | 0x5000000;
        puVar2[1] = uVar5 | 0x28000000;
        puVar2[2] = *(uint *)(param_2 + 0x114);
        puVar2[3] = *(uint *)(iVar1 + 0x108);
        iVar4 = iVar4 + -2;
        puVar2[4] = *(uint *)(iVar1 + 0x110);
        puVar3 = (uint *)(iVar1 + 0x10c);
        iVar1 = iVar1 + -8;
        puVar2[5] = *puVar3;
      }
      if (iVar4 == 3) {
        puVar3 = *(uint **)(param_1 + 4);
        *(uint **)(param_1 + 4) = puVar3 + 5;
        *puVar3 = (uint)(puVar3 + 5) & 0xffffff | 0x4000000;
        puVar3[1] = uVar5 | 0x20000000;
        puVar3[2] = *(uint *)(param_2 + 0x114);
        puVar3[3] = *(uint *)(param_2 + 0x118);
        puVar3[4] = *(uint *)(param_2 + 0x11c);
        return;
      }
    } while (2 < iVar4);
  }
  return;
}



/* 8009546c */
/* upstream candidate. loop / invokes gte_dpcs, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldsxy3c, gte_nclip_b, gte_stMAC0, gte_strgb, trap */


void resident_horizon_shaded_band_8009546c(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  undefined4 uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  
  iVar7 = param_3 + -1;
  iVar5 = param_2 + param_3 * 4;
  uVar14 = *(uint *)(iVar5 + 0xf8);
  uVar13 = *(undefined4 *)(param_2 + iVar7 * 4 + 0xf8);
  gte_ldRFC((uVar14 & 0xff) << 4);
  gte_ldGFC((int)uVar14 >> 4 & 0xff0);
  gte_ldBFC((int)uVar14 >> 0xc & 0xff0);
  gte_ldRGB(uVar13);
  iVar3 = param_3 * 8;
  gte_ldsxy3c((long *)(param_2 + iVar3 + 0x24));
  uVar12 = *(uint *)(iVar5 + 0x7c);
  uVar11 = *(uint *)(param_2 + (param_3 + 1) * 4 + 0x7c);
  gte_nclip_b();
  iVar8 = 0;
  iVar10 = gte_stMAC0();
  iVar10 = iVar10 >> 4;
  iVar18 = 0;
  uVar16 = 9;
  iVar3 = iVar3 + param_2;
  uVar15 = 6;
  iVar7 = iVar7 << 4;
  iVar9 = 0;
  iVar5 = param_2;
  iVar17 = param_2;
  do {
    if (((uVar12 | uVar11) & 3) == 3) {
      *(undefined4 *)(param_2 + 0x114) = *(undefined4 *)(iVar17 + 0xe8);
      if ((iVar10 == 0) || (iVar4 = *(int *)(iVar5 + iVar7 + 0x98), iVar1 = iVar4 << 8, iVar4 < 1))
      {
        *(undefined4 *)(param_2 + 0x134) = uVar13;
      }
      else {
        if (iVar10 == 0) {
          trap(0x1c00);
        }
        if ((iVar10 == -1) && (iVar1 == -0x80000000)) {
          trap(0x1800);
        }
        gte_ldIR0(iVar1 / iVar10);
        gte_dpcs();
        gte_strgb((CVECTOR *)(iVar5 + iVar9 + 0x134));
      }
      param_2 = param_2 + 4;
      iVar9 = iVar9 + 4;
      iVar8 = iVar8 + 1;
    }
    if ((uVar12 & 0xf) == uVar16) {
      iVar9 = iVar9 + 4;
      uVar2 = *(undefined4 *)(iVar3 + 0x50);
      iVar8 = iVar8 + 1;
      *(undefined4 *)(param_2 + 0x134) = uVar13;
      *(undefined4 *)(param_2 + 0x114) = uVar2;
      param_2 = param_2 + 4;
    }
    if ((uVar11 & 0xf) == uVar16) {
      iVar9 = iVar9 + 4;
      uVar2 = *(undefined4 *)(iVar3 + 0x58);
      iVar8 = iVar8 + 1;
      *(uint *)(param_2 + 0x134) = uVar14;
      *(undefined4 *)(param_2 + 0x114) = uVar2;
      param_2 = param_2 + 4;
    }
    if ((uVar11 & 0xf) == uVar15) {
      iVar9 = iVar9 + 4;
      uVar2 = *(undefined4 *)(iVar3 + 0x54);
      iVar8 = iVar8 + 1;
      *(uint *)(param_2 + 0x134) = uVar14;
      *(undefined4 *)(param_2 + 0x114) = uVar2;
      param_2 = param_2 + 4;
    }
    if ((uVar12 & 0xf) == uVar15) {
      iVar9 = iVar9 + 4;
      uVar2 = *(undefined4 *)(iVar3 + 0x4c);
      iVar8 = iVar8 + 1;
      *(undefined4 *)(param_2 + 0x134) = uVar13;
      *(undefined4 *)(param_2 + 0x114) = uVar2;
      param_2 = param_2 + 4;
    }
    iVar7 = iVar7 + 4;
    iVar17 = iVar17 + 4;
    iVar18 = iVar18 + 1;
    uVar12 = (int)uVar12 >> 2;
    uVar11 = (int)uVar11 >> 2;
  } while (iVar18 < 4);
  do {
    if (iVar8 < 3) {
      return;
    }
    if (3 < iVar8) {
      puVar6 = *(uint **)(param_1 + 4);
      *(uint **)(param_1 + 4) = puVar6 + 9;
      *puVar6 = (uint)(puVar6 + 9) & 0xffffff | 0x8000000;
      puVar6[1] = *(uint *)(iVar5 + 0x134) | 0x38000000;
      puVar6[2] = *(uint *)(iVar5 + 0x114);
      iVar17 = iVar8 * 4 + iVar5;
      puVar6[3] = *(uint *)(iVar5 + (iVar8 + -3) * 4 + 0x134);
      puVar6[4] = *(uint *)(iVar17 + 0x108);
      puVar6[5] = *(uint *)(iVar5 + (iVar8 + -1) * 4 + 0x134);
      iVar8 = iVar8 + -2;
      puVar6[6] = *(uint *)(iVar17 + 0x110);
      puVar6[7] = *(uint *)(iVar5 + iVar8 * 4 + 0x134);
      puVar6[8] = *(uint *)(iVar17 + 0x10c);
    }
  } while (iVar8 != 3);
  puVar6 = *(uint **)(param_1 + 4);
  *(uint **)(param_1 + 4) = puVar6 + 7;
  *puVar6 = (uint)(puVar6 + 7) & 0xffffff | 0x6000000;
  puVar6[1] = *(uint *)(iVar5 + 0x134) | 0x30000000;
  puVar6[2] = *(uint *)(iVar5 + 0x114);
  puVar6[3] = *(uint *)(iVar5 + 0x138);
  puVar6[4] = *(uint *)(iVar5 + 0x118);
  puVar6[5] = *(uint *)(iVar5 + 0x13c);
  puVar6[6] = *(uint *)(iVar5 + 0x11c);
  return;
}



/* 800957a4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_sky_800957a4(int param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  _DAT_1f800004 = param_2 + 2;
  _DAT_1f800000 = param_1;
  resident_horizon_view_setup_80094718(0x1f800000,&DAT_1f80001c);
  _DAT_1f80018c = (uint)(*(short *)(iGp000002ec + 0x38c) == 6);
  resident_horizon_colours_80094d10(0x1f800000,&DAT_1f80001c);
  uVar3 = resident_horizon_boundaries_80094ac8(0x1f800000,&DAT_1f80001c);
  resident_horizon_project_800948a0(&DAT_1f80001c,uVar3);
  resident_horizon_clip_codes_800949ac(&DAT_1f80001c);
  resident_horizon_draw_80095074(0x1f800000,&DAT_1f80001c);
  if ((*(ushort *)(*(int *)(iGp000002e0 + 0x244) + 2) & 0x200) != 0) {
    resident_sky_cylinder_80095930(0x1f800000,&DAT_1f80001c);
  }
  uVar5 = (uint)((_DAT_1f800184 & 4) != 0);
  puVar4 = param_2 + 2;
  if (_DAT_1f800004 == puVar4) {
    *param_2 = 0x1000000;
    param_2[1] = uVar5 | 0xe6000000;
    uVar5 = param_1 + 2U & 3;
    uVar1 = (int)param_2 + 2U & 3;
    puVar2 = (uint *)(((int)param_2 + 2U) - uVar1);
    *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar5) << (3 - uVar5) * 8 |
              (uint)puVar4 & 0xffffffffU >> (uVar5 + 1) * 8) >> (3 - uVar1) * 8;
    uVar5 = param_1 + 2U & 3;
    puVar4 = (uint *)((param_1 + 2U) - uVar5);
    *puVar4 = *puVar4 & -1 << (uVar5 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar5) * 8;
  }
  else {
    *param_2 = (uint)puVar4 & 0xffffff | 0x1000000;
    param_2[1] = 0xe6000001;
    *_DAT_1f800004 = 0x1000000;
    _DAT_1f800004[1] = uVar5 | 0xe6000000;
    uVar5 = param_1 + 2U & 3;
    uVar1 = (int)_DAT_1f800004 + 2U & 3;
    puVar4 = (uint *)(((int)_DAT_1f800004 + 2U) - uVar1);
    *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar5) << (3 - uVar5) * 8 |
              0xffffffffU >> (uVar5 + 1) * 8 & 0x1000000) >> (3 - uVar1) * 8;
    uVar5 = param_1 + 2U & 3;
    puVar4 = (uint *)((param_1 + 2U) - uVar5);
    *puVar4 = *puVar4 & -1 << (uVar5 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar5) * 8;
    param_2 = _DAT_1f800004;
  }
  _DAT_1f800004 = param_2 + 2;
  *(undefined4 *)(iGp0000041c + 0x5c8) = 0;
  return _DAT_1f800004;
}



/* 80095930 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldtr, gte_rtpt_b, gte_stRGB2, gte_stSXY0, gte_stSXY1, ratan2 */


void resident_sky_cylinder_80095930(int param_1,int param_2)

{
  short sVar1;
  bool bVar2;
  byte bVar3;
  char cVar4;
  char cVar5;
  long lVar6;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint *puVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  short sVar16;
  uint uVar17;
  
  uVar14 = *(uint *)(*(int *)(iGp000002e0 + 0x268) + 4);
  uVar13 = *(uint *)(*(int *)(iGp000002e0 + 0x268) + 0x18);
  uVar17 = uVar14 & 1;
  iVar15 = ((int)uVar14 >> 0x10) - *(int *)(param_1 + 0xc);
  iVar9 = iVar15 + -4000 >> 3;
  if (iVar9 < 0x1000) {
    gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
    gte_ldtr(0,0,0);
    sVar16 = 0x39;
    if ((int)uVar13 >> 0x18 != 0) {
      sVar16 = 0x59;
    }
    gte_ldIR0(iVar9);
    gte_ldfcdir(0,0,0);
    gte_ldRGB(uVar13 & 0xffffff | 0x2e000000);
    gte_dpcs();
    lVar6 = ratan2(200,(int)*(short *)(param_1 + 0x1a));
    uVar13 = ((int)((uint)*(ushort *)(param_1 + 0x16) << 0x10) >> 0x12) - lVar6 & 0xf80;
    uVar14 = gte_stRGB2();
    iVar9 = -0xc00;
    if (uVar17 != 0) {
      iVar9 = -0x1800;
    }
    *(short *)(param_2 + 0x116) = (short)(iVar15 + iVar9 >> 2);
    *(short *)(param_2 + 0x11a) = (short)(iVar15 - iVar9 >> 2);
    sVar1 = *(short *)(&DAT_800b7104 + uVar13);
    *(short *)(param_2 + 0x118) = sVar1 << 2;
    *(short *)(param_2 + 0x114) = sVar1 << 2;
    iVar9 = (int)*(short *)((int)&DAT_800b7104 + uVar13 * 4 + 2) << 2;
    gte_ldVXY0(param_2 + 0x114);
    gte_ldVXY1(param_2 + 0x118);
    gte_ldVZ0(iVar9);
    gte_ldVZ1(iVar9);
    gte_ldVXY2(0);
    gte_ldVZ2(0);
    bVar2 = false;
    puVar12 = *(uint **)(param_1 + 4);
    gte_rtpt_b();
    iVar9 = (lVar6 >> 6) + 2;
    uVar11 = ((int)uVar13 >> 7) - 1;
    gte_stSXY0();
    gte_stSXY1();
    for (; 0 < iVar9; iVar9 = iVar9 + -1) {
      uVar13 = uVar13 + 0x80 & 0xfff;
      sVar1 = *(short *)(&DAT_800b7104 + uVar13);
      *(short *)(param_2 + 0x118) = sVar1 << 2;
      *(short *)(param_2 + 0x114) = sVar1 << 2;
      iVar15 = (int)*(short *)((int)&DAT_800b7104 + uVar13 * 4 + 2) << 2;
      gte_ldVXY0(param_2 + 0x114);
      gte_ldVXY1(param_2 + 0x118);
      gte_ldVZ0(iVar15);
      gte_ldVZ1(iVar15);
      uVar7 = uVar11 + 1;
      uVar11 = uVar7 & 0xf;
      gte_rtpt_b();
      bVar3 = (byte)uVar7;
      puVar12[2] = *(uint *)(param_2 + 0x11c);
      uVar7 = *(uint *)(param_2 + 0x120);
      cVar4 = bVar3 * '@';
      *(char *)(puVar12 + 7) = cVar4;
      *(char *)(puVar12 + 3) = cVar4;
      *(char *)(puVar12 + 9) = cVar4 + '?';
      *(char *)(puVar12 + 5) = cVar4 + '?';
      puVar12[6] = uVar7;
      if (uVar17 == 0) {
        cVar4 = (bVar3 & 0xc) * '\b';
        cVar5 = cVar4 + -0x61;
      }
      else {
        cVar4 = (bVar3 & 4) * '\x10';
        cVar5 = cVar4 + -0x41;
      }
      *(char *)((int)puVar12 + 0x15) = cVar4 + -0x80;
      *(char *)((int)puVar12 + 0xd) = cVar4 + -0x80;
      *(char *)((int)puVar12 + 0x25) = cVar5;
      *(char *)((int)puVar12 + 0x1d) = cVar5;
      gte_stSXY0();
      gte_stSXY1();
      iVar15 = (int)*(short *)(param_2 + 0x11c);
      iVar10 = (int)*(short *)(param_2 + 0x120);
      if (iVar15 < 0) {
        iVar15 = -iVar15;
      }
      if (iVar10 < 0) {
        iVar10 = -iVar10;
      }
      if (iVar15 + iVar10 < 0x169) {
        iVar15 = (int)*(short *)(param_2 + 0x11e);
        iVar10 = (int)*(short *)(param_2 + 0x122);
        if (iVar15 < 0) {
          iVar15 = -iVar15;
        }
        if (iVar10 < 0) {
          iVar10 = -iVar10;
        }
        if (0x118 < iVar15 + iVar10) goto LAB_80095bdc;
        bVar2 = true;
LAB_80095c08:
        *puVar12 = (uint)(puVar12 + 10) & 0xffffff | 0x9000000;
        puVar12[1] = uVar14;
        *(undefined2 *)((int)puVar12 + 0xe) = 0x4ed6;
        *(short *)((int)puVar12 + 0x16) = sVar16;
        puVar12[4] = *(uint *)(param_2 + 0x11c);
        puVar12[8] = *(uint *)(param_2 + 0x120);
        puVar12 = puVar12 + 10;
      }
      else {
LAB_80095bdc:
        if (bVar2) {
          bVar2 = false;
          goto LAB_80095c08;
        }
        puVar8 = *(uint **)(param_1 + 4);
        if (puVar12 != puVar8) goto code_r0x80095c60;
      }
    }
    puVar8 = *(uint **)(param_1 + 4);
code_r0x80095c60:
    if (puVar12 != puVar8) {
      puVar8 = puVar12;
      if (sVar16 == 0x59) {
        puVar8 = puVar12 + 2;
        *puVar12 = (uint)puVar8 & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
        puVar12[1] = 0xe1000220;
      }
      *(uint **)(param_1 + 4) = puVar8;
    }
  }
  return;
}



/* 80095cb8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVZ0, gte_ldv0, gte_rtps_b, gte_rtv0_b, gte_stRGB2, gte_stSXY2, gte_stSZ3, gte_strgb, read_mt */


void resident_sky_points_80095cb8(int param_1,SVECTOR *param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  CVECTOR *r0;
  uint uVar6;
  undefined4 uVar7;
  CVECTOR CVar8;
  int iVar9;
  uint uVar10;
  uint *puVar11;
  undefined4 *puVar12;
  uint *puVar13;
  
  if (0 < param_3) {
    if (0x100 < param_3) {
      param_3 = 0x100;
    }
    iVar9 = iGp000002e0;
    gte_SetRotMatrix((MATRIX *)(iGp000002e0 + 0x2c));
    gte_ldVXY0(0);
    gte_ldVZ0(0x2000);
    puVar13 = *(uint **)(param_1 + 4);
    puVar11 = puVar13 + 2;
    gte_rtv0_b();
    *puVar13 = (uint)puVar11 & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar13[1] = 0xe1000220;
    puVar12 = *(undefined4 **)((int)register0x00000070 + 0x41c);
    read_mt(param_4,0x1000000,0xe1000220);
    gte_ldRFC(0x60);
    gte_ldGFC(0x70);
    gte_ldBFC(0x80);
    gte_ldRGB(0x6a807060);
    gte_ldIR0((0x80 - (uint)*(byte *)(*(int *)(iVar9 + 0x268) + 0x13)) * 0x20);
    *(int *)(param_2 + 0x2b) = -param_4;
    param_2[0x2b].vz = 0;
    param_2[0x2b].pad = -0x100;
    gte_dpcs_b();
    param_2[0x2c].vx = -0x220;
    param_2[0x2c].vy = 0x1eff;
    param_2->vx = ((ushort)-param_4 & 0x1fff) - 0x1000;
    param_2->vy = -0x1000;
    param_2->vz = 0xde0;
    uVar6 = gte_stRGB2();
    gte_ldRGB(uVar6);
    uVar6 = uVar6 >> 8;
    gte_SetRotMatrix((MATRIX *)(iVar9 + 0x4c));
    gte_ldTRX(0);
    gte_ldTRY(0);
    gte_ldTRZ(0x2000);
    uVar10 = 0;
    iVar9 = 0;
    if (0 < param_3) {
      do {
        gte_ldv0(param_2);
        uVar7 = *puVar12;
        puVar12 = puVar12 + 1;
        gte_rtps_b();
        sVar1 = param_2[0x2b].vz;
        param_2->vx = (param_2[0x2b].vx + (short)uVar7 & 0x1fffU) - 0x1000;
        sVar2 = param_2[0x2c].vx;
        param_2->vy = (sVar1 + (short)((uint)uVar7 >> 8) & 0x1fffU) - 0x1000;
        param_2->vz = (sVar2 + (short)((uint)uVar7 >> 0x10) & 0x1fffU) - 0x1000;
        CVar8 = (CVECTOR)gte_stSXY2();
        iVar5 = gte_stSZ3();
        iVar3 = (int)CVar8 >> 0x10;
        if (iVar3 < 0) {
          iVar3 = -iVar3;
        }
        if (iVar3 < 0x79) {
          iVar3 = (int)CVar8._0_2_;
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          iVar4 = iVar5 + -0x2000;
          if (iVar3 < 0xa1) {
            if (iVar4 < 0) {
              iVar4 = 0x2000 - iVar5;
            }
            if (iVar4 < 0x1001) {
              gte_ldIR0(iVar4);
              r0 = (CVECTOR *)(puVar11 + iVar9 * 2 + 1);
              gte_dpcs_b();
              iVar9 = iVar9 + 1;
              r0[1] = CVar8;
              if (6 < iVar9) {
                *puVar11 = (uint)(puVar11 + 0xf) & 0xffffff | 0xe000000;
                iVar9 = 0;
                puVar11 = puVar11 + 0xf;
              }
              gte_strgb(r0);
              if ((uVar10 & 0xf) == 0) {
                r0->r = (u_char)uVar6;
              }
            }
          }
        }
        uVar10 = uVar10 + 1;
      } while ((int)uVar10 < param_3);
    }
    if (iVar9 == 0) {
      if (puVar13 + 2 != puVar11) {
        *(uint **)(param_1 + 4) = puVar11;
      }
    }
    else {
      *(uint **)(param_1 + 4) = puVar11 + iVar9 * 2 + 1;
      *puVar11 = iVar9 << 0x19 | (uint)(puVar11 + iVar9 * 2 + 1) & 0xffffff;
    }
  }
  return;
}



/* 80095fa0 */
/* upstream candidate. loop / invokes trap */


void resident_ground_horizon_setup_80095fa0(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  *(undefined4 *)(param_2 + 0xf8) = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x1c);
  uVar3 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 8);
  *(undefined4 *)(param_2 + 0x100) = uVar3;
  *(undefined4 *)(param_2 + 0xfc) = uVar3;
  uVar3 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 4);
  *(undefined4 *)(param_2 + 0x108) = uVar3;
  *(undefined4 *)(param_2 + 0x104) = uVar3;
  if (((*(ushort *)(*(int *)(iGp000002e0 + 0x244) + 2) & 0x400) == 0) &&
     ((*(uint *)(param_2 + 0x168) & 1) == 0)) {
    *(uint *)(param_2 + 0x108) = *(uint *)(param_2 + 0x108) | 0x1000000;
  }
  iVar10 = (int)*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x2a);
  if (0x6800 < iVar10) {
    iVar10 = 0x6800;
  }
  iVar9 = (int)*(short *)(*(int *)(iGp000002e0 + 0x28) + 0x28);
  if (iVar9 < 1000) {
    iVar9 = 1000;
  }
  iVar6 = (int)*(short *)(param_1 + 0x1a);
  iVar4 = (iVar10 >> 1) * 200;
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  iVar5 = (iVar9 >> 1) * 200;
  if (iVar6 == 0) {
    trap(0x1c00);
  }
  if ((iVar6 == -1) && (iVar5 == -0x80000000)) {
    trap(0x1800);
  }
  iVar7 = 0;
  iVar8 = -0xe00 - *(int *)(param_1 + 0xc) >> 1;
  sVar1 = (short)(iVar4 / iVar6);
  sVar2 = (short)(iVar5 / iVar6);
  iVar4 = param_2;
  do {
    if (iVar7 - 1U < 2) {
      *(short *)(param_2 + 0x2c) = -sVar1;
      *(short *)(param_2 + 0x30) = sVar1;
      *(int *)(iVar4 + 0x7c) = iVar10 >> 1;
    }
    else {
      *(int *)(iVar4 + 0x7c) = iVar9 >> 1;
      *(short *)(param_2 + 0x2c) = -sVar2;
      *(short *)(param_2 + 0x30) = sVar2;
    }
    *(short *)(param_2 + 0x32) = (short)iVar8;
    *(short *)(param_2 + 0x2e) = (short)iVar8;
    if (iVar7 == 1) {
      iVar8 = 0x200 - *(int *)(param_1 + 0xc) >> 1;
    }
    param_2 = param_2 + 8;
    iVar7 = iVar7 + 1;
    iVar4 = iVar4 + 4;
  } while (iVar7 < 4);
  return;
}



/* 80096184 */
/* upstream candidate. Purpose unresolved */


void resident_ground_horizon_draw_80096184(int param_1,int param_2)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = (uint)*(ushort *)(param_2 + 0x28) << 0x10;
  uVar2 = iVar3 >> 0x10;
  if (uVar2 == 0) {
    if (*(char *)(param_2 + 0x10b) != '\0') {
      puVar1 = *(uint **)(param_1 + 4);
      *puVar1 = (uint)(puVar1 + 4) & 0xffffff | 0x3000000;
      puVar1[1] = *(uint *)(param_2 + 0xfc) | 0x60000000;
      uVar2 = *(uint *)(param_2 + 0xe8);
      puVar1[3] = 0xf00140;
      puVar1[2] = uVar2;
      *(uint **)(param_1 + 4) = puVar1 + 4;
    }
  }
  else {
    if (*(char *)(param_2 + 0x10b) == '\0') {
      if ((uVar2 & 1) != 0) {
        resident_horizon_flat_band_80095298(param_1,param_2,0);
      }
      if ((uVar2 & 8) != 0) {
        resident_horizon_flat_band_80095298(param_1,param_2,4);
      }
      if ((uVar2 & 1) != 0) {
        resident_horizon_shaded_band_8009546c(param_1,param_2,1);
      }
      if ((iVar3 >> 0x12 & 1U) != 0) {
        resident_horizon_shaded_band_8009546c(param_1,param_2,3);
      }
    }
    if ((uVar2 & 6) != 0) {
      resident_horizon_flat_band_80095298(param_1,param_2,2);
    }
  }
  return;
}



/* 800962b8 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_ground_horizon_800962b8(int param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar4 = param_2 + 2;
  _DAT_1f800000 = param_1;
  _DAT_1f800004 = puVar4;
  resident_horizon_view_setup_80094718(0x1f800000,&DAT_1f80001c);
  resident_ground_horizon_setup_80095fa0(0x1f800000,&DAT_1f80001c);
  resident_horizon_project_800948a0(&DAT_1f80001c,4);
  resident_horizon_clip_codes_800949ac(&DAT_1f80001c);
  resident_ground_horizon_draw_80096184(0x1f800000,&DAT_1f80001c);
  uVar3 = (uint)((_DAT_1f800184 & 4) != 0);
  if (_DAT_1f800004 == puVar4) {
    *param_2 = 0x1000000;
    param_2[1] = uVar3 | 0xe6000000;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)param_2 + 2U & 3;
    puVar4 = (uint *)(((int)param_2 + 2U) - uVar2);
    *puVar4 = *puVar4 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              uVar3 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar3 = param_1 + 2U & 3;
    puVar4 = (uint *)((param_1 + 2U) - uVar3);
    *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar3) * 8;
  }
  else {
    *param_2 = (uint)puVar4 & 0xffffff | 0x1000000;
    param_2[1] = 0xe6000001;
    *_DAT_1f800004 = 0x1000000;
    _DAT_1f800004[1] = uVar3 | 0xe6000000;
    uVar3 = param_1 + 2U & 3;
    uVar1 = (int)_DAT_1f800004 + 2U & 3;
    puVar4 = (uint *)(((int)_DAT_1f800004 + 2U) - uVar1);
    *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar3) << (3 - uVar3) * 8 |
              0xffffffffU >> (uVar3 + 1) * 8 & 0x1000000) >> (3 - uVar1) * 8;
    uVar3 = param_1 + 2U & 3;
    puVar4 = (uint *)((param_1 + 2U) - uVar3);
    *puVar4 = *puVar4 & -1 << (uVar3 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar3) * 8;
    param_2 = _DAT_1f800004;
  }
  _DAT_1f800004 = param_2 + 2;
  *(undefined4 *)(iGp0000041c + 0x5c8) = 0;
  return _DAT_1f800004;
}



/* 800963f8 */
/* upstream candidate. Purpose unresolved */


bool resident_quad_exceeds_gpu_span_800963f8(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = param_1 >> 0x10;
  iVar1 = param_2 >> 0x10;
  iVar5 = param_3 >> 0x10;
  iVar6 = param_4 >> 0x10;
  iVar2 = iVar1;
  if (iVar1 < iVar4) {
    iVar2 = iVar4;
  }
  iVar3 = iVar6;
  if (iVar6 < iVar5) {
    iVar3 = iVar5;
  }
  if (iVar3 < iVar2) {
    iVar3 = iVar2;
  }
  if (iVar4 < iVar1) {
    iVar1 = iVar4;
  }
  if (iVar5 < iVar6) {
    iVar6 = iVar5;
  }
  if (iVar1 < iVar6) {
    iVar6 = iVar1;
  }
  if (0x1ff < iVar3 - iVar6) {
    return true;
  }
  iVar4 = (int)(short)param_1;
  iVar1 = (int)(short)param_2;
  iVar5 = (int)(short)param_3;
  iVar6 = (int)(short)param_4;
  iVar2 = iVar1;
  if (iVar1 < iVar4) {
    iVar2 = iVar4;
  }
  iVar3 = iVar6;
  if (iVar6 < iVar5) {
    iVar3 = iVar5;
  }
  if (iVar3 < iVar2) {
    iVar3 = iVar2;
  }
  if (iVar4 < iVar1) {
    iVar1 = iVar4;
  }
  if (iVar5 < iVar6) {
    iVar6 = iVar5;
  }
  if (iVar1 < iVar6) {
    iVar6 = iVar1;
  }
  return 0x3ff < iVar3 - iVar6;
}



/* 80096518 */
/* upstream candidate. Purpose unresolved */


void resident_mesh_vertex_midpoint_80096518(undefined2 *param_1,short *param_2,short *param_3)

{
  *param_1 = (short)((int)*param_2 + (int)*param_3 >> 1);
  param_1[1] = (short)((int)param_2[1] + (int)param_3[1] >> 1);
  param_1[2] = (short)((int)param_2[2] + (int)param_3[2] >> 1);
  *(uint *)(param_1 + 6) =
       (*(uint *)(param_2 + 6) & 0xff00ff) + (*(uint *)(param_3 + 6) & 0xff00ff) >> 1 & 0xff00ff |
       (*(uint *)(param_2 + 6) & 0xff00ff00) + (*(uint *)(param_3 + 6) & 0xff00ff00) >> 1 &
       0xff00ff00;
  param_1[9] = (ushort)(((ushort)param_2[9] & 0xff00ff) + ((ushort)param_3[9] & 0xff00ff) >> 1) |
               (ushort)((int)(((ushort)param_2[9] & 0xff00ff00) + ((ushort)param_3[9] & 0xff00ff00))
                       >> 1) & 0xff00;
  return;
}



/* 800965d4 */
/* upstream candidate. Purpose unresolved */


uint resident_screen_outcode_800965d4(short *param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (*param_1 < -0xa0) {
    uVar1 = 1;
  }
  else if (0xa0 < *param_1) {
    uVar1 = 2;
  }
  if (param_1[1] < -0x78) {
    uVar1 = uVar1 | 4;
  }
  else if (0x78 < param_1[1]) {
    uVar1 = uVar1 | 8;
  }
  return uVar1;
}



/* 80096630 */
/* upstream candidate. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldv0, gte_nclip_b, gte_rtps_b, gte_stFLAG, gte_stMAC0, gte_stSXY2, gte_stSZ3 */


void resident_subdivide_terrain_quad_80096630(undefined4 *param_1,SVECTOR *param_2,uint **param_3,int param_4)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  undefined4 uVar4;
  SVECTOR *pSVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  ushort uVar12;
  undefined4 *puVar13;
  int iVar14;
  SVECTOR *pSVar15;
  ushort uVar16;
  short *psVar17;
  int iVar18;
  uint uVar19;
  undefined4 *puVar20;
  undefined4 uVar21;
  
  resident_mesh_vertex_midpoint_80096518(param_2,*param_1,param_1[1]);
  gte_ldv0(param_2);
  resident_mesh_vertex_midpoint_80096518(&param_2[2].vz,*param_1,param_1[2]);
  gte_rtps_b();
  iVar18 = 0;
  uVar19 = 0x7e01e000;
  uVar21 = 0xffffffff;
  resident_mesh_vertex_midpoint_80096518(param_2 + 5,param_1[1],param_1[3]);
  resident_mesh_vertex_midpoint_80096518(&param_2[7].vz,param_1[2],param_1[3]);
  resident_mesh_vertex_midpoint_80096518(param_2 + 10,param_1[1],param_1[2]);
  psVar17 = &param_2->pad;
  pSVar5 = param_2;
  do {
    pSVar15 = pSVar5;
    gte_stSXY2();
    uVar4 = gte_stSZ3();
    psVar17[5] = (short)uVar4;
    uVar9 = gte_stFLAG();
    gte_ldv0((SVECTOR *)&pSVar15[2].vz);
    gte_rtps_b();
    if ((uVar9 & uVar19) == 0) {
      sVar3 = resident_screen_outcode_800965d4(pSVar15 + 1);
      *psVar17 = sVar3;
    }
    else {
      *psVar17 = (short)uVar21;
    }
    iVar18 = iVar18 + 1;
    psVar17 = psVar17 + 10;
    pSVar5 = (SVECTOR *)&pSVar15[2].vz;
  } while (iVar18 < 4);
  gte_stSXY2();
  uVar21 = gte_stSZ3();
  pSVar15[4].vz = (short)uVar21;
  uVar19 = gte_stFLAG();
  sVar3 = -1;
  if ((uVar19 & 0x7e01e000) == 0) {
    sVar3 = resident_screen_outcode_800965d4(&pSVar15[3].vz);
  }
  pSVar15[3].vy = sVar3;
  iVar18 = 0;
  puVar20 = param_1;
  do {
    uVar12 = 0xffff;
    uVar16 = 0;
    iVar14 = 0x7fff;
    iVar10 = 0;
    puVar13 = param_1;
    iVar11 = 0;
    do {
      iVar6 = iVar10 + iVar18;
      if (iVar18 == iVar10) {
        puVar20[4] = *puVar20;
      }
      else {
        if (iVar6 == 3) {
          pSVar5 = param_2 + 10;
        }
        else {
          if (iVar6 < 3) {
            iVar6 = iVar6 * 0x14 + -0x14;
          }
          else {
            iVar6 = iVar6 * 0x14 + -0x28;
          }
          pSVar5 = (SVECTOR *)((int)&param_2->vx + iVar6);
        }
        puVar13[4] = pSVar5;
      }
      uVar1 = *(ushort *)(puVar13[4] + 6);
      iVar7 = (int)*(short *)(puVar13[4] + 0x10);
      uVar12 = uVar12 & uVar1;
      uVar16 = uVar16 | uVar1;
      iVar6 = iVar7;
      if ((iVar7 <= iVar11) && (iVar6 = iVar11, iVar7 < iVar14)) {
        iVar14 = iVar7;
      }
      iVar10 = iVar10 + 1;
      puVar13 = puVar13 + 1;
      iVar11 = iVar6;
    } while (iVar10 < 4);
    if ((iVar6 - 0x79U < 0x777f) && (uVar12 == 0)) {
      if ((short)uVar16 < 0) {
LAB_8009691c:
        if (param_4 + -1 < 0) {
LAB_8009693c:
          puVar8 = *param_3;
          *puVar8 = (uint)(puVar8 + 0xd) & 0xffffff | 0xc000000;
          *param_3 = puVar8 + 0xd;
          uVar19 = *(uint *)(param_1[4] + 8);
          puVar8[1] = *(uint *)(param_1[4] + 0xc);
          puVar8[2] = uVar19;
          uVar19 = *(uint *)(param_1[5] + 8);
          puVar8[4] = *(uint *)(param_1[5] + 0xc);
          puVar8[5] = uVar19;
          uVar19 = *(uint *)(param_1[6] + 8);
          puVar8[7] = *(uint *)(param_1[6] + 0xc);
          puVar8[8] = uVar19;
          uVar19 = *(uint *)(param_1[7] + 8);
          puVar8[10] = *(uint *)(param_1[7] + 0xc);
          puVar8[0xb] = uVar19;
          *(undefined2 *)((int)puVar8 + 0xe) = *(undefined2 *)(param_3 + 10);
          *(undefined2 *)((int)puVar8 + 0x1a) = *(undefined2 *)((int)param_3 + 0x2a);
          uVar2 = *(undefined2 *)(param_1[5] + 0x12);
          *(undefined2 *)(puVar8 + 3) = *(undefined2 *)(param_1[4] + 0x12);
          *(undefined2 *)(puVar8 + 6) = uVar2;
          uVar2 = *(undefined2 *)(param_1[7] + 0x12);
          *(undefined2 *)(puVar8 + 9) = *(undefined2 *)(param_1[6] + 0x12);
          *(undefined2 *)(puVar8 + 0xc) = uVar2;
        }
        else {
          resident_subdivide_terrain_quad_80096630(param_1 + 4,&param_2[0xc].vz,param_3,param_4 + -1);
        }
      }
      else {
        gte_ldSXY0(param_1[7] + 8);
        gte_ldSXY1(param_1[5] + 8);
        gte_ldSXY2(param_1[6] + 8);
        gte_nclip_b();
        iVar11 = gte_stMAC0();
        if (iVar11 < 0) {
          gte_ldSXY0(param_1[4] + 8);
          gte_nclip_b();
          iVar10 = gte_stMAC0();
          if (0 < iVar10) {
            if ((0x400 < iVar10 - iVar11) &&
               ((0x200 < (iVar10 - iVar11) * (iVar6 - iVar14) >> 0x10 ||
                ((0 < (short)uVar16 &&
                 (iVar11 = resident_quad_exceeds_gpu_span_800963f8(*(undefined4 *)(param_1[4] + 8),
                                        *(undefined4 *)(param_1[5] + 8),
                                        *(undefined4 *)(param_1[6] + 8),
                                        *(undefined4 *)(param_1[7] + 8)), iVar11 != 0)))))) {
              uVar16 = 0xffff;
            }
            if ((short)uVar16 < 0) goto LAB_8009691c;
            goto LAB_8009693c;
          }
        }
      }
    }
    puVar20 = puVar20 + 1;
    iVar18 = iVar18 + 1;
    if (3 < iVar18) {
      return;
    }
  } while( true );
}



/* 80096a48 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_dpcs, gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldSXY0, gte_ldSXYP, gte_ldVXY0, gte_ldVZ0, gte_nclip_b, gte_rtps_b, gte_stFLAG, gte_stMAC0, gte_stRGB2, gte_stSXY2, gte_stSZ3, gte_strgb */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_draw_terrain_mesh_80096a48(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 uVar1;
  MATRIX *r0;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint **ppuVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint **ppuVar10;
  uint *puVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint **ppuVar16;
  uint uVar17;
  undefined *puVar18;
  undefined auStack_38 [16];
  
  puVar18 = auStack_38;
  ppuVar16 = (uint **)&DAT_1f800000;
  _DAT_1f800028 = 0x4ed6;
  _DAT_1f80002a = 0x39;
  r0 = (MATRIX *)(iGp000002e0 + 0x4c);
  _DAT_1f800000 = param_3;
  gte_SetRotMatrix(r0);
  gte_SetTransMatrix(r0);
  ppuVar10 = *(uint ***)(puVar18 + 0x38);
  puVar6 = ppuVar10[0x13];
  puVar11 = ppuVar10[0xf];
  *(short *)(ppuVar16 + 9) = (short)ppuVar10[0x12] + (short)ppuVar10[0xe];
  *(short *)((int)ppuVar16 + 0x26) = (short)puVar6 + (short)puVar11;
  puVar6 = ppuVar10[0x17];
  ppuVar16[5] = ppuVar10[0x16];
  ppuVar16[6] = puVar6;
  puVar11 = *ppuVar10;
  puVar12 = ppuVar10[1];
  puVar6 = ppuVar10[2];
  ppuVar16[0x22] = (uint *)0x3ca6c8c5;
  sVar2 = (short)puVar12;
  ppuVar16[2] = puVar12;
  ppuVar16[1] = puVar11;
  ppuVar16[3] = puVar6;
  *(short *)(ppuVar16 + 0x25) = -0xc00 - sVar2;
  *(short *)((int)ppuVar16 + 0x96) = -0xb00 - sVar2;
  *(short *)(ppuVar16 + 0x26) = -0x800 - sVar2;
  gte_ldRFC(0xc50);
  gte_ldGFC(0xc80);
  gte_ldBFC(0xa60);
  gte_ldRGB(0x3c729081);
  iVar13 = 0;
  iVar7 = 0;
  iVar3 = 0x4c;
  do {
    gte_ldIR0(iVar7);
    gte_dpcs();
    iVar7 = iVar7 + 0x111;
    gte_strgb((CVECTOR *)((int)ppuVar16 + iVar3));
    iVar13 = iVar13 + 1;
    iVar3 = iVar3 + 4;
  } while (iVar13 < 0xf);
  gte_ldRFC(0x1d0);
  gte_ldGFC(0x390);
  gte_ldBFC(0x210);
  puVar6 = ppuVar16[6];
  ppuVar16[7] = (uint *)0x0;
  iVar3 = (int)*(short *)((int)ppuVar16 + 0x26);
  if (0 < (int)puVar6) {
    do {
      if (iVar3 - 0x57U < 0x4a) {
        ppuVar16[0x23] = (uint *)0x0;
LAB_80096c5c:
        iVar7 = iVar3 * 0x800 - (uint)*(ushort *)(ppuVar16 + 3);
        sVar2 = (short)iVar7;
        *(short *)(ppuVar16 + 0xc) = sVar2;
        if (iVar7 * 0x10000 >> 0x10 < 0x7800) {
          iVar7 = 0;
          *(short *)(ppuVar16 + 0xe) = sVar2 + 0x800;
          *(undefined2 *)((int)ppuVar16 + 0x2e) =
               *(undefined2 *)
                ((int)ppuVar16 + ((int)((uint)*(ushort *)(ppuVar16 + 0x23) << 0x10) >> 0xf) + 0x94);
          *(undefined2 *)((int)ppuVar16 + 0x36) =
               *(undefined2 *)
                ((int)ppuVar16 +
                ((int)((uint)*(ushort *)((int)ppuVar16 + 0x8e) << 0x10) >> 0xf) + 0x94);
          ppuVar10 = ppuVar16;
          ppuVar5 = ppuVar16;
          do {
            if (*(short *)(ppuVar10 + 0x23) == 2) {
              puVar11 = (uint *)0xffffffff;
              puVar6 = (uint *)0xffffffff;
            }
            else {
              iVar13 = ((iVar3 + iVar7) - 6U & 0xf) * 8;
              puVar6 = *(uint **)(&DAT_800b45f4 + iVar13);
              puVar11 = *(uint **)(&DAT_800b45f8 + iVar13);
            }
            ppuVar5[0xf] = puVar6;
            ppuVar5[0x10] = puVar11;
            ppuVar5 = ppuVar5 + 2;
            iVar7 = iVar7 + 1;
            ppuVar10 = (uint **)((int)ppuVar10 + 2);
          } while (iVar7 < 2);
          puVar6 = *(uint **)(*(int *)(puVar18 + 0x38) + (int)ppuVar16[7] * 4 + 0x60);
          ppuVar16[8] = (uint *)0x0;
          iVar7 = (int)*(short *)(ppuVar16 + 9);
          ppuVar16[4] = puVar6;
          uVar4 = 0;
          while ((puVar6 != (uint *)0x0 && ((int)ppuVar16[8] < (int)ppuVar16[5]))) {
            if (((uint)ppuVar16[4] & 1) == 0) {
LAB_80096e0c:
              uVar17 = 0;
            }
            else {
              if (iVar7 - 0x3fU < 0x4a) {
                ppuVar16[0x24] = (uint *)0x0;
              }
              else {
                if ((0x4d < iVar7 - 0x3dU) || (ppuVar16[0x23] != (uint *)0x0)) goto LAB_80096e0c;
                if (iVar7 == 0x3d) {
                  ppuVar16[0x24] = (uint *)0x10002;
                }
                else if (iVar7 == 0x3e) {
                  ppuVar16[0x24] = (uint *)0x1;
                }
                else if (iVar7 == 0x89) {
                  ppuVar16[0x24] = (uint *)0x10000;
                }
                else {
                  ppuVar16[0x24] = (uint *)0x20001;
                }
              }
              iVar13 = iVar7 * 0x800 - (uint)*(ushort *)(ppuVar16 + 1);
              uVar1 = (undefined2)iVar13;
              *(undefined2 *)(ppuVar16 + 0xb) = uVar1;
              if (0x77ff < iVar13 * 0x10000 >> 0x10) goto LAB_80096e0c;
              *(undefined2 *)(ppuVar16 + 0xd) = uVar1;
              if (uVar4 == 0) {
                if (ppuVar16[0x24] == (uint *)0x0) {
                  if (ppuVar16[0x23] == (uint *)0x0) {
                    uVar1 = *(undefined2 *)(ppuVar16 + 0x25);
                    *(undefined2 *)((int)ppuVar16 + 0x36) = uVar1;
                    goto LAB_80096e68;
                  }
                }
                else {
                  uVar1 = *(undefined2 *)
                           ((int)ppuVar16 +
                           ((int)((uint)*(ushort *)(ppuVar16 + 0x24) << 0x10) >> 0xf) + 0x94);
                  *(undefined2 *)((int)ppuVar16 + 0x36) = uVar1;
LAB_80096e68:
                  *(undefined2 *)((int)ppuVar16 + 0x2e) = uVar1;
                }
                gte_ldVXY0(ppuVar16[0xb]);
                gte_ldVZ0(ppuVar16[0xc]);
                *(short *)(ppuVar16 + 0x40) = (short)ppuVar16[0xc];
                gte_rtps_b();
                ppuVar16[0x3f] = ppuVar16[0xb];
                if (*(short *)(ppuVar16 + 0x24) == 2) {
                  puVar6 = ppuVar16[0x22];
                }
                else {
                  puVar6 = ppuVar16[(*(uint *)((int)ppuVar16 + ((int)(iVar7 - 4U) >> 1 & 4U) + 0x3c)
                                     >> ((iVar7 - 4U & 7) << 2) & 0xf) + 0x13];
                }
                puVar11 = ppuVar16[0xd];
                ppuVar16[0x49] = puVar11;
                uVar17 = gte_stFLAG();
                gte_stSXY2();
                iVar13 = gte_stSZ3();
                gte_ldRGB(puVar6);
                if ((uVar17 & 0x7e01e000) == 0) {
                  gte_dpcs_b();
                  uVar1 = resident_screen_outcode_800965d4(ppuVar16 + 0x41);
                  *(undefined2 *)((int)ppuVar16 + 0x102) = uVar1;
                  gte_stRGB2();
                }
                else {
                  *(undefined2 *)((int)ppuVar16 + 0x102) = 0xffff;
                  ppuVar16[0x42] = puVar6;
                }
                gte_ldVXY0(puVar11);
                gte_ldVZ0(ppuVar16[0xe]);
                *(short *)(ppuVar16 + 0x4a) = (short)ppuVar16[0xe];
                gte_rtps_b();
                *(short *)(ppuVar16 + 0x43) = (short)iVar13;
                if (*(short *)(ppuVar16 + 0x24) == 2) {
                  puVar6 = ppuVar16[0x22];
                }
                else {
                  puVar6 = ppuVar16[(*(uint *)((int)ppuVar16 + ((int)(iVar7 - 4U) >> 1 & 4U) + 0x44)
                                     >> ((iVar7 - 4U & 7) << 2) & 0xf) + 0x13];
                }
                uVar17 = gte_stFLAG();
                iVar14 = gte_stSZ3();
                gte_stSXY2();
                *(short *)(ppuVar16 + 0x4d) = (short)iVar14;
                if (iVar13 < iVar14) {
                  iVar13 = iVar14;
                }
                gte_ldRGB(puVar6);
                if ((uVar17 & 0x7e01e000) == 0) {
                  gte_dpcs_b();
                  uVar1 = resident_screen_outcode_800965d4(ppuVar16 + 0x4b);
                  *(undefined2 *)((int)ppuVar16 + 0x12a) = uVar1;
                  gte_stRGB2();
                }
                else {
                  *(undefined2 *)((int)ppuVar16 + 0x12a) = 0xffff;
                  ppuVar16[0x4c] = puVar6;
                }
              }
              else {
                iVar13 = (int)*(short *)(ppuVar16 + (uVar4 & 1) * 5 + 0x43);
                if (iVar13 < *(short *)(ppuVar16 + (uVar4 & 1) * 5 + 0x4d)) {
                  iVar13 = (int)*(short *)(ppuVar16 + (uVar4 & 1) * 5 + 0x4d);
                }
              }
              if (ppuVar16[0x24] != (uint *)0x0) {
                uVar1 = *(undefined2 *)
                         ((int)ppuVar16 +
                         ((int)((uint)*(ushort *)((int)ppuVar16 + 0x92) << 0x10) >> 0xf) + 0x94);
                *(undefined2 *)((int)ppuVar16 + 0x36) = uVar1;
                *(undefined2 *)((int)ppuVar16 + 0x2e) = uVar1;
              }
              sVar2 = *(short *)(ppuVar16 + 0xb);
              puVar6 = ppuVar16[0xc];
              *(short *)(ppuVar16 + 0xb) = sVar2 + 0x800;
              *(short *)(ppuVar16 + 0xd) = sVar2 + 0x800;
              gte_ldVXY0(ppuVar16[0xb]);
              gte_ldVZ0(puVar6);
              ppuVar10 = ppuVar16 + (uVar4 + 1 & 1) * 5 + 0x3f;
              gte_rtps_b();
              *ppuVar10 = ppuVar16[0xb];
              *(short *)(ppuVar10 + 1) = (short)puVar6;
              if (*(short *)((int)ppuVar16 + 0x92) == 2) {
                puVar6 = ppuVar16[0x22];
              }
              else {
                puVar6 = ppuVar16[(*(uint *)((int)ppuVar16 + ((int)(iVar7 - 3U) >> 1 & 4U) + 0x3c)
                                   >> ((iVar7 - 3U & 7) << 2) & 0xf) + 0x13];
              }
              uVar17 = gte_stFLAG();
              iVar14 = gte_stSZ3();
              gte_stSXY2();
              *(short *)(ppuVar10 + 4) = (short)iVar14;
              if (iVar14 <= iVar13) {
                iVar14 = iVar13;
              }
              gte_ldRGB(puVar6);
              if ((uVar17 & 0x7e01e000) == 0) {
                gte_dpcs_b();
                uVar1 = resident_screen_outcode_800965d4(ppuVar10 + 2);
                *(undefined2 *)((int)ppuVar10 + 6) = uVar1;
                gte_stRGB2();
              }
              else {
                *(undefined2 *)((int)ppuVar10 + 6) = 0xffff;
                ppuVar10[3] = puVar6;
              }
              puVar6 = ppuVar16[0xe];
              gte_ldVXY0(ppuVar16[0xd]);
              gte_ldVZ0(puVar6);
              ppuVar10[10] = ppuVar16[0xd];
              gte_rtps_b();
              *(short *)(ppuVar10 + 0xb) = (short)puVar6;
              if (*(short *)((int)ppuVar16 + 0x92) == 2) {
                puVar6 = ppuVar16[0x22];
              }
              else {
                puVar6 = ppuVar16[(*(uint *)((int)ppuVar16 + ((int)(iVar7 - 3U) >> 1 & 4U) + 0x44)
                                   >> ((iVar7 - 3U & 7) << 2) & 0xf) + 0x13];
              }
              uVar17 = uVar4 + 1;
              uVar8 = gte_stFLAG();
              iVar13 = gte_stSZ3();
              gte_stSXY2();
              *(short *)(ppuVar10 + 0xe) = (short)iVar13;
              if (iVar14 < iVar13) {
                iVar14 = iVar13;
              }
              gte_ldRGB(puVar6);
              if ((uVar8 & 0x7e01e000) == 0) {
                gte_dpcs_b();
                uVar1 = resident_screen_outcode_800965d4(ppuVar10 + 0xc);
                *(undefined2 *)((int)ppuVar10 + 0x2e) = uVar1;
                gte_stRGB2();
              }
              else {
                *(undefined2 *)((int)ppuVar10 + 0x2e) = 0xffff;
                ppuVar10[0xd] = puVar6;
              }
              if (iVar14 - 0x79U < 0x777f) {
                if ((*(ushort *)((int)ppuVar16 + 0x13e) &
                    *(ushort *)((int)ppuVar16 + 0x12a) &
                    *(ushort *)((int)ppuVar16 + 0x102) & *(ushort *)((int)ppuVar16 + 0x116)) == 0) {
                  iVar13 = (int)(short)(*(ushort *)((int)ppuVar16 + 0x13e) |
                                       *(ushort *)((int)ppuVar16 + 0x12a) |
                                       *(ushort *)((int)ppuVar16 + 0x102) |
                                       *(ushort *)((int)ppuVar16 + 0x116));
                  if (iVar13 < 0) {
LAB_80097340:
                    ppuVar16[0x27] = (uint *)(ppuVar16 + (uVar4 + 2 & 1) * 5 + 0x3f);
                    ppuVar16[0x2a] = (uint *)(ppuVar16 + (uVar17 & 1) * 5 + 0x3f + 10);
                    ppuVar16[0x29] = (uint *)(ppuVar16 + (uVar4 + 2 & 1) * 5 + 0x3f + 10);
                    ppuVar16[0x28] = (uint *)(ppuVar16 + (uVar17 & 1) * 5 + 0x3f);
                    *(undefined2 *)((int)ppuVar16[0x27] + 0x12) = 0x8000;
                    *(undefined2 *)((int)ppuVar16[0x28] + 0x12) = 0x803f;
                    *(undefined2 *)((int)ppuVar16[0x29] + 0x12) = 0xbf00;
                    *(undefined2 *)((int)ppuVar16[0x2a] + 0x12) = 0xbf3f;
                    resident_subdivide_terrain_quad_80096630(ppuVar16 + 0x27,ppuVar16 + 0x53,ppuVar16,4);
                  }
                  else {
                    gte_ldSXYP(ppuVar10 + 2);
                    uVar8 = uVar4 + 2 & 1;
                    gte_ldSXYP(ppuVar16 + uVar8 * 5 + 0x4b);
                    gte_nclip_b();
                    iVar9 = gte_stMAC0();
                    if (iVar9 < 0) {
                      gte_ldSXY0(ppuVar16 + uVar8 * 5 + 0x41);
                      gte_nclip_b();
                      iVar15 = gte_stMAC0();
                      if (0 < iVar15) {
                        if ((0x400 < iVar15 - iVar9) &&
                           ((0x200 < (iVar15 - iVar9) * (iVar14 - iVar13) >> 0x10 ||
                            ((0 < iVar13 &&
                             (iVar14 = resident_quad_exceeds_gpu_span_800963f8(ppuVar16[0x41],ppuVar16[0x46],ppuVar16[0x4b],
                                                    ppuVar16[0x50]), iVar14 != 0)))))) {
                          iVar13 = -1;
                        }
                        if (iVar13 < 0) goto LAB_80097340;
                        uVar4 = uVar4 + 2 & 1;
                        puVar6 = *ppuVar16;
                        *puVar6 = (uint)(puVar6 + 0xd) & 0xffffff | 0xc000000;
                        *(undefined2 *)(puVar6 + 9) = 0xbf00;
                        puVar6[3] = 0x4ed68000;
                        puVar6[6] = 0x39803f;
                        *(undefined2 *)(puVar6 + 0xc) = 0xbf3f;
                        puVar11 = ppuVar16[uVar4 * 5 + 0x41];
                        uVar8 = uVar17 & 1;
                        puVar6[1] = (uint)ppuVar16[uVar4 * 5 + 0x42];
                        puVar6[2] = (uint)puVar11;
                        puVar11 = ppuVar16[uVar4 * 5 + 0x4b];
                        puVar6[7] = (uint)ppuVar16[uVar4 * 5 + 0x4c];
                        puVar6[8] = (uint)puVar11;
                        puVar11 = ppuVar16[uVar8 * 5 + 0x41];
                        puVar6[4] = (uint)ppuVar16[uVar8 * 5 + 0x42];
                        puVar6[5] = (uint)puVar11;
                        puVar11 = ppuVar16[uVar8 * 5 + 0x4b];
                        puVar6[10] = (uint)ppuVar16[uVar8 * 5 + 0x4c];
                        puVar6[0xb] = (uint)puVar11;
                        *ppuVar16 = puVar6 + 0xd;
                      }
                    }
                  }
                }
              }
            }
            iVar7 = iVar7 + 1;
            puVar6 = (uint *)((uint)ppuVar16[4] >> 1);
            ppuVar16[8] = (uint *)((int)ppuVar16[8] + 1);
            ppuVar16[4] = puVar6;
            uVar4 = uVar17;
          }
        }
      }
      else if (iVar3 - 0x55U < 0x4e) {
        if (iVar3 == 0x55) {
          ppuVar16[0x23] = (uint *)0x10002;
        }
        else if (iVar3 == 0x56) {
          ppuVar16[0x23] = (uint *)0x1;
        }
        else if (iVar3 == 0xa1) {
          ppuVar16[0x23] = (uint *)0x10000;
        }
        else {
          ppuVar16[0x23] = (uint *)0x20001;
        }
        goto LAB_80096c5c;
      }
      puVar11 = ppuVar16[7];
      puVar6 = ppuVar16[6];
      ppuVar16[7] = (uint *)((int)puVar11 + 1);
      iVar3 = iVar3 + 1;
    } while ((int)(uint *)((int)puVar11 + 1) < (int)puVar6);
  }
  if (*(uint **)(puVar18 + 0x40) != *ppuVar16) {
    uVar17 = *(int *)(puVar18 + 0x3c) + 2U & 3;
    iVar3 = *(int *)(puVar18 + 0x40);
    iVar7 = *(int *)(puVar18 + 0x3c);
    uVar4 = (int)*ppuVar16 - 0x32;
    uVar8 = uVar4 & 3;
    puVar11 = (uint *)(uVar4 - uVar8);
    *puVar11 = *puVar11 & -1 << (uVar8 + 1) * 8 |
               (*(int *)((*(int *)(puVar18 + 0x3c) + 2U) - uVar17) << (3 - uVar17) * 8 |
               (uint)puVar6 & 0xffffffffU >> (uVar17 + 1) * 8) >> (3 - uVar8) * 8;
    uVar4 = iVar7 + 2U & 3;
    puVar6 = (uint *)((iVar7 + 2U) - uVar4);
    *puVar6 = *puVar6 & -1 << (uVar4 + 1) * 8 | (uint)(iVar3 << 8) >> (3 - uVar4) * 8;
    *(uint **)(puVar18 + 0x40) = *ppuVar16;
  }
  return *(undefined4 *)(puVar18 + 0x40);
}



/* 8009754c */
/* upstream candidate. Purpose unresolved */


void resident_draw_terrain_and_horizon_8009754c(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = resident_draw_terrain_mesh_80096a48();
  resident_draw_ground_horizon_800962b8(param_2,uVar1);
  return;
}



/* 8009757c */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVZ0, gte_nccs, gte_rtps_b, gte_stFLAG, gte_stRGB2, gte_stSXY2, rcos */


void resident_sky_ring_project_8009757c(undefined4 *param_1,short *param_2,int param_3)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  
  if (param_3 < 9) {
    iVar2 = rcos(param_3 * 100);
    param_3 = param_3 * 0x1fc;
  }
  else {
    iVar2 = rcos(0x35e);
    param_3 = 0x1000;
  }
  iVar7 = 0;
  puVar6 = param_1 + 1;
  do {
    puVar5 = param_1;
    psVar1 = param_2 + 1;
    iVar3 = param_3 * -(int)*param_2 >> 0xc;
    gte_ldVXY0(param_3 * -(int)*psVar1 >> 0xc & 0xffffU | iVar3 << 0x10);
    gte_ldVZ0(iVar2 - (iVar2 >> 2));
    gte_rtps_b();
    param_2 = param_2 + 2;
    *(short *)(puVar6 + 1) = (short)((uint)(param_3 * -(int)*psVar1) >> 0x10);
    *(short *)((int)puVar6 + 6) = (short)iVar3 >> 4;
    iVar3 = gte_stFLAG();
    if (iVar3 < 0) {
      *puVar5 = 0xffffffff;
    }
    else {
      gte_stSXY2();
      gte_ldVZ0(-iVar2);
      gte_nccs();
      uVar4 = resident_screen_outcode_800965d4(puVar6);
      *puVar5 = uVar4;
      gte_stRGB2();
    }
    iVar7 = iVar7 + 1;
    puVar6 = puVar6 + 4;
    param_1 = puVar5 + 4;
  } while (iVar7 < 0x18);
  puVar5[4] = puVar5[-0x5c];
  puVar5[5] = puVar5[-0x5b];
  puVar5[6] = puVar5[-0x5a];
  puVar5[7] = puVar5[-0x59];
  return;
}



/* 800976f8 */
/* upstream candidate. loop / invokes MulMatrix0, SetMulMatrix, gte_SetLightMatrix, gte_ldBBK, gte_ldGBK, gte_ldLB1LB2, gte_ldLB3, gte_ldLG2LG3, gte_ldLR1LR2, gte_ldLR3LG1, gte_ldRBK, gte_ldRGB, gte_ldVXY0, gte_ldVZ0, gte_ldbkdir, gte_ldtr, gte_nccs, gte_rtps_b, gte_stFLAG, gte_stRGB2, gte_stSXY2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_sky_rings_800976f8(void)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  short *psVar5;
  uint *puVar6;
  char cVar7;
  undefined4 uVar8;
  short sVar9;
  undefined4 uVar10;
  char *pcVar11;
  uint *puVar12;
  char *pcVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  uint *puVar19;
  uint *puVar20;
  uint uVar21;
  
  puVar20 = (uint *)&DAT_1f80001c;
  _DAT_1f80001c = 0x3000;
  _DAT_1f80001e = 0;
  _DAT_1f800020 = 0;
  resident_rot_matrix_yxz_80030778(&DAT_1f80001c,&DAT_1f800024);
  MulMatrix0((MATRIX *)(iGp000002e0 + 0x6c),(MATRIX *)&DAT_1f800024,(MATRIX *)&DAT_1f800044);
  uVar21 = 0x1f800000;
  gte_SetLightMatrix((MATRIX *)&DAT_1f800044);
  SetMulMatrix((MATRIX *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x4c),
               (MATRIX *)(uVar21 | 0x24));
  gte_ldtr(0,0,0);
  gte_ldRBK(0x300);
  gte_ldGBK(0x380);
  gte_ldBBK(0x600);
  gte_ldLR1LR2(0x1000);
  gte_ldLR3LG1(0x10000000);
  gte_ldLG2LG3(0);
  gte_ldLB1LB2(0x1000);
  gte_ldLB3(0);
  gte_ldRGB(0x34838383);
  gte_ldVXY0(0);
  gte_ldVZ0(0xc00);
  iVar16 = 0;
  puVar19 = (uint *)(uVar21 | 0x88);
  gte_rtps_b();
  uVar3 = uVar21 | 0x1c;
  do {
    iVar1 = iVar16 << 0xc;
    iVar16 = iVar16 + 1;
    *(undefined4 *)(uVar3 + 0xc) = (&DAT_800b7104)[iVar1 / 0x18];
    uVar3 = uVar3 + 4;
  } while (iVar16 < 0x18);
  iVar16 = gte_stFLAG();
  if (iVar16 < 0) {
    *puVar20 = 0xffffffff;
  }
  else {
    gte_stSXY2();
    gte_ldVXY0(0);
    gte_ldVZ0(0xfffff000);
    gte_nccs();
    uVar3 = resident_screen_outcode_800965d4(puVar20 + 1);
    *puVar20 = uVar3;
    gte_stRGB2();
  }
  gte_ldRGB(0x3c838383);
  resident_sky_ring_project_8009757c(puVar19,puVar20 + 3,1);
  uVar3 = *puVar20;
  if (uVar3 != 0xffffffff) {
    iVar16 = 0;
    psVar5 = (short *)((int)puVar19 + 0x1a);
    puVar12 = *(uint **)(uVar21 + 4);
    pcVar11 = (char *)((int)puVar12 + 0x25);
    uVar17 = (int)puVar12 * 0x100 + 0x2800;
    uVar4 = *puVar19;
    do {
      uVar14 = *(uint *)(psVar5 + -5);
      if (((uVar4 != 0xffffffff) && (uVar14 != 0xffffffff)) && ((uVar3 & uVar4 & uVar14) == 0)) {
        *puVar12 = uVar17 >> 8 | 0x9000000;
        uVar8 = *(undefined4 *)(psVar5 + -7);
        uVar10 = *(undefined4 *)(psVar5 + 1);
        *(uint *)(pcVar11 + -0x21) = puVar20[2];
        *(undefined4 *)(pcVar11 + -0x15) = uVar8;
        *(undefined4 *)(pcVar11 + -9) = uVar10;
        uVar4 = puVar20[1];
        uVar8 = *(undefined4 *)(psVar5 + -0xb);
        *(undefined4 *)(pcVar11 + -5) = *(undefined4 *)(psVar5 + -3);
        sVar9 = 0xa8;
        *(uint *)(pcVar11 + -0x1d) = uVar4;
        *(undefined4 *)(pcVar11 + -0x11) = uVar8;
        uVar4 = 0xff;
        if (-1 < (int)psVar5[-9] + (int)psVar5[-1]) {
          uVar4 = 0;
          sVar9 = 0xaa;
        }
        iVar1 = 0;
        if ((int)psVar5[-8] + (int)*psVar5 >> 1 < 0) {
          iVar1 = 0xff;
        }
        else {
          sVar9 = sVar9 + 4;
        }
        *(short *)(pcVar11 + -0xb) = sVar9;
        *(uint *)(pcVar11 + -0x19) = iVar1 << 8 | uVar4 | 0x3ff00000;
        pcVar11[-0xd] = *(char *)(psVar5 + -9) + (char)uVar4;
        pcVar11[-0xc] = *(char *)(psVar5 + -8) + (char)iVar1;
        uVar17 = uVar17 + 0x2800;
        pcVar11[-1] = *(char *)(psVar5 + -1) + (char)uVar4;
        puVar12 = puVar12 + 10;
        *pcVar11 = *(char *)psVar5 + (char)iVar1;
        pcVar11 = pcVar11 + 0x28;
      }
      iVar16 = iVar16 + 1;
      psVar5 = psVar5 + 8;
      uVar4 = uVar14;
    } while (iVar16 < 0x18);
    *(uint **)(uVar21 + 4) = puVar12;
  }
  puVar19 = *(uint **)(uVar21 + 4);
  uVar3 = 0;
  uVar4 = 1;
  do {
    puVar12 = puVar20 + (uVar4 & 1) * 100 + 0x1b;
    if (uVar4 == 7) {
      gte_ldbkdir(0x500,0x500,0x500);
      gte_ldLR1LR2(0x924);
      gte_ldLR3LG1(0x9240000);
      gte_ldLB1LB2(0x924);
      gte_ldRGB(0x3aa06858);
    }
    resident_sky_ring_project_8009757c(puVar12,puVar20 + 3);
    iVar16 = 0;
    psVar5 = (short *)((int)puVar12 + 0x1a);
    pcVar13 = (char *)((int)(puVar20 + (uVar3 & 1) * 100 + 0x1b) + 0x1a);
    pcVar11 = (char *)((int)puVar19 + 0x31);
    uVar14 = (int)puVar19 * 0x100 + 0x3400;
    uVar17 = *puVar12;
    uVar3 = puVar20[(uVar3 & 1) * 100 + 0x1b];
    do {
      uVar18 = *(uint *)(pcVar13 + -10);
      uVar15 = *(uint *)(psVar5 + -5);
      if (((uVar3 != 0xffffffff) && (uVar17 != 0xffffffff)) &&
         ((uVar18 != 0xffffffff &&
          ((uVar15 != 0xffffffff && ((uVar3 & uVar17 & uVar18 & uVar15) == 0)))))) {
        *puVar19 = uVar14 >> 8 | 0xc000000;
        uVar8 = *(undefined4 *)(pcVar13 + 2);
        *(undefined4 *)(pcVar11 + -0x2d) = *(undefined4 *)(pcVar13 + -0xe);
        *(undefined4 *)(pcVar11 + -0x21) = uVar8;
        if ((int)uVar4 < 7) {
          uVar8 = *(undefined4 *)(psVar5 + 1);
          *(undefined4 *)(pcVar11 + -0x15) = *(undefined4 *)(psVar5 + -7);
          *(undefined4 *)(pcVar11 + -9) = uVar8;
        }
        else {
          *(undefined4 *)(pcVar11 + -9) = 0;
          *(undefined4 *)(pcVar11 + -0x15) = 0;
        }
        uVar8 = *(undefined4 *)(pcVar13 + -6);
        *(undefined4 *)(pcVar11 + -0x29) = *(undefined4 *)(pcVar13 + -0x16);
        *(undefined4 *)(pcVar11 + -0x1d) = uVar8;
        uVar8 = *(undefined4 *)(psVar5 + -3);
        sVar9 = 0xa8;
        *(undefined4 *)(pcVar11 + -0x11) = *(undefined4 *)(psVar5 + -0xb);
        *(undefined4 *)(pcVar11 + -5) = uVar8;
        cVar2 = -1;
        if (-1 < (int)psVar5[-9] + (int)psVar5[-1]) {
          cVar2 = '\0';
          sVar9 = 0xaa;
        }
        cVar7 = '\0';
        if ((int)psVar5[-8] + (int)*psVar5 >> 1 < 0) {
          cVar7 = -1;
        }
        else {
          sVar9 = sVar9 + 4;
        }
        *(undefined2 *)(pcVar11 + -0x23) = 0x3ff0;
        *(short *)(pcVar11 + -0x17) = sVar9;
        pcVar11[-0x25] = pcVar13[-0x12] + cVar2;
        pcVar11[-0x24] = pcVar13[-0x10] + cVar7;
        pcVar11[-0x19] = pcVar13[-2] + cVar2;
        pcVar11[-0x18] = *pcVar13 + cVar7;
        pcVar11[-0xd] = *(char *)(psVar5 + -9) + cVar2;
        pcVar11[-0xc] = *(char *)(psVar5 + -8) + cVar7;
        uVar14 = uVar14 + 0x3400;
        pcVar11[-1] = *(char *)(psVar5 + -1) + cVar2;
        puVar19 = puVar19 + 0xd;
        *pcVar11 = *(char *)psVar5 + cVar7;
        pcVar11 = pcVar11 + 0x34;
      }
      iVar16 = iVar16 + 1;
      pcVar13 = pcVar13 + 0x10;
      psVar5 = psVar5 + 8;
      uVar17 = uVar15;
      uVar3 = uVar18;
    } while (iVar16 < 0x18);
    uVar17 = uVar4 + 1;
    uVar3 = uVar4 + 2;
    uVar4 = uVar17;
  } while ((int)uVar17 < 8);
  puVar12 = puVar19 + 2;
  iVar16 = 0;
  puVar6 = puVar20 + 0x84;
  *(uint **)(uVar21 + 4) = puVar19;
  *puVar19 = (uint)puVar12 & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar19[1] = 0xe1000220;
  uVar4 = puVar20[0x1b];
  uVar3 = puVar20[0x7f];
  puVar19 = puVar20 + 0x20;
  *(uint **)(uVar21 + 4) = puVar12;
  do {
    uVar14 = puVar19[-1];
    uVar17 = puVar6[-1];
    if ((((uVar4 != 0xffffffff) && (uVar3 != 0xffffffff)) && (uVar14 != 0xffffffff)) &&
       ((uVar17 != 0xffffffff && ((uVar4 & uVar3 & uVar14 & uVar17) == 0)))) {
      *puVar12 = (uint)(puVar12 + 9) & 0xffffff | 0x8000000;
      puVar12[1] = 0x3a000000;
      puVar12[3] = 0;
      uVar3 = puVar6[2];
      puVar12[5] = puVar6[-2];
      puVar12[7] = uVar3;
      uVar3 = *puVar19;
      puVar12[2] = puVar19[-4];
      puVar12[4] = uVar3;
      uVar3 = *puVar6;
      puVar12[6] = puVar6[-4];
      puVar12[8] = uVar3;
      puVar12 = puVar12 + 9;
    }
    iVar16 = iVar16 + 1;
    puVar19 = puVar19 + 4;
    puVar6 = puVar6 + 4;
    uVar3 = uVar17;
    uVar4 = uVar14;
  } while (iVar16 < 0x18);
  *(uint **)(uVar21 + 4) = puVar12;
  resident_sky_ring_project_8009757c(puVar20 + 0x1b,puVar20 + 3,9);
  iVar16 = 0;
  puVar6 = puVar20 + 0x20;
  puVar12 = puVar20 + 0x84;
  puVar19 = *(uint **)(uVar21 + 4);
  uVar3 = puVar20[0x1b];
  uVar4 = puVar20[0x7f];
  do {
    uVar14 = puVar12[-1];
    uVar17 = puVar6[-1];
    puVar20 = puVar19;
    if (((uVar4 != 0xffffffff) && (uVar3 != 0xffffffff)) &&
       ((uVar14 != 0xffffffff &&
        ((uVar17 != 0xffffffff && ((uVar4 & uVar3 & uVar14 & uVar17) == 0)))))) {
      puVar20 = puVar19 + 0x14;
      *puVar19 = (uint)(puVar19 + 10) & 0xffffff | 0x9000000;
      puVar19[10] = (uint)puVar20 & 0xffffff | 0x9000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
      puVar19[1] = 0xe1000240;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
      puVar19[0xb] = 0xe1000220;
      puVar19[0xc] = 0x3a010101;
      puVar19[2] = 0x3a010101;
      puVar19[0xe] = 0x10101;
      puVar19[4] = 0x10101;
      puVar19[8] = 0x939393;
      puVar19[6] = 0x939393;
      uVar3 = puVar12[2];
      puVar19[0x10] = puVar12[-2];
      puVar19[0x12] = uVar3;
      uVar3 = puVar6[-4];
      uVar4 = *puVar6;
      puVar19[0xd] = uVar3;
      puVar19[3] = uVar3;
      puVar19[0xf] = uVar4;
      puVar19[5] = uVar4;
      uVar3 = puVar12[-4];
      uVar4 = *puVar12;
      puVar19[0x11] = uVar3;
      puVar19[7] = uVar3;
      puVar19[0x13] = uVar4;
      puVar19[9] = uVar4;
    }
    iVar16 = iVar16 + 1;
    puVar12 = puVar12 + 4;
    puVar6 = puVar6 + 4;
    puVar19 = puVar20;
    uVar3 = uVar17;
    uVar4 = uVar14;
  } while (iVar16 < 0x18);
  *(uint **)(uVar21 + 4) = puVar20;
  return;
}



/* 80097eb4 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_night_sky_80097eb4(int param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  _DAT_1f800004 = param_2 + 6;
  _DAT_1f800000 = param_1;
  param_2[2] = (uint)_DAT_1f800004 & 0xffffff | 0x3000000;
  param_2[4] = 0xff88ff60;
  param_2[5] = 0xf00140;
  param_2[3] = 0x60000000;
  _DAT_1f800014 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x14);
  _DAT_1f800016 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x16);
  _DAT_1f800018 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x18);
  _DAT_1f80001a = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x24);
  resident_sky_points_80095cb8(0x1f800000,&DAT_1f80001c,0x100);
  resident_draw_sky_rings_800976f8();
  uVar4 = (uint)((*(uint *)(iGp0000041c + 0x5c8) & 4) != 0);
  if (_DAT_1f800004 == param_2 + 2) {
    *param_2 = 0x1000000;
    param_2[1] = uVar4 | 0xe6000000;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)param_2 + 2U & 3;
    puVar3 = (uint *)(((int)param_2 + 2U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              uVar4 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar4 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar4);
    *puVar3 = *puVar3 & -1 << (uVar4 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar4) * 8;
    puVar5 = param_2;
  }
  else {
    *param_2 = (uint)(param_2 + 2) & 0xffffff | 0x1000000;
    param_2[1] = 0xe6000001;
    puVar5 = _DAT_1f800004;
    *_DAT_1f800004 = 0x1000000;
    puVar5[1] = uVar4 | 0xe6000000;
    uVar4 = param_1 + 2U & 3;
    uVar1 = (int)puVar5 + 2U & 3;
    puVar3 = (uint *)(((int)puVar5 + 2U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar4) << (3 - uVar4) * 8 |
              0xffffffffU >> (uVar4 + 1) * 8 & 0x1000000) >> (3 - uVar1) * 8;
    uVar4 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar4);
    *puVar3 = *puVar3 & -1 << (uVar4 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar4) * 8;
  }
  *(undefined4 *)(iGp0000041c + 0x5c8) = 0;
  return puVar5 + 2;
}


