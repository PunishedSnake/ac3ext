/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80100304 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldfcdir, gte_ldv0, gte_ldv1, gte_ldv2, gte_rtps_b, gte_rtpt_b, gte_stIR0, gte_stMAC0, gte_stSZ1, gte_stSZ2, gte_stopz, gte_stsxy, gte_stsxy01c, gte_stsxy3c, gte_stsz, gte_stsz3c */


uint * overlay_2_o2_hangar_lights_draw_80100304(int param_1,int param_2,uint *param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  uint uVar10;
  undefined4 uVar11;
  int iVar12;
  uint *puVar13;
  uint uVar14;
  MATRIX *r0;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  undefined *puVar19;
  uint uVar20;
  undefined auStack_40 [16];
  uint local_30;
  int local_2c;
  
  puVar19 = auStack_40;
  iVar16 = 0x30;
  iVar15 = 0;
  local_30 = (uint)*(ushort *)(param_1 + 0xb0);
  iVar17 = param_2 + 0x1bc;
  uVar20 = (uint)*(ushort *)(param_1 + 0xb2);
  iVar18 = *(int *)(param_1 + 8);
  local_2c = (*(uint *)(param_1 + 0x7c) & 7) << 2;
  do {
    func_0x800a79a8(*(int *)(param_1 + 0x80) + iVar16 * 8,iVar17);
    func_0x800a6ed8(iVar17,*(int *)(param_1 + 0x84) + iVar16 * 0x10);
    r0 = (MATRIX *)(param_2 + 0x1dc);
    func_0x800a6748(param_1 + 0x2c,iVar17,r0);
    gte_SetRotMatrix(r0);
    gte_SetTransMatrix(r0);
    iVar12 = 0;
    iVar6 = -4;
    iVar7 = -8;
    do {
      iVar4 = *(int *)(param_1 + 0x104);
      gte_ldv0((SVECTOR *)(iVar4 + iVar12 * 8));
      iVar6 = iVar6 + 4;
      iVar12 = iVar12 + 1;
      iVar7 = iVar7 + 4;
      if (0xf < iVar12) {
        gte_rtps_b();
        iVar12 = iVar12 * 4;
        gte_stsxy((long *)(param_2 + iVar12));
        gte_stsz((long *)(param_2 + iVar12 + 0x80));
        gte_stopz((long *)(param_2 + iVar12 + 0x100));
        break;
      }
      gte_ldv1((SVECTOR *)(iVar4 + iVar12 * 8));
      iVar6 = iVar6 + 4;
      iVar12 = iVar12 + 1;
      iVar7 = iVar7 + 4;
      if (0xf < iVar12) {
        gte_rtpt_b();
        gte_stsxy01c((long *)(param_2 + iVar6));
        uVar11 = gte_stMAC0();
        gte_stSZ1();
        gte_stSZ2();
        *(undefined4 *)(param_2 + iVar6 + 0x104) = uVar11;
        *(undefined4 *)(param_2 + iVar7 + 0x104) = uVar11;
        break;
      }
      gte_ldv2((SVECTOR *)(iVar4 + iVar12 * 8));
      iVar6 = iVar6 + 4;
      iVar7 = iVar7 + 4;
      iVar12 = iVar12 + 1;
      gte_rtpt_b();
      iVar4 = iVar12 * 4;
      gte_stsxy3c((long *)(param_2 + iVar7));
      uVar11 = gte_stIR0();
      gte_stsz3c((long *)(param_2 + iVar4 + 0x78));
      *(undefined4 *)(param_2 + iVar6 + 0x104) = uVar11;
      *(undefined4 *)(param_2 + iVar7 + 0x104) = uVar11;
      *(undefined4 *)(param_2 + (iVar12 + -3) * 4 + 0x104) = uVar11;
    } while (iVar12 < 0x10);
    if (iVar15 != 0) {
      gte_ldfcdir(0x800,0x800,0x800);
      iVar12 = 0;
      puVar13 = param_3 + 9;
      uVar2 = (iVar15 - 1U & 7) * 4 - *(int *)(puVar19 + 0x14) & 0x1f;
      uVar14 = (uVar2 + 0xc0) * 0x100;
      uVar2 = (uVar2 + 199) * 0x100;
      puVar8 = param_3;
      do {
        param_3 = puVar8;
        if (((*(int *)(param_1 + 0x14) == 1) && (*(int *)(param_1 + 0x20) + -0x30 < iVar15)) ||
           ((iVar6 = iVar12 + 1, *(int *)(param_1 + 0x14) == 3 &&
            (iVar15 < *(int *)(param_1 + 0x20) + -0x30)))) break;
        iVar7 = iVar6;
        if (iVar6 < 0) {
          iVar7 = iVar12 + 0x10;
        }
        puVar5 = (uint *)(param_2 + iVar12 * 4 + 4);
        puVar3 = (uint *)(param_2 + (iVar6 + (iVar7 >> 4) * -0x10) * 4 + 4);
        if (((((-1 < *(short *)(puVar5 + 0x10)) || (-1 < *(short *)(puVar3 + 0x10))) ||
             (-1 < *(short *)puVar5)) || (-1 < *(short *)puVar3)) &&
           (((((-1 < *(short *)((int)puVar5 + 0x42) || (-1 < *(short *)((int)puVar3 + 0x42))) ||
              ((-1 < *(short *)((int)puVar5 + 2) || (-1 < *(short *)((int)puVar3 + 2))))) &&
             ((((*(short *)(puVar5 + 0x10) < 0x141 || (*(short *)(puVar3 + 0x10) < 0x141)) ||
               (*(short *)puVar5 < 0x141)) || (*(short *)puVar3 < 0x141)))) &&
            ((((*(short *)((int)puVar5 + 0x42) < 0x1e1 || (*(short *)((int)puVar3 + 0x42) < 0x1e1))
              || (*(short *)((int)puVar5 + 2) < 0x1e1)) || (*(short *)((int)puVar3 + 2) < 0x1e1)))))
           ) {
          uVar9 = puVar3[0x10];
          puVar13[-7] = puVar5[0x10];
          puVar13[-5] = uVar9;
          uVar9 = *puVar5;
          uVar10 = *puVar3;
          puVar13[-8] = 0x2c838383;
          puVar13[-6] = uVar14 | uVar20 << 0x10;
          iVar6 = *(int *)(puVar19 + 0x10);
          puVar13[-2] = uVar2;
          *puVar13 = uVar2 | 0x1f;
          puVar13[-4] = uVar14 | iVar6 << 0x10 | 0x1fU;
          puVar13[-3] = uVar9;
          puVar13[-1] = uVar10;
          iVar6 = *(int *)(param_2 + (iVar12 + 0x10) * 4 + 0x84) >> 8;
          if (0xff < iVar6) {
            iVar6 = 0xff;
          }
          puVar13 = puVar13 + 10;
          puVar3 = (uint *)(iVar6 * 4 + iVar18);
          *puVar8 = *puVar3 | 0x9000000;
          param_3 = puVar8 + 10;
          *puVar3 = (uint)puVar8 & 0xffffff;
        }
        iVar12 = iVar12 + 1;
        puVar8 = param_3;
      } while (iVar12 < 0x10);
    }
    iVar7 = 0;
    iVar6 = 0x40;
    iVar12 = param_2;
    do {
      iVar4 = param_2 + iVar6;
      iVar6 = iVar6 + 4;
      uVar11 = *(undefined4 *)(iVar12 + 0x84);
      puVar1 = (undefined4 *)(iVar12 + 0x104);
      iVar7 = iVar7 + 1;
      *(undefined4 *)(iVar12 + 0x44) = *(undefined4 *)(iVar12 + 4);
      iVar12 = iVar12 + 4;
      *(undefined4 *)(iVar4 + 0x104) = *puVar1;
      *(undefined4 *)(iVar4 + 0x84) = uVar11;
    } while (iVar7 < 0x10);
    iVar15 = iVar15 + 1;
    iVar16 = iVar16 + 1;
    if (0xf < iVar15) {
      return param_3;
    }
  } while( true );
}



/* 8010084c */
/* upstream candidate. Purpose unresolved */


undefined4 overlay_2_o2_hangar_flight_8010084c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  overlay_2_o2_hangar_tunnel_camera_800ff4ec();
  uVar1 = overlay_2_o2_hangar_tunnel_draw_800ff95c(param_1,param_2,param_3);
  uVar1 = overlay_2_o2_hangar_lights_draw_80100304(param_1,param_2,uVar1);
  if (*(int *)(param_1 + 0x14) == 1) {
    iVar2 = *(int *)(param_1 + 0x20);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 7;
    }
    if (0xb < iVar2 >> 3) {
      *(undefined4 *)(param_1 + 0x20) = 0;
      *(undefined4 *)(param_1 + 0x14) = 2;
      uVar3 = func_0x8002db4c(0x5d);
      *(undefined4 *)(DAT_80112dc4 + 0x130) = uVar3;
      uVar3 = func_0x8002db4c(0x5e);
      *(undefined4 *)(DAT_80112dc4 + 0x134) = uVar3;
      uVar3 = func_0x8002db4c(0x5f);
      *(undefined4 *)(DAT_80112dc4 + 0x138) = uVar3;
      uVar3 = func_0x8002db4c(0x60);
      *(undefined4 *)(DAT_80112dc4 + 0x13c) = uVar3;
      uVar3 = func_0x8002db4c(0x61);
      *(undefined4 *)(DAT_80112dc4 + 0x140) = uVar3;
    }
  }
  else if (*(int *)(param_1 + 0x14) == 3) {
    iVar2 = *(int *)(param_1 + 0x20);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 7;
    }
    if (0xb < iVar2 >> 3) {
      *(undefined4 *)(param_1 + 0x20) = 0;
      *(undefined4 *)(param_1 + 0x14) = 0;
    }
  }
  return uVar1;
}



/* 8010097c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_effect2_begin_8010097c(void)

{
  int iVar1;
  
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x18) = 1;
  *(undefined4 *)(iVar1 + 0x24) = 0;
  return;
}



/* 80100994 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_effect2_exit_80100994(void)

{
  int iVar1;
  
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x18) = 3;
  *(undefined4 *)(iVar1 + 0x24) = 0;
  return;
}



/* 801009ac */
/* upstream candidate. loop */


void overlay_2_o2_hangar_stars_801009ac(int param_1)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar5 = 0;
  do {
    iVar1 = func_0x800add48();
    iVar4 = iVar1;
    if (iVar1 < 0) {
      iVar4 = iVar1 + 0x3f;
    }
    *(short *)(iVar6 * 2 + *(int *)(param_1 + 0xdc)) = (short)iVar1 + (short)(iVar4 >> 6) * -0x40;
    uVar2 = func_0x800add48();
    iVar4 = func_0x800a61c8(uVar2 & 0xfff);
    iVar1 = func_0x800add48();
    iVar4 = iVar4 * (iVar1 % 0x600);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    *(int *)(iVar5 + *(int *)(param_1 + 0xe0)) = iVar4 >> 0xc;
    uVar2 = func_0x800add48();
    iVar4 = func_0x800a60f8(uVar2 & 0xfff);
    iVar1 = func_0x800add48();
    iVar4 = iVar4 * (iVar1 % 0x600);
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0xfff;
    }
    *(int *)(iVar5 + *(int *)(param_1 + 0xe0) + 4) = iVar4 >> 0xc;
    iVar4 = func_0x800add48();
    *(int *)(iVar5 + *(int *)(param_1 + 0xe0) + 8) = iVar4 % 0x61a;
    piVar3 = (int *)(iVar5 + *(int *)(param_1 + 0xe0));
    iVar4 = *piVar3;
    if (iVar4 < 0) {
      iVar4 = iVar4 + -0x180;
    }
    else {
      iVar4 = iVar4 + 0x180;
    }
    *piVar3 = iVar4;
    iVar1 = iVar5 + *(int *)(param_1 + 0xe0);
    iVar4 = *(int *)(iVar1 + 4);
    if (iVar4 < 0) {
      iVar4 = iVar4 + -0x180;
    }
    else {
      iVar4 = iVar4 + 0x180;
    }
    *(int *)(iVar1 + 4) = iVar4;
    iVar6 = iVar6 + 1;
    iVar5 = iVar5 + 0x10;
  } while (iVar6 < 0x30);
  return;
}



