/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80098044 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_SetTransMatrix */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_warp_sky_80098044(int param_1,undefined4 param_2)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  MATRIX *r0;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  
  iVar8 = *(int *)(iGp000002ec + 0x28);
  uVar4 = ((iVar8 * 0x1e00) / 0x1c2) % 0x1e00;
  iVar6 = 0x1f800000;
  if (0x800 < (int)uVar4) {
    uVar4 = 0x800;
  }
  iVar5 = (int)*(short *)((int)&DAT_800b7104 + (uVar4 & 0xfff) * 4 + 2);
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  iVar5 = 0x12aa - iVar5;
  if (iVar5 < 0x72e) {
    iVar5 = 0x72e;
  }
  puVar1 = (uint *)resident_framebuffer_blend_8008faa8(param_1 + -0x3ffc,param_2,0,iVar5);
  puVar3 = puVar1 + 2;
  _DAT_1f800008 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 4);
  _DAT_1f80000c = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 8);
  _DAT_1f800010 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 0xc);
  uVar7 = 0x1000000;
  _DAT_1f800004 = puVar1 + 8;
  _DAT_1f80001a = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x24);
  r0 = (MATRIX *)(iGp000002e0 + 0x4c);
  _DAT_1f800000 = param_1;
  puVar1[2] = (uint)(puVar1 + 4) & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar1[3] = 0xe1000200;
  puVar1[4] = (uint)_DAT_1f800004 & 0xffffff | 0x4000000;
  puVar1[5] = 0x60000000;
  puVar1[6] = 0xff88ff60;
  puVar1[7] = 0xf00140;
  gte_SetRotMatrix(r0);
  gte_SetTransMatrix(r0);
  resident_draw_ring_mesh_80098414(0x1f800000,iVar8);
  resident_draw_slice_mesh_80098850(0x1f800000);
  puVar2 = *(uint **)(iVar6 + 4);
  uVar4 = (uint)((*(uint *)(*(int *)((int)register0x00000070 + 0x41c) + 0x5c8) & 4) != 0);
  if (puVar2 == puVar3) {
    *puVar1 = uVar7;
    puVar1[1] = uVar4 | 0xe6000000;
    uVar4 = param_1 + 2U & 3;
    uVar7 = (int)puVar1 + 2U & 3;
    puVar3 = (uint *)(((int)puVar1 + 2U) - uVar7);
    *puVar3 = *puVar3 & -1 << (uVar7 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar4) << (3 - uVar4) * 8 |
              (uint)puVar2 & 0xffffffffU >> (uVar4 + 1) * 8) >> (3 - uVar7) * 8;
    uVar4 = param_1 + 2U & 3;
    puVar2 = (uint *)((param_1 + 2U) - uVar4);
    *puVar2 = *puVar2 & -1 << (uVar4 + 1) * 8 | (uint)((int)puVar1 << 8) >> (3 - uVar4) * 8;
    puVar1 = puVar1 + 2;
  }
  else {
    *puVar1 = (uint)puVar3 & 0xffffff | uVar7;
    puVar1[1] = 0xe6000001;
    puVar3 = *(uint **)(iVar6 + 4);
    *puVar3 = (uint)(puVar3 + 2) & 0xffffff | uVar7;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar3[1] = 0xe1000220;
    puVar3[2] = uVar7;
    puVar3[3] = uVar4 | 0xe6000000;
    uVar4 = param_1 + 2U & 3;
    uVar7 = (int)puVar3 + 10U & 3;
    puVar2 = (uint *)(((int)puVar3 + 10U) - uVar7);
    *puVar2 = *puVar2 & -1 << (uVar7 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar4) << (3 - uVar4) * 8 |
              (uint)puVar3 & 0xffffffffU >> (uVar4 + 1) * 8) >> (3 - uVar7) * 8;
    uVar4 = param_1 + 2U & 3;
    puVar2 = (uint *)((param_1 + 2U) - uVar4);
    *puVar2 = *puVar2 & -1 << (uVar4 + 1) * 8 | (uint)((int)puVar1 << 8) >> (3 - uVar4) * 8;
    puVar1 = puVar3 + 4;
  }
  *(undefined4 *)(*(int *)((int)register0x00000070 + 0x41c) + 0x5c8) = 0;
  resident_ot_skip_empty_80084978(param_1 + -0x3ff8,0xfff);
  return puVar1;
}



/* 8009830c */
/* upstream candidate. loop / invokes gte_dpcs, gte_ldVXY0, gte_ldVZ0, gte_ldtr, gte_rtps_b, gte_rtv0_b, gte_stFLAG, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stRGB2, gte_stSXY2 */


void resident_mesh_ring_project_8009830c(int param_1,undefined4 *param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  
  gte_ldVXY0(0);
  gte_ldVZ0(param_3);
  param_1 = param_1 + 0x4c;
  gte_rtv0_b();
  iVar4 = gte_stMAC3();
  uVar2 = gte_stMAC1();
  uVar3 = gte_stMAC2();
  if (iVar4 < -0x800) {
    iVar4 = 0x13;
    param_2 = param_2 + 0x39;
    do {
      *param_2 = 0xffffffff;
      iVar4 = iVar4 + -1;
      param_2 = param_2 + -3;
    } while (-1 < iVar4);
  }
  else {
    gte_ldtr(uVar2,uVar3,iVar4);
    gte_ldVZ0(0);
    iVar4 = 0;
    do {
      puVar5 = param_2;
      gte_ldVXY0(param_1);
      param_1 = param_1 + 4;
      iVar4 = iVar4 + 1;
      gte_rtps_b();
      iVar1 = gte_stFLAG();
      if (iVar1 < 0) {
        *puVar5 = 0xffffffff;
      }
      else {
        gte_stSXY2();
        gte_dpcs();
        uVar2 = resident_screen_outcode_800965d4(puVar5 + 1);
        *puVar5 = uVar2;
        gte_stRGB2();
      }
      param_2 = puVar5 + 3;
    } while (iVar4 < 0x14);
    puVar5[3] = puVar5[-0x39];
    puVar5[4] = puVar5[-0x38];
    puVar5[5] = puVar5[-0x37];
  }
  return;
}



/* 80098414 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldH, gte_ldRGB, gte_ldfcdir, gte_ldtr, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33 */


void resident_draw_ring_mesh_80098414(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  MATRIX *pMVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  uint *puVar12;
  uint uVar13;
  uint *puVar14;
  uint uVar15;
  uint *puVar16;
  uint uVar17;
  MATRIX *r0;
  
  r0 = (MATRIX *)(param_1 + 0x1c);
  uVar9 = gte_stR11R12();
  uVar10 = gte_stR13R21();
  *(undefined4 *)r0->m[0] = uVar9;
  *(undefined4 *)(param_1 + 0x20) = uVar10;
  uVar9 = gte_stR22R23();
  uVar10 = gte_stR31R32();
  uVar11 = gte_stR33();
  *(undefined4 *)(param_1 + 0x24) = uVar9;
  *(undefined4 *)(param_1 + 0x28) = uVar10;
  *(undefined4 *)(param_1 + 0x2c) = uVar11;
  iVar2 = (int)*(short *)((int)&DAT_800b7104 + (param_2 & 0x7f) * 0x80 + 2);
  iVar1 = iVar2 + 0x1000;
  if (iVar1 < 0) {
    iVar1 = iVar2 + 0x103f;
  }
  iVar1 = (iVar1 >> 6) + 0x80;
  gte_ldH(iVar1);
  *(int *)(param_1 + 100) = iVar1 * 0x800;
  resident_depth_cue_8005e7ec(10000,20000,(int)*(short *)(param_1 + 0x1a));
  puVar3 = &DAT_800b7104;
  pMVar4 = r0;
  iVar1 = 0;
  do {
    iVar2 = iVar1;
    iVar1 = iVar2 + 1;
    uVar9 = *puVar3;
    puVar3 = puVar3 + 0xcc;
    pMVar4[2].m[2][0] = (short)((int)uVar9 >> 0x11);
    pMVar4[2].m[2][1] = (short)uVar9 >> 1;
    pMVar4 = (MATRIX *)(pMVar4->m[0] + 2);
  } while (iVar1 < 0x14);
  *(undefined4 *)(r0[2].m[2] + iVar2 * 2 + 2) = *(undefined4 *)(param_1 + 0x68);
  gte_ldRGB(0x3c878787);
  gte_ldfcdir(0,0,0);
  iVar1 = (param_2 & 7) * -0x80 + 0x3000;
  puVar16 = *(uint **)(param_1 + 4);
  resident_mesh_ring_project_8009830c(r0,param_1 + 0xbc,iVar1);
  uVar17 = 0;
  do {
    iVar1 = iVar1 + -0x400;
    puVar14 = (uint *)((int)r0 + (uVar17 + 1 & 1) * 0xfc + 0xa0);
    puVar12 = (uint *)((int)r0 + (uVar17 & 1) * 0xfc + 0xa0);
    resident_mesh_ring_project_8009830c(r0,puVar14,iVar1);
    iVar2 = 0;
    puVar8 = puVar14 + 4;
    puVar5 = puVar12 + 4;
    uVar6 = *puVar12;
    uVar7 = *puVar14;
    do {
      uVar13 = puVar5[-1];
      uVar15 = puVar8[-1];
      if ((((uVar6 != 0xffffffff) && (uVar7 != 0xffffffff)) && (uVar13 != 0xffffffff)) &&
         ((uVar15 != 0xffffffff && ((uVar6 & uVar7 & uVar13 & uVar15) == 0)))) {
        *puVar16 = (uint)(puVar16 + 0xd) & 0xffffff | 0xc000000;
        uVar6 = puVar5[1];
        puVar16[1] = puVar5[-2];
        puVar16[4] = uVar6;
        uVar6 = *puVar5;
        puVar16[2] = puVar5[-3];
        puVar16[5] = uVar6;
        uVar6 = puVar8[1];
        puVar16[7] = puVar8[-2];
        puVar16[10] = uVar6;
        uVar6 = puVar8[-3];
        uVar7 = *puVar8;
        *(undefined2 *)(puVar16 + 9) = 0xbf00;
        puVar16[3] = 0x4ed68000;
        puVar16[6] = 0x19803f;
        *(undefined2 *)(puVar16 + 0xc) = 0xbf3f;
        puVar16[8] = uVar6;
        puVar16[0xb] = uVar7;
        puVar16 = puVar16 + 0xd;
      }
      iVar2 = iVar2 + 1;
      puVar5 = puVar5 + 3;
      puVar8 = puVar8 + 3;
      uVar6 = uVar13;
      uVar7 = uVar15;
    } while (iVar2 < 0x14);
    uVar17 = uVar17 + 1;
  } while ((int)uVar17 < 0x18);
  *(uint **)(param_1 + 4) = puVar16;
  gte_SetRotMatrix(r0);
  gte_ldtr(0,0,0);
  gte_ldH((uint)*(ushort *)(param_1 + 0x1a));
  return;
}



/* 80098714 */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_ldVXY0, gte_ldVZ0, gte_rtps_b, gte_stFLAG, gte_stRGB2, gte_stSXY2 */


