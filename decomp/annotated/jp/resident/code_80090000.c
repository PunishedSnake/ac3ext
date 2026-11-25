/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800900a4 */
/* unresolved. Purpose unresolved */


void resident_entry_800900a4(int param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint in_v1;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  iVar3 = *(int *)(iGp000002dc + 0xc);
  uVar1 = iVar3 + 0x7fU & 3;
  uVar7 = iVar3 + 0x7cU & 3;
  uVar4 = (*(int *)((iVar3 + 0x7fU) - uVar1) << (3 - uVar1) * 8 |
          in_v1 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
          *(uint *)((iVar3 + 0x7cU) - uVar7) >> uVar7 * 8;
  uVar1 = iVar3 + 0x83U & 3;
  uVar7 = iVar3 + 0x80U & 3;
  uVar5 = (*(int *)((iVar3 + 0x83U) - uVar1) << (3 - uVar1) * 8 |
          param_2 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
          *(uint *)((iVar3 + 0x80U) - uVar7) >> uVar7 * 8;
  uVar1 = iVar3 + 0x87U & 3;
  uVar7 = iVar3 + 0x84U & 3;
  uVar6 = (*(int *)((iVar3 + 0x87U) - uVar1) << (3 - uVar1) * 8 |
          param_3 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
          *(uint *)((iVar3 + 0x84U) - uVar7) >> uVar7 * 8;
  uVar1 = iVar3 + 0x8bU & 3;
  uVar7 = iVar3 + 0x88U & 3;
  uVar7 = (*(int *)((iVar3 + 0x8bU) - uVar1) << (3 - uVar1) * 8 |
          param_4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
          *(uint *)((iVar3 + 0x88U) - uVar7) >> uVar7 * 8;
  uVar1 = param_1 + 0xbU & 3;
  puVar2 = (uint *)((param_1 + 0xbU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar4 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 8U & 3;
  puVar2 = (uint *)((param_1 + 8U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar4 << uVar1 * 8;
  uVar1 = param_1 + 0xfU & 3;
  puVar2 = (uint *)((param_1 + 0xfU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar5 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0xcU & 3;
  puVar2 = (uint *)((param_1 + 0xcU) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar5 << uVar1 * 8;
  uVar1 = param_1 + 0x13U & 3;
  puVar2 = (uint *)((param_1 + 0x13U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar6 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0x10U & 3;
  puVar2 = (uint *)((param_1 + 0x10U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar6 << uVar1 * 8;
  uVar1 = param_1 + 0x17U & 3;
  puVar2 = (uint *)((param_1 + 0x17U) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar7 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0x14U & 3;
  puVar2 = (uint *)((param_1 + 0x14U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar7 << uVar1 * 8;
  uVar1 = iVar3 + 0x8fU & 3;
  uVar7 = iVar3 + 0x8cU & 3;
  uVar7 = (*(int *)((iVar3 + 0x8fU) - uVar1) << (3 - uVar1) * 8 |
          uVar4 & 0xffffffffU >> (uVar1 + 1) * 8) & -1 << (4 - uVar7) * 8 |
          *(uint *)((iVar3 + 0x8cU) - uVar7) >> uVar7 * 8;
  uVar1 = param_1 + 0x1bU & 3;
  puVar2 = (uint *)((param_1 + 0x1bU) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | uVar7 >> (3 - uVar1) * 8;
  uVar1 = param_1 + 0x18U & 3;
  puVar2 = (uint *)((param_1 + 0x18U) - uVar1);
  *puVar2 = *puVar2 & 0xffffffffU >> (4 - uVar1) * 8 | uVar7 << uVar1 * 8;
  return;
}



/* 80090110 */
/* unresolved. Purpose unresolved */


void resident_entry_80090110(uint param_1)

{
  *(uint *)(iGp0000041c + 0x394c) = param_1;
  *(undefined4 *)(iGp0000041c + 0x3948) = 1;
  resident_record_gun_flash_8007efbc(param_1 & 0xf,(int)param_1 >> 0x10);
  return;
}



/* 80090148 */
/* unresolved. Purpose unresolved */


void resident_entry_80090148(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (0 < iVar1) {
    if (iVar1 < param_1[1] >> 0x10) {
      *param_1 = iVar1 + 1;
    }
    else {
      *param_1 = 0;
    }
    if (((*puGp000002e0 & 2) != 0) && ((param_1[1] & 0xffffU) == 5)) {
      iVar1 = (iVar1 + -1) * 0x40;
      if (((*(uint *)(iGp000002ec + 0x128) & 0x800) == 0) && (iVar1 = iVar1 + 0x100, 0x400 < iVar1))
      {
        iVar1 = 0x400;
      }
      resident_gun_ray_800831d0(*piGp000002e8 + 8,*piGp000002e8 + 0x18,iVar1,
                   *(int *)(puGp000002e0[10] + 0x50) == 1);
    }
  }
  return;
}



/* 80090210 */
/* upstream candidate. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_rtv0, read_mt */


void resident_muzzle_light_80090210(int param_1,uint param_2,int param_3)

{
  int iVar1;
  undefined4 extraout_v1;
  undefined4 uVar2;
  MATRIX *pMVar3;
  MATRIX *r0;
  MATRIX *r0_00;
  
  if ((-1 < param_1) && (r0_00 = (MATRIX *)(param_3 + 0x50), param_2 < 6)) {
    gte_ReadRotMatrix(r0_00);
    r0 = (MATRIX *)(param_3 + 0x70);
    pMVar3 = r0;
    resident_rot_matrix_yxz_80030778(**(int **)((int)register0x00000070 + 0x2e8) + 0x18);
    uVar2 = extraout_v1;
    gte_SetRotMatrix(r0);
    gte_ldVXY0(0xff9c0000);
    gte_ldVZ0(0xf38);
    gte_rtv0();
    read_mt(uVar2,pMVar3,param_3);
    iVar1 = *(int *)((int)register0x00000070 + 0x2e0);
    *(short *)(iVar1 + 0x78) = (short)uVar2;
    *(short *)(iVar1 + 0x7a) = (short)pMVar3;
    *(short *)(iVar1 + 0x7c) = (short)param_3;
    gte_SetRotMatrix(r0_00);
                    /* WARNING: Could not recover jumptable at 0x8009033c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_8009033c::switchdataD_800248c8)[param_2])();
    return;
  }
  return;
}



/* 8009044c */
/* unresolved. loop / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_8009044c(int *param_1)

{
  uint *puVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  uint uVar5;
  undefined2 uVar6;
  undefined2 *puVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  undefined4 uVar14;
  uint *puVar15;
  uint *puVar16;
  
  iVar11 = (int)*(short *)(param_1 + 1);
  iVar13 = *param_1 + -2;
  _DAT_1f80001c = iVar11;
  _DAT_1f800020 = iVar13;
  if (*(int *)(*(int *)(iGp000002e0 + 0x28) + 0x50) != 1) {
    resident_muzzle_light_80090210(iVar13,iVar11,&DAT_1f80001c);
  }
  puVar15 = _DAT_1f800004;
  if (4 < iVar11) {
    return;
  }
  if (iVar13 < 0) {
    return;
  }
  uVar9 = (*(uint **)(iGp000002e0 + 0x28))[0x14];
  if (uVar9 != 1) {
    return;
  }
  if ((**(uint **)(iGp000002e0 + 0x28) & 0x200) != 0) {
    return;
  }
  _DAT_1f800024 = *(uint *)(iGp000002ec + 0x28);
  _DAT_1f800028 = *(uint *)((_DAT_1f800024 & 0xff) * 4 + iGp0000041c);
  puVar16 = _DAT_1f800004;
  if ((_DAT_1f800020 != 0) || (_DAT_1f80001c == 3)) goto LAB_80090710;
  if (4 < _DAT_1f80001c) {
    return;
  }
  *_DAT_1f800004 = *(uint *)(_DAT_1f800000 + 8) | 0x9000000;
  *(uint *)(_DAT_1f800000 + 8) = (uint)puVar15 & 0xffffff;
  _DAT_1f800034 = param_1[2];
  _DAT_1f800038 = param_1[3];
  puVar16 = puVar15 + 10;
  if (_DAT_1f80001c == 1) {
    _DAT_1f80003c = 2;
    _DAT_1f800040 = 4;
    *(undefined2 *)(puVar15 + 7) = 0x9fb0;
    uVar6 = 0x9fbf;
    puVar15[1] = 0x2e838383;
    puVar15[3] = 0x449660b0;
    puVar15[5] = 0x3860bf;
LAB_80090660:
    *(undefined2 *)(puVar15 + 9) = uVar6;
    _DAT_1f800034 =
         CONCAT22(_DAT_1f800036 + ((ushort)((int)_DAT_1f800028 >> 1) & 1),
                  _DAT_1f800034 + (_DAT_1f800028 & 1));
  }
  else if (_DAT_1f80001c < 2) {
    if (_DAT_1f80001c == 0) {
      _DAT_1f800040 = 3;
      _DAT_1f80003c = uVar9;
      puVar15[5] = 0x3860af;
      *(undefined2 *)(puVar15 + 7) = 0x9fa0;
      uVar6 = 0x9faf;
      puVar15[1] = 0x2e838383;
      puVar15[3] = 0x445660a0;
      goto LAB_80090660;
    }
  }
  else {
    if (_DAT_1f80001c == 2) {
      uVar10 = 0x44d660c0;
      uVar9 = 0x3860cf;
      _DAT_1f800040 = 4;
      _DAT_1f80003c = 3;
      *(undefined2 *)(puVar15 + 7) = 0x9fc0;
      uVar6 = 0x9fcf;
    }
    else {
      if (_DAT_1f80001c != 4) goto LAB_80090708;
      uVar10 = 0x455660d0;
      uVar9 = 0x3860df;
      _DAT_1f80003c = 6;
      _DAT_1f800040 = 7;
      *(undefined2 *)(puVar15 + 7) = 0x9fd0;
      uVar6 = 0x9fdf;
    }
    puVar15[1] = 0x2e838383;
    puVar15[3] = uVar10;
    puVar15[5] = uVar9;
    *(undefined2 *)(puVar15 + 9) = uVar6;
  }
LAB_80090708:
  resident_beam_quad_corners_8008de18(puVar15,&DAT_1f80002c);
LAB_80090710:
  if (_DAT_1f80001c < 5) {
    gte_ldfcdir(0,0,0);
    if (_DAT_1f80001c < 3) {
      gte_ldIR0(_DAT_1f800028 & 0x7ff);
      if (_DAT_1f80001c == 0) {
        gte_ldRGB(0x2e838383);
        _DAT_1f80003c = 0xe;
        _DAT_1f800040 = 0x10;
      }
      else if (_DAT_1f80001c == 1) {
        gte_ldRGB(0x2e738393);
        _DAT_1f80003c = 0x13;
        _DAT_1f800040 = 0x15;
      }
      else {
        gte_ldRGB(0x2e737383);
        _DAT_1f80003c = 0xf;
        _DAT_1f800040 = 0x12;
      }
      gte_dpcs_b();
      *puVar16 = *(uint *)(_DAT_1f800000 + 8) | 0x9000000;
      *(uint *)(_DAT_1f800000 + 8) = (uint)puVar16 & 0xffffff;
      uVar9 = ((int)_DAT_1f800024 % 5) * 0x20;
      puVar16[3] = uVar9 | 0x40566000;
      puVar16[5] = uVar9 + 0x1f | 0x386000;
      *(ushort *)(puVar16 + 7) = (ushort)uVar9 | 0x9f00;
      *(ushort *)(puVar16 + 9) = (ushort)(uVar9 + 0x1f) | 0x9f00;
      _DAT_1f800034 = param_1[4];
      _DAT_1f800038 = param_1[5];
      gte_stRGB2();
      resident_beam_quad_corners_8008de18(&DAT_1f800044,&DAT_1f80002c);
      uVar5 = _DAT_1f800064;
      uVar12 = _DAT_1f80005c;
      uVar10 = _DAT_1f800054;
      uVar9 = _DAT_1f80004c;
      if ((_DAT_1f800024 & 1) == 0) {
        puVar16[2] = _DAT_1f80004c;
        uVar8 = uVar5;
      }
      else {
        puVar16[2] = _DAT_1f800054;
        uVar8 = uVar12;
        uVar12 = uVar5;
        uVar10 = uVar9;
      }
      puVar16[4] = uVar10;
      puVar16[6] = uVar12;
      puVar16[8] = uVar8;
      puVar16 = puVar16 + 10;
    }
    else {
      gte_ldIR0(_DAT_1f800020 * 0x400 + (_DAT_1f800028 & 0x3ff));
      if (_DAT_1f80001c == 3) {
        gte_ldRGB(0x2e231333);
      }
      else {
        gte_ldRGB(0x2e332313);
      }
      uVar10 = param_1[6];
      gte_dpcs_b();
      uVar4 = (ushort)((int)_DAT_1f800028 >> 7) & 7;
      sVar2 = 100 - uVar4;
      sVar3 = 0x5a - uVar4;
      _DAT_1f80004c = (short)uVar10;
      _DAT_1f80004e = (short)(uVar10 >> 0x10);
      _DAT_1f800054 = CONCAT22(_DAT_1f80004e - sVar3,_DAT_1f80004c - sVar2);
      _DAT_1f80005c = CONCAT22(_DAT_1f80004e + sVar3,_DAT_1f80004c + sVar2);
      uVar14 = gte_stRGB2();
      uVar12 = 0;
      puVar7 = (undefined2 *)((int)puVar16 + 0x1a);
      uVar9 = (int)puVar16 * 0x100;
      _DAT_1f80004c = uVar10;
      do {
        puVar15 = puVar16;
        uVar9 = uVar9 + 0x2800;
        *puVar15 = uVar9 >> 8 | 0x9000000;
        *(undefined4 *)(puVar7 + -0xb) = uVar14;
        *(undefined4 *)(puVar7 + -7) = 0x459680e0;
        *(undefined4 *)(puVar7 + -3) = 0x3880ff;
        puVar7[1] = 0x9fe0;
        puVar7[5] = 0x9fff;
        *(uint *)(puVar7 + -9) = uVar10;
        puVar7[-1] = _DAT_1f80004c;
        puVar7[-4] = _DAT_1f80004e;
        if ((uVar12 & 1) == 0) {
          uVar6 = _DAT_1f800054;
          puVar7[3] = _DAT_1f800054;
        }
        else {
          uVar6 = _DAT_1f80005c;
          puVar7[3] = _DAT_1f80005c;
        }
        puVar7[-5] = uVar6;
        if ((uVar12 & 2) == 0) {
          uVar6 = _DAT_1f800056;
          puVar7[4] = _DAT_1f800056;
        }
        else {
          uVar6 = _DAT_1f80005e;
          puVar7[4] = _DAT_1f80005e;
        }
        *puVar7 = uVar6;
        iVar11 = _DAT_1f800000;
        uVar12 = uVar12 + 1;
        puVar7 = puVar7 + 0x14;
        puVar16 = puVar15 + 10;
      } while ((int)uVar12 < 4);
      uVar9 = _DAT_1f800000 + 10U & 3;
      uVar10 = (int)puVar15 + 2U & 3;
      puVar1 = (uint *)(((int)puVar15 + 2U) - uVar10);
      *puVar1 = *puVar1 & -1 << (uVar10 + 1) * 8 |
                (*(int *)((_DAT_1f800000 + 10U) - uVar9) << (3 - uVar9) * 8 |
                0xffffffffU >> (uVar9 + 1) * 8 & 0x3880ff) >> (3 - uVar10) * 8;
      uVar9 = iVar11 + 10U & 3;
      puVar1 = (uint *)((iVar11 + 10U) - uVar9);
      *puVar1 = *puVar1 & -1 << (uVar9 + 1) * 8 |
                (uint)((int)(puVar15 + -0x1e) * 0x100) >> (3 - uVar9) * 8;
    }
  }
  _DAT_1f800004 = puVar16;
  return;
}



/* 80090a74 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_dpct_b, gte_ldIR0, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldfcdir, gte_stMAC1, gte_stRGB0, gte_stRGB1 */


uint * resident_draw_fading_lines_80090a74(uint *param_1,int param_2,uint *param_3)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  
  uVar3 = param_1[3];
  if ((int)uVar3 < 0) {
    return param_3;
  }
  gte_ldfcdir(0,0,0);
  gte_ldRGB(0x52000000);
  puVar7 = param_1 + 3;
  uVar2 = *(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x24);
  puVar8 = param_3 + 4;
  do {
    if (uVar3 != 0) {
      sVar1 = *(short *)(puVar7 + -1);
      if ((int)((uint)uVar2 << 0x10) >> 0x12 < (int)sVar1) {
        if ((int)uVar3 < 0x1c) {
          iVar4 = (0x1c - uVar3) * 0x80;
        }
        else {
          iVar4 = 0;
        }
        gte_ldIR0(iVar4);
        gte_ldRGB0(0x6433d);
        gte_ldRGB1(0x14cfbf);
        uVar3 = *param_1;
        uVar6 = puVar7[-2];
        gte_dpct_b();
        if ((((int)uVar3 >> 0x10 < 0x79) || ((int)uVar6 >> 0x10 < 0x79)) &&
           ((-0x79 < (int)uVar3 >> 0x10 || (-0x79 < (int)uVar6 >> 0x10)))) {
          if ((((short)uVar3 < 0xa1) || ((short)uVar6 < 0xa1)) &&
             ((-0xa1 < (short)uVar3 || (-0xa1 < (short)uVar6)))) {
            puVar8[-2] = uVar3;
            *puVar8 = uVar6;
            puVar5 = (uint *)(((int)sVar1 + (int)*(short *)((int)puVar7 + -2) >> 4) * 4 + param_2);
            *param_3 = *puVar5 | 0x4000000;
            *puVar5 = (uint)param_3 & 0xffffff;
            gte_stRGB0();
            gte_stRGB1();
            puVar8 = puVar8 + 5;
            param_3 = param_3 + 5;
            goto LAB_80090bd4;
          }
        }
        gte_stMAC1();
      }
    }
LAB_80090bd4:
    puVar7 = puVar7 + 4;
    uVar3 = *puVar7;
    param_1 = param_1 + 4;
    if ((int)uVar3 < 0) {
      return param_3;
    }
  } while( true );
}



/* 80090bf8 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_narrow_beams_80090bf8(undefined4 *param_1,int param_2,uint *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  uint *puVar7;
  int *piVar8;
  int iVar9;
  
  iVar2 = param_1[3];
  if (-1 < iVar2) {
    gte_ldRGB(0x2e838383);
    gte_ldfcdir(0,0,0);
    piVar8 = param_1 + 3;
    puVar7 = param_3 + 9;
    iVar1 = (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x24) << 0x10;
    iVar9 = iVar1 >> 0xf;
    iVar1 = iVar1 >> 0x12;
    while (-1 < iVar2) {
      uVar3 = _DAT_1f80000c;
      if (iVar2 != 0) {
        iVar4 = (int)*(short *)(piVar8 + -1);
        iVar6 = (int)*(short *)((int)piVar8 + -2);
        if ((iVar1 < iVar4) && (iVar1 < iVar6)) {
          if (iVar2 < 0x1c) {
            iVar2 = (0x1c - iVar2) * 0x80;
          }
          else {
            iVar2 = 0;
          }
          gte_ldIR0(iVar2);
          uVar3 = *param_1;
          _DAT_1f800008 = piVar8[-2];
          gte_dpcs_b();
          _DAT_1f800014 = iVar9 / iVar4;
          if (iVar4 == 0) {
            trap(0x1c00);
          }
          if ((iVar4 == -1) && (iVar9 == -0x80000000)) {
            trap(0x1800);
          }
          _DAT_1f800010 = iVar9 / iVar6;
          if (iVar6 == 0) {
            trap(0x1c00);
          }
          if ((iVar6 == -1) && (iVar9 == -0x80000000)) {
            trap(0x1800);
          }
          if (_DAT_1f800014 < 1) {
            _DAT_1f800014 = 1;
          }
          if (_DAT_1f800010 < 1) {
            _DAT_1f800010 = 1;
          }
          gte_stRGB2();
          iVar2 = (int)_DAT_1f800008;
          _DAT_1f80000c = (short)uVar3;
          if (((iVar2 + _DAT_1f800014 < 0xa1) || (_DAT_1f80000c + _DAT_1f800010 < 0xa1)) &&
             ((-0xa1 < iVar2 - _DAT_1f800014 || (-0xa1 < _DAT_1f80000c - _DAT_1f800010)))) {
            _DAT_1f80000a = (short)((uint)_DAT_1f800008 >> 0x10);
            iVar2 = (int)_DAT_1f80000a;
            _DAT_1f80000e = (short)((uint)uVar3 >> 0x10);
            if (((iVar2 + _DAT_1f800014 < 0x79) || (_DAT_1f80000e + _DAT_1f800010 < 0x79)) &&
               ((-0x79 < iVar2 - _DAT_1f800014 || (-0x79 < _DAT_1f80000e - _DAT_1f800010)))) {
              puVar5 = (uint *)((iVar4 + iVar6 >> 4) * 4 + param_2);
              _DAT_1f80000c = uVar3;
              *param_3 = *puVar5 | 0x9000000;
              *puVar5 = (uint)param_3 & 0xffffff;
              *(undefined2 *)(puVar7 + -2) = 0x9fb0;
              puVar7[-4] = 0x3860bf;
              puVar7[-6] = 0x449660b0;
              *(undefined2 *)puVar7 = 0x9fbf;
              resident_beam_quad_corners_8008de18(param_3,0x1f800000);
              puVar7 = puVar7 + 10;
              param_3 = param_3 + 10;
              uVar3 = _DAT_1f80000c;
            }
          }
        }
      }
      _DAT_1f80000c = uVar3;
      piVar8 = piVar8 + 4;
      param_1 = param_1 + 4;
      iVar2 = *piVar8;
    }
  }
  return param_3;
}



/* 80090ed0 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_medium_beams_80090ed0(undefined4 *param_1,int param_2,uint *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  int *piVar9;
  
  iVar6 = param_1[3];
  if (-1 < iVar6) {
    gte_ldRGB(0x2e838383);
    gte_ldfcdir(0,0,0);
    piVar9 = param_1 + 3;
    puVar8 = param_3 + 9;
    iVar2 = (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x24) << 0x10;
    iVar1 = (iVar2 >> 0x10) * 3;
    iVar2 = iVar2 >> 0x12;
    while (-1 < iVar6) {
      uVar3 = _DAT_1f80000c;
      if (iVar6 != 0) {
        iVar4 = (int)*(short *)(piVar9 + -1);
        iVar7 = (int)*(short *)((int)piVar9 + -2);
        if ((iVar2 < iVar4) && (iVar2 < iVar7)) {
          if (iVar6 < 0x1c) {
            iVar6 = (0x1c - iVar6) * 0x80;
          }
          else {
            iVar6 = 0;
          }
          gte_ldIR0(iVar6);
          uVar3 = *param_1;
          _DAT_1f800008 = piVar9[-2];
          gte_dpcs_b();
          _DAT_1f800014 = iVar1 / iVar4;
          if (iVar4 == 0) {
            trap(0x1c00);
          }
          if ((iVar4 == -1) && (iVar1 == -0x80000000)) {
            trap(0x1800);
          }
          _DAT_1f800010 = iVar1 / iVar7;
          if (iVar7 == 0) {
            trap(0x1c00);
          }
          if ((iVar7 == -1) && (iVar1 == -0x80000000)) {
            trap(0x1800);
          }
          if (_DAT_1f800014 < 1) {
            _DAT_1f800014 = 1;
          }
          if (_DAT_1f800010 < 1) {
            _DAT_1f800010 = 1;
          }
          gte_stRGB2();
          iVar6 = (int)_DAT_1f800008;
          _DAT_1f80000c = (short)uVar3;
          if (((iVar6 + _DAT_1f800014 < 0xa1) || (_DAT_1f80000c + _DAT_1f800010 < 0xa1)) &&
             ((-0xa1 < iVar6 - _DAT_1f800014 || (-0xa1 < _DAT_1f80000c - _DAT_1f800010)))) {
            _DAT_1f80000a = (short)((uint)_DAT_1f800008 >> 0x10);
            iVar6 = (int)_DAT_1f80000a;
            _DAT_1f80000e = (short)((uint)uVar3 >> 0x10);
            if (((iVar6 + _DAT_1f800014 < 0x79) || (_DAT_1f80000e + _DAT_1f800010 < 0x79)) &&
               ((-0x79 < iVar6 - _DAT_1f800014 || (-0x79 < _DAT_1f80000e - _DAT_1f800010)))) {
              puVar5 = (uint *)((iVar4 + iVar7 >> 4) * 4 + param_2);
              _DAT_1f80000c = uVar3;
              *param_3 = *puVar5 | 0x9000000;
              *puVar5 = (uint)param_3 & 0xffffff;
              *(undefined2 *)(puVar8 + -2) = 0x9fc0;
              puVar8[-4] = 0x3860cf;
              puVar8[-6] = 0x44d660c0;
              *(undefined2 *)puVar8 = 0x9fcf;
              resident_beam_quad_corners_8008de18(param_3,0x1f800000);
              puVar8 = puVar8 + 10;
              param_3 = param_3 + 10;
              uVar3 = _DAT_1f80000c;
            }
          }
        }
      }
      _DAT_1f80000c = uVar3;
      piVar9 = piVar9 + 4;
      param_1 = param_1 + 4;
      iVar6 = *piVar9;
    }
  }
  return param_3;
}



/* 800911b0 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2, trap */


uint * resident_draw_beam_squares_800911b0(int param_1,int param_2,uint *param_3)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  
  iVar10 = *(int *)(param_1 + 0xc);
  if (iVar10 < 0) {
    return param_3;
  }
  iVar4 = (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x24) << 0x10;
  iVar13 = (iVar4 >> 0x10) * 0x14;
  gte_ldRGB(0x2e838383);
  gte_ldfcdir(0,0,0);
  piVar12 = (int *)(param_1 + 0xc);
  puVar8 = param_3 + 9;
  do {
    if (iVar10 != 0) {
      iVar9 = (int)*(short *)((int)piVar12 + -2);
      iVar6 = piVar12[-2];
      iVar11 = iVar6 >> 0x10;
      if (iVar4 >> 0x11 < iVar9) {
        iVar7 = (int)(short)iVar6;
        if (iVar7 < 0) {
          iVar7 = -iVar7;
        }
        if (iVar7 < 0xab) {
          if (iVar11 < 0) {
            iVar11 = -iVar11;
          }
          if (iVar11 < 0x83) {
            if (iVar10 < 0x1c) {
              iVar10 = (0x1c - iVar10) * 0x80;
            }
            else {
              iVar10 = 0;
            }
            gte_ldIR0(iVar10);
            puVar5 = (uint *)((iVar9 >> 3) * 4 + param_2);
            *param_3 = *puVar5 | 0x9000000;
            *puVar5 = (uint)param_3 & 0xffffff;
            gte_dpcs_b();
            iVar10 = iVar13 / iVar9;
            if (iVar9 == 0) {
              trap(0x1c00);
            }
            if ((iVar9 == -1) && (iVar13 == -0x80000000)) {
              trap(0x1800);
            }
            sVar2 = (short)(iVar10 >> 1);
            if (iVar10 < 2) {
              iVar10 = 2;
              sVar2 = 1;
            }
            sVar1 = (short)iVar6 - sVar2;
            sVar2 = (short)((uint)iVar6 >> 0x10) - sVar2;
            sVar3 = sVar1 + (short)iVar10;
            *(short *)(puVar8 + -1) = sVar3;
            *(short *)(puVar8 + -5) = sVar3;
            sVar3 = sVar2 + (short)iVar10;
            *(short *)((int)puVar8 + -2) = sVar3;
            *(short *)((int)puVar8 + -10) = sVar3;
            *(undefined2 *)(puVar8 + -2) = 0x7fe0;
            *(short *)(puVar8 + -3) = sVar1;
            *(short *)(puVar8 + -7) = sVar1;
            *(short *)((int)puVar8 + -0x12) = sVar2;
            *(short *)((int)puVar8 + -0x1a) = sVar2;
            puVar8[-6] = 0x451660e0;
            puVar8[-4] = 0x3860ff;
            *(undefined2 *)puVar8 = 0x7fff;
            gte_stRGB2();
            puVar8 = puVar8 + 10;
            param_3 = param_3 + 10;
          }
        }
      }
    }
    piVar12 = piVar12 + 4;
    iVar10 = *piVar12;
  } while (-1 < iVar10);
  return param_3;
}



/* 80091370 */
/* upstream candidate. loop / visible returns param_3 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_draw_broad_beams_80091370(undefined4 *param_1,int param_2,uint *param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int *piVar8;
  int iVar9;
  
  iVar5 = param_1[3];
  if (-1 < iVar5) {
    gte_ldRGB(0x2e838383);
    gte_ldfcdir(0,0,0);
    piVar8 = param_1 + 3;
    puVar7 = param_3 + 9;
    iVar1 = (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x24) << 0x10;
    iVar9 = (iVar1 >> 0x10) * 6;
    iVar1 = iVar1 >> 0x12;
    while (-1 < iVar5) {
      uVar2 = _DAT_1f80000c;
      if (iVar5 != 0) {
        iVar3 = (int)*(short *)(piVar8 + -1);
        iVar6 = (int)*(short *)((int)piVar8 + -2);
        if ((iVar1 < iVar3) && (iVar1 < iVar6)) {
          if (iVar5 < 0xe) {
            iVar5 = (0xe - iVar5) * 0x100;
          }
          else {
            iVar5 = 0;
          }
          gte_ldIR0(iVar5);
          uVar2 = *param_1;
          _DAT_1f800008 = piVar8[-2];
          gte_dpcs_b();
          _DAT_1f800014 = iVar9 / iVar3;
          if (iVar3 == 0) {
            trap(0x1c00);
          }
          if ((iVar3 == -1) && (iVar9 == -0x80000000)) {
            trap(0x1800);
          }
          _DAT_1f800010 = iVar9 / iVar6;
          if (iVar6 == 0) {
            trap(0x1c00);
          }
          if ((iVar6 == -1) && (iVar9 == -0x80000000)) {
            trap(0x1800);
          }
          if (_DAT_1f800014 < 1) {
            _DAT_1f800014 = 1;
          }
          if (_DAT_1f800010 < 1) {
            _DAT_1f800010 = 1;
          }
          gte_stRGB2();
          iVar5 = (int)_DAT_1f800008;
          _DAT_1f80000c = (short)uVar2;
          if (((iVar5 + _DAT_1f800014 < 0xa1) || (_DAT_1f80000c + _DAT_1f800010 < 0xa1)) &&
             ((-0xa1 < iVar5 - _DAT_1f800014 || (-0xa1 < _DAT_1f80000c - _DAT_1f800010)))) {
            _DAT_1f80000a = (short)((uint)_DAT_1f800008 >> 0x10);
            iVar5 = (int)_DAT_1f80000a;
            _DAT_1f80000e = (short)((uint)uVar2 >> 0x10);
            if (((iVar5 + _DAT_1f800014 < 0x79) || (_DAT_1f80000e + _DAT_1f800010 < 0x79)) &&
               ((-0x79 < iVar5 - _DAT_1f800014 || (-0x79 < _DAT_1f80000e - _DAT_1f800010)))) {
              puVar4 = (uint *)((iVar3 + iVar6 >> 4) * 4 + param_2);
              _DAT_1f80000c = uVar2;
              *param_3 = *puVar4 | 0x9000000;
              *puVar4 = (uint)param_3 & 0xffffff;
              *(undefined2 *)(puVar7 + -2) = 0x9fd0;
              puVar7[-4] = 0x3860df;
              puVar7[-6] = 0x455660d0;
              *(undefined2 *)puVar7 = 0x9fdf;
              resident_beam_quad_corners_8008de18(param_3,0x1f800000);
              puVar7 = puVar7 + 10;
              param_3 = param_3 + 10;
              uVar2 = _DAT_1f80000c;
            }
          }
        }
      }
      _DAT_1f80000c = uVar2;
      piVar8 = piVar8 + 4;
      param_1 = param_1 + 4;
      iVar5 = *piVar8;
    }
  }
  return param_3;
}



/* 80091654 */
/* upstream candidate. loop */


void resident_sparks_update_80091654(ushort *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = (uint)*param_1;
  uVar1 = 1;
  if (uVar3 != 0) {
    uVar2 = (uint)param_1[1];
    uVar4 = uVar3;
    do {
      if ((uVar3 & 1) != 0) {
        if ((uVar2 & uVar1) == 0) {
          uVar4 = uVar4 & ~uVar1;
        }
        else {
          uVar2 = uVar2 & ~uVar1;
        }
      }
      uVar3 = uVar3 >> 1;
      uVar1 = uVar1 << 1;
    } while (uVar3 != 0);
    *param_1 = (ushort)uVar4;
    param_1[1] = (ushort)uVar2;
  }
  return;
}



/* 800916a8 */
/* upstream candidate. visible returns param_1 / invokes gte_gpf12, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldTRX, gte_ldTRY, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_rtps_b, gte_rtpt_b, gte_stMAC1, gte_stMAC2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


uint * resident_effect_round_end_800916a8(uint *param_1,int param_2,int *param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint *puVar9;
  uint *puVar10;
  
  if (*param_3 == 0) {
    iVar2 = resident_screen_outcode_800965d4(param_3 + 3);
    param_3[2] = iVar2;
    param_3[6] = param_3[2];
    param_3[7] = param_3[3];
    param_3[4] = param_3[6];
    param_3[5] = param_3[7];
  }
  else {
    gte_ldTRX((int)(short)param_3[3]);
    gte_ldTRY(param_3[3] >> 0x10);
    gte_ldIR0(*param_3);
    gte_ldIR1((int)(short)(&DAT_800b7104)[*(uint *)(param_2 + 0x20) & 0xfff]);
    gte_ldIR2((int)(&DAT_800b7104)[*(uint *)(param_2 + 0x20) & 0xfff] >> 0x10);
    gte_gpf12();
    uVar3 = resident_screen_outcode_800965d4(param_3 + 3);
    iVar2 = gte_stMAC1();
    uVar6 = gte_stMAC2();
    gte_ldR11R12(uVar6 & 0xffff | iVar2 * -0x10000);
    gte_ldR22R23(uVar6 & 0xffff);
    gte_ldR13R21(iVar2 << 0x10);
    gte_ldR31R32(0);
    gte_ldR33(0x1000);
    gte_ldVXY0(0x10000000);
    param_3[2] = uVar3;
    uVar6 = *(uint *)(param_2 + 0x24);
    gte_rtps_b();
    iVar2 = (int)uVar6 / 3 + ((int)uVar6 >> 0x1f);
    uVar7 = (&DAT_800b7104)[uVar6 & 0xfff];
    uVar8 = (&DAT_800b7104)[iVar2 - ((int)uVar6 >> 0x1f) & 0xfff];
    *(undefined4 *)(param_2 + 0x2c) = (&DAT_800b7104)[(int)(uVar6 << 1) / 3 & 0xfff];
    *(undefined4 *)(param_2 + 0x30) = uVar7;
    *(undefined4 *)(param_2 + 0x28) = uVar8;
    gte_stSXY2();
    gte_ldVXY0(param_2 + 0x28);
    gte_ldVXY1(param_2 + 0x2c);
    gte_ldVXY2(param_2 + 0x30);
    uVar6 = (uint)*(short *)(param_2 + 0x2c);
    gte_rtpt_b();
    sVar1 = *(short *)(param_2 + 0x30);
    *(short *)(param_2 + 0x28) = -*(short *)(param_2 + 0x28);
    *(short *)(param_2 + 0x2c) = -*(short *)(param_2 + 0x2c);
    *(short *)(param_2 + 0x30) = -sVar1;
    if (uVar3 != 0) {
      uVar7 = resident_screen_outcode_800965d4(param_2 + 0x34,(int)sVar1,iVar2,0x1000);
      *(undefined4 *)(param_2 + 0x40) = uVar7;
    }
    gte_stSXY0();
    gte_stSXY1();
    gte_stSXY2();
    gte_ldVXY0(param_2 + 0x28);
    gte_ldVXY1(param_2 + 0x2c);
    gte_ldVXY2(param_2 + 0x30);
    uVar4 = resident_screen_outcode_800965d4(param_3 + 5);
    gte_rtpt_b();
    param_3[4] = uVar4;
    if (uVar3 != 0) {
      uVar6 = resident_screen_outcode_800965d4(param_2 + 0x38);
      *(uint *)(param_2 + 0x44) = uVar6;
      uVar6 = uVar6 & uVar3 & uVar4;
      if (uVar6 != 0) {
        uVar5 = resident_screen_outcode_800965d4(param_2 + 0x3c);
        uVar6 = uVar6 & uVar5;
      }
    }
    puVar9 = param_1;
    if ((uVar3 & uVar6) == 0) {
      puVar9 = param_1 + 9;
      *param_1 = (uint)puVar9 & 0xffffff | 0x8000000;
      uVar4 = param_3[3];
      uVar6 = param_3[1];
      param_1[2] = param_3[5];
      param_1[4] = uVar4;
      param_1[3] = uVar6;
      uVar4 = *(uint *)(param_2 + 0x3c);
      uVar6 = *(uint *)(param_2 + 0x38);
      param_1[7] = 0x3a020202;
      param_1[5] = 0x3a020202;
      param_1[1] = 0x3a020202;
      param_1[6] = uVar4;
      param_1[8] = uVar6;
    }
    gte_stSXY0();
    uVar4 = uVar3 & uVar4;
    if (uVar3 != 0) {
      uVar6 = resident_screen_outcode_800965d4(param_2 + 0x3c);
      uVar3 = uVar3 & uVar6;
      uVar6 = *(uint *)(param_2 + 0x44);
      uVar4 = uVar3 & *(uint *)(param_2 + 0x40);
    }
    puVar10 = puVar9;
    if ((uVar4 & uVar6) == 0) {
      puVar10 = puVar9 + 9;
      *puVar9 = (uint)puVar10 & 0xffffff | 0x8000000;
      uVar4 = param_3[3];
      uVar6 = param_3[1];
      puVar9[2] = *(uint *)(param_2 + 0x38);
      puVar9[4] = uVar4;
      puVar9[3] = uVar6;
      uVar4 = *(uint *)(param_2 + 0x34);
      uVar6 = *(uint *)(param_2 + 0x3c);
      puVar9[7] = 0x3a020202;
      puVar9[5] = 0x3a020202;
      puVar9[1] = 0x3a020202;
      puVar9[6] = uVar4;
      puVar9[8] = uVar6;
    }
    gte_stSXY1();
    gte_stSXY2();
    uVar6 = resident_screen_outcode_800965d4(param_3 + 7);
    param_3[6] = uVar6;
    if (((uVar3 & uVar6) == 0) ||
       (uVar4 = resident_screen_outcode_800965d4(param_2 + 0x38), param_1 = puVar10, (uVar3 & uVar6 & uVar4) == 0)) {
      param_1 = puVar10 + 9;
      *puVar10 = (uint)param_1 & 0xffffff | 0x8000000;
      uVar6 = param_3[3];
      uVar3 = param_3[1];
      puVar10[2] = param_3[7];
      puVar10[4] = uVar6;
      puVar10[3] = uVar3;
      uVar6 = *(uint *)(param_2 + 0x38);
      uVar3 = *(uint *)(param_2 + 0x3c);
      puVar10[7] = 0x3a020202;
      puVar10[5] = 0x3a020202;
      puVar10[1] = 0x3a020202;
      puVar10[6] = uVar6;
      puVar10[8] = uVar3;
    }
  }
  return param_1;
}



/* 80091a70 */
/* upstream candidate. loop / visible returns param_1 / invokes gte_gpf12_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldTRX, gte_ldTRY, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_rtpt_b, gte_stMAC1, gte_stMAC2, gte_stSXY0, gte_stSXY1, gte_stSXY2 */


uint * resident_effect_round_disc_80091a70(uint *param_1,int param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  uint *puVar8;
  
  if (*param_3 != 0) {
    gte_ldTRX((int)(short)param_3[3]);
    gte_ldTRY(param_3[3] >> 0x10);
    iVar4 = (&DAT_800b7104)[*(uint *)(param_2 + 0x20) & 0xfff];
    gte_ldIR0(*param_3);
    gte_ldIR1((int)(short)iVar4);
    gte_ldIR2(iVar4 >> 0x10);
    *(undefined4 *)(param_2 + 0x28) = 0x10000000;
    gte_gpf12_b();
    uVar1 = resident_screen_outcode_800965d4(param_3 + 3,iVar4);
    iVar4 = gte_stMAC1();
    uVar2 = gte_stMAC2();
    gte_ldR11R12(uVar2 & 0xffff | iVar4 * -0x10000);
    gte_ldR22R23(uVar2 & 0xffff);
    gte_ldR13R21(iVar4 << 0x10);
    gte_ldR31R32(0);
    gte_ldR33(0x1000);
    uVar2 = 0;
    iVar4 = 0x400;
    *(undefined4 *)(param_2 + 0x2c) = 0xec8061f;
    *(undefined4 *)(param_2 + 0x30) = 0xb500b50;
    puVar8 = param_1;
    do {
      gte_ldVXY0(param_2 + 0x28);
      gte_ldVXY1(param_2 + 0x2c);
      gte_ldVXY2(param_2 + 0x30);
      uVar7 = param_3[1];
      uVar5 = param_3[3];
      gte_rtpt_b();
      puVar8[5] = 0x30303;
      puVar8[7] = 0x30303;
      puVar8[1] = 0x3a030303;
      puVar8[3] = uVar7;
      puVar8[4] = uVar5;
      if ((uVar2 & 1) == 0) {
        *(short *)(param_2 + 0x28) = -*(short *)(param_2 + 0x28);
        *(short *)(param_2 + 0x2c) = -*(short *)(param_2 + 0x2c);
        *(short *)(param_2 + 0x30) = -*(short *)(param_2 + 0x30);
      }
      else {
        uVar6 = *(undefined4 *)((int)&DAT_800b7504 + iVar4);
        uVar3 = *(undefined4 *)((int)&DAT_800b7904 + iVar4);
        *(undefined4 *)(param_2 + 0x28) = *(undefined4 *)((int)&DAT_800b7104 + iVar4);
        *(undefined4 *)(param_2 + 0x2c) = uVar6;
        *(undefined4 *)(param_2 + 0x30) = uVar3;
      }
      if (uVar1 == 0) {
        gte_stSXY0();
        gte_stSXY1();
        gte_stSXY2();
LAB_80091c88:
        param_1 = puVar8 + 9;
        *puVar8 = (uint)param_1 & 0xffffff | 0x8000000;
      }
      else {
        gte_stSXY0();
        gte_stSXY1();
        gte_stSXY2();
        uVar5 = resident_screen_outcode_800965d4(param_2 + 0x34);
        if ((uVar1 & uVar5) == 0) {
LAB_80091c60:
          uVar7 = *(uint *)(param_2 + 0x38);
          uVar5 = *(uint *)(param_2 + 0x3c);
          puVar8[2] = *(uint *)(param_2 + 0x34);
          puVar8[6] = uVar7;
          puVar8[8] = uVar5;
          goto LAB_80091c88;
        }
        uVar7 = resident_screen_outcode_800965d4(param_2 + 0x38);
        uVar7 = uVar1 & uVar5 & uVar7;
        if ((uVar7 == 0) ||
           (uVar5 = resident_screen_outcode_800965d4(param_2 + 0x3c), param_1 = puVar8, (uVar7 & uVar5) == 0))
        goto LAB_80091c60;
      }
      uVar2 = uVar2 + 1;
      iVar4 = iVar4 + 0x400;
      puVar8 = param_1;
    } while ((int)uVar2 < 8);
  }
  return param_1;
}



/* 80091ce8 */
/* upstream candidate. invokes gte_ReadRotMatrix, gte_SetRotMatrix, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, ratan2, trap */


void resident_effect_rounded_segment_80091ce8(int param_1,int *param_2,int *param_3,MATRIX *param_4)

{
  short sVar1;
  short sVar2;
  long lVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  undefined4 uVar12;
  uint *puVar13;
  int iVar14;
  undefined8 uVar15;
  
  sVar1 = *(short *)(param_2 + 3);
  sVar2 = *(short *)(param_3 + 3);
  iVar9 = (int)*(short *)((int)param_2 + 0xe) - (int)*(short *)((int)param_3 + 0xe);
  lVar3 = ratan2(-((int)sVar1 - (int)sVar2),iVar9);
  *(long *)param_4[1].m[0] = lVar3;
  iVar4 = resident_length3_80083f40((int)sVar1 - (int)sVar2,iVar9,0);
  iVar14 = 0x1f800000;
  gte_ReadRotMatrix(param_4);
  uVar7 = (uint)*(ushort *)(iVar14 + 0x1a);
  gte_ldVZ0(uVar7);
  gte_ldVZ1(uVar7);
  gte_ldVZ2(uVar7);
  gte_ldTRZ(0);
  uVar12 = *(undefined4 *)(iVar14 + 4);
  iVar8 = *param_2 - *param_3;
  iVar9 = iVar8;
  if (iVar8 < 0) {
    iVar9 = -iVar8;
  }
  if (iVar9 < iVar4) {
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar8 * 0x4000 == -0x80000000)) {
      trap(0x1800);
    }
    iVar9 = resident_asin_table_80030eb8((iVar8 * 0x4000) / iVar4);
    *(int *)(param_4[1].m[0] + 2) = (iVar9 >> 2) + 0x400;
    uVar12 = resident_effect_round_end_800916a8(uVar12,param_4,param_2);
    iVar4 = *(int *)param_4[1].m[0];
    *(int *)(param_4[1].m[0] + 2) = 0x400 - (iVar9 >> 2);
    *(int *)param_4[1].m[0] = iVar4 + 0x800;
    puVar5 = (uint *)resident_effect_round_end_800916a8(uVar12,param_4,param_3);
    uVar6 = param_2[2];
    uVar7 = param_3[2];
    puVar13 = puVar5;
    if ((uVar6 & uVar7 & param_2[4] & param_3[6]) == 0) {
      puVar13 = puVar5 + 9;
      *puVar5 = (uint)puVar13 & 0xffffff | 0x8000000;
      uVar10 = param_3[3];
      puVar5[2] = param_2[3];
      puVar5[4] = uVar10;
      uVar10 = param_3[7];
      puVar5[6] = param_2[5];
      puVar5[8] = uVar10;
      uVar10 = param_2[1];
      uVar11 = param_3[1];
      puVar5[7] = 0x20202;
      puVar5[5] = 0x20202;
      puVar5[1] = uVar10 & 0xffffff | 0x3a000000;
      puVar5[3] = uVar11;
    }
    uVar15 = CONCAT44(param_3[4],puVar13);
    if ((uVar6 & uVar7 & param_2[6] & param_3[4]) == 0) {
      *puVar13 = (uint)(puVar13 + 9) & 0xffffff | 0x8000000;
      uVar7 = param_3[3];
      puVar13[2] = param_2[3];
      puVar13[4] = uVar7;
      uVar7 = param_3[5];
      puVar13[6] = param_2[7];
      puVar13[8] = uVar7;
      uVar7 = param_2[1];
      uVar6 = param_3[1];
      uVar15 = CONCAT44(0x3a000000,puVar13 + 9);
      puVar13[7] = 0x20202;
      puVar13[5] = 0x20202;
      puVar13[1] = uVar7 & 0xffffff | 0x3a000000;
      puVar13[3] = uVar6;
    }
  }
  else {
    if (-1 < iVar8) {
      param_3 = param_2;
    }
    uVar15 = resident_effect_round_disc_80091a70(uVar12,param_4,param_3);
  }
  iVar4 = (int)uVar15;
  iVar9 = *(int *)(iVar14 + 4);
  if (iVar9 != iVar4) {
    uVar7 = param_1 + 2U & 3;
    uVar6 = iVar4 - 0x22U & 3;
    puVar13 = (uint *)((iVar4 - 0x22U) - uVar6);
    *puVar13 = *puVar13 & -1 << (uVar6 + 1) * 8 |
               (*(int *)((param_1 + 2U) - uVar7) << (3 - uVar7) * 8 |
               (uint)((ulonglong)uVar15 >> 0x20) & 0xffffffffU >> (uVar7 + 1) * 8) >>
               (3 - uVar6) * 8;
    uVar7 = param_1 + 2U & 3;
    puVar13 = (uint *)((param_1 + 2U) - uVar7);
    *puVar13 = *puVar13 & -1 << (uVar7 + 1) * 8 | (uint)(iVar9 << 8) >> (3 - uVar7) * 8;
    *(int *)(iVar14 + 4) = iVar4;
  }
  gte_SetRotMatrix(param_4);
  gte_ldTRX(0);
  gte_ldTRY(0);
  return;
}



/* 80092014 */
/* upstream candidate. visible returns 0x7fffffff / invokes gte_ldLZCS, gte_ldsv_, gte_sqr0_b, gte_stLZCR, read_mt, trap */


int resident_effect_plane_distance_80092014(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = param_1[1];
  gte_ldsv_(*param_1,iVar2,param_1[2]);
  gte_sqr0_b(0);
  iVar4 = *param_1 * *param_2;
  iVar5 = param_2[2] * param_1[2];
  iVar1 = iVar4 + param_2[1] * iVar2 + iVar5;
  read_mt(iVar4,iVar2,iVar5);
  iVar5 = iVar4 + iVar2 + iVar5;
  gte_ldLZCS(iVar5);
  if (iVar5 < 1) {
    return 0x7fffffff;
  }
  uVar3 = gte_stLZCR();
  uVar3 = uVar3 & 0xfe;
  if (uVar3 < 0x18) {
    iVar5 = iVar5 >> (0x18 - uVar3 & 0x1f);
  }
  else {
    iVar5 = iVar5 << (uVar3 - 0x18 & 0x1f);
  }
  iVar5 = ((int)*(short *)(&DAT_800b6dd4 + (iVar5 + -0x40) * 2) <<
          ((int)(0x1f - uVar3) >> 1 & 0x1fU)) >> 0xc;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  return iVar1 / iVar5;
}



/* 8009211c */
/* upstream candidate. invokes gte_intpl, gte_ldIR0, gte_ldfcdir, gte_ldlvl, gte_stlvnl */


void resident_effect_interpolate_8009211c(VECTOR *param_1,undefined4 *param_2,VECTOR *param_3,undefined4 param_4)

{
  gte_ldIR0(param_4);
  gte_ldlvl(param_1);
  gte_ldfcdir(*param_2,param_2[1],param_2[2]);
  gte_intpl();
  gte_stlvnl(param_3);
  return;
}



/* 80092168 */
/* upstream candidate. loop / visible returns 0, 1 / invokes gte_stH, trap */


undefined4 resident_clip_effect_segment_80092168(int param_1,int param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  
  iVar5 = *(int *)(param_1 + 8);
  iVar3 = *(int *)(param_2 + 8);
  if (iVar5 < param_3) {
    if (iVar3 < param_3) {
      return 0;
    }
  }
  else if (param_3 <= iVar3) goto LAB_80092230;
  iVar1 = (param_3 - iVar5) * 0x1000;
  iVar2 = iVar3 - iVar5;
  if (iVar2 == 0) {
    trap(0x1c00);
  }
  if ((iVar2 == -1) && (iVar1 == -0x80000000)) {
    trap(0x1800);
  }
  iVar4 = param_2;
  if (iVar5 < iVar3) {
    iVar4 = param_1;
  }
  resident_effect_interpolate_8009211c(param_1,param_2,iVar4,iVar1 / iVar2);
LAB_80092230:
  uVar6 = gte_stH();
  iVar3 = 0;
  puVar8 = param_4 + 0x10;
  param_4[4] = 0xffffff48;
  param_4[8] = 0xffffff48;
  *param_4 = 0xb8;
  param_4[1] = 0x90;
  param_4[2] = uVar6;
  param_4[5] = 0x90;
  param_4[6] = uVar6;
  param_4[9] = 0xffffff70;
  param_4[10] = uVar6;
  param_4[0xc] = 0xb8;
  param_4[0xd] = 0xffffff70;
  param_4[0xe] = uVar6;
  puVar7 = param_4;
  do {
    resident_outer_product0_800a72e4(puVar7,param_4 + (iVar3 + 1U & 3) * 4,puVar8);
    iVar5 = resident_effect_plane_distance_80092014(puVar8,param_1);
    iVar1 = resident_effect_plane_distance_80092014(puVar8,param_2);
    if (iVar5 < 0) {
      if (iVar1 < 0) {
        return 0;
      }
LAB_800922d8:
      iVar2 = iVar5 - iVar1;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (iVar5 << 0xc == -0x80000000)) {
        trap(0x1800);
      }
      iVar4 = param_2;
      if (iVar5 < iVar1) {
        iVar4 = param_1;
      }
      resident_effect_interpolate_8009211c(param_1,param_2,iVar4,(iVar5 << 0xc) / iVar2);
    }
    else if (iVar1 < 0) goto LAB_800922d8;
    iVar3 = iVar3 + 1;
    puVar7 = puVar7 + 4;
    if (3 < iVar3) {
      return 1;
    }
  } while( true );
}



/* 8009236c */
/* upstream candidate. invokes gte_SetRotMatrix, gte_dpct_b, gte_ldIR0, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldVXY0, gte_ldVXY1, gte_ldVZ0, gte_ldVZ1, gte_ldfcdir, gte_ldsv_, gte_rtir_b, gte_rtpt_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stRGB0, gte_stRGB1, gte_stSXY0, gte_stSXY1, trap */


void resident_draw_effect_segment_8009236c(int *param_1,int *param_2,short *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar5 = (int)param_3[1];
  uVar6 = (uint)*param_3;
  iVar2 = 0xc;
  if (iVar5 == 2) {
    iVar2 = 0xf;
  }
  iVar1 = *(int *)(param_3 + 2) - param_1[2] >> iVar2;
  if (iVar1 + 0x8000U < 0x10000) {
    iVar3 = *(int *)(param_3 + 4) - param_1[3] >> iVar2;
    if (iVar3 + 0x8000U < 0x10000) {
      iVar4 = *(int *)(param_3 + 6) - param_1[4] >> iVar2;
      if (iVar4 + 0x8000U < 0x10000) {
        gte_ldsv_(iVar1,iVar3,iVar4);
        iVar1 = *(int *)(param_3 + 8) - param_1[2] >> iVar2;
        gte_rtir_b();
        if (((iVar1 + 0x8000U < 0x10000) &&
            (iVar3 = *(int *)(param_3 + 10) - param_1[3] >> iVar2, iVar3 + 0x8000U < 0x10000)) &&
           (iVar4 = *(int *)(param_3 + 0xc) - param_1[4] >> iVar2, iVar4 + 0x8000U < 0x10000)) {
          gte_stMAC1();
          gte_stMAC2();
          gte_stMAC3();
          gte_ldsv_(iVar1,iVar3,iVar4);
          iVar1 = (int)((uint)*(ushort *)((int)param_1 + 0x1a) << 0x10) >> 0x12;
          gte_rtir_b();
          if (iVar1 < 1) {
            iVar1 = 1;
          }
          gte_stMAC1();
          gte_stMAC2();
          gte_stMAC3();
          iVar1 = resident_clip_effect_segment_80092168(param_2 + 1,param_2 + 5,iVar1,param_2 + 9);
          if (iVar1 != 0) {
            param_2[0x47] = 0x1000;
            param_2[0x49] = 0x1000;
            param_2[0x4b] = 0x1000;
            param_2[0x48] = 0;
            param_2[0x4a] = 0;
            gte_SetRotMatrix((MATRIX *)(param_2 + 0x47));
            iVar4 = param_2[3];
            gte_ldVXY0((uint)*(ushort *)(param_2 + 1) | param_2[2] << 0x10);
            gte_ldVZ0(iVar4);
            iVar3 = param_2[7];
            gte_ldVXY1((uint)*(ushort *)(param_2 + 5) | param_2[6] << 0x10);
            gte_ldVZ1(iVar3);
            iVar1 = iVar3;
            if (iVar4 < iVar3) {
              iVar1 = iVar4;
            }
            gte_rtpt_b();
            iVar1 = iVar1 >> (0xfU - iVar2 & 0x1f);
            if (iVar1 < 0xfff) {
              if (iVar1 < 0) {
                iVar1 = 0;
              }
            }
            else {
              iVar1 = 0xffe;
            }
            *param_2 = *param_1 + iVar1 * 4;
            if ((iVar5 != 3) &&
               (uVar6 = (uint)*(short *)(&DAT_800b7104 + (uVar6 & 0xfff)), uVar6 == 0)) {
              uVar6 = 0xfffff000;
            }
            gte_stSXY0();
            gte_stSXY1();
            gte_SetRotMatrix((MATRIX *)(param_2 + 0x3f));
            gte_ldfcdir(0x30,0x30,0x30);
            gte_ldIR0(uVar6);
            gte_ldRGB(0);
            gte_ldRGB0(0x279327);
            gte_ldRGB1(0x838383);
            if (iVar4 == 0) {
              iVar4 = 1;
            }
            if (iVar3 == 0) {
              iVar3 = 1;
            }
            gte_dpct_b();
            if (iVar5 == 3) {
              iVar5 = (uint)*(byte *)(param_3 + 2) * (int)*(short *)((int)param_1 + 0x1a);
              if (iVar4 == 0) {
                trap(0x1c00);
              }
              if ((iVar4 == -1) && (iVar5 == -0x80000000)) {
                trap(0x1800);
              }
              iVar2 = (uint)*(byte *)(param_3 + 4) * (int)*(short *)((int)param_1 + 0x1a);
              if (iVar3 == 0) {
                trap(0x1c00);
              }
              if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
                trap(0x1800);
              }
            }
            else {
              iVar2 = 8;
              if (iVar5 == 2) {
                iVar2 = 0xc;
              }
              iVar2 = iVar2 * *(short *)((int)param_1 + 0x1a);
              if (iVar4 == 0) {
                trap(0x1c00);
              }
              if ((iVar4 == -1) && (iVar2 == -0x80000000)) {
                trap(0x1800);
              }
              if (iVar3 == 0) {
                trap(0x1c00);
              }
              iVar5 = iVar2;
              if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
                trap(0x1800);
              }
            }
            iVar5 = iVar5 / iVar4;
            iVar2 = iVar2 / iVar3;
            if (iVar5 < 2) {
              iVar5 = 2;
            }
            if (iVar2 < 2) {
              iVar2 = 2;
            }
            param_2[0x1d] = iVar5;
            param_2[0x25] = iVar2;
            iVar1 = gte_stRGB0();
            iVar3 = gte_stRGB1();
            param_2[0x26] = iVar1;
            param_2[0x1e] = iVar1;
            resident_effect_rounded_segment_80091ce8(*param_2,param_2 + 0x1d,param_2 + 0x25,param_2 + 0x2d);
            param_2[0x1d] = iVar5 >> 1;
            param_2[0x26] = iVar3;
            param_2[0x1e] = iVar3;
            param_2[0x25] = iVar2 >> 1;
            resident_effect_rounded_segment_80091ce8(*param_2,param_2 + 0x1d,param_2 + 0x25,param_2 + 0x2d);
          }
        }
      }
    }
  }
  return;
}



/* 80092850 */
/* upstream candidate. loop / invokes gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_draw_effect_segments_80092850(ushort *param_1)

{
  uint uVar1;
  
  uVar1 = (uint)*param_1;
  param_1 = param_1 + 2;
  if (uVar1 != 0) {
    _DAT_1f800118 = gte_stR11R12();
    _DAT_1f80011c = gte_stR13R21();
    _DAT_1f800120 = gte_stR22R23();
    _DAT_1f800124 = gte_stR31R32();
    _DAT_1f800128 = gte_stR33();
    do {
      if ((uVar1 & 1) != 0) {
        resident_draw_effect_segment_8009236c(0x1f800000,&DAT_1f80001c,param_1);
      }
      uVar1 = uVar1 >> 1;
      param_1 = param_1 + 0xe;
    } while (uVar1 != 0);
  }
  return;
}



/* 800928f4 */
/* upstream candidate. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_screen_flash_update_800928f4(int *param_1)

{
  undefined4 uVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  if (*param_1 != 0) {
    iVar5 = (int)*(short *)((int)param_1 + 6);
    if (iVar5 < 0x31) {
      *(short *)((int)param_1 + 6) = *(short *)((int)param_1 + 6) + 1;
      if (iVar5 - 4U < 0xd) {
        if (iVar5 < 8) {
          iVar4 = (8 - iVar5) * 0x100;
        }
        else {
          iVar4 = (iVar5 + -8) * 0x40;
        }
        resident_spark_add_80083054(param_1 + 8,param_1 + 5,iVar4,2);
      }
      if (iVar5 - 4U < 5) {
        _DAT_1f800000 = 0xff60;
        _DAT_1f800002 = 0xff88;
        _DAT_1f800004 = 0x140;
        _DAT_1f800006 = 0xf0;
        uVar1 = resident_entry_80093b2c(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),
                             0x1f800000,(0x400 >> (iVar5 - 4U & 0x1f)) + 0x100);
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
      }
      if ((iVar5 == 9) &&
         (puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6), puVar2 != (undefined2 *)0x0
         )) {
        *puVar2 = 0;
        iVar4 = rand();
        puVar2[1] = ((ushort)iVar4 & 7) + 0x3c;
        *(int *)(puVar2 + 2) = param_1[2];
        *(int *)(puVar2 + 4) = param_1[3];
        iVar4 = param_1[4];
        puVar2[8] = 0x400;
        puVar2[9] = 0;
        puVar2[10] = 1;
        *(int *)(puVar2 + 6) = iVar4;
        iVar4 = rand();
        puVar2[0xb] = ((ushort)iVar4 & 0xff) + 2000;
      }
      if (0xf < iVar5) {
        uVar3 = rand();
        uVar1 = resident_noise_overlay_80084474(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),
                             (0x30 - iVar5) * 0x20 + (uVar3 & 0x1ff));
        *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
      }
    }
    else {
      *param_1 = 0;
    }
  }
  return;
}



/* 80092ab8 */
/* upstream candidate. loop */


void resident_transient_particles_clear_80092ab8(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = iGp0000041c;
  do {
    uVar1 = *(uint *)(iVar2 + 0x108c);
    iVar3 = iVar3 + 1;
    *(undefined4 *)(iVar2 + 0x108c) = 0;
    *(uint *)(iVar2 + 0x600) = *(uint *)(iVar2 + 0x600) & ~uVar1;
    iVar2 = iVar2 + 4;
  } while (iVar3 < 3);
  *(undefined4 *)(iGp0000041c + 0x33c0) = 0;
  *(undefined4 *)(iGp0000041c + 0x3964) = 0;
  *(undefined4 *)(iGp0000041c + 0x3b28) = 0;
  return;
}



/* 80092b04 */
/* upstream candidate. loop / visible returns 0 */


int resident_transient_particle_alloc_80092b04(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  
  iVar4 = 0;
  iVar3 = 0xc;
  puVar6 = (uint *)(iGp0000041c + 0x600);
  do {
    uVar2 = *puVar6;
    iVar4 = iVar4 + 1;
    if (uVar2 != 0xffffffff) {
      uVar5 = 1;
      iVar3 = (int)(uint *)(iGp0000041c + 0x600) + iVar3;
      uVar1 = uVar2 & 1;
      while (uVar1 != 0) {
        uVar5 = uVar5 << 1;
        iVar3 = iVar3 + 0x1c;
        uVar1 = uVar2 & uVar5;
      }
      *puVar6 = uVar2 | uVar5;
      puVar6[0x2a3] = puVar6[0x2a3] | uVar5;
      return iVar3;
    }
    puVar6 = puVar6 + 1;
    iVar3 = iVar3 + 0x380;
  } while (iVar4 < 3);
  return 0;
}



/* 80092b80 */
/* upstream candidate. invokes rand */


void resident_emit_hot_puff_80092b80(uint *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar6 = (int)*(short *)((int)param_1 + 10);
  uVar4 = rand();
  iVar9 = param_1[3] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 3);
  uVar4 = rand();
  iVar8 = param_1[4] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 3);
  uVar4 = rand();
  iVar7 = param_1[5] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 3);
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar5 != (undefined2 *)0x0) {
    puVar5[1] = 10;
    *puVar5 = 0;
    *(int *)(puVar5 + 2) = iVar9;
    *(int *)(puVar5 + 4) = iVar8;
    *(int *)(puVar5 + 6) = iVar7;
    puVar5[0xb] = 0;
    puVar5[0xc] = 0x100;
    uVar4 = rand();
    puVar5[0xd] = (short)((int)(iVar6 * ((uVar4 & 0x3f) + 0x4e)) >> 0xc);
  }
  if ((((*param_1 >> 0xd & 1) != 0) && (uVar4 = rand(), (uVar4 & 1) != 0)) &&
     (puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar5 != (undefined2 *)0x0))
  {
    sVar1 = *(short *)(param_1 + 1);
    sVar2 = *(short *)((int)param_1 + 6);
    sVar3 = *(short *)(param_1 + 2);
    *puVar5 = 0;
    iVar6 = rand();
    puVar5[1] = ((ushort)iVar6 & 7) + 0x14;
    puVar5[0xc] = 0;
    iVar6 = rand();
    puVar5[0xd] = ((ushort)iVar6 & 7) + 0xc;
    *(int *)(puVar5 + 2) = iVar9 + sVar1;
    *(int *)(puVar5 + 4) = iVar8 + sVar2;
    *(int *)(puVar5 + 6) = iVar7 + sVar3;
    iVar6 = rand();
    puVar5[8] = (sVar1 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
    iVar6 = rand();
    puVar5[9] = (sVar2 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
    iVar6 = rand();
    puVar5[10] = (sVar3 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
    puVar5[0xb] = 0x188;
  }
  return;
}



/* 80092d90 */
/* upstream candidate. invokes rand */


void resident_emit_fire_smoke_80092d90(uint *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if ((*(int *)(iGp000002e0 + 0xc) + (int)*(short *)((int)param_1 + 2) & 1U) == 0) {
    iVar6 = (int)*(short *)((int)param_1 + 10);
    uVar4 = rand();
    iVar9 = param_1[3] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    uVar4 = rand();
    iVar8 = param_1[4] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    uVar4 = rand();
    iVar7 = param_1[5] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    if ((((*param_1 >> 0xe & 1) != 0) && (uVar4 = rand(), (uVar4 & 3) != 0)) &&
       (puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar5 != (undefined2 *)0x0))
    {
      puVar5[1] = 10;
      *puVar5 = 0;
      *(int *)(puVar5 + 2) = iVar9;
      *(int *)(puVar5 + 4) = iVar8;
      *(int *)(puVar5 + 6) = iVar7;
      puVar5[0xb] = 0;
      puVar5[0xc] = 0x100;
      uVar4 = rand();
      puVar5[0xd] = (short)((int)(iVar6 * ((uVar4 & 0x3f) + 0x3a)) >> 0xc);
    }
    puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar5 != (undefined2 *)0x0) {
      *puVar5 = 0xfffd;
      puVar5[1] = 0x28;
      *(int *)(puVar5 + 2) = iVar9;
      *(int *)(puVar5 + 4) = iVar8;
      *(int *)(puVar5 + 6) = iVar7;
      puVar5[0xb] = 0;
      puVar5[0xc] = 0x210;
      uVar4 = rand();
      puVar5[0xd] = (short)((int)(iVar6 * ((uVar4 & 0x7f) + 0x4c)) >> 0xc);
    }
    if ((((*param_1 >> 0xd & 1) != 0) && (uVar4 = rand(), (uVar4 & 1) != 0)) &&
       (puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar5 != (undefined2 *)0x0)
       ) {
      sVar1 = *(short *)(param_1 + 1);
      sVar2 = *(short *)((int)param_1 + 6);
      sVar3 = *(short *)(param_1 + 2);
      *puVar5 = 0;
      iVar6 = rand();
      puVar5[1] = ((ushort)iVar6 & 7) + 0x14;
      puVar5[0xc] = 0;
      iVar6 = rand();
      puVar5[0xd] = ((ushort)iVar6 & 7) + 0xc;
      *(int *)(puVar5 + 2) = iVar9 + sVar1;
      *(int *)(puVar5 + 4) = iVar8 + sVar2;
      *(int *)(puVar5 + 6) = iVar7 + sVar3;
      iVar6 = rand();
      puVar5[8] = (sVar1 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      iVar6 = rand();
      puVar5[9] = (sVar2 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      iVar6 = rand();
      puVar5[10] = (sVar3 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      puVar5[0xb] = 0x188;
    }
  }
  return;
}



/* 80092d94 */
/* unresolved. invokes rand */


void resident_entry_80092d94(uint *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int in_v0;
  uint uVar4;
  undefined2 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if ((*(int *)(in_v0 + 0xc) + (int)*(short *)((int)param_1 + 2) & 1U) == 0) {
    iVar6 = (int)*(short *)((int)param_1 + 10);
    uVar4 = rand();
    iVar9 = param_1[3] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    uVar4 = rand();
    iVar8 = param_1[4] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    uVar4 = rand();
    iVar7 = param_1[5] + ((int)(iVar6 * ((uVar4 & 0xff) - 0x80)) >> 2);
    if ((((*param_1 >> 0xe & 1) != 0) && (uVar4 = rand(), (uVar4 & 3) != 0)) &&
       (puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar5 != (undefined2 *)0x0))
    {
      puVar5[1] = 10;
      *puVar5 = 0;
      *(int *)(puVar5 + 2) = iVar9;
      *(int *)(puVar5 + 4) = iVar8;
      *(int *)(puVar5 + 6) = iVar7;
      puVar5[0xb] = 0;
      puVar5[0xc] = 0x100;
      uVar4 = rand();
      puVar5[0xd] = (short)((int)(iVar6 * ((uVar4 & 0x3f) + 0x3a)) >> 0xc);
    }
    puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar5 != (undefined2 *)0x0) {
      *puVar5 = 0xfffd;
      puVar5[1] = 0x28;
      *(int *)(puVar5 + 2) = iVar9;
      *(int *)(puVar5 + 4) = iVar8;
      *(int *)(puVar5 + 6) = iVar7;
      puVar5[0xb] = 0;
      puVar5[0xc] = 0x210;
      uVar4 = rand();
      puVar5[0xd] = (short)((int)(iVar6 * ((uVar4 & 0x7f) + 0x4c)) >> 0xc);
    }
    if ((((*param_1 >> 0xd & 1) != 0) && (uVar4 = rand(), (uVar4 & 1) != 0)) &&
       (puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar5 != (undefined2 *)0x0)
       ) {
      sVar1 = *(short *)(param_1 + 1);
      sVar2 = *(short *)((int)param_1 + 6);
      sVar3 = *(short *)(param_1 + 2);
      *puVar5 = 0;
      iVar6 = rand();
      puVar5[1] = ((ushort)iVar6 & 7) + 0x14;
      puVar5[0xc] = 0;
      iVar6 = rand();
      puVar5[0xd] = ((ushort)iVar6 & 7) + 0xc;
      *(int *)(puVar5 + 2) = iVar9 + sVar1;
      *(int *)(puVar5 + 4) = iVar8 + sVar2;
      *(int *)(puVar5 + 6) = iVar7 + sVar3;
      iVar6 = rand();
      puVar5[8] = (sVar1 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      iVar6 = rand();
      puVar5[9] = (sVar2 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      iVar6 = rand();
      puVar5[10] = (sVar3 >> 1) + ((ushort)iVar6 & 0xff) + -0x80;
      puVar5[0xb] = 0x188;
    }
  }
  return;
}



/* 80093040 */
/* upstream candidate. invokes rand */


void resident_emit_rising_smoke_80093040(int param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  
  if ((*(int *)(iGp000002e0 + 0xc) + (int)*(short *)(param_1 + 2) & 3U) == 0) {
    iVar3 = (int)*(short *)(param_1 + 10);
    puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = 0x500000;
      uVar2 = rand();
      puVar1[1] = *(int *)(param_1 + 0xc) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      puVar1[2] = *(int *)(param_1 + 0x10) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      puVar1[3] = *(int *)(param_1 + 0x14) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      *(short *)((int)puVar1 + 0x12) = (short)(iVar3 * -0x90 >> 0xc);
      *(short *)(puVar1 + 4) = (short)((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 0xc);
      uVar2 = rand();
      *(undefined2 *)((int)puVar1 + 0x16) = 0x80;
      *(undefined2 *)(puVar1 + 6) = 0x210;
      *(short *)(puVar1 + 5) = (short)((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 0xc);
      uVar2 = rand();
      *(short *)((int)puVar1 + 0x1a) = (short)((int)(iVar3 * ((uVar2 & 0x3f) + 0x58)) >> 0xc);
    }
  }
  return;
}



/* 80093044 */
/* unresolved. invokes rand */


void resident_entry_80093044(int param_1)

{
  int in_v0;
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  
  if ((*(int *)(in_v0 + 0xc) + (int)*(short *)(param_1 + 2) & 3U) == 0) {
    iVar3 = (int)*(short *)(param_1 + 10);
    puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = 0x500000;
      uVar2 = rand();
      puVar1[1] = *(int *)(param_1 + 0xc) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      puVar1[2] = *(int *)(param_1 + 0x10) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      puVar1[3] = *(int *)(param_1 + 0x14) + ((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 1);
      uVar2 = rand();
      *(short *)((int)puVar1 + 0x12) = (short)(iVar3 * -0x90 >> 0xc);
      *(short *)(puVar1 + 4) = (short)((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 0xc);
      uVar2 = rand();
      *(undefined2 *)((int)puVar1 + 0x16) = 0x80;
      *(undefined2 *)(puVar1 + 6) = 0x210;
      *(short *)(puVar1 + 5) = (short)((int)(iVar3 * ((uVar2 & 0x3f) - 0x20)) >> 0xc);
      uVar2 = rand();
      *(short *)((int)puVar1 + 0x1a) = (short)((int)(iVar3 * ((uVar2 & 0x3f) + 0x58)) >> 0xc);
    }
  }
  return;
}



/* 8009319c */
/* upstream candidate. invokes rand */


void resident_emit_trailing_smoke_8009319c(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined2 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if (((*(uint *)(iGp000002e0 + 0xc) & 1) == 0) &&
     (puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar4 != (undefined2 *)0x0)) {
    iVar8 = (int)*(short *)(param_1 + 2);
    iVar9 = (int)*(short *)(param_1 + 10);
    iVar5 = iVar8;
    if (iVar8 < 0) {
      iVar5 = iVar8 + 0x3ff;
    }
    *puVar4 = (short)(iVar5 >> 10);
    uVar6 = rand();
    iVar8 = ((uVar6 & 0xf) + 0x40) * iVar8;
    if (iVar8 < 0) {
      iVar8 = iVar8 + 0xfff;
    }
    puVar4[1] = (short)(iVar8 >> 0xc);
    sVar1 = *(short *)(param_1 + 4);
    sVar2 = *(short *)(param_1 + 6);
    sVar3 = *(short *)(param_1 + 8);
    puVar4[0xb] = 6;
    puVar4[8] = sVar1;
    puVar4[9] = sVar2;
    puVar4[10] = sVar3;
    iVar5 = *(int *)(param_1 + 0xc);
    iVar8 = *(int *)(param_1 + 0x10);
    iVar7 = *(int *)(param_1 + 0x14);
    uVar6 = rand();
    *(int *)(puVar4 + 2) = iVar5 + sVar1 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    *(int *)(puVar4 + 4) = iVar8 + sVar2 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    puVar4[0xc] = 0x111;
    *(int *)(puVar4 + 6) = iVar7 + sVar3 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    puVar4[0xd] = (short)((int)(((uVar6 & 0xf) + 0xf0) * iVar9) >> 0xc);
  }
  return;
}



/* 800931a0 */
/* unresolved. invokes rand */


void resident_entry_800931a0(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int in_v0;
  undefined2 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if (((*(uint *)(in_v0 + 0xc) & 1) == 0) &&
     (puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar4 != (undefined2 *)0x0)) {
    iVar8 = (int)*(short *)(param_1 + 2);
    iVar9 = (int)*(short *)(param_1 + 10);
    iVar5 = iVar8;
    if (iVar8 < 0) {
      iVar5 = iVar8 + 0x3ff;
    }
    *puVar4 = (short)(iVar5 >> 10);
    uVar6 = rand();
    iVar8 = ((uVar6 & 0xf) + 0x40) * iVar8;
    if (iVar8 < 0) {
      iVar8 = iVar8 + 0xfff;
    }
    puVar4[1] = (short)(iVar8 >> 0xc);
    sVar1 = *(short *)(param_1 + 4);
    sVar2 = *(short *)(param_1 + 6);
    sVar3 = *(short *)(param_1 + 8);
    puVar4[0xb] = 6;
    puVar4[8] = sVar1;
    puVar4[9] = sVar2;
    puVar4[10] = sVar3;
    iVar5 = *(int *)(param_1 + 0xc);
    iVar8 = *(int *)(param_1 + 0x10);
    iVar7 = *(int *)(param_1 + 0x14);
    uVar6 = rand();
    *(int *)(puVar4 + 2) = iVar5 + sVar1 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    *(int *)(puVar4 + 4) = iVar8 + sVar2 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    puVar4[0xc] = 0x111;
    *(int *)(puVar4 + 6) = iVar7 + sVar3 * 0x200 + ((int)(((uVar6 & 0xff) - 0x80) * iVar9) >> 3);
    uVar6 = rand();
    puVar4[0xd] = (short)((int)(((uVar6 & 0xf) + 0xf0) * iVar9) >> 0xc);
  }
  return;
}



/* 80093324 */
/* upstream candidate. invokes rand */


void resident_emit_travelling_debris_80093324(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 *puVar5;
  uint uVar6;
  int iVar7;
  
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar5 != (undefined2 *)0x0) {
    *puVar5 = 0;
    sVar1 = *(short *)(param_1 + 4);
    sVar2 = *(short *)(param_1 + 6);
    sVar3 = *(short *)(param_1 + 8);
    puVar5[8] = sVar1;
    puVar5[9] = sVar2;
    puVar5[10] = sVar3;
    *(int *)(puVar5 + 2) = *(int *)(param_1 + 0xc) + sVar1 * -0x140;
    *(int *)(puVar5 + 4) = *(int *)(param_1 + 0x10) + sVar2 * -0x140;
    *(int *)(puVar5 + 6) = *(int *)(param_1 + 0x14) + sVar3 * -0x140;
    uVar6 = rand();
    iVar7 = ((uVar6 & 0x7f) + 0xa0) * (int)*(short *)(param_1 + 10);
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    puVar5[0xd] = (short)(iVar7 >> 0xc);
    if (param_2 == 2) {
      iVar7 = (int)*(short *)(param_1 + 2);
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xff;
      }
      puVar5[1] = (short)((uint)iVar7 >> 8);
      puVar5[0xb] = 0x8c;
      uVar4 = 0xa04;
    }
    else {
      iVar7 = *(short *)(param_1 + 2) * 0x50;
      if (iVar7 < 0) {
        iVar7 = iVar7 + 0xfff;
      }
      puVar5[1] = (short)(iVar7 >> 0xc);
      puVar5[0xb] = 0x18d;
      if (param_2 == 0) {
        uVar4 = 0x1600;
      }
      else {
        uVar4 = 0x1603;
      }
    }
    puVar5[0xc] = uVar4;
  }
  return;
}



/* 80093484 */
/* upstream candidate. Purpose unresolved */


void resident_emit_billboard_80093484(int param_1,int param_2)

{
  undefined2 uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = (uint *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar2 != (uint *)0x0) {
    uVar4 = *(uint *)(param_1 + 0x10);
    uVar3 = *(uint *)(param_1 + 0x14);
    puVar2[1] = *(uint *)(param_1 + 0xc);
    puVar2[2] = uVar4;
    puVar2[3] = uVar3;
    if (param_2 == 0) {
      *(undefined2 *)(puVar2 + 5) = 0;
    }
    else {
      uVar3 = *(uint *)(param_1 + 4);
      *(undefined2 *)(puVar2 + 5) = 1;
      puVar2[4] = uVar3;
    }
    uVar1 = *(undefined2 *)(param_1 + 10);
    *puVar2 = (int)*(short *)(param_1 + 2) | 0x10000000;
    *(undefined2 *)((int)puVar2 + 0x16) = uVar1;
  }
  return;
}



/* 8009351c */
/* upstream candidate. Purpose unresolved */


void resident_emit_transient_particle_8009351c(int param_1,uint param_2)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  puVar3 = (undefined4 *)resident_transient_particle_alloc_80092b04();
  if (puVar3 != (undefined4 *)0x0) {
    uVar4 = *(undefined4 *)(param_1 + 0x10);
    puVar3[1] = *(undefined4 *)(param_1 + 0xc);
    puVar3[2] = uVar4;
    uVar4 = *(undefined4 *)(param_1 + 4);
    puVar3[3] = *(undefined4 *)(param_1 + 0x14);
    *puVar3 = uVar4;
    uVar1 = *(undefined2 *)(param_1 + 10);
    *(undefined2 *)((int)puVar3 + 0x16) = 0;
    *(undefined2 *)((int)puVar3 + 0x1a) = uVar1;
    if ((int)param_2 < 4) {
      uVar2 = (ushort)((param_2 & 3) << 8);
    }
    else {
      uVar2 = (((ushort)param_2 & 1) + 1) * 0x100 | 0x10;
    }
    *(ushort *)(puVar3 + 6) = uVar2;
  }
  return;
}



/* 800935ac */
/* upstream candidate. loop / invokes rand, srand */


void resident_emit_seeded_cloud_800935ac(int param_1,int param_2,int param_3)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  if (0 < param_2) {
    iVar11 = 0;
    uVar3 = rand();
    srand((int)*(short *)(param_1 + 2));
    iVar7 = *(int *)(param_1 + 0xc);
    iVar8 = *(int *)(param_1 + 0x10);
    iVar9 = *(int *)(param_1 + 0x14);
    sVar1 = *(short *)(param_1 + 4);
    iVar12 = (int)*(short *)(param_1 + 6);
    sVar2 = *(short *)(param_1 + 10);
    if (0 < param_2) {
      do {
        uVar4 = rand();
        if (param_3 == 0) {
          uVar5 = uVar4 & 1;
          iVar10 = (uVar4 & 7) + 8;
        }
        else {
          uVar5 = uVar4 & 3;
          iVar10 = ((int)uVar4 >> 2 & 7U) + 0x14;
        }
        uVar4 = (int)sVar1 - (iVar11 + uVar5);
        if (((int)uVar4 < 0) || (iVar10 <= (int)uVar4)) {
          rand();
          rand();
        }
        else {
          puVar6 = (uint *)resident_transient_particle_alloc_80092b04();
          if (puVar6 != (uint *)0x0) {
            *puVar6 = uVar4 | iVar10 << 0x10;
            uVar4 = rand();
            *(undefined2 *)((int)puVar6 + 0x16) = 0;
            puVar6[1] = iVar7 + ((uVar4 & 0x1ff) - 0x100) * iVar12 * 0x10;
            puVar6[2] = iVar8 + (((int)uVar4 >> 2 & 0x1ffU) - 0x100) * iVar12 * 0x10;
            puVar6[3] = iVar9 + (((int)uVar4 >> 4 & 0x1ffU) - 0x100) * iVar12 * 0x10;
            uVar4 = rand();
            *(short *)((int)puVar6 + 0x1a) =
                 (short)((int)((int)sVar2 * (((int)uVar4 >> 3 & 0x7ffU) + 0xc00)) >> 0xc);
            if (param_3 == 0) {
              if ((uVar4 & 3) == 0) {
                *(undefined2 *)(puVar6 + 6) = 0;
              }
              else {
                *(undefined2 *)(puVar6 + 6) = 0x100;
              }
            }
            else if (param_3 == 1) {
              *(undefined2 *)(puVar6 + 6) = 0x110;
            }
            else {
              *(undefined2 *)(puVar6 + 6) = 0x210;
            }
          }
        }
        iVar11 = iVar11 + 1;
      } while (iVar11 < param_2);
    }
    srand(uVar3);
  }
  return;
}



/* 800937d8 */
/* upstream candidate. loop / invokes rand */


void resident_emit_debris_burst_800937d8(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  if (0 < param_2) {
    iVar9 = *(int *)(param_1 + 0xc);
    iVar8 = *(int *)(param_1 + 0x10);
    iVar7 = *(int *)(param_1 + 0x14);
    iVar2 = (int)*(short *)(param_1 + 4);
    iVar6 = (int)*(short *)(param_1 + 6);
    sVar1 = *(short *)(param_1 + 10);
    iVar5 = 0;
    if (0 < param_2) {
      do {
        piVar3 = (int *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
        if (piVar3 == (int *)0x0) {
          return;
        }
        *piVar3 = iVar2 << 0x10;
        uVar4 = rand();
        iVar10 = (((int)uVar4 >> 2 & 0xffU) - 0x80) * iVar6;
        iVar11 = (((int)uVar4 >> 4 & 0xffU) - 0x80) * iVar6;
        iVar12 = ((uVar4 & 0xff) - 0x80) * iVar6;
        *(undefined2 *)((int)piVar3 + 0x16) = 0x188;
        piVar3[1] = iVar9 + (iVar10 >> 8) * 0x200;
        piVar3[2] = iVar8 + (iVar11 >> 8) * 0x200;
        *(short *)((int)piVar3 + 0x12) = (short)((uint)iVar10 >> 8) - (short)(iVar10 >> 10);
        *(short *)(piVar3 + 5) = (short)((uint)iVar11 >> 8);
        piVar3[3] = iVar7 + (iVar12 >> 8) * 0x200;
        *(short *)(piVar3 + 4) = (short)((uint)iVar12 >> 8);
        uVar4 = rand();
        iVar10 = (int)sVar1 * ((uVar4 & 0xfff) + 0x800);
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0xfff;
        }
        *(short *)((int)piVar3 + 0x1a) = (short)(iVar10 >> 0xc);
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + 2;
      } while (iVar5 < param_2);
    }
  }
  return;
}



/* 80093944 */
/* upstream candidate. Purpose unresolved */


void resident_emit_short_segment_80093944(int param_1)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  puVar3 = (undefined2 *)resident_spark_take_80082ff0();
  if (puVar3 != (undefined2 *)0x0) {
    uVar1 = *(undefined2 *)(param_1 + 2);
    puVar3[1] = 3;
    *puVar3 = uVar1;
    iVar4 = *(int *)(param_1 + 0xc);
    uVar5 = *(undefined4 *)(param_1 + 0x10);
    sVar2 = *(short *)(param_1 + 6);
    *(uint *)(puVar3 + 2) = (*(int *)(param_1 + 8) >> 8) << 8 | (uint)*(byte *)(param_1 + 4);
    *(undefined4 *)(puVar3 + 6) = uVar5;
    *(uint *)(puVar3 + 4) = (iVar4 >> 8) << 8 | (int)sVar2 & 0xffU;
    uVar5 = *(undefined4 *)(param_1 + 0x18);
    uVar6 = *(undefined4 *)(param_1 + 0x1c);
    *(undefined4 *)(puVar3 + 8) = *(undefined4 *)(param_1 + 0x14);
    *(undefined4 *)(puVar3 + 10) = uVar5;
    *(undefined4 *)(puVar3 + 0xc) = uVar6;
  }
  return;
}



/* 800939d4 */
/* upstream candidate. visible returns param_2 */


uint * resident_effect_letterbox_800939d4(int param_1,uint *param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if (param_3 < 1) {
    return param_2;
  }
  if (param_3 < 0x1000) {
    iVar7 = (int)*(short *)(&DAT_800b7104 + (param_3 >> 2));
  }
  else {
    iVar7 = 0x1000;
  }
  iVar6 = (iVar7 << 5) >> 0xc;
  iVar5 = iVar7 * 0x30 >> 0xc;
  iVar8 = 0xf0 - iVar5;
  iVar7 = *(int *)(iGp000002ec + 4);
  *param_2 = 0x2000000;
  uVar3 = (uint)(iVar7 != 0);
  iVar7 = uVar3 * 0x100;
  uVar2 = iVar7 + iVar6;
  param_2[1] = (uVar2 & 0x3ff) << 10 | 0xe3000000;
  param_2[2] = ((uVar2 + (iVar8 - iVar6)) - 1 & 0x3ff) << 10 | 0xe400013f;
  *param_2 = *(uint *)(param_1 + 0x3ffc) | 0x2000000;
  *(uint *)(param_1 + 0x3ffc) = (uint)param_2 & 0xffffff;
  param_2[3] = (uint)(param_2 + 6) & 0xffffff | 0x2000000;
  uVar4 = (iVar7 + 0xef) * 0x400 | 0xe400013f;
  param_2[4] = uVar3 << 0x12 | 0xe3000000;
  param_2[5] = uVar4;
  param_2[6] = 0x6000000;
  param_2[7] = 0x60000000;
  param_2[10] = 0x60000000;
  *(undefined2 *)(param_2 + 0xb) = 0;
  *(undefined2 *)(param_2 + 8) = 0;
  *(undefined2 *)((int)param_2 + 0x22) = 0;
  *(short *)((int)param_2 + 0x2e) = (short)iVar8;
  param_2[9] = iVar6 << 0x10 | 0x140;
  param_2[0xc] = iVar5 << 0x10 | 0x140;
  uVar2 = param_1 + 6U & 3;
  uVar3 = (int)param_2 + 0x1aU & 3;
  puVar1 = (uint *)(((int)param_2 + 0x1aU) - uVar3);
  *puVar1 = *puVar1 & -1 << (uVar3 + 1) * 8 |
            (*(int *)((param_1 + 6U) - uVar2) << (3 - uVar2) * 8 |
            uVar4 & 0xffffffffU >> (uVar2 + 1) * 8) >> (3 - uVar3) * 8;
  uVar2 = param_1 + 6U & 3;
  puVar1 = (uint *)((param_1 + 6U) - uVar2);
  *puVar1 = *puVar1 & -1 << (uVar2 + 1) * 8 | (uint)((int)(param_2 + 3) * 0x100) >> (3 - uVar2) * 8;
  return param_2 + 0xd;
}



/* 80093b2c */
/* unresolved. visible returns param_2 / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_stRGB2 */


uint * resident_entry_80093b2c(uint *param_1,uint *param_2,uint *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  
  if (param_4 != 0) {
    iVar2 = 1;
    if (param_4 < 0) {
      param_4 = -param_4;
      iVar2 = 2;
    }
    gte_ldfcdir(0,0,0);
    gte_ldRGB(0x62ffffff);
    gte_ldIR0(0x1000 - param_4);
    *param_2 = *param_1 | 0x4000000;
    *param_1 = (uint)param_2 & 0xffffff;
    gte_dpcs_b();
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[1] = iVar2 << 5 | 0xe1000200;
    uVar1 = param_3[1];
    param_2[3] = *param_3;
    param_2[4] = uVar1;
    gte_stRGB2();
    return param_2 + 5;
  }
  return param_2;
}



/* 80093bc4 */
/* upstream candidate. visible returns param_2 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_effect_masked_flash_80093bc4(uint *param_1,uint *param_2,int param_3,int param_4)

{
  uint *puVar1;
  
  if (param_4 < 0x1000) {
    param_4 = 0x1000 - param_4;
    _DAT_1f800000 = 0;
    _DAT_1f800004 = 0xf00140;
    if (param_3 == 0) {
      param_4 = -param_4;
    }
    *(undefined4 *)(iGp0000041c + 0x5c8) = 1;
    puVar1 = (uint *)resident_entry_80093b2c(param_1,param_2,0x1f800000,param_4);
    *puVar1 = 0x1000000;
    puVar1[1] = 0xe6000001;
    param_2 = puVar1 + 2;
    *puVar1 = *param_1 & 0xffffff | 0x1000000;
    *param_1 = *param_1 & 0xff000000 | (uint)puVar1 & 0xffffff;
  }
  return param_2;
}



/* 80093c90 */
/* unresolved. visible returns param_2 / invokes gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_stRGB2 */


uint * resident_entry_80093c90(uint *param_1,uint *param_2,int param_3)

{
  if (param_3 != 0) {
    gte_ldRFC(0x30);
    gte_ldGFC(0);
    gte_ldBFC(0);
    gte_ldRGB(0x6203135f);
    gte_ldIR0(0x1000 - param_3);
    gte_dpcs_b();
    *param_2 = *param_1 | 0x3000000;
    *param_1 = (uint)param_2 & 0xffffff;
    param_2[2] = 0xff88ff60;
    param_2[3] = 0xf00140;
    gte_stRGB2();
    return param_2 + 4;
  }
  return param_2;
}



/* 80093d1c */
/* upstream candidate. invokes rand */


void resident_emit_cinematic_fire_80093d1c(int param_1,int param_2,int param_3,uint param_4)

{
  short sVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  
  if (((param_4 & 1) != 0) &&
     (puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar2 != (undefined2 *)0x0)) {
    uVar3 = rand();
    if ((uVar3 & 1) == 0) {
      *puVar2 = 0xffff;
      iVar4 = rand();
      puVar2[1] = ((ushort)iVar4 & 7) + 0x1e;
      iVar4 = rand();
      *(int *)(puVar2 + 2) = param_1 + (iVar4 + -0x4000) * 0x200;
      *(int *)(puVar2 + 4) = param_2;
      iVar4 = rand();
      *(int *)(puVar2 + 6) = param_3 + (iVar4 + -0x4000) * 0x200;
      puVar2[0xb] = 0;
      puVar2[0xc] = 0x210;
      iVar4 = rand();
      sVar1 = ((ushort)iVar4 & 0xff) + 0x640;
    }
    else {
      *puVar2 = 0xffff;
      iVar4 = rand();
      puVar2[1] = ((ushort)iVar4 & 7) + 0xc;
      iVar4 = rand();
      *(int *)(puVar2 + 2) = param_1 + (iVar4 + -0x4000) * 0x200;
      *(int *)(puVar2 + 4) = param_2;
      iVar4 = rand();
      *(int *)(puVar2 + 6) = param_3 + (iVar4 + -0x4000) * 0x200;
      puVar2[0xb] = 0;
      puVar2[0xc] = 0x100;
      iVar4 = rand();
      sVar1 = ((ushort)iVar4 & 0x1ff) + 1000;
    }
    puVar2[0xd] = sVar1;
  }
  uVar3 = rand();
  if (((uVar3 & 1) != 0) &&
     (puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar2 != (undefined2 *)0x0))
  {
    *puVar2 = 0;
    iVar4 = rand();
    puVar2[1] = ((ushort)iVar4 & 0xf) + 0x3c;
    iVar4 = rand();
    *(int *)(puVar2 + 2) = param_1 + (iVar4 + -0x4000) * 0x200;
    *(int *)(puVar2 + 4) = param_2 + -0x320000;
    iVar4 = rand();
    *(int *)(puVar2 + 6) = param_3 + (iVar4 + -0x4000) * 0x200;
    puVar2[0xb] = 0x98;
    iVar4 = rand();
    puVar2[8] = ((ushort)iVar4 & 0xff) - 0x80;
    iVar4 = rand();
    puVar2[10] = ((ushort)iVar4 & 0xff) - 0x80;
    puVar2[9] = 0;
    puVar2[0xc] = 0;
    iVar4 = rand();
    puVar2[0xd] = ((ushort)iVar4 & 0xff) + 0xf0;
  }
  puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar2 != (undefined2 *)0x0) {
    *puVar2 = 0x1e;
    iVar4 = rand();
    puVar2[1] = ((ushort)iVar4 & 7) + 0x50;
    iVar4 = rand();
    *(int *)(puVar2 + 2) = param_1 + ((iVar4 + -0x4000) * 0x200 >> 1);
    *(int *)(puVar2 + 4) = param_2 + -0xc8000;
    iVar4 = rand();
    *(int *)(puVar2 + 6) = param_3 + ((iVar4 + -0x4000) * 0x200 >> 1);
    puVar2[0xb] = 0x98;
    iVar4 = rand();
    puVar2[8] = ((ushort)iVar4 & 0x7f) - 0x40;
    iVar4 = rand();
    puVar2[10] = ((ushort)iVar4 & 0x7f) - 0x40;
    puVar2[9] = 0;
    puVar2[0xc] = 0x1e04;
    iVar4 = rand();
    puVar2[0xd] = ((ushort)iVar4 & 0x3ff) + 2000;
  }
  return;
}



/* 80093fc0 */
/* upstream candidate. invokes rand, rsin */


void resident_cinematic_fire_update_80093fc0(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  if ((10 < (int)param_1) && ((int)param_1 < 0x2e0)) {
    iVar1 = rsin(param_1 << 6);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (0x185 < (int)param_1) {
      iVar1 = (iVar1 >> 1) + 0x800;
    }
    uVar2 = resident_entry_80093c90(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14),
                         0x1000 - iVar1);
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar2;
    *(undefined4 *)(iGp0000041c + 0x5c8) = 1;
    if ((int)param_1 < 0x187) {
      uVar3 = rand();
      if ((uVar3 & 1) != 0) {
        *(ushort *)(iGp000002e0 + 0x290) =
             *(short *)(iGp000002e0 + 0x290) + ((ushort)((int)uVar3 >> 1) & 1);
        *(ushort *)(iGp000002e0 + 0x292) =
             *(short *)(iGp000002e0 + 0x292) + ((ushort)((int)uVar3 >> 3) & 7);
      }
      if ((param_1 & 1) != 0) {
        if ((int)param_1 < 0x6f) {
          iVar5 = -0x251c000;
          iVar6 = -0x960000;
          iVar1 = -0x1388000;
        }
        else if ((int)param_1 < 0xc9) {
          iVar5 = -0x1b58000;
          iVar6 = -0x9c4000;
          iVar1 = -0xdac000;
        }
        else {
          if ((int)param_1 < 0x119) {
            iVar1 = (int)((param_1 - 0xdc) * 0x1000) / 0x32;
            iVar5 = iVar1 * -1000;
            if (iVar5 < 0) {
              iVar5 = iVar5 + 0xfff;
            }
            iVar5 = (iVar5 >> 0xc) + -16000;
            iVar6 = iVar1 * 500;
            if (iVar6 < 0) {
              iVar6 = iVar6 + 0xfff;
            }
            iVar1 = iVar1 * 12000;
            if (iVar1 < 0) {
              iVar1 = iVar1 + 0xfff;
            }
            iVar4 = 55000;
          }
          else {
            iVar1 = (int)((param_1 - 0x140) * 0x1000) / 0x28;
            iVar5 = iVar1 * 1000;
            if (iVar5 < 0) {
              iVar5 = iVar5 + 0xfff;
            }
            iVar5 = (iVar5 >> 0xc) + -18000;
            iVar6 = iVar1 * 800;
            if (iVar6 < 0) {
              iVar6 = iVar6 + 0xfff;
            }
            iVar1 = iVar1 * 7000;
            if (iVar1 < 0) {
              iVar1 = iVar1 + 0xfff;
            }
            iVar4 = 63000;
          }
          iVar6 = ((iVar6 >> 0xc) + -0x9c4) * 0x1000;
          iVar5 = iVar5 * 0x1000;
          iVar1 = ((iVar1 >> 0xc) + iVar4) * 0x1000;
        }
        resident_emit_cinematic_fire_80093d1c(iVar5,iVar6,iVar1,(int)param_1 >> 1);
      }
    }
  }
  return;
}