/* 80100b94 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldRFC, gte_ldRGB, gte_ldVXY0, gte_ldVZ0, gte_rtps, gte_stRGB2, gte_stSXY2, gte_stSZ3, trap */


/* WARNING: Removing unreachable block (ram,0x80100e3c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * overlay_2_o2_hangar_stars_draw_80100b94(int param_1,int *param_2,uint *param_3)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  int iVar6;
  MATRIX *r0;
  uint uVar7;
  uint *puVar8;
  int iVar9;
  uint *puVar10;
  int *piVar11;
  undefined *puVar12;
  int *piVar13;
  int iVar14;
  undefined auStack_40 [16];
  undefined4 local_30;
  int *local_2c;
  
  puVar12 = auStack_40;
  sVar1 = *(short *)(param_1 + 0x74);
  local_30 = *(undefined4 *)(param_1 + 8);
  if (sVar1 != 0) {
    iVar9 = 0;
    do {
      psVar4 = (short *)(iVar9 * 2 + *(int *)(param_1 + 0xdc));
      iVar3 = (int)*psVar4 + (int)sVar1;
      if (0x3d < iVar3) {
        iVar3 = iVar3 % 0x3e;
      }
      iVar9 = iVar9 + 1;
      *psVar4 = (short)iVar3;
    } while (iVar9 < 0x30);
  }
  gte_ldRFC((uint)*(byte *)(_DAT_800bce48 + 0x10) << 4);
  gte_ldGFC((uint)*(byte *)(_DAT_800bce48 + 0x11) << 4);
  gte_ldBFC((uint)*(byte *)(_DAT_800bce48 + 0x12) << 4);
  gte_ldRGB(0x2cb4b4b4);
  iVar9 = 0;
  piVar13 = param_2 + 0x11;
  piVar11 = param_2 + 0x19;
  local_2c = param_2 + 1;
  iVar3 = 0;
  puVar8 = param_3 + 8;
  do {
    puVar10 = param_3;
    if (((*(int *)(param_1 + 0x18) != 1) ||
        ((int)*(short *)(iVar3 + *(int *)(param_1 + 0xdc)) <= *(int *)(param_1 + 0x24))) &&
       ((*(int *)(param_1 + 0x18) != 3 ||
        (*(int *)(param_1 + 0x24) <= (int)*(short *)(iVar3 + *(int *)(param_1 + 0xdc)))))) {
      func_0x800a7488(DAT_80112da8 + 0x88,piVar13);
      func_0x800a6ed8(piVar13,*(int *)(DAT_80112da8 + 0xe0) + iVar9 * 0x10);
      iVar6 = (int)*(short *)(iVar3 + *(int *)(param_1 + 0xdc));
      func_0x800a7488(*(int *)(param_1 + 0x80) + iVar6 * 8,piVar11);
      func_0x800a6ed8(piVar11,*(int *)(param_1 + 0x84) + iVar6 * 0x10);
      func_0x800a6748(piVar11,piVar13,*(undefined4 *)(puVar12 + 0x14));
      r0 = (MATRIX *)(param_2 + 9);
      func_0x800a6748(param_1 + 0x2c,*(undefined4 *)(puVar12 + 0x14),r0);
      gte_SetRotMatrix(r0);
      gte_SetTransMatrix(r0);
      gte_ldVXY0(0);
      gte_ldVZ0(0);
      gte_rtps();
      puVar8[-3] = 0xfe02f;
      *(undefined2 *)(puVar8 + -1) = 0xef20;
      puVar8[-5] = 0x343fe020;
      *(undefined2 *)(puVar8 + 1) = 0xef2f;
      iVar6 = gte_stSZ3();
      gte_stSXY2();
      puVar10 = param_3;
      if (0 < iVar6) {
        gte_dpcs_b();
        iVar14 = 64000 / iVar6;
        if (iVar6 == 0) {
          trap(0x1c00);
        }
        if (iVar14 < 2) {
          iVar14 = 2;
        }
        *param_2 = iVar6 >> 8;
        uVar7 = (int)*(short *)(param_2 + 0x28) - (iVar14 >> 2);
        uVar5 = uVar7 + (iVar14 >> 1);
        iVar6 = (int)*(short *)((int)param_2 + 0xa2) - (iVar14 >> 1);
        if ((((-1 < (int)uVar5) && ((int)uVar7 < 0x141)) && (-1 < iVar6 + iVar14)) &&
           (iVar6 < 0x1e1)) {
          puVar8[-4] = iVar6 * 0x10000 | uVar5;
          uVar2 = (iVar6 + iVar14) * 0x10000;
          puVar8[-6] = iVar6 * 0x10000 | uVar7;
          puVar8[-2] = uVar2 | uVar7;
          *puVar8 = uVar2 | uVar5;
          gte_stRGB2();
          iVar6 = *param_2;
          if (0xff < iVar6) {
            iVar6 = 0xff;
          }
          puVar8 = puVar8 + 10;
          iVar14 = *(int *)(puVar12 + 0x10);
          *param_3 = *(uint *)(iVar6 * 4 + iVar14) | 0x9000000;
          puVar10 = param_3 + 10;
          *(uint *)(iVar6 * 4 + iVar14) = (uint)param_3 & 0xffffff;
        }
      }
    }
    iVar9 = iVar9 + 1;
    iVar3 = iVar3 + 2;
    param_3 = puVar10;
  } while (iVar9 < 0x30);
  iVar9 = *(int *)(param_1 + 0x18);
  if ((iVar9 == 1) && (0x3f < *(int *)(param_1 + 0x24))) {
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x18) = 2;
    iVar9 = *(int *)(param_1 + 0x18);
  }
  if ((iVar9 == 3) && (0x3f < *(int *)(param_1 + 0x24))) {
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x18) = 0;
  }
  return puVar10;
}



/* 80100fac */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_effect3_begin_80100fac(void)

{
  int iVar1;
  
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x1c) = 1;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  return;
}



/* 80100fc4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_effect3_exit_80100fc4(void)

{
  int iVar1;
  
  iVar1 = DAT_80112da8;
  *(undefined4 *)(DAT_80112da8 + 0x1c) = 3;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  return;
}



/* 80100fdc */
/* upstream candidate. loop */


void overlay_2_o2_hangar_streak_80100fdc(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  ushort *puVar7;
  undefined2 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  uVar4 = func_0x800add48();
  uVar4 = uVar4 & 0x3fff;
  uVar1 = (uVar4 * 0xa0) / 0xfa;
  uVar2 = (uVar4 * 0xf0) / 0xfa;
  uVar5 = func_0x800add48();
  uVar5 = uVar5 & 3;
  if (uVar5 == 1) {
    iVar11 = func_0x800add48();
    iVar6 = param_1 * 4;
    **(int **)(iVar6 + *(int *)(param_2 + 0xf4)) = -((int)(uVar1 * 0x10000) >> 0x10);
    *(int *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 4) =
         (int)((iVar11 % 0x1e0 + -0xf0) * uVar4) / 0xfa;
    *(uint *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 8) = uVar4;
    uVar3 = func_0x800add48();
    **(ushort **)(iVar6 + *(int *)(param_2 + 0xf0)) = uVar3 & 0x1ff;
    uVar3 = func_0x800add48();
    iVar11 = *(int *)(iVar6 + *(int *)(param_2 + 0xf0));
    uVar3 = uVar3 & 0x5ff;
  }
  else if (uVar5 < 2) {
    iVar11 = 1;
    if (uVar5 != 0) goto LAB_80101408;
    iVar11 = func_0x800add48();
    iVar6 = param_1 * 4;
    **(int **)(iVar6 + *(int *)(param_2 + 0xf4)) = (int)(uVar1 * 0x10000) >> 0x10;
    *(int *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 4) =
         (int)((iVar11 % 0x1e0 + -0xf0) * uVar4) / 0xfa;
    *(uint *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 8) = uVar4;
    uVar3 = func_0x800add48();
    **(ushort **)(iVar6 + *(int *)(param_2 + 0xf0)) = uVar3 & 0x1ff;
    uVar3 = func_0x800add48();
    iVar11 = *(int *)(iVar6 + *(int *)(param_2 + 0xf0));
    uVar3 = uVar3 & 0xdff;
  }
  else {
    if (uVar5 == 2) {
      iVar6 = param_1 * 4;
      iVar11 = func_0x800add48();
      **(int **)(iVar6 + *(int *)(param_2 + 0xf4)) = (int)((iVar11 % 0x140 + -0xa0) * uVar4) / 0xfa;
      *(int *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 4) = (int)(uVar2 * 0x10000) >> 0x10;
      *(uint *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 8) = uVar4;
      uVar3 = func_0x800add48();
      puVar7 = *(ushort **)(iVar6 + *(int *)(param_2 + 0xf0));
      uVar3 = uVar3 & 0xdff;
    }
    else {
      iVar11 = 1;
      if (uVar5 != 3) goto LAB_80101408;
      iVar6 = param_1 * 4;
      iVar11 = func_0x800add48();
      **(int **)(iVar6 + *(int *)(param_2 + 0xf4)) = (int)((iVar11 % 0x140 + -0xa0) * uVar4) / 0xfa;
      *(int *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 4) = -((int)(uVar2 * 0x10000) >> 0x10);
      *(uint *)(*(int *)(iVar6 + *(int *)(param_2 + 0xf4)) + 8) = uVar4;
      uVar3 = func_0x800add48();
      puVar7 = *(ushort **)(iVar6 + *(int *)(param_2 + 0xf0));
      uVar3 = uVar3 & 0x5ff;
    }
    *puVar7 = uVar3;
    uVar3 = func_0x800add48();
    iVar11 = *(int *)(param_1 * 4 + *(int *)(param_2 + 0xf0));
    uVar3 = uVar3 & 0xfff;
  }
  *(ushort *)(iVar11 + 2) = uVar3;
  *(undefined2 *)(*(int *)(param_1 * 4 + *(int *)(param_2 + 0xf0)) + 4) = 0;
  iVar11 = 1;
LAB_80101408:
  do {
    iVar12 = param_1 * 4;
    iVar10 = iVar11 * 8;
    puVar8 = (undefined2 *)(iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf0)));
    *puVar8 = puVar8[-4];
    iVar6 = iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf0));
    *(undefined2 *)(iVar6 + 2) = *(undefined2 *)(iVar6 + -6);
    iVar10 = iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf0));
    *(undefined2 *)(iVar10 + 4) = *(undefined2 *)(iVar10 + -4);
    iVar10 = iVar11 * 0x10;
    puVar9 = (undefined4 *)(iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf4)));
    *puVar9 = puVar9[-4];
    iVar6 = iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf4));
    *(undefined4 *)(iVar6 + 4) = *(undefined4 *)(iVar6 + -0xc);
    iVar10 = iVar10 + *(int *)(iVar12 + *(int *)(param_2 + 0xf4));
    iVar11 = iVar11 + 1;
    *(undefined4 *)(iVar10 + 8) = *(undefined4 *)(iVar10 + -8);
  } while (iVar11 < 0xf);
  return;
}