void resident_mesh_slice_project_80098714(int param_1,uint *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar1 = *(int *)(param_1 + 0x28) + 0x2000 + param_3 * -0x400;
  gte_ldVZ0(iVar1);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  iVar1 = iVar1 * 0xf00;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1fff;
  }
  iVar5 = 0x1000 - (iVar1 >> 0xd);
  iVar1 = *(int *)(param_1 + 0x24) * iVar5;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xfff;
  }
  iVar6 = 0;
  iVar7 = (*(int *)(param_1 + 0x20) + -0x2000) * iVar5;
  do {
    iVar2 = iVar7;
    if (iVar7 < 0) {
      iVar2 = iVar7 + 0xfff;
    }
    gte_ldVXY0(iVar2 >> 0xc & 0xffffU | (iVar1 >> 0xc) << 0x10);
    iVar7 = iVar7 + iVar5 * 0x400;
    gte_rtps_b();
    iVar2 = gte_stFLAG();
    if (iVar2 < 0) {
      *param_2 = 0xffffffff;
    }
    else {
      uVar4 = gte_stSXY2();
      uVar3 = 0;
      gte_dpcs_b();
      param_2[1] = uVar4;
      if ((short)uVar4 < -0xa0) {
        uVar3 = 1;
      }
      else if (0xa0 < (short)uVar4) {
        uVar3 = 2;
      }
      if ((int)uVar4 >> 0x10 < -0x78) {
        uVar3 = uVar3 | 4;
      }
      else if (0x78 < (int)uVar4 >> 0x10) {
        uVar3 = uVar3 | 8;
      }
      *param_2 = uVar3;
      gte_stRGB2();
    }
    iVar6 = iVar6 + 1;
    param_2 = param_2 + 3;
  } while (iVar6 < 0x10);
  *param_2 = 0xffffffff;
  return;
}



/* 80098850 */
/* upstream candidate. loop / invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_ldRGB, gte_ldVXY0, gte_ldVZ0, gte_ldfcdir, gte_rtv0_b, gte_stIR3, rand */


void resident_draw_slice_mesh_80098850(int param_1)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  uint uVar11;
  uint *puVar12;
  undefined *puVar13;
  MATRIX *r0;
  undefined auStack_40 [24];
  
  puVar13 = auStack_40;
  r0 = (MATRIX *)(param_1 + 0x1c);
  gte_ldfcdir(0,0,0);
  resident_depth_cue_8005e7ec(2000,20000,(int)*(short *)(param_1 + 0x1a),0);
  gte_ReadRotMatrix(r0);
  gte_SetRotMatrix((MATRIX *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x2c));
  gte_ldVXY0(0);
  gte_ldVZ0(0x1000);
  iVar6 = *(int *)(puVar13 + 0x40);
  iVar2 = *(int *)(iVar6 + 0x10);
  gte_rtv0_b();
  *(uint *)r0[1].m[0] = -*(int *)(iVar6 + 8) >> 0xb & 0x3ff;
  *(uint *)(r0[1].m[1] + 1) = -iVar2 >> 0xb & 0x3ff;
  *(uint *)(r0[1].m[0] + 2) = (-*(int *)(iVar6 + 0xc) >> 0xb & 0x7ffU) - 0x14cc;
  gte_stIR3();
  gte_SetRotMatrix(r0);
  gte_ldRGB(0xc05020);
  *(undefined4 *)(puVar13 + 0x10) = 0;
  puVar3 = *(uint **)(*(int *)(puVar13 + 0x40) + 4);
  puVar9 = puVar3 + 2;
  *puVar3 = (uint)puVar9 & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar3[1] = 0xe1000220;
  do {
    iVar2 = -(*(int *)(r0[1].m[2] + 2) >> 10);
    iVar6 = iVar2 + 4;
    *(int *)(puVar13 + 0x14) = iVar2 + 0xd;
    if (iVar6 < 0) {
      iVar6 = 0;
    }
    if (0x10 < *(int *)(puVar13 + 0x14)) {
      *(undefined4 *)(puVar13 + 0x14) = 0x10;
    }
    uVar7 = iVar6 + 1;
    resident_mesh_slice_project_80098714(r0,(int)r0 + (uVar7 & 1) * 0xcc + 0x34);
    if ((int)uVar7 <= *(int *)(puVar13 + 0x14)) {
      do {
        puVar12 = (uint *)((int)r0 + (uVar7 + 1 & 1) * 0xcc + 0x34);
        puVar3 = (uint *)((int)r0 + (uVar7 & 1) * 0xcc + 0x34);
        if (uVar7 == *(uint *)(puVar13 + 0x14)) {
          iVar2 = 0x10;
          puVar1 = puVar12 + 0x30;
          do {
            *puVar1 = 0xffffffff;
            iVar2 = iVar2 + -1;
            puVar1 = puVar1 + -3;
          } while (-1 < iVar2);
        }
        else {
          resident_mesh_slice_project_80098714(r0,puVar12,uVar7);
        }
        iVar2 = 0;
        puVar10 = puVar12 + 1;
        puVar8 = puVar3 + 1;
        puVar1 = puVar9;
        uVar5 = *puVar3;
        do {
          uVar11 = puVar8[2];
          uVar4 = uVar11 & *puVar12;
          puVar9 = puVar1;
          if (((uVar5 != 0xffffffff) && (uVar4 != 0xffffffff)) && ((uVar5 & uVar4) == 0)) {
            puVar9 = puVar1 + 8;
            if ((int)(uVar11 | *puVar12) < 0) {
              puVar9 = puVar1 + 5;
              uVar4 = puVar8[1];
              uVar5 = *puVar8;
              *puVar1 = (uint)puVar9 & 0xffffff | 0x4000000;
              puVar1[1] = uVar4 | 0x52000000;
              puVar1[2] = uVar5;
              if ((int)uVar11 < 0) {
                uVar5 = *puVar10;
                puVar1[3] = puVar10[1];
              }
              else {
                uVar5 = puVar8[3];
                puVar1[3] = puVar8[4];
              }
              puVar1[4] = uVar5;
            }
            else {
              uVar4 = puVar8[4];
              uVar5 = puVar8[3];
              *puVar1 = (uint)puVar9 & 0xffffff | 0x7000000;
              puVar1[1] = uVar4 | 0x5a000000;
              puVar1[2] = uVar5;
              uVar5 = *puVar8;
              puVar1[3] = puVar8[1];
              puVar1[4] = uVar5;
              uVar5 = *puVar10;
              puVar1[5] = puVar10[1];
              puVar1[6] = uVar5;
              rand();
              rand();
              puVar1[7] = 0x55555555;
            }
          }
          iVar2 = iVar2 + 1;
          puVar8 = puVar8 + 3;
          puVar10 = puVar10 + 3;
          puVar12 = puVar12 + 3;
          puVar1 = puVar9;
          uVar5 = uVar11;
        } while (iVar2 < 0x10);
        uVar7 = uVar7 + 1;
      } while ((int)uVar7 <= *(int *)(puVar13 + 0x14));
    }
    iVar6 = *(int *)(puVar13 + 0x10);
    iVar2 = *(int *)(r0[1].m[0] + 2);
    *(int *)(puVar13 + 0x10) = iVar6 + 1;
    *(int *)(r0[1].m[0] + 2) = iVar2 + 0x800;
  } while (iVar6 + 1 < 4);
  *(uint **)(*(int *)(puVar13 + 0x40) + 4) = puVar9;
  return;
}



/* 80098c68 */
/* upstream candidate. invokes trap */


bool resident_ray_plane_clip_80098c68(int param_1,short *param_2,int param_3,int *param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar6 = (int)*param_2;
  iVar4 = (int)param_2[1];
  iVar3 = (int)param_2[2];
  iVar5 = param_3 - iVar2;
  if (iVar4 < 1) {
    if (-1 < iVar4) {
      if (param_3 != iVar2) {
        return false;
      }
      *param_4 = iVar6;
      param_4[2] = iVar3;
      param_4[1] = iVar5;
      goto LAB_80098d48;
    }
    if (iVar2 < param_3) {
      return false;
    }
  }
  else if (param_3 < iVar2) {
    return false;
  }
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar6 * iVar5 == -0x80000000)) {
    trap(0x1800);
  }
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar3 * iVar5 == -0x80000000)) {
    trap(0x1800);
  }
  param_4[1] = iVar5;
  *param_4 = (iVar6 * iVar5) / iVar4;
  param_4[2] = (iVar3 * iVar5) / iVar4;
LAB_80098d48:
  if (iVar6 < 0) {
    bVar1 = *param_4 < iVar6;
  }
  else {
    bVar1 = iVar6 < *param_4;
  }
  if (bVar1) {
    *param_4 = iVar6;
    param_4[1] = iVar4;
  }
  if (iVar3 < 0) {
    bVar1 = param_4[2] < iVar3;
  }
  else {
    bVar1 = iVar3 < param_4[2];
  }
  if (bVar1) {
    param_4[2] = iVar3;
    param_4[1] = iVar4;
  }
  return param_4[1] != iVar4;
}



/* 80098dbc */
/* upstream candidate. loop / invokes gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_nclip, gte_stMAC0 */