/* 80101514 */
/* upstream candidate. Purpose unresolved */


int overlay_2_o2_hangar_draw_mode_80101514(uint param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint extraout_v1;
  
  func_0x800ac7f8(param_3,0,0,(param_1 & 3) << 5,0);
  uVar1 = param_2 + 2U & 3;
  uVar2 = param_3 + 2U & 3;
  puVar3 = (uint *)((param_3 + 2U) - uVar2);
  *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
            (*(int *)((param_2 + 2U) - uVar1) << (3 - uVar1) * 8 |
            extraout_v1 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
  uVar1 = param_2 + 2U & 3;
  puVar3 = (uint *)((param_2 + 2U) - uVar1);
  *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)(param_3 << 8) >> (3 - uVar1) * 8;
  return param_3 + 0xc;
}



/* 80101570 */
/* upstream candidate. loop */


void overlay_2_o2_hangar_streaks_80101570(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar1 = func_0x80027410(0xc);
  *(undefined4 *)(param_1 + 0xf0) = uVar1;
  uVar1 = func_0x80027410(0xc);
  *(undefined4 *)(param_1 + 0xf4) = uVar1;
  uVar1 = func_0x80027410(0x28);
  *(undefined4 *)(param_1 + 0xf8) = uVar1;
  iVar5 = 0;
  do {
    uVar1 = func_0x80027410(0x78);
    *(undefined4 *)(iVar5 * 4 + *(int *)(param_1 + 0xf0)) = uVar1;
    uVar1 = func_0x80027410(0xf0);
    iVar4 = iVar5 + 1;
    *(undefined4 *)(iVar5 * 4 + *(int *)(param_1 + 0xf4)) = uVar1;
    overlay_2_o2_hangar_streak_80100fdc(iVar5,param_1);
    iVar6 = -0x200;
    iVar5 = iVar4;
  } while (iVar4 < 3);
  iVar5 = 1;
  **(undefined4 **)(param_1 + 0xf8) = 0;
  *(undefined4 *)(*(int *)(param_1 + 0xf8) + 4) = 0;
  do {
    iVar4 = func_0x800a61c8(iVar6);
    iVar2 = func_0x800a60f8(iVar6);
    iVar3 = iVar5 * 8;
    if (iVar4 < 0) {
      iVar4 = iVar4 + 0x1f;
    }
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0x1f;
    }
    *(uint *)(iVar3 + *(int *)(param_1 + 0xf8)) = iVar4 >> 5 & 0xffffU | (iVar2 >> 5) << 0x10;
    iVar5 = iVar5 + 1;
    *(undefined4 *)(iVar3 + *(int *)(param_1 + 0xf8) + 4) = 0;
    iVar6 = iVar6 + 0x400;
  } while (iVar5 < 5);
  *(undefined4 *)(param_1 + 0xfc) = 0;
  *(undefined4 *)(param_1 + 0x100) = 0x200;
  return;
}



/* 801016a4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_camera_reset_801016a4(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 + 0x4c;
  *(undefined4 *)(param_1 + 0x88) = 0;
  *(undefined4 *)(param_1 + 0x8c) = 0;
  *(undefined4 *)(param_1 + 0x90) = 0;
  *(undefined4 *)(param_1 + 0x94) = 0;
  *(undefined4 *)(param_1 + 0x98) = 0;
  func_0x800a7488(param_1 + 0x88,iVar2);
  *(int *)(param_2 + 0xd8) = -*(int *)(param_1 + 0x90);
  *(int *)(param_2 + 0xdc) = -*(int *)(param_1 + 0x94);
  *(int *)(param_2 + 0xe0) = -*(int *)(param_1 + 0x98);
  func_0x800a6ed8(iVar2,param_2 + 0xd8);
  iVar1 = param_1 + 0x2c;
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x4c);
  *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x50);
  *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x54);
  *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)(param_1 + 0x58);
  *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(param_1 + 0x5c);
  *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 0x60);
  *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(param_1 + 0x68);
  func_0x800a7448(iVar2,iVar1);
  func_0x800a68a8(iVar1,param_2 + 0xd8,param_1 + 0xa0);
  func_0x800a6ed8(iVar1,param_1 + 0xa0);
  return;
}



/* 801017a8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldv0, gte_ldv1, gte_ldv2, gte_rtpt, gte_stsxy0, gte_stsxy1, gte_stsxy3 */


void overlay_2_o2_hangar_project_mesh_801017a8(SVECTOR *param_1,int param_2,int param_3)

{
  MATRIX *r0;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar4 = param_2 + 0x60;
  r0 = (MATRIX *)(param_2 + 0x40);
  gte_SetRotMatrix(r0);
  gte_SetTransMatrix(r0);
  iVar3 = -4;
  iVar1 = -8;
  while( true ) {
    gte_ldv0(param_1);
    param_1 = param_1 + 1;
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 4;
    if (param_3 <= iVar2) {
      gte_rtpt();
      gte_stsxy0((long *)(iVar4 + iVar3));
      return;
    }
    gte_ldv1(param_1);
    param_1 = param_1 + 1;
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 4;
    if (param_3 <= iVar2) break;
    gte_ldv2(param_1);
    param_1 = param_1 + 1;
    gte_rtpt();
    iVar3 = iVar3 + 4;
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + 1;
    gte_stsxy3((long *)(iVar4 + iVar2 * 4 + -0xc),(long *)(iVar4 + iVar1),(long *)(iVar4 + iVar3));
    if (param_3 <= iVar2) {
      return;
    }
  }
  gte_rtpt();
  gte_stsxy0((long *)(iVar4 + iVar1));
  gte_stsxy1((long *)(iVar4 + iVar3));
  return;
}



/* 801018d8 */
/* upstream candidate. loop / visible returns param_4 */


uint * overlay_2_o2_hangar_trail_strip_801018d8(int param_1,undefined4 *param_2,int param_3,uint *param_4)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  
  puVar8 = *(uint **)(param_1 + 8);
  iVar7 = 1;
  puVar5 = param_2 + 1;
  puVar4 = (undefined *)((int)param_4 + 7);
  uVar6 = (0x40 - (param_3 * 0x40) / 0xf) * 0x10000 >> 0x10;
  uVar3 = (0x40 - ((param_3 + 1) * 0x40) / 0xf) * 0x10000 >> 0x10;
  do {
    iVar7 = iVar7 + 1;
    uVar2 = uVar6 | uVar6 << 8 | uVar6 << 0x10;
    *(uint *)(puVar4 + -3) = uVar2;
    *(uint *)(puVar4 + 5) = uVar2;
    uVar2 = uVar3 | uVar3 << 8 | uVar3 << 0x10;
    *(uint *)(puVar4 + 0xd) = uVar2;
    *(uint *)(puVar4 + 0x15) = uVar2;
    *(undefined4 *)(puVar4 + 1) = *param_2;
    *(undefined4 *)(puVar4 + 9) = *puVar5;
    *(undefined4 *)(puVar4 + 0x11) = param_2[5];
    uVar1 = puVar5[5];
    puVar5 = puVar5 + 1;
    *puVar4 = 0x3a;
    *(undefined4 *)(puVar4 + 0x19) = uVar1;
    puVar4 = puVar4 + 0x24;
    *param_4 = *puVar8 | 0x8000000;
    *puVar8 = (uint)param_4 & 0xffffff;
    param_4 = param_4 + 9;
  } while (iVar7 < 5);
  return param_4;
}



/* 80101a0c */
/* upstream candidate. loop */


undefined4 overlay_2_o2_hangar_points_visible_80101a0c(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  
  uVar7 = 0;
  iVar6 = 0;
  piVar3 = param_1 + 1;
  do {
    iVar2 = piVar3[1];
    iVar5 = *piVar3;
    piVar3 = piVar3 + 4;
    iVar4 = *param_1;
    param_1 = param_1 + 4;
    if ((iVar2 < 0x8001) && (0xfff < iVar2)) {
      iVar1 = (iVar2 * 0xa0) / 0xfa;
      iVar2 = (iVar2 * 0xf0) / 0xfa;
      if ((-iVar1 <= iVar4) && (((iVar4 <= iVar1 && (-iVar2 <= iVar5)) && (iVar5 <= iVar2)))) {
        uVar7 = 1;
      }
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xf);
  return uVar7;
}



/* 80101ad4 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldv0, gte_rt, gte_stlvnl */


void overlay_2_o2_hangar_trails_80101ad4(int param_1,MATRIX *param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined2 *puVar5;
  MATRIX *pMVar6;
  int iVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar11 = 0;
  iVar10 = 0;
  uVar2 = overlay_2_o2_hangar_draw_mode_80101514(0,*(undefined4 *)(param_1 + 8));
  iVar9 = 0xe;
  do {
    do {
      iVar7 = iVar9 * 0x10;
      puVar4 = (undefined4 *)(iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf4)));
      *puVar4 = puVar4[-4];
      iVar3 = iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf4));
      *(undefined4 *)(iVar3 + 4) = *(undefined4 *)(iVar3 + -0xc);
      iVar7 = iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf4));
      *(undefined4 *)(iVar7 + 8) = *(undefined4 *)(iVar7 + -8);
      iVar7 = iVar9 * 8;
      puVar5 = (undefined2 *)(iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf0)));
      *puVar5 = puVar5[-4];
      iVar3 = iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf0));
      *(undefined2 *)(iVar3 + 2) = *(undefined2 *)(iVar3 + -6);
      iVar7 = iVar7 + *(int *)(iVar10 + *(int *)(param_1 + 0xf0));
      iVar9 = iVar9 + -1;
      *(undefined2 *)(iVar7 + 4) = *(undefined2 *)(iVar7 + -4);
    } while (0 < iVar9);
    uVar1 = func_0x800add48();
    psVar8 = *(short **)(iVar10 + *(int *)(param_1 + 0xf0));
    *psVar8 = *psVar8 + (uVar1 & 0x1f);
    uVar1 = func_0x800add48();
    iVar9 = *(int *)(iVar10 + *(int *)(param_1 + 0xf0));
    *(ushort *)(iVar9 + 2) = *(short *)(iVar9 + 2) + (uVar1 & 0x1f);
    uVar1 = func_0x800add48();
    iVar9 = *(int *)(iVar10 + *(int *)(param_1 + 0xf0));
    *(ushort *)(iVar9 + 4) = *(short *)(iVar9 + 4) + (uVar1 & 0x1f);
    func_0x800a7488(*(undefined4 *)(iVar10 + *(int *)(param_1 + 0xf0)),param_2);
    func_0x800a6ed8(param_2,*(int *)(iVar10 + *(int *)(param_1 + 0xf4)) + 0x10);
    gte_SetRotMatrix(param_2);
    gte_SetTransMatrix(param_2);
    gte_ldv0((SVECTOR *)(param_1 + 0xfc));
    gte_rt();
    gte_stlvnl(*(VECTOR **)(iVar10 + *(int *)(param_1 + 0xf4)));
    iVar9 = overlay_2_o2_hangar_points_visible_80101a0c(*(undefined4 *)(iVar10 + *(int *)(param_1 + 0xf4)));
    iVar3 = 0;
    if (iVar9 == 0) {
      overlay_2_o2_hangar_streak_80100fdc(iVar11,param_1);
    }
    else {
      do {
        func_0x800a7488(*(int *)(iVar10 + *(int *)(param_1 + 0xf0)) + iVar3 * 8,param_2);
        func_0x800a6ed8(param_2,*(int *)(iVar10 + *(int *)(param_1 + 0xf4)) + iVar3 * 0x10);
        func_0x800a6748(param_1 + 0x2c,param_2,param_2 + 2);
        overlay_2_o2_hangar_project_mesh_801017a8(*(undefined4 *)(param_1 + 0xf8),param_2,5);
        if (iVar3 != 0) {
          uVar2 = overlay_2_o2_hangar_trail_strip_801018d8(param_1,param_2 + 3,iVar3 + -1,uVar2);
        }
        iVar9 = 0;
        pMVar6 = param_2;
        do {
          iVar9 = iVar9 + 1;
          pMVar6[3].t[0] = *(long *)pMVar6[3].m[0];
          pMVar6 = (MATRIX *)(pMVar6->m[0] + 2);
        } while (iVar9 < 5);
        iVar3 = iVar3 + 1;
      } while (iVar3 < 0xf);
    }
    iVar10 = iVar10 + 4;
    iVar11 = iVar11 + 1;
    iVar9 = 0xe;
  } while (iVar11 < 3);
  overlay_2_o2_hangar_draw_mode_80101514(1,*(int *)(param_1 + 8) + 0x3fc,uVar2);
  return;
}



/* 80101e4c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_hangar_trails_tick_80101e4c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x1c);
  if (iVar1 == 1) {
    *(undefined4 *)(param_1 + 0x1c) = 2;
    iVar1 = *(int *)(param_1 + 0x1c);
  }
  if (iVar1 == 3) {
    if (*(int *)(param_1 + 0x28) < 0x3c) {
      *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 1;
    }
    else {
      *(undefined4 *)(param_1 + 0x1c) = 0;
    }
  }
  overlay_2_o2_hangar_camera_reset_801016a4(param_1,param_2);
  overlay_2_o2_hangar_trails_80101ad4(param_1,param_2,param_3);
  return;
}



/* 80101ee4 */
/* upstream candidate. loop */


void overlay_2_o2_hangar_alloc_80101ee4(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = func_0x80027410(0x110);
  DAT_80112da8 = iVar1;
  uVar2 = func_0x80027410(0x200);
  *(undefined4 *)(iVar1 + 0x80) = uVar2;
  uVar2 = func_0x80027410(0x400);
  *(undefined4 *)(iVar1 + 0x84) = uVar2;
  uVar2 = func_0x80027410(0x60);
  *(undefined4 *)(iVar1 + 0xdc) = uVar2;
  uVar2 = func_0x80027410(0x300);
  *(undefined4 *)(iVar1 + 0xe0) = uVar2;
  uVar2 = func_0x80027410(0x80);
  iVar5 = 0;
  *(undefined4 *)(iVar1 + 0x104) = uVar2;
  do {
    iVar3 = func_0x800a61c8(iVar5 << 8);
    iVar4 = iVar5 * 8;
    *(short *)(iVar4 + *(int *)(iVar1 + 0x104)) = (short)(iVar3 / 2);
    iVar3 = func_0x800a60f8(iVar5 << 8);
    *(short *)(iVar4 + *(int *)(iVar1 + 0x104) + 2) = (short)(iVar3 / 2);
    iVar5 = iVar5 + 1;
    *(undefined2 *)(iVar4 + *(int *)(iVar1 + 0x104) + 4) = 0;
  } while (iVar5 < 0x10);
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  overlay_2_o2_hangar_camera_800ff390(iVar1);
  overlay_2_o2_hangar_stars_801009ac(iVar1);
  overlay_2_o2_hangar_streaks_80101570(iVar1);
  return;
}



/* 80101fec */
/* upstream candidate. visible returns param_1 / invokes gte_ldDQA, gte_ldDQB, gte_ldH, gte_ldOFX, gte_ldOFY */


undefined4 overlay_2_o2_hangar_draw_80101fec(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_80112da8;
  gte_ldOFX(0xa00000);
  gte_ldOFY(0xf00000);
  gte_ldH(0xfa);
  gte_ldDQA(0xffffd450);
  gte_ldDQB(0x1555000);
  iVar2 = *(int *)(DAT_80112da8 + 0x14);
  iVar3 = *(int *)(DAT_80112da8 + 0x18);
  if (iVar2 != 0) {
    param_1 = overlay_2_o2_hangar_flight_8010084c(DAT_80112da8,0x1f800000,param_1,0x1555000);
  }
  if (iVar3 != 0) {
    param_1 = overlay_2_o2_hangar_stars_draw_80100b94(iVar1,0x1f800000);
  }
  if (((iVar2 == 0) && (iVar3 == 0)) && (*(int *)(iVar1 + 0x1c) != 0)) {
    param_1 = overlay_2_o2_hangar_trails_tick_80101e4c(iVar1,0x1f800000);
  }
  *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 1;
  return param_1;
}



/* 801020c0 */
/* upstream candidate. body: DAT_80112dac = func_0x80027410(0xa7c); *(undefined4 *)(DAT_80112dac + 0x9c4) = 0xffffffff; return; */


void overlay_2_o2_aircraft_panel_alloc_801020c0(void)

{
  DAT_80112dac = func_0x80027410(0xa7c);
  *(undefined4 *)(DAT_80112dac + 0x9c4) = 0xffffffff;
  return;
}



/* 801020f4 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_panel_reset_801020f4(void)

{
  int iVar1;
  
  iVar1 = DAT_80112dac;
  *(undefined2 *)(DAT_80112dac + 0x90) = 0x80;
  *(undefined2 *)(iVar1 + 0x92) = 0x80;
  *(undefined4 *)(iVar1 + 0x74) = 0;
  *(undefined4 *)(iVar1 + 0x78) = 0;
  *(undefined2 *)(iVar1 + 0x7c) = 0;
  *(undefined2 *)(iVar1 + 0x7e) = 0;
  *(undefined2 *)(iVar1 + 0x80) = 0;
  return;
}



/* 80102120 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_light_half_80102120(short *param_1)

{
  *param_1 = *param_1 >> 1;
  param_1[1] = param_1[1] >> 1;
  param_1[7] = param_1[7] >> 1;
  param_1[2] = param_1[2] >> 1;
  param_1[6] = param_1[6] >> 1;
  param_1[8] = param_1[8] >> 1;
  return;
}



/* 80102184 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldv0, gte_rt, gte_stflg, gte_stlvnl */


void overlay_2_o2_aircraft_camera_80102184(void)

{
  short *psVar1;
  short sVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  MATRIX *r0;
  undefined *puVar9;
  undefined *puVar10;
  undefined auStack_78 [48];
  undefined2 local_48;
  undefined2 local_46;
  short local_44;
  MATRIX MStack_40;
  
  puVar10 = auStack_78;
  func_0x800a7118(*(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x40) + 0x9a,
                  *(short *)(*(int *)(DAT_80112dc4 + 0x16c) + 0x42) + 0x9a);
  iVar7 = DAT_80112dc4;
  psVar1 = DAT_80112dac;
  if (((*(char *)(DAT_80112dac + 0x4ea) == '\0') &&
      (iVar5 = *(int *)(DAT_80112dc4 + 0x50), 0x51 < iVar5)) && (iVar5 < 0x72)) {
    DAT_80112dac[0xc] = ((short)iVar5 + -0x52) * -0x10 + 0x400;
    uVar4 = *(undefined4 *)(iVar7 + 0x50);
    psVar1[0xe] = 0;
    psVar1[0xd] = (short)uVar4 * 8 + 0x570;
    iVar5 = (*(int *)(iVar7 + 0x50) + -0x52) * 0x6da4;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x1f;
    }
    iVar6 = *(int *)(psVar1 + 0x10);
    *(int *)(psVar1 + 0x38) = 0x8000 - (iVar5 >> 5);
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xff;
    }
    iVar5 = 0x72 - *(int *)(iVar7 + 0x50);
    iVar6 = (iVar6 >> 8) * iVar5;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0x1f;
    }
    iVar8 = *(int *)(psVar1 + 0x14);
    iVar6 = (iVar6 >> 5) + *(short *)(*(int *)(iVar7 + 0x16c) + 0x40) + 0x9a;
    if (iVar8 < 0) {
      iVar8 = iVar8 + 0xff;
    }
    iVar5 = (iVar8 >> 8) * iVar5;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 0x1f;
    }
    iVar7 = *(short *)(*(int *)(iVar7 + 0x16c) + 0x42) + 0x9a + (iVar5 >> 5) * -2;
  }
  else {
    DAT_80112dac[0xc] = 0x200;
    psVar1[0xd] = 0x900;
    iVar7 = DAT_80112dc4;
    psVar1[0xe] = 0;
    *(undefined4 *)(psVar1 + 0x38) = 0x125c;
    iVar6 = *(short *)(*(int *)(iVar7 + 0x16c) + 0x40) + 0x9a;
    iVar7 = *(short *)(*(int *)(iVar7 + 0x16c) + 0x42) + 0x9a;
  }
  puVar9 = &DAT_80110000;
  func_0x800a7118(iVar6,iVar7);
  r0 = &MStack_40;
  local_48 = 0;
  local_46 = 0;
  local_44 = DAT_80112dac[0x38];
  func_0x800a7718(DAT_80112dac + 0xc,r0);
  func_0x800a6ed8(r0,DAT_80112dac + 0x10);
  gte_SetRotMatrix(r0);
  gte_SetTransMatrix(r0);
  gte_ldv0((SVECTOR *)(puVar10 + 0x30));
  gte_rt();
  gte_stlvnl((VECTOR *)(*(int *)(puVar9 + 0x2dac) + 8));
  gte_stflg((long *)(puVar10 + 0x58));
  iVar7 = *(int *)(puVar9 + 0x2dac);
  iVar8 = *(int *)(iVar7 + 0x20) - *(int *)(iVar7 + 8);
  iVar6 = *(int *)(iVar7 + 0x28) - *(int *)(iVar7 + 0x10);
  iVar5 = *(int *)(iVar7 + 0x24);
  iVar7 = *(int *)(iVar7 + 0xc);
  uVar4 = func_0x800a62f8(iVar8 * iVar8 + iVar6 * iVar6);
  sVar2 = func_0x800a7bb8(iVar5 - iVar7,uVar4);
  **(short **)(puVar9 + 0x2dac) = -sVar2;
  uVar3 = func_0x800a7bb8(iVar8,iVar6);
  iVar7 = *(int *)(puVar9 + 0x2dac);
  *(undefined2 *)(iVar7 + 2) = uVar3;
  *(undefined2 *)(iVar7 + 4) = 0;
  func_0x800a7718(iVar7,iVar7 + 0x30);
  iVar7 = *(int *)(puVar9 + 0x2dac);
  *(int *)(puVar10 + 0x10) = -*(int *)(iVar7 + 8);
  *(int *)(puVar10 + 0x14) = -*(int *)(iVar7 + 0xc);
  *(int *)(puVar10 + 0x18) = -*(int *)(iVar7 + 0x10);
  func_0x800a6ed8(iVar7 + 0x30,puVar10 + 0x10);
  iVar7 = *(int *)(puVar9 + 0x2dac);
  *(undefined4 *)(iVar7 + 0x50) = *(undefined4 *)(iVar7 + 0x30);
  *(undefined4 *)(iVar7 + 0x54) = *(undefined4 *)(iVar7 + 0x34);
  *(undefined4 *)(iVar7 + 0x58) = *(undefined4 *)(iVar7 + 0x38);
  *(undefined4 *)(iVar7 + 0x5c) = *(undefined4 *)(iVar7 + 0x3c);
  *(undefined4 *)(iVar7 + 0x60) = *(undefined4 *)(iVar7 + 0x40);
  *(undefined4 *)(iVar7 + 100) = *(undefined4 *)(iVar7 + 0x44);
  *(undefined4 *)(iVar7 + 0x68) = *(undefined4 *)(iVar7 + 0x48);
  *(undefined4 *)(iVar7 + 0x6c) = *(undefined4 *)(iVar7 + 0x4c);
  func_0x800a7448(iVar7 + 0x30,iVar7 + 0x50);
  overlay_2_o2_aircraft_light_half_80102120(*(int *)(puVar9 + 0x2dac) + 0x50);
  func_0x800a68a8(*(int *)(puVar9 + 0x2dac) + 0x50,puVar10 + 0x10,puVar10 + 0x20);
  func_0x800a6ed8(*(int *)(puVar9 + 0x2dac) + 0x50,puVar10 + 0x20);
  return;
}