void resident_ray_cells_80098dbc(uint *param_1,uint *param_2,int param_3,short *param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  ushort uVar12;
  int iVar13;
  uint uVar14;
  ushort uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint *puVar19;
  int iVar20;
  uint *puVar21;
  int iVar22;
  uint uVar23;
  short local_d0;
  undefined2 local_ce;
  short local_cc;
  uint local_c8;
  uint local_c4;
  uint local_c0;
  uint local_b8 [2];
  uint local_b0;
  uint local_a8 [31];
  undefined4 local_2c;
  
  if (((int)param_1[1] < -3000) && ((int)param_2[1] < -3000)) goto LAB_800993f8;
  local_d0 = *(short *)param_2 - *(short *)param_1;
  local_ce = (undefined2)((uint)*(ushort *)(param_2 + 1) - (uint)*(ushort *)(param_1 + 1));
  local_cc = *(short *)(param_2 + 2) - *(short *)(param_1 + 2);
  if (((int)param_1[1] < -2999) ||
     (-1 < (int)(((uint)*(ushort *)(param_2 + 1) - (uint)*(ushort *)(param_1 + 1)) * 0x10000))) {
    iVar6 = resident_ray_plane_clip_80098c68(param_1,&local_d0,0xfffff448,&local_c8);
    if (iVar6 == 0) {
      local_c8 = *param_1;
      local_c4 = param_1[1];
      local_c0 = param_1[2];
    }
    else {
      local_c8 = local_c8 + *param_1;
      local_c4 = local_c4 + param_1[1];
      local_c0 = local_c0 + param_1[2];
    }
    iVar6 = resident_ray_plane_clip_80098c68(param_1,&local_d0,0,local_b8);
    if (iVar6 != 0) goto LAB_80098f80;
    local_b8[0] = *param_2;
    local_b0 = param_2[2];
  }
  else {
    local_c8 = *param_1;
    local_c4 = param_1[1];
    local_c0 = param_1[2];
    iVar6 = resident_ray_plane_clip_80098c68(param_1,&local_d0,0xfffff448,local_b8);
    if (iVar6 == 0) {
      local_b8[0] = *param_2;
      local_b0 = param_2[2];
    }
    else {
LAB_80098f80:
      local_b8[0] = local_b8[0] + *param_1;
      local_b0 = local_b0 + param_1[2];
    }
  }
  iVar16 = (local_b8[0] & 0xffff) - (local_c8 & 0xffff);
  iVar20 = iVar16 * 0x10000 >> 0x10;
  iVar6 = iVar20;
  if (iVar20 < 0) {
    iVar6 = -iVar20;
  }
  iVar13 = (local_b0 & 0xffff) - (local_c0 & 0xffff);
  uVar15 = (ushort)iVar16;
  uVar12 = (ushort)iVar13;
  uVar18 = local_c8 & 0x7ff;
  uVar9 = local_c0 & 0x7ff;
  if (iVar6 < 0) {
    iVar6 = iVar6 + 0x7ff;
  }
  iVar16 = iVar13 * 0x10000 >> 0x10;
  if (iVar16 < 0) {
    iVar16 = -iVar16;
  }
  iVar13 = (iVar6 >> 0xb) + 2;
  if (iVar16 < 0) {
    iVar16 = iVar16 + 0x7ff;
  }
  iVar22 = (iVar16 >> 0xb) + 2;
  if (iVar20 < 0) {
    iVar20 = (int)(short)(uVar15 & 0xf800);
LAB_80099068:
    iVar13 = (iVar6 >> 0xb) + 1;
  }
  else {
    iVar20 = -0x800;
    if (uVar18 != 0) {
      iVar20 = 0;
      goto LAB_80099068;
    }
  }
  if ((short)uVar12 < 0) {
    uVar23 = (uint)(short)(uVar12 & 0xf800);
LAB_80099094:
    iVar22 = (iVar16 >> 0xb) + 1;
  }
  else {
    uVar23 = 0xfffff800;
    if (uVar9 != 0) {
      uVar23 = 0;
      goto LAB_80099094;
    }
  }
  iVar6 = 0x1f;
  puVar7 = &local_2c;
  do {
    *puVar7 = 0;
    iVar6 = iVar6 + -1;
    puVar7 = puVar7 + -1;
  } while (-1 < iVar6);
  gte_ldSXY0(uVar9 | uVar18 << 0x10);
  gte_ldSXY1(uVar9 + (int)(short)uVar12 & 0xffff | (uVar18 + (int)(short)uVar15) * 0x10000);
  iVar6 = 0;
  if (-1 < iVar22 + 1) {
    uVar9 = uVar23;
    do {
      uVar18 = 0x7fff;
      if (((int)uVar9 < 0x8000) && (uVar18 = 0x8000, -0x8001 < (int)uVar9)) {
        uVar18 = uVar9 & 0xffff;
      }
      iVar16 = 0;
      if (-1 < iVar13 + 1) {
        iVar11 = iVar6;
        iVar17 = iVar20;
        do {
          uVar10 = 0x7fff0000;
          if ((iVar17 < 0x8000) && (uVar10 = 0x80000000, -0x8001 < iVar17)) {
            uVar10 = iVar17 << 0x10;
          }
          gte_ldSXY2(uVar18 | uVar10);
          gte_nclip();
          iVar8 = gte_stMAC0();
          if (iVar8 < 1) {
            if (iVar8 < 0) {
              *(undefined *)(param_3 + iVar11) = 0xff;
            }
            else {
              *(undefined *)(param_3 + iVar11) = 0;
            }
          }
          else {
            *(undefined *)(param_3 + iVar11) = 1;
          }
          iVar17 = iVar17 + 0x800;
          iVar16 = iVar16 + 1;
          iVar11 = iVar11 + 0x20;
        } while (iVar16 <= iVar13 + 1);
      }
      iVar6 = iVar6 + 1;
      uVar9 = uVar9 + 0x800;
    } while (iVar6 <= iVar22 + 1);
  }
  iVar6 = 0;
  if (-1 < iVar22) {
    puVar21 = local_a8;
    do {
      uVar9 = 0;
      if (-1 < iVar13) {
        iVar11 = 0x20;
        iVar17 = 1;
        iVar16 = iVar6;
        do {
          bVar1 = *(byte *)(param_3 + iVar16);
          bVar2 = *(byte *)(param_3 + iVar6 + iVar17);
          if (bVar1 == bVar2) {
            bVar3 = *(byte *)(param_3 + iVar6 + iVar11);
            if (bVar1 != bVar3) goto LAB_80099244;
            bVar4 = *(byte *)(param_3 + iVar6 + iVar11 + 1);
            if ((bVar1 != bVar4) || ((bVar4 & bVar3 & bVar1 & bVar2) == 0)) goto LAB_80099244;
          }
          else {
LAB_80099244:
            *puVar21 = *puVar21 | 1 << (uVar9 & 0x1f);
          }
          iVar11 = iVar11 + 0x20;
          iVar17 = iVar17 + 0x20;
          uVar9 = uVar9 + 1;
          iVar16 = iVar16 + 0x20;
        } while ((int)uVar9 <= iVar13);
      }
      iVar6 = iVar6 + 1;
      puVar21 = puVar21 + 1;
    } while (iVar6 <= iVar22);
  }
  iVar6 = 0;
  uVar9 = param_1[1];
  if (-1 < iVar22) {
    puVar21 = local_a8;
    do {
      uVar18 = 0;
      if (-1 < iVar13) {
        puVar19 = (uint *)(param_4 + 4);
        iVar16 = iVar20;
        do {
          if ((*puVar21 & 1 << (uVar18 & 0x1f)) != 0) {
            iVar11 = iVar16;
            if (iVar16 < 0) {
              iVar11 = iVar16 + 0x7ff;
            }
            uVar14 = ((int)local_c8 >> 0xb) + 0x80 + (iVar11 >> 0xb);
            uVar10 = uVar23;
            if ((int)uVar23 < 0) {
              uVar10 = uVar23 + 0x7ff;
            }
            uVar10 = ((int)local_c0 >> 0xb) + 0x80 + ((int)uVar10 >> 0xb);
            if ((int)(uVar14 * 0x10000) < 0) {
              uVar14 = uVar14 & 7;
            }
            if ((int)(uVar10 * 0x10000) < 0) {
              uVar10 = uVar10 & 7;
            }
            if (0xff < (short)uVar14) {
              uVar14 = uVar14 & 7 | 0xf8;
            }
            if (0xff < (short)uVar10) {
              uVar10 = uVar10 & 7 | 0xf8;
            }
            uVar10 = (int)*(short *)(((int)(uVar10 << 0x10) >> 7) +
                                    ((int)(uVar14 << 0x10) >> 0xf) + param_5) & 0x1ff;
            if (uVar10 != 0) {
              *param_4 = (((short)iVar16 - ((ushort)local_c8 & 0x7ff)) + (ushort)local_c8 + 0x400) -
                         *(short *)param_1;
              sVar5 = *(short *)(param_1 + 2);
              param_4 = param_4 + 6;
              *(short *)((int)puVar19 + -6) = -(short)uVar9;
              *puVar19 = uVar10;
              *(ushort *)(puVar19 + -1) =
                   (((short)uVar23 - ((ushort)local_c0 & 0x7ff)) + (ushort)local_c0 + 0x400) - sVar5
              ;
              puVar19 = puVar19 + 3;
            }
          }
          uVar18 = uVar18 + 1;
          iVar16 = iVar16 + 0x800;
        } while ((int)uVar18 <= iVar13);
      }
      uVar23 = uVar23 + 0x800;
      iVar6 = iVar6 + 1;
      puVar21 = puVar21 + 1;
    } while (iVar6 <= iVar22);
  }
LAB_800993f8:
  *(undefined4 *)(param_4 + 4) = 0x200000;
  return;
}



/* 80099428 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldclmv, gte_rtir, gte_stclmv, trap */