/* 80102564 */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_materials_80102564(void)

{
  int iVar1;
  
  iVar1 = DAT_80112dac;
  *(undefined4 *)(DAT_80112dac + 0x894) = 0x804040;
  *(undefined4 *)(iVar1 + 0x898) = 0x606040;
  *(undefined4 *)(iVar1 + 0x89c) = 0x608040;
  *(undefined4 *)(iVar1 + 0x8a0) = 0x408040;
  *(undefined4 *)(iVar1 + 0x8a4) = 0x408060;
  *(undefined4 *)(iVar1 + 0x8a8) = 0x408080;
  *(undefined4 *)(iVar1 + 0x8ac) = 0x406080;
  *(undefined4 *)(iVar1 + 0x8b0) = 0x404080;
  *(undefined4 *)(iVar1 + 0x8b4) = 0x404060;
  *(undefined4 *)(iVar1 + 0x8b8) = 0x849494;
  *(undefined4 *)(iVar1 + 0x8bc) = 0x90a0a0;
  *(undefined4 *)(iVar1 + 0x8c0) = 0xacb4b4;
  *(undefined4 *)(iVar1 + 0x8c4) = 0xb4c4c4;
  *(undefined4 *)(iVar1 + 0x8c8) = 0xc8d2d2;
  *(undefined4 *)(iVar1 + 0x8cc) = 0xd2dcdc;
  *(undefined4 *)(iVar1 + 0x8d0) = 0xe6f0f0;
  return;
}



/* 80102650 */
/* upstream candidate. body: return; */


void overlay_2_o2_aircraft_material_idle_80102650(void)

{
  return;
}



/* 80102658 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_marker_add_80102658(short param_1)

{
  int *piVar1;
  byte bVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  
  iVar8 = DAT_80112dac;
  uVar5 = (uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3);
  psVar7 = *(short **)(DAT_80112dac + uVar5 * 4 + 0x9dc);
  piVar1 = (int *)(DAT_80112dac + 0x9c8);
  *(uint *)(DAT_80112dac + 0x9d0) = *(uint *)(DAT_80112dac + 0x9d0) | 1 << (uVar5 & 0x1f);
  bVar2 = *(byte *)(*piVar1 + 2);
  psVar7[2] = param_1 + 0xf;
  psVar7[3] = param_1 + 0xf;
  psVar7[1] = (ushort)bVar2;
  *psVar7 = *(short *)(*(int *)(iVar8 + 0x9c8) + 4);
  psVar7[6] = (*(short *)(*(int *)(iVar8 + 0x9c8) + 6) + -0x80) * 0x80;
  psVar7[7] = (short)(-(int)*(short *)(*(int *)(iVar8 + 0x9c8) + 8) / 10);
  sVar3 = *(short *)(*(int *)(iVar8 + 0x9c8) + 10);
  psVar7[10] = 0;
  psVar7[8] = (sVar3 + -0x80) * 0x80;
  sVar3 = *(short *)(*(int *)(iVar8 + 0x9c8) + 0xc);
  iVar8 = 0;
  psVar7[0xc] = 0;
  psVar7[0xb] = (short)((ulonglong)((longlong)(sVar3 * 0x1000) * 0xb60b60b7) >> 0x28) -
                (sVar3 >> 0xf);
  do {
    iVar4 = DAT_80112dac;
    iVar6 = *(int *)(DAT_80112dc4 + iVar8 * 4 + 0x38);
    *(undefined2 *)(iVar6 + (uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + 0xb9a) =
         0x303f;
    *(char *)((uint)*(byte *)(*(int *)(iVar4 + 0x9c8) + 3) * 0x28 + iVar6 + 0xb98) =
         (char)(((int)*psVar7 % 10) * 0x10000 >> 0xc) + ' ';
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xb99) =
         (char)(((int)*psVar7 / 10) * 0x10000 >> 0xc) + -0x40;
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xba0) =
         (char)(((int)*psVar7 % 10) * 0x10000 >> 0xc) + '/';
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xba1) =
         (char)(((int)*psVar7 / 10) * 0x10000 >> 0xc) + -0x40;
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xba8) =
         (char)(((int)*psVar7 % 10) * 0x10000 >> 0xc) + ' ';
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xba9) =
         (char)(((int)*psVar7 / 10) * 0x10000 >> 0xc) + -0x31;
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xbb0) =
         (char)(((int)*psVar7 % 10) * 0x10000 >> 0xc) + '/';
    iVar8 = iVar8 + 1;
    *(char *)((uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 0x28 + iVar6 + 0xbb1) =
         (char)(((int)*psVar7 / 10) * 0x10000 >> 0xc) + -0x31;
  } while (iVar8 < 2);
  return;
}



/* 80102aa8 */
/* upstream candidate. invokes trap */


void overlay_2_o2_aircraft_marker_move_80102aa8(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = DAT_80112dac;
  iVar6 = *(int *)(DAT_80112dac + (uint)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 3) * 4 + 0x9dc);
  *(ushort *)(iVar6 + 2) = (ushort)*(byte *)(*(int *)(DAT_80112dac + 0x9c8) + 2);
  *(undefined2 *)(iVar6 + 4) = *(undefined2 *)(*(int *)(iVar4 + 0x9c8) + 4);
  uVar1 = *(ushort *)(iVar6 + 0xc);
  *(undefined2 *)(iVar6 + 6) = *(undefined2 *)(*(int *)(iVar4 + 0x9c8) + 4);
  iVar5 = *(short *)(*(int *)(iVar4 + 0x9c8) + 6) + -0x80;
  iVar4 = *(short *)(*(int *)(iVar4 + 0x9c8) + 10) + -0x80;
  uVar2 = *(ushort *)(iVar6 + 0x10);
  uVar3 = func_0x800a7bb8((iVar5 * 0x800000 >> 0x10) - (int)(short)uVar1,
                          (iVar4 * 0x800000 >> 0x10) - (int)(short)uVar2);
  iVar5 = (int)((iVar5 * 0x80 - (uint)uVar1) * 0x10000) >> 0x10;
  iVar4 = (int)((iVar4 * 0x80 - (uint)uVar2) * 0x10000) >> 0x10;
  *(undefined2 *)(iVar6 + 0x16) = uVar3;
  iVar4 = func_0x800a62f8(iVar5 * iVar5 + iVar4 * iVar4);
  iVar5 = (int)*(short *)(*(int *)(DAT_80112dac + 0x9c8) + 4);
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  *(short *)(iVar6 + 8) = (short)(iVar4 / iVar5);
  return;
}



/* 80102bfc */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_caption_add_80102bfc(void)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar1 = DAT_80112dac;
  iVar2 = DAT_80112dac + (uint)*(byte *)(DAT_80112dac + 0x9ce) * 4;
  *(ushort *)(DAT_80112dac + 0x9cc) =
       *(ushort *)(DAT_80112dac + 0x9cc) | (ushort)(1 << (*(byte *)(DAT_80112dac + 0x9ce) & 0x1f));
  puVar3 = *(undefined **)(iVar2 + 0xa5c);
  *puVar3 = *(undefined *)(*(int *)(iVar1 + 0x9c8) + 4);
  puVar3[1] = *(undefined *)(*(int *)(DAT_80112dac + 0x9c8) + 3);
  *(char *)(DAT_80112dac + 0x9ce) = *(char *)(DAT_80112dac + 0x9ce) + '\x01';
  overlay_2_o2_fade_set_800dee08(2,1,0,0x1e);
  overlay_2_o2_flag_800def94(5,*puVar3);
  if (1 < *(byte *)(DAT_80112dac + 0x9ce)) {
    overlay_2_o2_fade_set_800dee08(3,1,0,0x1e);
    overlay_2_o2_flag_800def94(6,puVar3[-4]);
  }
  if (2 < *(byte *)(DAT_80112dac + 0x9ce)) {
    overlay_2_o2_fade_set_800dee08(4,1,0,0x1e);
    overlay_2_o2_flag_800def94(7,puVar3[-8]);
  }
  func_0x8002db4c(100);
  return;
}



/* 80102d1c */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_wipe_begin_80102d1c(void)

{
  int *piVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = DAT_80112dac;
  iVar7 = 0;
  piVar1 = (int *)(DAT_80112dac + 0x9c8);
  *(int *)(DAT_80112dac + 0x8c) = (int)*(short *)(*(int *)(DAT_80112dac + 0x9c8) + 4);
  uVar4 = *(undefined2 *)(*piVar1 + 0xc);
  *(undefined4 *)(iVar5 + 0x88) = 0;
  *(undefined2 *)(iVar5 + 0x84) = uVar4;
  do {
    iVar5 = DAT_80112dac;
    iVar6 = *(int *)(DAT_80112dc4 + iVar7 * 4 + 0x38);
    *(undefined2 *)(iVar6 + 0x1274) = 0x20;
    *(undefined2 *)(iVar6 + 0x1276) = 300;
    *(undefined2 *)(iVar6 + 0x127c) = 0x120;
    *(undefined2 *)(iVar6 + 0x127e) = 300;
    *(undefined2 *)(iVar6 + 0x1284) = 0x20;
    sVar2 = *(short *)(iVar5 + 0x84);
    *(undefined2 *)(iVar6 + 0x128c) = 0x120;
    *(short *)(iVar6 + 0x1286) = sVar2 * 0x18 + 300;
    sVar2 = *(short *)(iVar5 + 0x84);
    *(undefined *)(iVar6 + 0x1278) = 0;
    iVar5 = DAT_80112dac;
    *(short *)(iVar6 + 0x128e) = sVar2 * 0x18 + 300;
    uVar4 = *(undefined2 *)(iVar5 + 0x86);
    *(undefined *)(iVar6 + 0x1280) = 0xff;
    *(char *)(iVar6 + 0x1279) = (char)uVar4 * '\f';
    uVar4 = *(undefined2 *)(DAT_80112dac + 0x86);
    *(undefined *)(iVar6 + 0x1288) = 0;
    *(char *)(iVar6 + 0x1281) = (char)uVar4 * '\f';
    uVar4 = *(undefined2 *)(DAT_80112dac + 0x86);
    uVar3 = *(undefined2 *)(DAT_80112dac + 0x84);
    *(undefined *)(iVar6 + 0x1290) = 0xff;
    *(char *)(iVar6 + 0x1289) = (char)uVar4 * '\f' + (char)uVar3 * '\f' + -2;
    iVar7 = iVar7 + 1;
    *(char *)(iVar6 + 0x1291) =
         (char)*(undefined2 *)(DAT_80112dac + 0x86) * '\f' +
         (char)*(undefined2 *)(DAT_80112dac + 0x84) * '\f' + -2;
  } while (iVar7 < 2);
  return;
}



/* 80102e78 */
/* upstream candidate. invokes trap */


void overlay_2_o2_aircraft_move_to_80102e78(void)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_80112dac;
  piVar1 = (int *)(DAT_80112dac + 0x9c8);
  *(int *)(DAT_80112dac + 0x78) = (int)*(short *)(*(int *)(DAT_80112dac + 0x9c8) + 4);
  iVar6 = (*(short *)(*piVar1 + 6) + -0x80) * 0x80 - *(int *)(iVar3 + 0x20);
  iVar5 = (*(short *)(*piVar1 + 10) + -0x80) * 0x80 - *(int *)(iVar3 + 0x28);
  iVar3 = func_0x800a62f8(iVar6 * iVar6 + iVar5 * iVar5);
  iVar4 = *(int *)(DAT_80112dac + 0x78);
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar3 == -0x80000000)) {
    trap(0x1800);
  }
  *(int *)(DAT_80112dac + 0x74) = iVar3 / iVar4;
  uVar2 = func_0x800a7bb8(iVar6,iVar5);
  *(undefined2 *)(DAT_80112dac + 0x7e) = uVar2;
  return;
}



/* 80102f5c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_panel_centre_80102f5c(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_80112dac;
  iVar3 = *(int *)(DAT_80112dac + 0x9c8);
  sVar1 = *(short *)(*(int *)(DAT_80112dac + 0x9c8) + 6);
  *(undefined4 *)(DAT_80112dac + 0x24) = 0;
  *(int *)(iVar2 + 0x20) = (sVar1 + -0x80) * 0x80;
  *(int *)(iVar2 + 0x28) = (*(short *)(iVar3 + 10) + -0x80) * 0x80;
  return;
}



/* 80102f9c */
/* upstream candidate. Purpose unresolved */


void overlay_2_o2_aircraft_bounds_apply_80102f9c(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_80112dac;
  iVar2 = *(int *)(DAT_80112dac + 0x9c8);
  *(short *)(DAT_80112dac + 0x9bc) = (*(short *)(*(int *)(DAT_80112dac + 0x9c8) + 6) + -0x80) * 0x80
  ;
  *(undefined2 *)(iVar1 + 0x9be) = *(undefined2 *)(iVar2 + 8);
  *(short *)(iVar1 + 0x9c0) = (*(short *)(iVar2 + 10) + -0x80) * 0x80;
  *(int *)(iVar1 + 0x9c4) = (int)*(short *)(iVar2 + 4);
  return;
}



/* 80102ff0 */
/* upstream candidate. loop */


void overlay_2_o2_aircraft_markers_move_80102ff0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    iVar3 = *(int *)(DAT_80112dac + iVar4 * 4 + 0x9dc);
    if ((*(short *)(iVar3 + 2) == 2) && (0 < *(short *)(iVar3 + 4))) {
      iVar1 = func_0x800a60f8((int)*(short *)(iVar3 + 0x16));
      iVar1 = *(short *)(iVar3 + 8) * iVar1;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xfff;
      }
      iVar2 = func_0x800a61c8((int)*(short *)(iVar3 + 0x16));
      iVar2 = *(short *)(iVar3 + 8) * iVar2;
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xfff;
      }
      *(short *)(iVar3 + 0xc) = *(short *)(iVar3 + 0xc) + (short)(iVar1 >> 0xc);
      *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + -1;
      *(short *)(iVar3 + 0x10) = *(short *)(iVar3 + 0x10) + (short)(iVar2 >> 0xc);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x20);
  return;
}



/* 801030e0 */
/* upstream candidate. body: FUN_80102ff0(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_2_o2_aircraft_markers_tick_801030e0(void)

{
  overlay_2_o2_aircraft_markers_move_80102ff0();
  return;
}



/* 80103100 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldclmv, gte_ldlv0, gte_ldv0, gte_ldv3, gte_rt, gte_rtir, gte_rtps, gte_rtpt, gte_stclmv, gte_stdp, gte_stflg, gte_stlvnl, gte_stsxy, gte_stsxy3, gte_stszotz, trap */


void overlay_2_o2_aircraft_marker_geometry_80103100(void)

{
  int iVar1;
  long *r0;
  int iVar2;
  long *r0_00;
  long *r0_01;
  int iVar3;
  uint uVar4;
  int iVar5;
  MATRIX *r0_02;
  MATRIX *r0_03;
  undefined2 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined auStack_d8 [80];
  MATRIX MStack_88;
  MATRIX aMStack_68 [2];
  
  puVar10 = auStack_d8;
  uVar4 = 0;
  puVar11 = &DAT_80110000;
  uVar7 = 0xffffff80;
  r0_03 = &MStack_88;
  r0_02 = aMStack_68;
  iVar8 = *(int *)(DAT_80112dc4 + 0x40);
  iVar5 = 0;
  iVar9 = iVar8;
  do {
    iVar2 = *(int *)(puVar11 + 0x2dac);
    if ((*(int *)(iVar2 + 0x9d0) >> (uVar4 & 0x1f) & 1U) != 0) {
      iVar3 = *(int *)(iVar2 + uVar4 * 4 + 0x9dc);
      *(undefined2 *)(iVar3 + 0x1c) = 0xffff;
      *(undefined2 *)(iVar3 + 0x1e) = 0xffff;
      iVar1 = (int)*(short *)(iVar3 + 0xc) - *(int *)(iVar2 + 0x20);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (iVar1 < 0x401) {
        iVar2 = (int)*(short *)(iVar3 + 0x10) - *(int *)(iVar2 + 0x28);
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        if (iVar2 < 0x401) {
          if ((*(short *)(iVar3 + 2) == 1) && (0 < *(short *)(iVar3 + 4))) {
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x12) = 0;
            *(short *)(puVar10 + 0x10) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x14) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x1a) = 0;
            *(short *)(puVar10 + 0x18) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x1c) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x22) = 0;
            *(short *)(puVar10 + 0x20) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x24) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x2a) = 0;
            *(short *)(puVar10 + 0x28) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x2c) = (short)(iVar2 / iVar1);
            *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + -1;
          }
          else {
            uVar6 = (undefined2)uVar7;
            *(undefined2 *)(puVar10 + 0x10) = uVar6;
            *(undefined2 *)(puVar10 + 0x12) = 0;
            *(undefined2 *)(puVar10 + 0x14) = 0x80;
            *(undefined2 *)(puVar10 + 0x18) = 0x80;
            *(undefined2 *)(puVar10 + 0x1a) = 0;
            *(undefined2 *)(puVar10 + 0x1c) = 0x80;
            *(undefined2 *)(puVar10 + 0x20) = uVar6;
            *(undefined2 *)(puVar10 + 0x22) = 0;
            *(undefined2 *)(puVar10 + 0x24) = uVar6;
            *(undefined2 *)(puVar10 + 0x28) = 0x80;
            *(undefined2 *)(puVar10 + 0x2a) = 0;
            *(undefined2 *)(puVar10 + 0x2c) = uVar6;
          }
          func_0x800a79a8(iVar3 + 0x14,r0_03);
          *(int *)(puVar10 + 0x90) = (int)*(short *)(iVar3 + 0xc);
          *(int *)(puVar10 + 0x94) = (int)*(short *)(iVar3 + 0xe);
          *(int *)(puVar10 + 0x98) = (int)*(short *)(iVar3 + 0x10);
          func_0x800a6ed8(r0_03,puVar10 + 0x90);
          gte_SetRotMatrix((MATRIX *)(*(int *)(puVar11 + 0x2dac) + 0x50));
          gte_ldclmv(r0_03);
          gte_rtir();
          gte_stclmv(r0_02);
          gte_ldclmv((MATRIX *)(puVar10 + 0x52));
          gte_rtir();
          gte_stclmv((MATRIX *)(puVar10 + 0x72));
          gte_ldclmv((MATRIX *)(puVar10 + 0x54));
          gte_rtir();
          gte_stclmv((MATRIX *)(puVar10 + 0x74));
          gte_SetTransMatrix((MATRIX *)(*(int *)(puVar11 + 0x2dac) + 0x50));
          gte_ldlv0((VECTOR *)(puVar10 + 100));
          gte_rt();
          gte_stlvnl((VECTOR *)(puVar10 + 0x84));
          gte_SetRotMatrix(r0_02);
          gte_SetTransMatrix(r0_02);
          gte_ldv3((SVECTOR *)(puVar10 + 0x10),(SVECTOR *)(puVar10 + 0x18),
                   (SVECTOR *)(puVar10 + 0x20));
          gte_rtpt();
          gte_stsxy3((long *)(puVar10 + 0x30),(long *)(puVar10 + 0x38),(long *)(puVar10 + 0x40));
          r0_01 = (long *)(puVar10 + 0xa0);
          gte_stdp(r0_01);
          r0_00 = (long *)(puVar10 + 0xa4);
          gte_stflg(r0_00);
          r0 = (long *)(puVar10 + 0xa8);
          gte_stszotz(r0);
          gte_ldv0((SVECTOR *)(puVar10 + 0x28));
          gte_rtps();
          gte_stsxy((long *)(puVar10 + 0x48));
          gte_stdp(r0_01);
          gte_stflg(r0_00);
          gte_stszotz(r0);
          *(short *)(iVar3 + 0x1c) =
               (short)(((int)*(short *)(puVar10 + 0x30) + (int)*(short *)(puVar10 + 0x48)) / 2);
          *(short *)(iVar3 + 0x1e) =
               (short)(((int)*(short *)(puVar10 + 0x32) + (int)*(short *)(puVar10 + 0x4a)) / 2);
          *(undefined2 *)(iVar8 + 0xb94) = *(undefined2 *)(puVar10 + 0x30);
          *(undefined2 *)(iVar8 + 0xb96) = *(undefined2 *)(puVar10 + 0x32);
          *(undefined2 *)(iVar8 + 0xb9c) = *(undefined2 *)(puVar10 + 0x38);
          *(undefined2 *)(iVar8 + 0xb9e) = *(undefined2 *)(puVar10 + 0x3a);
          *(undefined2 *)(iVar8 + 0xba4) = *(undefined2 *)(puVar10 + 0x40);
          *(undefined2 *)(iVar8 + 0xba6) = *(undefined2 *)(puVar10 + 0x42);
          *(undefined2 *)(iVar8 + 0xbac) = *(undefined2 *)(puVar10 + 0x48);
          *(undefined2 *)(iVar8 + 0xbae) = *(undefined2 *)(puVar10 + 0x4a);
          iVar2 = DAT_80112dc4;
          *(uint *)(iVar8 + 0xb8c) =
               *(uint *)(iVar8 + 0xb8c) & 0xff000000 | **(uint **)(DAT_80112dc4 + 0x14) & 0xffffff;
          **(uint **)(iVar2 + 0x14) =
               **(uint **)(iVar2 + 0x14) & 0xff000000 | iVar9 + iVar5 + 0xb8c & 0xffffffU;
        }
      }
    }
    iVar8 = iVar8 + 0x28;
    uVar4 = uVar4 + 1;
    iVar5 = iVar5 + 0x28;
  } while ((int)uVar4 < 0x20);
  return;
}