void resident_ray_matrix_80099428(MATRIX *param_1,short *param_2)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  int iVar4;
  MATRIX *r0;
  MATRIX *r0_00;
  MATRIX *r0_01;
  MATRIX *r0_02;
  MATRIX *r0_03;
  undefined *puVar5;
  undefined auStack_40 [16];
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  short local_26;
  undefined2 local_24;
  short local_22;
  undefined2 local_20;
  
  puVar5 = auStack_40;
  uVar3 = 0x1000;
  param_1->m[0][0] = 0x1000;
  param_1->m[0][1] = 0;
  param_1->m[0][2] = 0;
  param_1->m[1][0] = 0;
  param_1->m[1][1] = 0x1000;
  param_1->m[1][2] = 0;
  param_1->m[2][0] = 0;
  param_1->m[2][1] = 0;
  param_1->m[2][2] = 0x1000;
  iVar4 = resident_length3_80083f40((int)*param_2,0,(int)param_2[2]);
  local_22 = param_2[1];
  local_30 = 0x1000;
  local_2e = 0;
  local_2c = 0;
  local_2a = 0;
  local_24 = 0;
  local_28 = (undefined2)iVar4;
  local_26 = -local_22;
  local_20 = local_28;
  gte_SetRotMatrix(param_1);
  r0_03 = (MATRIX *)(puVar5 + 0x10);
  gte_ldclmv(r0_03);
  gte_rtir();
  gte_stclmv(param_1);
  r0_02 = (MATRIX *)(puVar5 + 0x12);
  gte_ldclmv(r0_02);
  gte_rtir();
  r0_01 = (MATRIX *)(param_1->m[0] + 1);
  gte_stclmv(r0_01);
  r0_00 = (MATRIX *)(puVar5 + 0x14);
  gte_ldclmv(r0_00);
  gte_rtir();
  r0 = (MATRIX *)(param_1->m[0] + 2);
  gte_stclmv(r0);
  if (iVar4 != 0) {
    sVar1 = *param_2;
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && ((int)sVar1 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = param_2[2];
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && ((int)sVar2 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    *(undefined2 *)(puVar5 + 0x10) = uVar3;
    *(undefined2 *)(puVar5 + 0x12) = 0;
    *(undefined2 *)(puVar5 + 0x14) = 0;
    *(undefined2 *)(puVar5 + 0x16) = 0;
    *(undefined2 *)(puVar5 + 0x18) = uVar3;
    *(undefined2 *)(puVar5 + 0x1a) = 0;
    *(undefined2 *)(puVar5 + 0x1c) = 0;
    *(undefined2 *)(puVar5 + 0x1e) = 0;
    *(undefined2 *)(puVar5 + 0x20) = uVar3;
    sVar1 = (short)(((int)sVar1 << 0xc) / iVar4);
    *(short *)(puVar5 + 0x14) = -sVar1;
    *(short *)(puVar5 + 0x1c) = sVar1;
    uVar3 = (undefined2)(((int)sVar2 << 0xc) / iVar4);
    *(undefined2 *)(puVar5 + 0x10) = uVar3;
    *(undefined2 *)(puVar5 + 0x20) = uVar3;
    gte_SetRotMatrix(param_1);
    gte_ldclmv(r0_03);
    gte_rtir();
    gte_stclmv(param_1);
    gte_ldclmv(r0_02);
    gte_rtir();
    gte_stclmv(r0_01);
    gte_ldclmv(r0_00);
    gte_rtir();
    gte_stclmv(r0);
  }
  return;
}



/* 80099750 */
/* upstream candidate. loop / invokes gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_rtv0_b, gte_rtv1_b, gte_rtv2_b, gte_stsv */


void resident_tile_transform_80099750(int *param_1,short *param_2,SVECTOR *param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar3 = param_1 + 1;
  iVar6 = (int)*param_2;
  iVar7 = *param_1;
  iVar5 = (int)param_2[1];
  iVar4 = (int)param_2[2];
  gte_ldVXY0(*(short *)piVar3 + iVar6 & 0xffffU | (*(short *)((int)param_1 + 6) + iVar5) * 0x10000);
  gte_ldVZ0(*(short *)(param_1 + 4) + iVar4);
  piVar1 = param_1 + 4;
  do {
    gte_rtv0_b();
    gte_ldVXY1(*(short *)(piVar1 + -2) + iVar6 & 0xffffU |
               (*(short *)((int)piVar1 + -6) + iVar5) * 0x10000);
    gte_ldVZ1(*(short *)((int)piVar1 + 2) + iVar4);
    gte_stsv(param_3);
    param_3 = param_3 + 1;
    gte_rtv1_b();
    gte_ldVXY2(*(short *)(piVar1 + -1) + iVar6 & 0xffffU |
               (*(short *)((int)piVar1 + -2) + iVar5) * 0x10000);
    gte_ldVZ2(*(short *)(piVar1 + 1) + iVar4);
    gte_stsv(param_3);
    param_3 = param_3 + 1;
    gte_rtv2_b();
    piVar2 = piVar1 + 5;
    piVar3 = piVar3 + 5;
    iVar7 = iVar7 + -3;
    gte_ldVXY0(*(short *)piVar3 + iVar6 & 0xffffU | (*(short *)((int)piVar1 + 10) + iVar5) * 0x10000
              );
    gte_ldVZ0(*(short *)piVar2 + iVar4);
    gte_stsv(param_3);
    param_3 = param_3 + 1;
    piVar1 = piVar2;
  } while (0 < iVar7);
  return;
}



/* 80099894 */
/* upstream candidate. loop / invokes VectorNormalSS, gte_SetRotMatrix, gte_SetTransMatrix, gte_ldL11L12, gte_ldL13L21, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldVXY0, gte_ldVZ0, gte_ldclmv, gte_ldlv0, gte_ldv0, gte_ll_b, gte_nclip, gte_nclip_b, gte_rt, gte_rtir, gte_rtv0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3, gte_stMAC0, gte_stMAC1, gte_stclmv, gte_stlvnl */


int resident_ray_hit_tiles_80099894(short *param_1,int *param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  short sVar1;
  long lVar2;
  int iVar3;
  MATRIX *pMVar4;
  VECTOR *r0;
  int iVar5;
  MATRIX *r0_00;
  int *piVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  short *psVar10;
  SVECTOR *pSVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  MATRIX *r0_01;
  int iVar15;
  short *unaff_s1;
  int iVar16;
  int iVar17;
  uint unaff_s5;
  SVECTOR *unaff_s6;
  int iVar18;
  int iVar19;
  undefined *puVar20;
  undefined auStack_88 [16];
  SVECTOR local_78;
  MATRIX MStack_70;
  undefined2 local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_42;
  undefined2 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  puVar20 = auStack_88;
  local_78.vx = *param_1;
  iVar16 = 0x7fffffff;
  local_78.vy = param_1[2];
  local_78.vz = param_1[4];
  lVar2 = VectorNormalSS(&local_78,&local_78);
  iVar3 = resident_isqrt_80083d88(lVar2);
  r0_01 = &MStack_70;
  resident_ray_matrix_80099428(r0_01,&local_78);
  MStack_70.t[2] = 0;
  MStack_70.t[1] = 0;
  MStack_70.t[0] = 0;
  local_50 = 0x1000;
  local_4e = 0;
  local_4c = 0;
  local_4a = 0;
  local_48 = 0x1000;
  local_46 = 0;
  local_44 = 0;
  local_42 = 0;
  local_40 = 0x1000;
  local_34 = 0;
  local_38 = 0;
  local_3c = 0;
  gte_SetRotMatrix(r0_01);
  r0_00 = (MATRIX *)(puVar20 + 0x38);
  gte_ldclmv(r0_00);
  gte_rtir();
  gte_stclmv(r0_00);
  pMVar4 = (MATRIX *)(puVar20 + 0x3a);
  gte_ldclmv(pMVar4);
  gte_rtir();
  gte_stclmv(pMVar4);
  pMVar4 = (MATRIX *)(puVar20 + 0x3c);
  gte_ldclmv(pMVar4);
  gte_rtir();
  gte_stclmv(pMVar4);
  gte_SetTransMatrix(r0_01);
  r0 = (VECTOR *)(puVar20 + 0x4c);
  gte_ldlv0(r0);
  gte_rt();
  gte_stlvnl(r0);
  gte_SetRotMatrix(r0_00);
  gte_SetTransMatrix(r0_00);
  gte_ldSXY2(0);
  uVar7 = *(uint *)(param_5 + 8);
  if ((~uVar7 & 0x200000) != 0) {
    iVar15 = *(int *)(puVar20 + 0x90);
    do {
      iVar5 = *(int *)((uVar7 & 0x1ff) * 4 + *(int *)(puVar20 + 0x94));
      *(int *)(puVar20 + 0x58) = iVar5;
      resident_tile_transform_80099750(*(undefined4 *)(iVar5 + 4),param_5,*(undefined4 *)(puVar20 + 0x90));
      iVar5 = 0;
      iVar17 = *(int *)(puVar20 + 0x58);
      piVar6 = *(int **)(iVar17 + 0x10);
      iVar18 = *(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x25c);
      iVar19 = *piVar6;
      puVar12 = (uint *)(piVar6 + 1);
      if (0 < iVar19) {
        piVar6 = piVar6 + 2;
        do {
          pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)piVar6);
          gte_ldv0(pSVar11);
          uVar7 = *puVar12;
          if ((uVar7 & 0x200) == 0) {
            gte_rtv0_b();
            uVar9 = piVar6[3];
            psVar10 = (short *)(iVar15 + (uVar9 & 0xff) * 8);
            uVar13 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar17 = gte_stIR3();
            gte_ldVZ0(iVar17);
            gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
            if (iVar17 < 0) {
              gte_ldL11L12(-(int)*psVar10 & 0xffffU | psVar10[1] * -0x10000);
              gte_ldL13L21(-(int)psVar10[2]);
              unaff_s1 = (short *)(iVar15 + (uVar9 >> 8 & 0xff) * 8);
              gte_ll_b();
              iVar8 = iVar15 + (uVar9 >> 0x10 & 0xff) * 8;
              gte_ldSXY0(psVar10);
              gte_ldSXY1(unaff_s1);
              iVar14 = gte_stMAC1();
              iVar17 = (iVar14 * -0x1000) / iVar17;
              if ((uVar7 & 0x100) == 0) {
                gte_nclip_b();
                iVar14 = gte_stMAC0();
                gte_ldSXY0(iVar15 + (uVar9 >> 0x18) * 8);
                gte_nclip();
                if (-1 < iVar14) {
                  iVar14 = gte_stMAC0();
                  gte_ldSXY1(iVar8);
                  gte_nclip();
                  if (iVar14 < 1) {
                    iVar14 = gte_stMAC0();
                    gte_ldSXY0(psVar10);
                    gte_nclip();
                    if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) goto LAB_80099f30;
                  }
                }
              }
              else {
                gte_nclip_b();
                iVar14 = gte_stMAC0();
                gte_ldSXY0(iVar8);
                gte_nclip();
                if (-1 < iVar14) {
                  iVar14 = gte_stMAC0();
                  gte_ldSXY1(psVar10);
                  gte_nclip();
                  if ((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) {
LAB_80099f30:
                    uVar7 = *puVar12;
                    pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)piVar6);
                    goto LAB_80099f40;
                  }
                }
              }
            }
          }
          else {
            gte_rtv0_b();
            uVar9 = piVar6[3];
            psVar10 = (short *)(iVar15 + (uVar9 & 0xff) * 8);
            uVar13 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar17 = gte_stIR3();
            gte_ldVZ0(iVar17);
            gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
            if (iVar17 < 0) {
              gte_ldL11L12(-(int)*psVar10 & 0xffffU | psVar10[1] * -0x10000);
              gte_ldL13L21(-(int)psVar10[2]);
              unaff_s1 = (short *)(iVar15 + (uVar9 >> 8 & 0xff) * 8);
              gte_ll_b();
              gte_ldSXY0(psVar10);
              gte_ldSXY1(unaff_s1);
              iVar14 = gte_stMAC1();
              iVar17 = (iVar14 * -0x1000) / iVar17;
              gte_nclip_b();
              iVar14 = gte_stMAC0();
              gte_ldSXY0(iVar15 + (uVar9 >> 0xd & 0x7f8));
              gte_nclip();
              if (-1 < iVar14) {
                iVar14 = gte_stMAC0();
                gte_ldSXY1(psVar10);
                gte_nclip();
                if ((((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) && (-1 < iVar17)) &&
                   ((iVar17 <= iVar3 && (iVar17 < iVar16)))) {
                  iVar16 = iVar17;
                  unaff_s5 = uVar7;
                  unaff_s6 = pSVar11;
                }
              }
            }
            pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)((int)piVar6 + 2));
            gte_ldv0(pSVar11);
            gte_rtv0();
            uVar7 = piVar6[3];
            uVar9 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar17 = gte_stIR3();
            gte_ldVZ0(iVar17);
            gte_ldVXY0(uVar9 & 0xffff | iVar14 << 0x10);
            if (iVar17 < 0) {
              gte_ldL11L12(-(int)*unaff_s1 & 0xffffU | unaff_s1[1] * -0x10000);
              gte_ldL13L21(-(int)unaff_s1[2]);
              unaff_s1 = (short *)(iVar15 + (uVar7 >> 8 & 0xff) * 8);
              gte_ll_b();
              gte_ldSXY0(unaff_s1);
              gte_ldSXY1(iVar15 + (uVar7 >> 0x10 & 0xff) * 8);
              iVar14 = gte_stMAC1();
              iVar17 = (iVar14 * -0x1000) / iVar17;
              gte_nclip_b();
              iVar14 = gte_stMAC0();
              gte_ldSXY0(iVar15 + (uVar7 >> 0x18) * 8);
              gte_nclip();
              if (iVar14 < 1) {
                iVar14 = gte_stMAC0();
                gte_ldSXY1(unaff_s1);
                gte_nclip();
                if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) {
                  uVar7 = *puVar12;
LAB_80099f40:
                  if (((-1 < iVar17) && (iVar17 <= iVar3)) && (iVar17 < iVar16)) {
                    iVar16 = iVar17;
                    unaff_s5 = uVar7;
                    unaff_s6 = pSVar11;
                  }
                }
              }
            }
          }
          iVar5 = iVar5 + 1;
          piVar6 = piVar6 + 0xc;
          puVar12 = puVar12 + 0xc;
        } while (iVar5 < iVar19);
        iVar17 = *(int *)(puVar20 + 0x58);
      }
      piVar6 = *(int **)(iVar17 + 0xc);
      iVar5 = 0;
      iVar17 = *piVar6;
      puVar12 = (uint *)(piVar6 + 1);
      if (0 < iVar17) {
        piVar6 = piVar6 + 2;
        do {
          pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)piVar6);
          gte_ldv0(pSVar11);
          uVar7 = *puVar12;
          if ((uVar7 & 0x200) == 0) {
            gte_rtv0_b();
            uVar9 = piVar6[3];
            psVar10 = (short *)(iVar15 + (uVar9 & 0xff) * 8);
            uVar13 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar19 = gte_stIR3();
            gte_ldVZ0(iVar19);
            gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
            if (iVar19 < 0) {
              gte_ldL11L12(-(int)*psVar10 & 0xffffU | psVar10[1] * -0x10000);
              gte_ldL13L21(-(int)psVar10[2]);
              gte_ll_b();
              unaff_s1 = (short *)(iVar15 + (uVar9 >> 8 & 0xff) * 8);
              iVar8 = iVar15 + (uVar9 >> 0x10 & 0xff) * 8;
              gte_ldSXY0(psVar10);
              gte_ldSXY1(unaff_s1);
              iVar14 = gte_stMAC1();
              iVar19 = (iVar14 * -0x1000) / iVar19;
              if ((uVar7 & 0x100) == 0) {
                gte_nclip_b();
                iVar14 = gte_stMAC0();
                gte_ldSXY0(iVar15 + (uVar9 >> 0x18) * 8);
                gte_nclip();
                if (-1 < iVar14) {
                  iVar14 = gte_stMAC0();
                  gte_ldSXY1(iVar8);
                  gte_nclip();
                  if (iVar14 < 1) {
                    iVar14 = gte_stMAC0();
                    gte_ldSXY0(psVar10);
                    gte_nclip();
                    if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) goto LAB_8009a384;
                  }
                }
              }
              else {
                gte_nclip_b();
                iVar14 = gte_stMAC0();
                gte_ldSXY0(iVar8);
                gte_nclip();
                if (-1 < iVar14) {
                  iVar14 = gte_stMAC0();
                  gte_ldSXY1(psVar10);
                  gte_nclip();
                  if ((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) {
LAB_8009a384:
                    uVar7 = *puVar12;
                    pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)piVar6);
                    goto LAB_8009a394;
                  }
                }
              }
            }
          }
          else {
            gte_rtv0_b();
            uVar9 = piVar6[3];
            psVar10 = (short *)(iVar15 + (uVar9 & 0xff) * 8);
            uVar13 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar19 = gte_stIR3();
            gte_ldVZ0(iVar19);
            gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
            if (iVar19 < 0) {
              gte_ldL11L12(-(int)*psVar10 & 0xffffU | psVar10[1] * -0x10000);
              gte_ldL13L21(-(int)psVar10[2]);
              unaff_s1 = (short *)(iVar15 + (uVar9 >> 8 & 0xff) * 8);
              gte_ll_b();
              gte_ldSXY0(psVar10);
              gte_ldSXY1(unaff_s1);
              iVar14 = gte_stMAC1();
              iVar19 = (iVar14 * -0x1000) / iVar19;
              gte_nclip_b();
              iVar14 = gte_stMAC0();
              gte_ldSXY0(iVar15 + (uVar9 >> 0xd & 0x7f8));
              gte_nclip();
              if (-1 < iVar14) {
                iVar14 = gte_stMAC0();
                gte_ldSXY1(psVar10);
                gte_nclip();
                if ((((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) && (-1 < iVar19)) &&
                   ((iVar19 <= iVar3 && (iVar19 < iVar16)))) {
                  iVar16 = iVar19;
                  unaff_s5 = uVar7;
                  unaff_s6 = pSVar11;
                }
              }
            }
            pSVar11 = (SVECTOR *)(iVar18 + (uint)*(ushort *)((int)piVar6 + 2));
            gte_ldv0(pSVar11);
            gte_rtv0();
            uVar7 = piVar6[3];
            uVar9 = gte_stIR1();
            iVar14 = gte_stIR2();
            iVar19 = gte_stIR3();
            gte_ldVZ0(iVar19);
            gte_ldVXY0(uVar9 & 0xffff | iVar14 << 0x10);
            if (iVar19 < 0) {
              gte_ldL11L12(-(int)*unaff_s1 & 0xffffU | unaff_s1[1] * -0x10000);
              gte_ldL13L21(-(int)unaff_s1[2]);
              unaff_s1 = (short *)(iVar15 + (uVar7 >> 8 & 0xff) * 8);
              gte_ll_b();
              gte_ldSXY0(unaff_s1);
              gte_ldSXY1(iVar15 + (uVar7 >> 0x10 & 0xff) * 8);
              iVar14 = gte_stMAC1();
              iVar19 = (iVar14 * -0x1000) / iVar19;
              gte_nclip_b();
              iVar14 = gte_stMAC0();
              gte_ldSXY0(iVar15 + (uVar7 >> 0x18) * 8);
              gte_nclip();
              if (iVar14 < 1) {
                iVar14 = gte_stMAC0();
                gte_ldSXY1(unaff_s1);
                gte_nclip();
                if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) {
                  uVar7 = *puVar12;
LAB_8009a394:
                  if (((-1 < iVar19) && (iVar19 <= iVar3)) && (iVar19 < iVar16)) {
                    iVar16 = iVar19;
                    unaff_s5 = uVar7;
                    unaff_s6 = pSVar11;
                  }
                }
              }
            }
          }
          iVar5 = iVar5 + 1;
          piVar6 = piVar6 + 9;
          puVar12 = puVar12 + 9;
        } while (iVar5 < iVar17);
      }
      uVar7 = *(uint *)(param_5 + 0x14);
      param_5 = param_5 + 0xc;
    } while ((~uVar7 & 0x200000) != 0);
  }
  if (iVar16 < 0x8000) {
    *param_2 = *(short *)(puVar20 + 0x10) * iVar16;
    param_2[1] = *(short *)(puVar20 + 0x12) * iVar16;
    sVar1 = *(short *)(puVar20 + 0x14);
    *(SVECTOR **)((int)register0x00000070 + 0x54c) = unaff_s6;
    *(uint *)((int)register0x00000070 + 0x550) = unaff_s5;
    param_2[2] = sVar1 * iVar16;
  }
  else {
    param_2[2] = 0;
    param_2[1] = 0;
    *param_2 = 0;
    *(undefined4 *)((int)register0x00000070 + 0x54c) = 0;
  }
  return iVar16;
}