/* 80103108 */
/* unresolved. loop / invokes gte_SetRotMatrix, gte_SetTransMatrix, gte_ldclmv, gte_ldlv0, gte_ldv0, gte_ldv3, gte_rt, gte_rtir, gte_rtps, gte_rtpt, gte_stclmv, gte_stdp, gte_stflg, gte_stlvnl, gte_stsxy, gte_stsxy3, gte_stszotz, trap */


void overlay_2_entry_80103108(void)

{
  int in_v0;
  int iVar1;
  long *r0;
  int iVar2;
  long *r0_00;
  long *r0_01;
  int iVar3;
  uint uVar4;
  int iVar5;
  MATRIX *r0_02;
  MATRIX *r0_03;
  undefined2 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined auStack_d8 [80];
  MATRIX MStack_88;
  MATRIX aMStack_68 [2];
  
  puVar10 = auStack_d8;
  uVar4 = 0;
  puVar11 = &DAT_80110000;
  uVar7 = 0xffffff80;
  r0_03 = &MStack_88;
  r0_02 = aMStack_68;
  iVar8 = *(int *)(in_v0 + 0x40);
  iVar5 = 0;
  iVar9 = iVar8;
  do {
    iVar2 = *(int *)(puVar11 + 0x2dac);
    if ((*(int *)(iVar2 + 0x9d0) >> (uVar4 & 0x1f) & 1U) != 0) {
      iVar3 = *(int *)(iVar2 + uVar4 * 4 + 0x9dc);
      *(undefined2 *)(iVar3 + 0x1c) = 0xffff;
      *(undefined2 *)(iVar3 + 0x1e) = 0xffff;
      iVar1 = (int)*(short *)(iVar3 + 0xc) - *(int *)(iVar2 + 0x20);
      if (iVar1 < 0) {
        iVar1 = -iVar1;
      }
      if (iVar1 < 0x401) {
        iVar2 = (int)*(short *)(iVar3 + 0x10) - *(int *)(iVar2 + 0x28);
        if (iVar2 < 0) {
          iVar2 = -iVar2;
        }
        if (iVar2 < 0x401) {
          if ((*(short *)(iVar3 + 2) == 1) && (0 < *(short *)(iVar3 + 4))) {
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x12) = 0;
            *(short *)(puVar10 + 0x10) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x14) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x1a) = 0;
            *(short *)(puVar10 + 0x18) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x1c) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x22) = 0;
            *(short *)(puVar10 + 0x20) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x24) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * 0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(undefined2 *)(puVar10 + 0x2a) = 0;
            *(short *)(puVar10 + 0x28) = (short)(iVar2 / iVar1);
            iVar1 = (int)*(short *)(iVar3 + 6);
            iVar2 = (iVar1 - *(short *)(iVar3 + 4)) * -0x80;
            if (iVar1 == 0) {
              trap(0x1c00);
            }
            if ((iVar1 == -1) && (iVar2 == -0x80000000)) {
              trap(0x1800);
            }
            *(short *)(puVar10 + 0x2c) = (short)(iVar2 / iVar1);
            *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + -1;
          }
          else {
            uVar6 = (undefined2)uVar7;
            *(undefined2 *)(puVar10 + 0x10) = uVar6;
            *(undefined2 *)(puVar10 + 0x12) = 0;
            *(undefined2 *)(puVar10 + 0x14) = 0x80;
            *(undefined2 *)(puVar10 + 0x18) = 0x80;
            *(undefined2 *)(puVar10 + 0x1a) = 0;
            *(undefined2 *)(puVar10 + 0x1c) = 0x80;
            *(undefined2 *)(puVar10 + 0x20) = uVar6;
            *(undefined2 *)(puVar10 + 0x22) = 0;
            *(undefined2 *)(puVar10 + 0x24) = uVar6;
            *(undefined2 *)(puVar10 + 0x28) = 0x80;
            *(undefined2 *)(puVar10 + 0x2a) = 0;
            *(undefined2 *)(puVar10 + 0x2c) = uVar6;
          }
          func_0x800a79a8(iVar3 + 0x14,r0_03);
          *(int *)(puVar10 + 0x90) = (int)*(short *)(iVar3 + 0xc);
          *(int *)(puVar10 + 0x94) = (int)*(short *)(iVar3 + 0xe);
          *(int *)(puVar10 + 0x98) = (int)*(short *)(iVar3 + 0x10);
          func_0x800a6ed8(r0_03,puVar10 + 0x90);
          gte_SetRotMatrix((MATRIX *)(*(int *)(puVar11 + 0x2dac) + 0x50));
          gte_ldclmv(r0_03);
          gte_rtir();
          gte_stclmv(r0_02);
          gte_ldclmv((MATRIX *)(puVar10 + 0x52));
          gte_rtir();
          gte_stclmv((MATRIX *)(puVar10 + 0x72));
          gte_ldclmv((MATRIX *)(puVar10 + 0x54));
          gte_rtir();
          gte_stclmv((MATRIX *)(puVar10 + 0x74));
          gte_SetTransMatrix((MATRIX *)(*(int *)(puVar11 + 0x2dac) + 0x50));
          gte_ldlv0((VECTOR *)(puVar10 + 100));
          gte_rt();
          gte_stlvnl((VECTOR *)(puVar10 + 0x84));
          gte_SetRotMatrix(r0_02);
          gte_SetTransMatrix(r0_02);
          gte_ldv3((SVECTOR *)(puVar10 + 0x10),(SVECTOR *)(puVar10 + 0x18),
                   (SVECTOR *)(puVar10 + 0x20));
          gte_rtpt();
          gte_stsxy3((long *)(puVar10 + 0x30),(long *)(puVar10 + 0x38),(long *)(puVar10 + 0x40));
          r0_01 = (long *)(puVar10 + 0xa0);
          gte_stdp(r0_01);
          r0_00 = (long *)(puVar10 + 0xa4);
          gte_stflg(r0_00);
          r0 = (long *)(puVar10 + 0xa8);
          gte_stszotz(r0);
          gte_ldv0((SVECTOR *)(puVar10 + 0x28));
          gte_rtps();
          gte_stsxy((long *)(puVar10 + 0x48));
          gte_stdp(r0_01);
          gte_stflg(r0_00);
          gte_stszotz(r0);
          *(short *)(iVar3 + 0x1c) =
               (short)(((int)*(short *)(puVar10 + 0x30) + (int)*(short *)(puVar10 + 0x48)) / 2);
          *(short *)(iVar3 + 0x1e) =
               (short)(((int)*(short *)(puVar10 + 0x32) + (int)*(short *)(puVar10 + 0x4a)) / 2);
          *(undefined2 *)(iVar8 + 0xb94) = *(undefined2 *)(puVar10 + 0x30);
          *(undefined2 *)(iVar8 + 0xb96) = *(undefined2 *)(puVar10 + 0x32);
          *(undefined2 *)(iVar8 + 0xb9c) = *(undefined2 *)(puVar10 + 0x38);
          *(undefined2 *)(iVar8 + 0xb9e) = *(undefined2 *)(puVar10 + 0x3a);
          *(undefined2 *)(iVar8 + 0xba4) = *(undefined2 *)(puVar10 + 0x40);
          *(undefined2 *)(iVar8 + 0xba6) = *(undefined2 *)(puVar10 + 0x42);
          *(undefined2 *)(iVar8 + 0xbac) = *(undefined2 *)(puVar10 + 0x48);
          *(undefined2 *)(iVar8 + 0xbae) = *(undefined2 *)(puVar10 + 0x4a);
          iVar2 = DAT_80112dc4;
                    /* Probable PsyQ macro: addPrim(). */
          *(uint *)(iVar8 + 0xb8c) =
               *(uint *)(iVar8 + 0xb8c) & 0xff000000 | **(uint **)(DAT_80112dc4 + 0x14) & 0xffffff;
          **(uint **)(iVar2 + 0x14) =
               **(uint **)(iVar2 + 0x14) & 0xff000000 | iVar9 + iVar5 + 0xb8c & 0xffffffU;
        }
      }
    }
    iVar8 = iVar8 + 0x28;
    uVar4 = uVar4 + 1;
    iVar5 = iVar5 + 0x28;
  } while ((int)uVar4 < 0x20);
  return;
}



/* 80103834 */
/* upstream candidate. body: FUN_80103100(); return; */


/* Possible op_vnew.obj/__builtin_vec_new
   Possible op_vdel.obj/__builtin_vec_delete */

void overlay_2_o2_aircraft_markers_draw_80103834(void)

{
  overlay_2_o2_aircraft_marker_geometry_80103100();
  return;
}