/* 8009a484 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_raycast_tile_8009a484(int *param_1,int *param_2,int *param_3,undefined4 param_4,int param_5)

{
  undefined4 uVar1;
  int iVar2;
  short local_38;
  undefined2 local_36;
  short local_34;
  int local_30;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  
  if (param_5 == 0) {
    *param_3 = *param_1;
    param_3[1] = param_1[1];
    iVar2 = param_1[2];
    uVar1 = 0x7fffffff;
  }
  else {
    local_38 = 0x400 - ((ushort)(*param_1 >> 0xc) & 0x7ff);
    local_34 = 0x400 - ((ushort)(param_1[2] >> 0xc) & 0x7ff);
    local_30 = param_5;
    local_36 = (undefined2)(-param_1[1] >> 0xc);
    local_24 = 0x200000;
    local_20 = *param_2 - *param_1 >> 0xc;
    local_1c = param_2[1] - param_1[1] >> 0xc;
    local_18 = param_2[2] - param_1[2] >> 0xc;
    uVar1 = resident_ray_hit_tiles_80099894(&local_20,param_3,param_4,*(undefined4 *)(iGp000002e0 + 0x24c),&local_38);
    *param_3 = *param_3 + *param_1;
    param_3[1] = param_3[1] + param_1[1];
    iVar2 = param_3[2] + param_1[2];
  }
  param_3[2] = iVar2;
  return uVar1;
}



/* 8009a5d0 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_ray_cell_8009a5d0(int *param_1,int *param_2,int *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int local_58;
  int local_54;
  int local_50;
  int local_48;
  int local_44;
  int local_40;
  int local_38;
  int local_34;
  int local_30;
  short local_28;
  undefined2 local_26;
  short local_24;
  uint local_20;
  undefined4 local_14;
  
  uVar4 = (*param_1 >> 0x17) + 0x80;
  local_48 = *param_1 >> 0xc;
  local_44 = param_1[1] >> 0xc;
  local_40 = param_1[2] >> 0xc;
  uVar2 = (param_1[2] >> 0x17) + 0x80;
  local_38 = *param_2 >> 0xc;
  local_34 = param_2[1] >> 0xc;
  local_30 = param_2[2] >> 0xc;
  if ((int)uVar4 < 0) {
    uVar4 = uVar4 & 7;
  }
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 & 7;
  }
  if (0xff < (short)uVar4) {
    uVar4 = uVar4 & 7 | 0xf8;
  }
  if (0xff < (short)uVar2) {
    uVar2 = uVar2 & 7 | 0xf8;
  }
  local_20 = (int)*(short *)(((int)(uVar2 << 0x10) >> 7) +
                            ((int)(uVar4 << 0x10) >> 0xf) + *(int *)(iGp000002e0 + 0x248)) & 0x1ff;
  if (local_20 == 0) {
    *param_3 = *param_1;
    param_3[1] = param_1[1];
    iVar3 = param_1[2];
    uVar1 = 0x7fffffff;
  }
  else {
    local_28 = 0x400 - ((ushort)(*param_1 >> 0xc) & 0x7ff);
    local_24 = 0x400 - ((ushort)(param_1[2] >> 0xc) & 0x7ff);
    local_26 = (undefined2)(-param_1[1] >> 0xc);
    local_14 = 0x200000;
    local_58 = *param_2 - *param_1 >> 0xc;
    local_54 = param_2[1] - param_1[1] >> 0xc;
    local_50 = param_2[2] - param_1[2] >> 0xc;
    uVar1 = resident_ray_hit_tiles_80099894(&local_58,param_3,param_4,*(undefined4 *)(iGp000002e0 + 0x24c),&local_28);
    *param_3 = *param_3 + *param_1;
    param_3[1] = param_3[1] + param_1[1];
    iVar3 = param_3[2] + param_1[2];
  }
  param_3[2] = iVar3;
  return uVar1;
}



/* 8009a800 */
/* upstream candidate. Purpose unresolved */


void resident_terrain_raycast_8009a800(int *param_1,int *param_2,int *param_3,undefined4 param_4)

{
  int iVar1;
  undefined auStack_278 [576];
  int local_38;
  int local_34;
  int local_30;
  int local_28;
  int local_24;
  int local_20;
  
  iVar1 = iGp000002e0;
  local_38 = *param_1 >> 0xc;
  local_34 = param_1[1] >> 0xc;
  local_30 = param_1[2] >> 0xc;
  local_28 = *param_2 >> 0xc;
  local_24 = param_2[1] >> 0xc;
  local_20 = param_2[2] >> 0xc;
  resident_ray_cells_80098dbc(&local_38,&local_28,param_4,auStack_278,*(undefined4 *)(iGp000002e0 + 0x248));
  local_28 = local_28 - local_38;
  local_24 = local_24 - local_34;
  local_20 = local_20 - local_30;
  resident_ray_hit_tiles_80099894(&local_28,param_3,param_4,*(undefined4 *)(iVar1 + 0x24c),auStack_278);
  *param_3 = *param_3 + *param_1;
  param_3[1] = param_3[1] + param_1[1];
  param_3[2] = param_3[2] + param_1[2];
  return;
}



/* 8009a944 */
/* upstream candidate. loop / invokes VectorNormalSS, gte_SetRotMatrix, gte_SetTransMatrix, gte_ldL11L12, gte_ldL13L21, gte_ldSXY0, gte_ldSXY1, gte_ldSXY2, gte_ldVXY0, gte_ldVZ0, gte_ldclmv, gte_ldlv0, gte_ldv0, gte_ll_b, gte_nclip, gte_nclip_b, gte_rt, gte_rtir, gte_rtv0, gte_rtv0_b, gte_stIR1, gte_stIR2, gte_stIR3, gte_stMAC0, gte_stMAC1, gte_stclmv, gte_stlvnl */


int resident_model_hit_tiles_8009a944(short *param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5
                ,undefined4 param_6)

{
  short sVar1;
  long lVar2;
  int iVar3;
  MATRIX *pMVar4;
  VECTOR *r0;
  MATRIX *r0_00;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  short *psVar9;
  uint uVar10;
  SVECTOR *pSVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  MATRIX *r0_01;
  int iVar16;
  int iVar17;
  short *unaff_s4;
  int iVar18;
  uint unaff_s7;
  undefined4 *puVar19;
  undefined *puVar20;
  SVECTOR *unaff_s8;
  undefined auStack_80 [16];
  SVECTOR local_70;
  MATRIX MStack_68;
  undefined2 local_48;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_42;
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  puVar20 = auStack_80;
  local_70.vx = *param_1;
  iVar18 = 0x7fffffff;
  local_70.vy = param_1[2];
  local_70.vz = param_1[4];
  lVar2 = VectorNormalSS(&local_70,&local_70);
  iVar3 = resident_isqrt_80083d88(lVar2);
  r0_01 = &MStack_68;
  resident_ray_matrix_80099428(r0_01,&local_70);
  MStack_68.t[2] = 0;
  MStack_68.t[1] = 0;
  MStack_68.t[0] = 0;
  local_48 = 0x1000;
  local_46 = 0;
  local_44 = 0;
  local_42 = 0;
  local_40 = 0x1000;
  local_3e = 0;
  local_3c = 0;
  local_3a = 0;
  local_38 = 0x1000;
  local_2c = 0;
  local_30 = 0;
  local_34 = 0;
  gte_SetRotMatrix(r0_01);
  r0_00 = (MATRIX *)(puVar20 + 0x38);
  gte_ldclmv(r0_00);
  gte_rtir();
  gte_stclmv(r0_00);
  pMVar4 = (MATRIX *)(puVar20 + 0x3a);
  gte_ldclmv(pMVar4);
  gte_rtir();
  gte_stclmv(pMVar4);
  pMVar4 = (MATRIX *)(puVar20 + 0x3c);
  gte_ldclmv(pMVar4);
  gte_rtir();
  gte_stclmv(pMVar4);
  gte_SetTransMatrix(r0_01);
  r0 = (VECTOR *)(puVar20 + 0x4c);
  gte_ldlv0(r0);
  gte_rt();
  gte_stlvnl(r0);
  gte_SetRotMatrix(r0_00);
  gte_SetTransMatrix(r0_00);
  gte_ldSXY2(0);
  resident_tile_transform_80099750(param_5,param_6,param_3);
  iVar15 = 0;
  piVar5 = *(int **)(*(int *)(puVar20 + 0x8c) + 0x10);
  iVar16 = *(int *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x25c);
  iVar17 = *piVar5;
  puVar12 = (uint *)(piVar5 + 1);
  if (0 < iVar17) {
    piVar5 = piVar5 + 2;
    do {
      pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)piVar5);
      gte_ldv0(pSVar11);
      uVar10 = *puVar12;
      if ((uVar10 & 0x200) == 0) {
        gte_rtv0_b();
        uVar7 = piVar5[3];
        psVar9 = (short *)(param_3 + (uVar7 & 0xff) * 8);
        uVar13 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*psVar9 & 0xffffU | psVar9[1] * -0x10000);
          gte_ldL13L21(-(int)psVar9[2]);
          unaff_s4 = (short *)(param_3 + (uVar7 >> 8 & 0xff) * 8);
          gte_ll_b();
          iVar6 = param_3 + (uVar7 >> 0x10 & 0xff) * 8;
          gte_ldSXY0(psVar9);
          gte_ldSXY1(unaff_s4);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          if ((uVar10 & 0x100) == 0) {
            gte_nclip_b();
            iVar14 = gte_stMAC0();
            gte_ldSXY0(param_3 + (uVar7 >> 0x18) * 8);
            gte_nclip();
            if (-1 < iVar14) {
              iVar14 = gte_stMAC0();
              gte_ldSXY1(iVar6);
              gte_nclip();
              if (iVar14 < 1) {
                iVar14 = gte_stMAC0();
                gte_ldSXY0(psVar9);
                gte_nclip();
                if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) goto LAB_8009afac;
              }
            }
          }
          else {
            gte_nclip_b();
            iVar14 = gte_stMAC0();
            gte_ldSXY0(iVar6);
            gte_nclip();
            if (-1 < iVar14) {
              iVar14 = gte_stMAC0();
              gte_ldSXY1(psVar9);
              gte_nclip();
              if ((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) {
LAB_8009afac:
                uVar10 = *puVar12;
                pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)piVar5);
                goto LAB_8009afbc;
              }
            }
          }
        }
      }
      else {
        gte_rtv0_b();
        uVar7 = piVar5[3];
        psVar9 = (short *)(param_3 + (uVar7 & 0xff) * 8);
        uVar13 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*psVar9 & 0xffffU | psVar9[1] * -0x10000);
          gte_ldL13L21(-(int)psVar9[2]);
          unaff_s4 = (short *)(param_3 + (uVar7 >> 8 & 0xff) * 8);
          gte_ll_b();
          gte_ldSXY0(psVar9);
          gte_ldSXY1(unaff_s4);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          gte_nclip_b();
          iVar14 = gte_stMAC0();
          gte_ldSXY0(param_3 + (uVar7 >> 0xd & 0x7f8));
          gte_nclip();
          if (-1 < iVar14) {
            iVar14 = gte_stMAC0();
            gte_ldSXY1(psVar9);
            gte_nclip();
            if ((((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) && (-1 < iVar8)) &&
               ((iVar8 <= iVar3 && (iVar8 < iVar18)))) {
              iVar18 = iVar8;
              unaff_s7 = uVar10;
              unaff_s8 = pSVar11;
            }
          }
        }
        pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)((int)piVar5 + 2));
        gte_ldv0(pSVar11);
        gte_rtv0();
        uVar10 = piVar5[3];
        uVar7 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar7 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*unaff_s4 & 0xffffU | unaff_s4[1] * -0x10000);
          gte_ldL13L21(-(int)unaff_s4[2]);
          unaff_s4 = (short *)(param_3 + (uVar10 >> 8 & 0xff) * 8);
          gte_ll_b();
          gte_ldSXY0(unaff_s4);
          gte_ldSXY1(param_3 + (uVar10 >> 0x10 & 0xff) * 8);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          gte_nclip_b();
          iVar14 = gte_stMAC0();
          gte_ldSXY0(param_3 + (uVar10 >> 0x18) * 8);
          gte_nclip();
          if (iVar14 < 1) {
            iVar14 = gte_stMAC0();
            gte_ldSXY1(unaff_s4);
            gte_nclip();
            if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) {
              uVar10 = *puVar12;
LAB_8009afbc:
              if (((-1 < iVar8) && (iVar8 <= iVar3)) && (iVar8 < iVar18)) {
                iVar18 = iVar8;
                unaff_s7 = uVar10;
                unaff_s8 = pSVar11;
              }
            }
          }
        }
      }
      iVar15 = iVar15 + 1;
      piVar5 = piVar5 + 0xc;
      puVar12 = puVar12 + 0xc;
    } while (iVar15 < iVar17);
  }
  piVar5 = *(int **)(*(int *)(puVar20 + 0x8c) + 0xc);
  iVar15 = 0;
  iVar17 = *piVar5;
  puVar12 = (uint *)(piVar5 + 1);
  if (0 < iVar17) {
    piVar5 = piVar5 + 2;
    do {
      pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)piVar5);
      gte_ldv0(pSVar11);
      uVar10 = *puVar12;
      if ((uVar10 & 0x200) == 0) {
        gte_rtv0_b();
        uVar7 = piVar5[3];
        psVar9 = (short *)(param_3 + (uVar7 & 0xff) * 8);
        uVar13 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*psVar9 & 0xffffU | psVar9[1] * -0x10000);
          gte_ldL13L21(-(int)psVar9[2]);
          gte_ll_b();
          unaff_s4 = (short *)(param_3 + (uVar7 >> 8 & 0xff) * 8);
          iVar6 = param_3 + (uVar7 >> 0x10 & 0xff) * 8;
          gte_ldSXY0(psVar9);
          gte_ldSXY1(unaff_s4);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          if ((uVar10 & 0x100) == 0) {
            gte_nclip_b();
            iVar14 = gte_stMAC0();
            gte_ldSXY0(param_3 + (uVar7 >> 0x18) * 8);
            gte_nclip();
            if (-1 < iVar14) {
              iVar14 = gte_stMAC0();
              gte_ldSXY1(iVar6);
              gte_nclip();
              if (iVar14 < 1) {
                iVar14 = gte_stMAC0();
                gte_ldSXY0(psVar9);
                gte_nclip();
                if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) goto LAB_8009b400;
              }
            }
          }
          else {
            gte_nclip_b();
            iVar14 = gte_stMAC0();
            gte_ldSXY0(iVar6);
            gte_nclip();
            if (-1 < iVar14) {
              iVar14 = gte_stMAC0();
              gte_ldSXY1(psVar9);
              gte_nclip();
              if ((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) {
LAB_8009b400:
                uVar10 = *puVar12;
                pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)piVar5);
                goto LAB_8009b410;
              }
            }
          }
        }
      }
      else {
        gte_rtv0_b();
        uVar7 = piVar5[3];
        psVar9 = (short *)(param_3 + (uVar7 & 0xff) * 8);
        uVar13 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar13 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*psVar9 & 0xffffU | psVar9[1] * -0x10000);
          gte_ldL13L21(-(int)psVar9[2]);
          unaff_s4 = (short *)(param_3 + (uVar7 >> 8 & 0xff) * 8);
          gte_ll_b();
          gte_ldSXY0(psVar9);
          gte_ldSXY1(unaff_s4);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          gte_nclip_b();
          iVar14 = gte_stMAC0();
          gte_ldSXY0(param_3 + (uVar7 >> 0xd & 0x7f8));
          gte_nclip();
          if (-1 < iVar14) {
            iVar14 = gte_stMAC0();
            gte_ldSXY1(psVar9);
            gte_nclip();
            if ((((iVar14 < 1) && (iVar14 = gte_stMAC0(), -1 < iVar14)) && (-1 < iVar8)) &&
               ((iVar8 <= iVar3 && (iVar8 < iVar18)))) {
              iVar18 = iVar8;
              unaff_s7 = uVar10;
              unaff_s8 = pSVar11;
            }
          }
        }
        pSVar11 = (SVECTOR *)(iVar16 + (uint)*(ushort *)((int)piVar5 + 2));
        gte_ldv0(pSVar11);
        gte_rtv0();
        uVar10 = piVar5[3];
        uVar7 = gte_stIR1();
        iVar14 = gte_stIR2();
        iVar8 = gte_stIR3();
        gte_ldVZ0(iVar8);
        gte_ldVXY0(uVar7 & 0xffff | iVar14 << 0x10);
        if (iVar8 < 0) {
          gte_ldL11L12(-(int)*unaff_s4 & 0xffffU | unaff_s4[1] * -0x10000);
          gte_ldL13L21(-(int)unaff_s4[2]);
          unaff_s4 = (short *)(param_3 + (uVar10 >> 8 & 0xff) * 8);
          gte_ll_b();
          gte_ldSXY0(unaff_s4);
          gte_ldSXY1(param_3 + (uVar10 >> 0x10 & 0xff) * 8);
          iVar14 = gte_stMAC1();
          iVar8 = (iVar14 * -0x1000) / iVar8;
          gte_nclip_b();
          iVar14 = gte_stMAC0();
          gte_ldSXY0(param_3 + (uVar10 >> 0x18) * 8);
          gte_nclip();
          if (iVar14 < 1) {
            iVar14 = gte_stMAC0();
            gte_ldSXY1(unaff_s4);
            gte_nclip();
            if ((-1 < iVar14) && (iVar14 = gte_stMAC0(), iVar14 < 1)) {
              uVar10 = *puVar12;
LAB_8009b410:
              if (((-1 < iVar8) && (iVar8 <= iVar3)) && (iVar8 < iVar18)) {
                iVar18 = iVar8;
                unaff_s7 = uVar10;
                unaff_s8 = pSVar11;
              }
            }
          }
        }
      }
      iVar15 = iVar15 + 1;
      piVar5 = piVar5 + 9;
      puVar12 = puVar12 + 9;
    } while (iVar15 < iVar17);
  }
  if (iVar18 < 0x8000) {
    piVar5 = *(int **)(puVar20 + 0x84);
    *piVar5 = *(short *)(puVar20 + 0x10) * iVar18;
    piVar5[1] = *(short *)(puVar20 + 0x12) * iVar18;
    sVar1 = *(short *)(puVar20 + 0x14);
    *(SVECTOR **)((int)register0x00000070 + 0x54c) = unaff_s8;
    *(uint *)((int)register0x00000070 + 0x550) = unaff_s7;
    piVar5[2] = sVar1 * iVar18;
  }
  else {
    puVar19 = *(undefined4 **)(puVar20 + 0x84);
    *(undefined4 *)((int)register0x00000070 + 0x54c) = 0;
    puVar19[2] = 0;
    puVar19[1] = 0;
    *puVar19 = 0;
  }
  return iVar18;
}