/* 80103854 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void overlay_2_o2_aircraft_captions_draw_80103854(void)

{
  undefined2 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  uint *puVar14;
  int iVar15;
  uint *puVar16;
  uint *puVar17;
  uint *puVar18;
  
  iVar3 = overlay_2_o2_fade_state_800dee84(2);
  iVar4 = overlay_2_o2_fade_state_800dee84(3);
  iVar5 = overlay_2_o2_fade_state_800dee84(4);
  iVar6 = overlay_2_o2_fade_value_800deea8(3);
  iVar7 = overlay_2_o2_fade_value_800deea8(4);
  iVar8 = DAT_80112dac;
  iVar11 = *(int *)(_DAT_800bce60 + 4) * 0x28;
  iVar13 = DAT_80112dac + iVar11 + 0x8d4;
  puVar17 = (uint *)(DAT_80112dac + *(int *)(_DAT_800bce60 + 4) * 0x24 + 0x924);
  iVar15 = DAT_80112dac + iVar11 + 0x96c;
  iVar11 = *(int *)(DAT_80112dc4 + 8);
  puVar16 = (uint *)(iVar11 + 4);
  *puVar17 = *puVar17 & 0xff000000 | *(uint *)(iVar11 + 4) & 0xffffff;
  *(uint *)(iVar11 + 4) = *(uint *)(iVar11 + 4) & 0xff000000 | (uint)puVar17 & 0xffffff;
  puVar18 = puVar17 + 3;
  if ((1 < *(byte *)(iVar8 + 0x9ce)) || ((*(byte *)(iVar8 + 0x9ce) == 1 && (iVar3 != 1)))) {
    if ((iVar4 == 0) || (iVar4 == 2)) {
      iVar11 = *(byte *)(iVar8 + 0x9ce) - 1;
      iVar6 = iVar11;
      if (iVar11 < 0) {
        iVar6 = *(byte *)(iVar8 + 0x9ce) + 2;
      }
      *(char *)(iVar13 + 0xc) = ((char)iVar11 + (char)(iVar6 >> 2) * -4) * '<';
      *(undefined *)(iVar13 + 0xd) = 0xbb;
      iVar8 = DAT_80112dac;
      iVar6 = *(byte *)(DAT_80112dac + 0x9ce) - 1;
      if (iVar6 < 0) {
        iVar6 = *(byte *)(DAT_80112dac + 0x9ce) + 2;
      }
      *(ushort *)(iVar13 + 0xe) = ((short)(iVar6 >> 2) + 0x10) * 0x40 | 0x1b;
      *(undefined2 *)(iVar13 + 8) = 0x11;
      *(undefined2 *)(iVar13 + 10) = 0x49;
      iVar11 = *(byte *)(iVar8 + 0x9ce) - 1;
      iVar6 = iVar11;
      if (iVar11 < 0) {
        iVar6 = *(byte *)(iVar8 + 0x9ce) + 2;
      }
      *(char *)(iVar15 + 0xc) = ((char)iVar11 + (char)(iVar6 >> 2) * -4) * '8' + ' ';
      *(undefined *)(iVar15 + 0xd) = 0xb4;
      iVar8 = *(byte *)(DAT_80112dac + 0x9ce) - 1;
      if (iVar8 < 0) {
        iVar8 = *(byte *)(DAT_80112dac + 0x9ce) + 2;
      }
      *(ushort *)(iVar15 + 0xe) = ((short)(iVar8 >> 2) + 0x33) * 0x40 | 0x19;
      *(undefined2 *)(iVar15 + 8) = 0x11;
      *(undefined2 *)(iVar15 + 10) = 0x93;
    }
    else {
      iVar9 = *(byte *)(iVar8 + 0x9ce) - 2;
      iVar11 = iVar9;
      if (iVar9 < 0) {
        iVar11 = *(byte *)(iVar8 + 0x9ce) + 1;
      }
      *(char *)(iVar13 + 0xc) = ((char)iVar9 + (char)(iVar11 >> 2) * -4) * '<';
      *(undefined *)(iVar13 + 0xd) = 0xbb;
      iVar8 = DAT_80112dac;
      iVar11 = *(byte *)(DAT_80112dac + 0x9ce) - 2;
      if (iVar11 < 0) {
        iVar11 = *(byte *)(DAT_80112dac + 0x9ce) + 1;
      }
      *(ushort *)(iVar13 + 0xe) = ((short)(iVar11 >> 2) + 0x10) * 0x40 | 0x1b;
      *(undefined2 *)(iVar13 + 8) = 0x11;
      sVar2 = (short)((iVar6 * 0x6b) / 0x1e);
      *(short *)(iVar13 + 10) = sVar2 + 0x49;
      iVar11 = *(byte *)(iVar8 + 0x9ce) - 2;
      iVar6 = iVar11;
      if (iVar11 < 0) {
        iVar6 = *(byte *)(iVar8 + 0x9ce) + 1;
      }
      *(char *)(iVar15 + 0xc) = ((char)iVar11 + (char)(iVar6 >> 2) * -4) * '8' + ' ';
      *(undefined *)(iVar15 + 0xd) = 0xb4;
      iVar8 = *(byte *)(DAT_80112dac + 0x9ce) - 2;
      if (iVar8 < 0) {
        iVar8 = *(byte *)(DAT_80112dac + 0x9ce) + 1;
      }
      uVar1 = func_0x800ac708(400,(iVar8 >> 2) + 0x33);
      *(undefined2 *)(iVar15 + 0xe) = uVar1;
      *(undefined2 *)(iVar15 + 8) = 0x11;
      *(short *)(iVar15 + 10) = sVar2 + 0x93;
    }
  }
  if ((2 < *(byte *)(DAT_80112dac + 0x9ce)) ||
     ((*(byte *)(DAT_80112dac + 0x9ce) == 2 && (iVar4 != 1)))) {
    if ((iVar5 == 0) || (iVar5 == 2)) {
      iVar5 = *(byte *)(DAT_80112dac + 0x9ce) - 2;
      iVar8 = iVar5;
      if (iVar5 < 0) {
        iVar8 = *(byte *)(DAT_80112dac + 0x9ce) + 1;
      }
      *(char *)(iVar13 + 0x20) = ((char)iVar5 + (char)(iVar8 >> 2) * -4) * '<';
      *(undefined *)(iVar13 + 0x21) = 0xbb;
      iVar8 = DAT_80112dac;
      iVar5 = *(byte *)(DAT_80112dac + 0x9ce) - 2;
      if (iVar5 < 0) {
        iVar5 = *(byte *)(DAT_80112dac + 0x9ce) + 1;
      }
      *(ushort *)(iVar13 + 0x22) = ((short)(iVar5 >> 2) + 0x10) * 0x40 | 0x1b;
      *(undefined2 *)(iVar13 + 0x1c) = 0x11;
      *(undefined2 *)(iVar13 + 0x1e) = 0xb4;
      iVar6 = *(byte *)(iVar8 + 0x9ce) - 2;
      iVar5 = iVar6;
      if (iVar6 < 0) {
        iVar5 = *(byte *)(iVar8 + 0x9ce) + 1;
      }
      *(char *)(iVar15 + 0x20) = ((char)iVar6 + (char)(iVar5 >> 2) * -4) * '8' + ' ';
      *(undefined *)(iVar15 + 0x21) = 0xb4;
      iVar8 = *(byte *)(DAT_80112dac + 0x9ce) - 2;
      if (iVar8 < 0) {
        iVar8 = *(byte *)(DAT_80112dac + 0x9ce) + 1;
      }
      *(ushort *)(iVar15 + 0x22) = ((short)(iVar8 >> 2) + 0x33) * 0x40 | 0x19;
      sVar2 = 0xfe;
      *(undefined2 *)(iVar15 + 0x1c) = 0x11;
    }
    else {
      uVar10 = *(byte *)(DAT_80112dac + 0x9ce) - 3;
      uVar12 = uVar10;
      if ((int)uVar10 < 0) {
        uVar12 = (uint)*(byte *)(DAT_80112dac + 0x9ce);
      }
      *(char *)(iVar13 + 0x20) = ((char)uVar10 + (char)((int)uVar12 >> 2) * -4) * '<';
      *(undefined *)(iVar13 + 0x21) = 0xbb;
      iVar8 = DAT_80112dac;
      uVar12 = *(byte *)(DAT_80112dac + 0x9ce) - 3;
      if ((int)uVar12 < 0) {
        uVar12 = (uint)*(byte *)(DAT_80112dac + 0x9ce);
      }
      *(ushort *)(iVar13 + 0x22) = ((short)((int)uVar12 >> 2) + 0x10) * 0x40 | 0x1b;
      *(undefined2 *)(iVar13 + 0x1c) = 0x11;
      sVar2 = (short)((iVar7 * 0x137) / 0x1e);
      *(short *)(iVar13 + 0x1e) = sVar2 + 0xb4;
      uVar10 = *(byte *)(iVar8 + 0x9ce) - 3;
      uVar12 = uVar10;
      if ((int)uVar10 < 0) {
        uVar12 = (uint)*(byte *)(iVar8 + 0x9ce);
      }
      *(char *)(iVar15 + 0x20) = ((char)uVar10 + (char)((int)uVar12 >> 2) * -4) * '8' + ' ';
      *(undefined *)(iVar15 + 0x21) = 0xb4;
      uVar12 = *(byte *)(DAT_80112dac + 0x9ce) - 3;
      if ((int)uVar12 < 0) {
        uVar12 = (uint)*(byte *)(DAT_80112dac + 0x9ce);
      }
      *(ushort *)(iVar15 + 0x22) = ((short)((int)uVar12 >> 2) + 0x33) * 0x40 | 0x19;
      sVar2 = sVar2 + 0xfe;
      *(undefined2 *)(iVar15 + 0x1c) = 0x11;
    }
    *(short *)(iVar15 + 0x1e) = sVar2;
  }
  puVar14 = (uint *)(DAT_80112dac + *(int *)(_DAT_800bce60 + 4) * 0x28 + 0x8d4);
  if (((1 < *(byte *)(DAT_80112dac + 0x9ce)) ||
      ((*(byte *)(DAT_80112dac + 0x9ce) == 1 && (iVar3 != 1)))) &&
     (*(char *)(DAT_80112dac + 0x9d6) == '\0')) {
                    /* Probable PsyQ macro: addPrim(). */
    uVar12 = (uint)puVar14 & 0xffffff;
    *puVar14 = *puVar14 & 0xff000000 | *puVar16 & 0xffffff;
    puVar14 = puVar14 + 5;
    *puVar16 = *puVar16 & 0xff000000 | uVar12;
  }
  if ((2 < *(byte *)(DAT_80112dac + 0x9ce)) ||
     ((*(byte *)(DAT_80112dac + 0x9ce) == 2 && (iVar4 != 1)))) {
    if (*(char *)(DAT_80112dac + 0x9d6) != '\0') goto LAB_80104010;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar14 = *puVar14 & 0xff000000 | *puVar16 & 0xffffff;
    *puVar16 = *puVar16 & 0xff000000 | (uint)puVar14 & 0xffffff;
  }
  if (*(char *)(DAT_80112dac + 0x9d6) == '\0') {
                    /* Probable PsyQ macro: addPrim(). */
    uVar12 = (uint)puVar18 & 0xffffff;
    *puVar18 = *puVar18 & 0xff000000 | *puVar16 & 0xffffff;
    puVar18 = puVar17 + 6;
    *puVar16 = *puVar16 & 0xff000000 | uVar12;
  }
LAB_80104010:
  puVar17 = (uint *)(DAT_80112dac + *(int *)(_DAT_800bce60 + 4) * 0x28 + 0x96c);
  if (((1 < *(byte *)(DAT_80112dac + 0x9ce)) ||
      ((*(byte *)(DAT_80112dac + 0x9ce) == 1 && (iVar3 != 1)))) &&
     (*(char *)(DAT_80112dac + 0x9d6) == '\0')) {
                    /* Probable PsyQ macro: addPrim(). */
    uVar12 = (uint)puVar17 & 0xffffff;
    *puVar17 = *puVar17 & 0xff000000 | *puVar16 & 0xffffff;
    puVar17 = puVar17 + 5;
    *puVar16 = *puVar16 & 0xff000000 | uVar12;
  }
  if (((2 < *(byte *)(DAT_80112dac + 0x9ce)) ||
      ((*(byte *)(DAT_80112dac + 0x9ce) == 2 && (iVar4 != 1)))) &&
     (*(char *)(DAT_80112dac + 0x9d6) == '\0')) {
                    /* Probable PsyQ macro: addPrim(). */
    *puVar17 = *puVar17 & 0xff000000 | *puVar16 & 0xffffff;
    *puVar16 = *puVar16 & 0xff000000 | (uint)puVar17 & 0xffffff;
  }
                    /* Probable PsyQ macro: addPrim(). */
  *puVar18 = *puVar18 & 0xff000000 | *puVar16 & 0xffffff;
  *puVar16 = *puVar16 & 0xff000000 | (uint)puVar18 & 0xffffff;
  return;
}