/* 8009b4ec */
/* upstream candidate. Purpose unresolved */


void resident_model_raycast_8009b4ec(int *param_1,int *param_2,int param_3,int *param_4,undefined4 param_5)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  int local_30;
  int local_2c;
  int local_28;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  
  local_30 = *param_2 >> 0xc;
  local_2c = param_2[1] >> 0xc;
  local_28 = param_2[2] >> 0xc;
  local_20 = (undefined2)(*(int *)(param_3 + 8) - *param_1 >> 0xc);
  local_1e = (undefined2)(*(int *)(param_3 + 0xc) - param_1[1] >> 0xc);
  local_1c = (undefined2)(*(int *)(param_3 + 0x10) - param_1[2] >> 0xc);
  piVar4 = (int *)((uint)*(byte *)(param_3 + 4) * 4 + *(int *)(iGp000002e0 + 600));
  if ((*(byte *)(param_3 + 5) & 4) == 0) {
    iVar3 = *piVar4;
  }
  else {
    uVar1 = *(ushort *)(param_3 + 6);
    iVar3 = (int)((uint)uVar1 << 0x10) >> 0x1c;
    if (iVar3 < 0) {
      iVar3 = 0;
    }
    if (4 < iVar3) {
      iVar3 = 4;
    }
    iVar5 = 4;
    if ((uVar1 & 0xfff) != 0) {
      if (iVar3 < 4) {
        iVar5 = iVar3 + 1;
      }
      iVar3 = piVar4[iVar3];
      uVar2 = resident_morph_vertices_80066a9c(uVar1 & 0xfff,*(undefined4 *)(iVar3 + 4),
                           *(undefined4 *)(piVar4[iVar5] + 4),param_5);
      uVar6 = param_5;
      goto LAB_8009b634;
    }
    iVar3 = piVar4[iVar3];
  }
  uVar6 = *(undefined4 *)(iVar3 + 4);
  uVar2 = param_5;
LAB_8009b634:
  resident_model_hit_tiles_8009a944(&local_30,param_4,uVar2,iVar3,uVar6,&local_20);
  *param_4 = *param_4 + *param_1;
  param_4[1] = param_4[1] + param_1[1];
  param_4[2] = param_4[2] + param_1[2];
  return;
}



/* 8009b6ac */
/* upstream candidate. body: uGp00000554 = 0; return; */


void resident_overlay_record_done_8009b6ac(void)

{
  uGp00000554 = 0;
  return;
}



/* 8009b6b8 */
/* upstream candidate. visible returns 0x4000000 */


undefined4 resident_overlay_load_begin_8009b6b8(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puGp000002d4[5] = 0;
  *puGp000002d4 = *puGp000002d4 | 5;
  if (puGp000002d4[1] == 0) {
    if (*(int *)(iGp000002ec + 4) == 0) {
      uVar4 = 0x100;
      uVar1 = *(undefined4 *)(iGp000002ec + 0x10);
      uVar2 = *(undefined4 *)(iGp000002ec + 0x14);
      uVar3 = 0;
    }
    else {
      uVar4 = 0;
      uVar1 = *(undefined4 *)(iGp000002ec + 0x10);
      uVar2 = *(undefined4 *)(iGp000002ec + 0x14);
      uVar3 = 0x100;
    }
    uVar1 = resident_vram_copy_packet_800363b0(uVar1,uVar2,0,uVar3,0,uVar4,0x140,0xf0);
    *(undefined4 *)(iGp000002ec + 0x14) = uVar1;
    uGp000002bc = 1;
  }
  else if (puGp000002d4[1] == 1) {
    uGp000002bc = 2;
  }
  else {
    uGp000002bc = 0;
  }
  uGp00000554 = 1;
  uGp000002c0 = param_1;
  resident_ld_request_record_8002c8b8(param_1,param_2,resident_overlay_record_done_8009b6ac);
  return 0x4000000;
}



/* 8009b6bc */
/* unresolved. visible returns 0x4000000 */


undefined4 resident_entry_8009b6bc(undefined4 param_1,undefined4 param_2)

{
  uint *in_v1;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  in_v1[5] = 0;
  *in_v1 = *in_v1 | 5;
  if (in_v1[1] == 0) {
    if (*(int *)(iGp000002ec + 4) == 0) {
      uVar4 = 0x100;
      uVar1 = *(undefined4 *)(iGp000002ec + 0x10);
      uVar2 = *(undefined4 *)(iGp000002ec + 0x14);
      uVar3 = 0;
    }
    else {
      uVar4 = 0;
      uVar1 = *(undefined4 *)(iGp000002ec + 0x10);
      uVar2 = *(undefined4 *)(iGp000002ec + 0x14);
      uVar3 = 0x100;
    }
    uVar1 = resident_vram_copy_packet_800363b0(uVar1,uVar2,0,uVar3,0,uVar4,0x140,0xf0);
    *(undefined4 *)(iGp000002ec + 0x14) = uVar1;
    uGp000002bc = 1;
  }
  else if (in_v1[1] == 1) {
    uGp000002bc = 2;
  }
  else {
    uGp000002bc = 0;
  }
  uGp00000554 = 1;
  uGp000002c0 = param_1;
  resident_ld_request_record_8002c8b8(param_1,param_2,resident_overlay_record_done_8009b6ac);
  return 0x4000000;
}



/* 8009b7cc */
/* upstream candidate. invokes VSync */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_overlay_load_poll_8009b7cc(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = resident_cd_current_8002cad0();
  if (iVar1 == iGp000002c0) {
    iVar1 = resident_load_progress_8002ca2c(0);
    if (iGp000002bc == 1) {
      _DAT_1f800006 = 0xf0;
    }
    else {
      if (iGp000002bc != 2) goto LAB_8009b86c;
      _DAT_1f800006 = 0x1e0;
    }
    _DAT_1f800004 = 0x140;
    _DAT_1f800000 = 0;
    _DAT_1f800002 = 0;
    uVar2 = resident_entry_80093b2c(*(undefined4 *)(iGp000002ec + 0xc),*(undefined4 *)(iGp000002ec + 0x14),
                         0x1f800000,-iVar1);
    *(undefined4 *)(iGp000002ec + 0x14) = uVar2;
  }
LAB_8009b86c:
  uVar2 = 0;
  if (iGp00000554 == 0) {
    if (puGp000002d4[1] == 0) {
      VSync(0);
      resident_ClearImage_800a8318(&gp0x000002c4,0,0,0);
      resident_entry_800a8194(0);
    }
    *(undefined *)(puGp000002d4 + 4) = 0;
    *(undefined *)((int)puGp000002d4 + 0x11) = 0;
    *(undefined *)((int)puGp000002d4 + 0x12) = 0;
    uVar2 = 0x2000000;
    *puGp000002d4 = *puGp000002d4 | 8;
  }
  return uVar2;
}



/* 8009b904 */
/* upstream candidate. body: *(undefined4 *)(iGp000002ec + 0x44) = 0; return; */


void resident_scene_record_done_8009b904(void)

{
  *(undefined4 *)(iGp000002ec + 0x44) = 0;
  return;
}



/* 8009b910 */
/* unresolved. indirect call expression */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_8009b910(uint param_1)

{
  uint uVar1;
  
  uVar1 = DAT_800b46d8 << 1 | (uint)(DAT_800b46d4 == 0);
  if (uVar1 != param_1) {
    DAT_800b46bc = 0;
    if ((param_1 & 1) == 0) {
      DAT_800b46d4 = 1;
    }
    else {
      DAT_800b46d4 = 0;
      if (0x95 < _DAT_800c7c08) {
        (*DAT_800b4688)(DAT_800b46b8);
      }
      _DAT_800c7c08 = 0;
    }
    if ((param_1 & 2) == 0) {
      DAT_800b46d8 = 0;
    }
    else {
      DAT_800b46d8 = 1;
      if (0x95 < _DAT_800c7c0c) {
        (*DAT_800b4688)(DAT_800b46b8 + 0xf0);
      }
      _DAT_800c7c0c = 0;
    }
    DAT_800b46bc = 1;
  }
  return uVar1;
}



/* 8009b920 */
/* unresolved. indirect call expression */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_8009b920(uint param_1)

{
  int in_v0;
  int in_v1;
  uint uVar1;
  
  uVar1 = in_v1 << 1 | (uint)(in_v0 == 0);
  if (uVar1 != param_1) {
    DAT_800b46bc = 0;
    if ((param_1 & 1) == 0) {
      DAT_800b46d4 = 1;
    }
    else {
      DAT_800b46d4 = 0;
      if (0x95 < _DAT_800c7c08) {
        (*DAT_800b4688)(DAT_800b46b8);
      }
      _DAT_800c7c08 = 0;
    }
    if ((param_1 & 2) == 0) {
      DAT_800b46d8 = 0;
    }
    else {
      DAT_800b46d8 = 1;
      if (0x95 < _DAT_800c7c0c) {
        (*DAT_800b4688)(DAT_800b46b8 + 0xf0);
      }
      _DAT_800c7c0c = 0;
    }
    DAT_800b46bc = 1;
  }
  return uVar1;
}



/* 8009ba28 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_pad_set_vsync_param_8009ba28(void)

{
  _DAT_800c7bfc = resident_entry_8009babc;
  _DAT_800c7c00 = resident_entry_8009ba54;
  _DAT_800c7bf8 = 0;
  _DAT_800c7c04 = 0;
  return;
}



/* 8009ba54 */
/* unresolved. indirect call expression */


undefined4 resident_entry_8009ba54(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((DAT_800b46e4[1] & 1) != 0) && (uVar1 = 0, (*DAT_800b46e4 & 1) != 0)) {
    if (DAT_800b46ac != (code *)0x0) {
      (*DAT_800b46ac)();
    }
    uVar1 = 1;
  }
  return uVar1;
}



/* 8009ba5c */
/* unresolved. indirect call expression */


undefined4 resident_entry_8009ba5c(void)

{
  undefined4 uVar1;
  uint *in_v1;
  
  uVar1 = 0;
  if (((in_v1[1] & 1) != 0) && (uVar1 = 0, (*in_v1 & 1) != 0)) {
    if (DAT_800b46ac != (code *)0x0) {
      (*DAT_800b46ac)();
    }
    uVar1 = 1;
  }
  return uVar1;
}



/* 8009babc */
/* unresolved. loop / indirect call expression / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_8009babc(void)

{
  int iVar1;
  
  if ((*(ushort *)(DAT_800b46e8 + 10) & 2) == 0) {
    DAT_800b46ec = 1;
    if ((DAT_800b46d4 != 0) && (_DAT_800c7c08 < 0x96)) {
      _DAT_800c7c08 = _DAT_800c7c08 + 1;
    }
    if ((DAT_800b46d8 == 0) && (_DAT_800c7c0c < 0x96)) {
      _DAT_800c7c0c = _DAT_800c7c0c + 1;
    }
    if ((DAT_800b46bc != 0) && (DAT_800b46d4 <= DAT_800b46d8)) {
      DAT_800b46c8 = 0;
      DAT_800b46c4 = DAT_800b46d4;
      iVar1 = resident_entry_8009bd70(DAT_800b46b8 + DAT_800b46d4 * 0xf0);
      if (iVar1 == 0) {
        (*DAT_800b4684)(0xffff);
      }
      DAT_800b46cc = 0;
      if (DAT_800b46c4 <= DAT_800b46d8) {
        do {
          resident_pad_xfer_step_8009c0a4(DAT_800b46b8 + DAT_800b46c4 * 0xf0);
        } while (DAT_800b46c4 <= DAT_800b46d8);
      }
      *(undefined2 *)(DAT_800b46e8 + 0xe) = 0x88;
    }
  }
  else {
    *(undefined2 *)(DAT_800b46e8 + 10) = 0;
  }
  return 0;
}



/* 8009bac4 */
/* unresolved. loop / indirect call expression / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_8009bac4(void)

{
  int iVar1;
  int in_v1;
  
  if ((*(ushort *)(in_v1 + 10) & 2) == 0) {
    DAT_800b46ec = 1;
    if ((DAT_800b46d4 != 0) && (_DAT_800c7c08 < 0x96)) {
      _DAT_800c7c08 = _DAT_800c7c08 + 1;
    }
    if ((DAT_800b46d8 == 0) && (_DAT_800c7c0c < 0x96)) {
      _DAT_800c7c0c = _DAT_800c7c0c + 1;
    }
    if ((DAT_800b46bc != 0) && (DAT_800b46d4 <= DAT_800b46d8)) {
      DAT_800b46c8 = 0;
      DAT_800b46c4 = DAT_800b46d4;
      iVar1 = resident_entry_8009bd70(DAT_800b46b8 + DAT_800b46d4 * 0xf0);
      if (iVar1 == 0) {
        (*DAT_800b4684)(0xffff);
      }
      DAT_800b46cc = 0;
      if (DAT_800b46c4 <= DAT_800b46d8) {
        do {
          resident_pad_xfer_step_8009c0a4(DAT_800b46b8 + DAT_800b46c4 * 0xf0);
        } while (DAT_800b46c4 <= DAT_800b46d8);
      }
      *(undefined2 *)(DAT_800b46e8 + 0xe) = 0x88;
    }
  }
  else {
    *(undefined2 *)(in_v1 + 10) = 0;
  }
  return 0;
}



/* 8009bc4c */
/* unresolved. Purpose unresolved */


undefined4 resident_entry_8009bc4c(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_800b46ec;
  DAT_800b46ec = 0;
  return uVar1;
}



/* 8009bc60 */
/* existing catalogue symbol. indirect call expression / invokes ChangeClearRCnt, SysDeqIntRP, SysEnqIntRP */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PadStartCom(void)

{
  undefined4 *puVar1;
  
  DAT_800b46bc = 0;
  resident_entry_800af3b8();
  SysDeqIntRP(2,&DAT_800c7bf8);
  SysEnqIntRP(2,&DAT_800c7bf8);
  puVar1 = DAT_800b46e4;
  *DAT_800b46e4 = 0xfffffffe;
  puVar1[1] = puVar1[1] | 1;
  ChangeClearRCnt(3,0);
  resident_entry_800af3c8();
  (*DAT_800b4688)(DAT_800b46b8);
  (*DAT_800b4688)(DAT_800b46b8 + 0xf0);
  _DAT_800c7c0c = 0;
  _DAT_800c7c08 = 0;
  DAT_800b46bc = 1;
  return;
}



/* 8009bd2c */
/* existing catalogue symbol. invokes ChangeClearRCnt, SysDeqIntRP */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PadStopCom(void)

{
  resident_entry_800af3b8();
  ChangeClearRCnt(3,1);
  SysDeqIntRP(2,&DAT_800c7bf8);
  resident_entry_800af3c8();
  return;
}



/* 8009bd70 */
/* unresolved. loop / indirect call expression / visible returns 0, 1 */


undefined4 resident_entry_8009bd70(int param_1)

{
  code *pcVar1;
  undefined *puVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_800b46e8;
  *(undefined2 *)(DAT_800b46e8 + 10) = 0x40;
  *(undefined2 *)(puVar2 + 10) = 0;
  *(undefined2 *)(puVar2 + 8) = 0xd;
  *(undefined2 *)(puVar2 + 0xe) = 0x88;
  uVar5 = 0x91;
  if (*(char *)(param_1 + 0xe8) == '\b') {
    uVar5 = 0x50;
  }
  resident_pad_wait_set_8009e8f0(uVar5);
  uVar4 = 0x1003;
  if (DAT_800b46c4 != 0) {
    uVar4 = 0x3003;
  }
  iVar3 = DAT_800b46c4 * 4;
  *(undefined2 *)(DAT_800b46e8 + 10) = uVar4;
  iVar3 = *(int *)(&DAT_800b46dc + iVar3);
  pcVar1 = DAT_800b46a4;
  if (-1 < iVar3) {
    while (DAT_800b46a4 = pcVar1, 0 < iVar3) {
      iVar3 = *(int *)(&DAT_800b46dc + DAT_800b46c4 * 4) + -1;
      *(int *)(&DAT_800b46dc + DAT_800b46c4 * 4) = iVar3;
      (*DAT_800b46a4)(*(int *)(param_1 + 0xc) + iVar3 * 0xf0);
      pcVar1 = DAT_800b46a4;
      iVar3 = *(int *)(&DAT_800b46dc + DAT_800b46c4 * 4);
    }
    if (*(int *)(&DAT_800b46dc + DAT_800b46c4 * 4) == 0) {
      *(int *)(&DAT_800b46dc + DAT_800b46c4 * 4) = -1;
      (*pcVar1)(param_1);
      (*DAT_800b46a8)(param_1);
    }
  }
  puVar2 = DAT_800b46e8;
  if ((*(ushort *)(DAT_800b46e8 + 4) & 0x200) != 0) {
    *(ushort *)(DAT_800b46e8 + 10) = *(ushort *)(DAT_800b46e8 + 10) | 0x10;
    if ((*(ushort *)(puVar2 + 4) & 0x200) != 0) {
      do {
        iVar3 = resident_pad_wait_over_8009e910();
      } while (iVar3 == 0);
      *DAT_800b46e8 = 1;
      resident_pad_wait_set_8009e8f0(2000);
      iVar3 = resident_entry_8009c61c();
      if (iVar3 == 0) {
        return 0;
      }
      resident_entry_8009c6ac();
      resident_pad_wait_set_8009e8f0(0x1ae);
      do {
        if ((*DAT_800b46e4 & 0x80) != 0) {
          *DAT_800b46e8 = 0x42;
          resident_pad_wait_set_8009e8f0();
          iVar3 = resident_entry_8009c61c();
          if (iVar3 == 0) {
            return 0;
          }
          resident_entry_8009c6ac();
          resident_pad_wait_set_8009e8f0(0x1ae);
          do {
            if ((*DAT_800b46e4 & 0x80) != 0) {
              *DAT_800b46e8 = 1;
              resident_pad_wait_set_8009e8f0();
              iVar3 = resident_entry_8009c61c();
              if (iVar3 == 0) {
                return 0;
              }
              resident_entry_8009c6ac();
              return 0;
            }
            iVar3 = resident_pad_wait_over_8009e910(0x3c);
          } while (iVar3 == 0);
          return 0;
        }
        iVar3 = resident_pad_wait_over_8009e910(0x3c);
      } while (iVar3 == 0);
      return 0;
    }
    *DAT_800b46e4 = 0xffffff7f;
  }
  if (*(char *)(param_1 + 0x50) == '\0') {
    return 1;
  }
  if (*(char *)(param_1 + 0x37) != '\0') {
    return 0;
  }
  return 1;
}


