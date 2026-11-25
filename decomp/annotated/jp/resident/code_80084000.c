/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80084318 */
/* upstream candidate. loop / visible returns param_1 / invokes gte_dpcs_b, gte_ldfcdir, gte_stRGB2, rand */


uint * resident_noise_sprites_80084318(uint *param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  int iVar7;
  short sVar8;
  undefined4 uVar9;
  
  gte_ldfcdir(0x30,0x30,0x30);
  gte_dpcs_b();
  iVar4 = param_3 >> 0x10;
  iVar5 = param_4 >> 0x10;
  uVar9 = gte_stRGB2();
  for (; 0 < iVar5; iVar5 = iVar5 + -0x30) {
    uVar1 = (int)param_1 * 0x100;
    if (0 < (short)param_4) {
      puVar6 = (undefined2 *)((int)param_1 + 0x12);
      iVar7 = (int)(short)param_4;
      sVar8 = (short)param_3;
      do {
        uVar1 = uVar1 + 0x1400;
        *param_1 = uVar1 >> 8 | 0x4000000;
        *(undefined4 *)(puVar6 + -7) = uVar9;
        puVar6[-5] = sVar8;
        puVar6[-4] = (short)iVar4;
        iVar2 = rand();
        if (param_2 == 0x4696) {
          uVar3 = (ushort)iVar2 & 0x7c7e;
        }
        else {
          uVar3 = (ushort)iVar2 & 0x7e7f;
        }
        puVar6[-3] = uVar3;
        puVar6[-2] = (short)param_2;
        if (iVar7 < 0x20) {
          puVar6[-1] = (short)iVar7;
        }
        else {
          puVar6[-1] = 0x20;
        }
        if (iVar5 < 0x30) {
          *puVar6 = (short)iVar5;
        }
        else {
          *puVar6 = 0x30;
        }
        puVar6 = puVar6 + 10;
        param_1 = param_1 + 5;
        iVar7 = iVar7 + -0x20;
        sVar8 = sVar8 + 0x20;
      } while (0 < iVar7);
    }
    iVar4 = iVar4 + 0x30;
  }
  return param_1;
}



/* 80084474 */
/* upstream candidate. visible returns param_2 / invokes gte_ldIR0, gte_ldRGB */


uint * resident_noise_overlay_80084474(int param_1,uint *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  int iVar6;
  
  if (param_3 != 0) {
    iVar6 = 1;
    if (param_3 < 0) {
      iVar6 = 2;
      param_3 = -param_3;
    }
    puVar5 = param_2 + 4;
    *param_2 = (uint)puVar5 & 0xffffff | 0x3000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[1] = iVar6 << 5 | 0xe1000218;
    param_2[2] = 0xe20c4318;
    param_2[3] = 0;
    gte_ldRGB(0x66838383);
    gte_ldIR0(0x1000 - param_3);
    puVar4 = (undefined4 *)resident_noise_sprites_80084318(puVar5,0x46d6,0xff88ff60,0xf00140);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar4[1] = 0xe1000220;
    *puVar4 = 0x3000000;
    puVar4[2] = 0xe2000000;
    puVar4[3] = 0;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)puVar4 + 2U & 3;
    puVar3 = (uint *)(((int)puVar4 + 2U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              (uint)puVar5 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar1 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
    param_2 = puVar4 + 4;
  }
  return param_2;
}



/* 80084560 */
/* upstream candidate. loop / visible returns param_2 / invokes gte_ldIR0, gte_ldRGB */


uint * resident_noise_fade_80084560(int param_1,uint *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  uint *puVar4;
  int iVar5;
  undefined8 uVar6;
  
  if (0 < param_3 >> 8) {
    iVar5 = 0;
    puVar4 = param_2 + 2;
    *param_2 = (uint)puVar4 & 0xffffff | 0x1000000;
    param_2[1] = 0xe6000000;
    param_2[2] = (uint)(param_2 + 0xf) & 0xffffff | 0xc000000;
    param_2[3] = 0xa0000000;
    param_2[4] = 0x10001d0;
    param_2[5] = 0x10010;
    param_2[0xe] = 0x1000000;
    do {
      if (iVar5 < 0x10 - (param_3 >> 8)) {
        *(undefined2 *)(puVar4 + 4) = 0;
      }
      else {
        *(undefined2 *)(puVar4 + 4) = 0x8000;
      }
      iVar5 = iVar5 + 1;
      puVar4 = (uint *)((int)puVar4 + 2);
    } while (iVar5 < 0x10);
    param_2[0xf] = (uint)(param_2 + 0x13) & 0xffffff | 0x3000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[0x10] = 0xe1000238;
    param_2[0x11] = 0xe20c4318;
    param_2[0x12] = 0;
    gte_ldRGB(0x64838383);
    gte_ldIR0(0);
    uVar6 = resident_noise_sprites_80084318(param_2 + 0x13,0x401d,0xff88ff60,0xf00140);
    puVar3 = (undefined4 *)uVar6;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar3[1] = 0xe1000220;
    *puVar3 = 0x3000000;
    puVar3[2] = 0xe2000000;
    puVar3[3] = 0;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)puVar3 + 2U & 3;
    puVar4 = (uint *)(((int)puVar3 + 2U) - uVar2);
    *puVar4 = *puVar4 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              (uint)((ulonglong)uVar6 >> 0x20) & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar1 = param_1 + 2U & 3;
    puVar4 = (uint *)((param_1 + 2U) - uVar1);
    *puVar4 = *puVar4 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
    param_2 = puVar3 + 4;
  }
  return param_2;
}



/* 800846cc */
/* upstream candidate. visible returns param_2 / invokes gte_ldIR0, gte_ldRGB */


uint * resident_noise_rect_800846cc(int param_1,uint *param_2,undefined4 *param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  
  if ((0 < *(short *)(param_3 + 1)) && (0 < *(short *)((int)param_3 + 6))) {
    puVar5 = param_2 + 4;
    *param_2 = (uint)puVar5 & 0xffffff | 0x3000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[1] = 0xe1000218;
    param_2[2] = 0xe20c6318;
    param_2[3] = 0;
    gte_ldRGB(0x64838383);
    gte_ldIR0(param_4);
    puVar4 = (undefined4 *)resident_noise_sprites_80084318(puVar5,0x4696,*param_3,param_3[1]);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar4[1] = 0xe1000220;
    *puVar4 = 0x3000000;
    puVar4[2] = 0xe2000000;
    puVar4[3] = 0;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)puVar4 + 2U & 3;
    puVar3 = (uint *)(((int)puVar4 + 2U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              (uint)puVar5 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar1 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
    param_2 = puVar4 + 4;
  }
  return param_2;
}



/* 800847a8 */
/* upstream candidate. visible returns param_2 / invokes gte_ldIR0, gte_ldRGB */


uint * resident_noise_rect_800847a8(int param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  
  if ((0 < *(short *)(param_3 + 1)) && (0 < *(short *)((int)param_3 + 6))) {
    puVar5 = param_2 + 4;
    *param_2 = (uint)puVar5 & 0xffffff | 0x3000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[1] = 0xe1000218;
    param_2[2] = 0xe20c4318;
    param_2[3] = 0;
    gte_ldRGB(0x64838383);
    gte_ldIR0(0x1000 - param_4);
    puVar4 = (undefined4 *)resident_noise_sprites_80084318(puVar5,0x46d6,*param_3,param_3[1]);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar4[1] = 0xe1000220;
    *puVar4 = 0x3000000;
    puVar4[2] = 0xe2000000;
    puVar4[3] = 0;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)puVar4 + 2U & 3;
    puVar3 = (uint *)(((int)puVar4 + 2U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              (uint)puVar5 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar1 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
    param_2 = puVar4 + 4;
  }
  return param_2;
}



/* 8008488c */
/* upstream candidate. visible returns param_2 / invokes gte_ldIR0, gte_ldRGB */


uint * resident_noise_overlay_green_8008488c(int param_1,uint *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint *puVar5;
  int iVar6;
  
  if (param_3 != 0) {
    iVar6 = 1;
    if (param_3 < 0) {
      iVar6 = 2;
      param_3 = -param_3;
    }
    puVar5 = param_2 + 4;
    *param_2 = (uint)puVar5 & 0xffffff | 0x3000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    param_2[1] = iVar6 << 5 | 0xe1000218;
    param_2[2] = 0xe20c4318;
    param_2[3] = 0;
    gte_ldRGB(0x66008300);
    gte_ldIR0(0x1000 - param_3);
    puVar4 = (undefined4 *)resident_noise_sprites_80084318(puVar5,0x46d6,0xff88ff60,0xf00140);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar4[1] = 0xe1000220;
    *puVar4 = 0x3000000;
    puVar4[2] = 0xe2000000;
    puVar4[3] = 0;
    uVar1 = param_1 + 2U & 3;
    uVar2 = (int)puVar4 + 2U & 3;
    puVar3 = (uint *)(((int)puVar4 + 2U) - uVar2);
    *puVar3 = *puVar3 & -1 << (uVar2 + 1) * 8 |
              (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
              (uint)puVar5 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
    uVar1 = param_1 + 2U & 3;
    puVar3 = (uint *)((param_1 + 2U) - uVar1);
    *puVar3 = *puVar3 & -1 << (uVar1 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar1) * 8;
    param_2 = puVar4 + 4;
  }
  return param_2;
}



/* 80084978 */
/* upstream candidate. loop */


void resident_ot_skip_empty_80084978(uint param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = param_1 & 0xffffff;
  iVar4 = 1;
  iVar3 = 0;
  if (1 < param_2) {
    puVar2 = (uint *)(param_1 + 4);
    do {
      if (*puVar2 == uVar1) {
        iVar3 = iVar3 + 4;
      }
      else {
        if (4 < iVar3) {
          puVar2[-1] = uVar1 - iVar3;
        }
        iVar3 = 0;
      }
      puVar2 = puVar2 + 1;
      iVar4 = iVar4 + 1;
      uVar1 = uVar1 + 4;
    } while (iVar4 < param_2);
  }
  if (iVar3 != 0) {
    *(uint *)(iVar4 * 4 + param_1 + -4) = uVar1 - iVar3;
  }
  return;
}



/* 800849ec */
/* upstream candidate. loop */


void resident_effects_reset_800849ec(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = iGp0000041c;
  do {
    *(undefined4 *)(iVar2 + 0x600) = 0;
    *(undefined4 *)(iVar2 + 0x108c) = 0;
    iVar1 = iVar1 + 1;
    iVar2 = iVar2 + 4;
  } while (iVar1 < 3);
  iVar1 = 9;
  iVar2 = iGp0000041c + 0x24;
  do {
    *(undefined4 *)(iVar2 + 0x1098) = 0;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + -4;
  } while (-1 < iVar1);
  iVar2 = 0x1f;
  iVar1 = iGp0000041c + 0x26c;
  *(undefined4 *)(iGp0000041c + 0x36c4) = 0;
  do {
    *(undefined4 *)(iVar1 + 0x36d8) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + -0x14;
  } while (-1 < iVar2);
  *(undefined4 *)(iGp0000041c + 0x33c0) = 0;
  *(undefined4 *)(iGp0000041c + 0x3948) = 0;
  *(undefined4 *)(iGp0000041c + 0x394c) = 0;
  *(undefined4 *)(iGp0000041c + 0x3964) = 0;
  *(undefined4 *)(iGp0000041c + 0x3b28) = 0;
  return;
}



/* 80084a6c */
/* upstream candidate. Purpose unresolved */


void resident_effects_setup_80084a6c(void)

{
  short sVar1;
  ushort uVar2;
  undefined uVar3;
  
  iGp0000041c = resident_mem_alloc_80027410(0x3b54);
  resident_noise_tables_80084b84();
  resident_sun_directions_8008b178(iGp0000041c + 0x5c8);
  resident_entry_800900a4(iGp0000041c + 0x3948);
  resident_effects_reset_800849ec();
  if ((*(uint *)(iGp000002ec + 0x96c) & 0x10) != 0) {
    sVar1 = *(short *)(iGp000002ec + 0x38c);
    uVar2 = *(ushort *)(iGp000002ec + 0x5e);
    if (((sVar1 != 0xd) && (sVar1 != 0x2a)) && (sVar1 != 0x38)) {
      if ((((uVar2 & 0x1008) == 0x1008) && (sVar1 != 0x20)) &&
         ((sVar1 != 0x2f && ((sVar1 != 0x35 && (uVar3 = 7, sVar1 != 0x37)))))) {
        *(undefined *)(iGp000002ec + 0x3aa) = 7;
      }
      else {
        if ((uVar2 & 0x4008) == 0x4008) {
          uVar3 = 10;
        }
        else {
          if ((uVar2 & 0x8008) != 0x8008) {
            if ((uVar2 & 0x2008) != 0x2008) {
              return;
            }
            *(undefined *)(iGp000002ec + 0x3ab) = 9;
            return;
          }
          uVar3 = 5;
        }
        *(undefined *)(iGp000002ec + 0x3aa) = uVar3;
      }
      *(undefined *)(iGp000002ec + 0x3ab) = uVar3;
    }
  }
  return;
}



/* 80084b84 */
/* upstream candidate. loop / invokes rand */


void resident_noise_tables_80084b84(short *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  short *psVar14;
  short sVar15;
  int iVar16;
  
  iVar16 = 0;
  psVar14 = param_1;
  do {
    iVar1 = rand();
    sVar15 = (short)iVar1;
    uVar2 = rand();
    if ((uVar2 & 1) != 0) {
      sVar15 = -sVar15;
    }
    *psVar14 = sVar15;
    iVar16 = iVar16 + 1;
    psVar14 = psVar14 + 1;
  } while (iVar16 < 0x210);
  iVar16 = 0;
  do {
    iVar16 = iVar16 + 1;
    uVar2 = rand();
    uVar3 = rand();
    uVar4 = rand();
    uVar5 = rand();
    uVar6 = rand();
    uVar7 = rand();
    uVar8 = rand();
    uVar9 = rand();
    uVar10 = rand();
    uVar11 = rand();
    uVar12 = rand();
    uVar13 = rand();
    *(uint *)(param_1 + 0x210) =
         ((int)((uVar2 & 0x7ff) + (uVar3 & 0x7ff) + (uVar4 & 0x7ff) + (uVar5 & 0x7ff)) >> 2) -
         0x400U & 0x7ff |
         (((int)((uVar6 & 0x7ff) + (uVar7 & 0x7ff) + (uVar8 & 0x7ff) + (uVar9 & 0x7ff)) >> 2) -
          0x400U & 0x7fe) << 10 |
         (((int)((uVar10 & 0x7ff) + (uVar11 & 0x7ff) + (uVar12 & 0x7ff) + (uVar13 & 0x7ff)) >> 2) +
         -0x400) * 0x200000;
    param_1 = param_1 + 2;
  } while (iVar16 < 0x6a);
  return;
}



/* 80084d04 */
/* upstream candidate. loop */


void resident_particles_update_80084d04(uint *param_1,int param_2)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  
  iVar12 = 0;
  if (0 < param_2) {
    iVar13 = 0;
    puVar4 = param_1;
    do {
      uVar10 = *puVar4;
      psVar9 = (short *)((int)param_1 + iVar13 + param_2 * 4);
      uVar11 = 0;
      if (uVar10 != 0) {
        psVar6 = psVar9 + 10;
        do {
          if ((uVar10 & 1) != 0) {
            sVar1 = *psVar9;
            *psVar9 = sVar1 + 1;
            if ((short)(sVar1 + 1) < psVar6[-9]) {
              uVar2 = psVar6[1];
              if ((uVar2 & 0xff) != 0) {
                iVar7 = psVar6[-2] * 0x100;
                iVar5 = psVar6[-1] * 0x100;
                iVar8 = *psVar6 * 0x100;
                *(int *)(psVar6 + -8) = *(int *)(psVar6 + -8) + iVar7;
                *(int *)(psVar6 + -4) = *(int *)(psVar6 + -4) + iVar8;
                *(int *)(psVar6 + -6) = *(int *)(psVar6 + -6) + iVar5;
                uVar3 = uVar2 & 7;
                if ((uVar2 & 0x1f) != 0) {
                  if ((uVar2 & 7) != 0) {
                    iVar7 = iVar7 - (iVar7 >> uVar3);
                    iVar5 = iVar5 - (iVar5 >> uVar3);
                    iVar8 = iVar8 - (iVar8 >> uVar3);
                  }
                  uVar3 = uVar2 & 0x18;
                  if ((uVar2 & 0x18) != 0) {
                    if (uVar3 == 8) {
                      iVar5 = iVar5 + 0x8aa;
                    }
                    else if (uVar3 == 0x10) {
                      iVar5 = iVar5 + 0x1a00;
                    }
                    else {
                      iVar5 = iVar5 + 0x3400;
                    }
                  }
                  psVar6[-2] = (short)((uint)iVar7 >> 8);
                  psVar6[-1] = (short)((uint)iVar5 >> 8);
                  *psVar6 = (short)((uint)iVar8 >> 8);
                }
              }
            }
            else {
              *puVar4 = *puVar4 & ~(1 << (uVar11 & 0x1f));
            }
          }
          uVar11 = uVar11 + 1;
          psVar6 = psVar6 + 0xe;
          uVar10 = uVar10 >> 1;
          psVar9 = psVar9 + 0xe;
        } while (uVar10 != 0);
      }
      puVar4 = puVar4 + 1;
      iVar12 = iVar12 + 1;
      iVar13 = iVar13 + 0x380;
    } while (iVar12 < param_2);
  }
  return;
}



/* 80084e6c */
/* upstream candidate. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sea_spray_80084e6c(int *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = param_1[1];
  iVar3 = param_2[1];
  iVar2 = (iVar4 - *(int *)(iGp0000033c + 4) >> 0xc) + (iVar3 >> 10);
  if ((-1 < iVar2) && (uVar1 = rand(), (int)(uVar1 & 0xfff) <= iVar2)) {
    _DAT_1f800010 = *param_2;
    _DAT_1f800018 = param_2[2];
    _DAT_1f800004 = iVar4 + iVar3;
    _DAT_1f800000 = *param_1 + _DAT_1f800010 * 2;
    _DAT_1f800008 = param_1[2] + _DAT_1f800018 * 2;
    _DAT_1f800014 = iVar3;
    if ((*puGp000002e0 & 2) == 0) {
      resident_puff_spawn_800827e0(0x1f800000,&DAT_1f800010,8);
    }
    else {
      resident_puff_spawn_recorded_800829bc(0x1f800000,&DAT_1f800010,8);
    }
  }
  return;
}



/* 80084e70 */
/* unresolved. invokes rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_80084e70(int *param_1,int *param_2)

{
  int in_v0;
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = param_1[1];
  iVar3 = param_2[1];
  iVar2 = (iVar4 - *(int *)(in_v0 + 4) >> 0xc) + (iVar3 >> 10);
  if ((-1 < iVar2) && (uVar1 = rand(), (int)(uVar1 & 0xfff) <= iVar2)) {
    _DAT_1f800010 = *param_2;
    _DAT_1f800018 = param_2[2];
    _DAT_1f800004 = iVar4 + iVar3;
    _DAT_1f800000 = *param_1 + _DAT_1f800010 * 2;
    _DAT_1f800008 = param_1[2] + _DAT_1f800018 * 2;
    _DAT_1f800014 = iVar3;
    if ((*puGp000002e0 & 2) == 0) {
      resident_puff_spawn_800827e0(0x1f800000,&DAT_1f800010,8);
    }
    else {
      resident_puff_spawn_recorded_800829bc(0x1f800000,&DAT_1f800010,8);
    }
  }
  return;
}



/* 80084f6c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_player_exhaust_80084f6c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if (param_1 == 0x3a) {
    sVar3 = 0x780;
    iVar7 = 0x1e;
    iVar8 = 5;
  }
  else {
    sVar3 = 0xc00;
    if (1 < param_2 - 0x19U) {
      return;
    }
    iVar7 = 0x3c;
    iVar8 = param_2 + -0x13;
  }
  if (sVar3 <= *(short *)(_DAT_800bd090 + 6)) {
    iVar1 = *piGp000002e8;
    iVar4 = *(int *)(iVar1 + 0x38);
    iVar5 = *(int *)(iVar1 + 0x3c);
    iVar6 = *(int *)(iVar1 + 0x40);
    iVar2 = resident_length3_80083f40(iVar4 >> 0xc,iVar5 >> 0xc,iVar6 >> 0xc);
    if (iVar7 <= iVar2) {
      _DAT_1f800000 = *(int *)(*piGp000002e8 + 8);
      _DAT_1f800004 = *(int *)(*piGp000002e8 + 0xc);
      _DAT_1f800008 = *(int *)(*piGp000002e8 + 0x10);
      if (2 < param_2 - 0x19U) {
        _DAT_1f800000 = _DAT_1f800000 - (iVar4 - (iVar4 >> 2));
        _DAT_1f800004 = _DAT_1f800004 - (iVar5 - (iVar5 >> 2));
        _DAT_1f800008 = _DAT_1f800008 - (iVar6 - (iVar6 >> 2));
      }
      resident_puff_spawn_recorded_800829bc(0x1f800000,iVar1 + 0x38,iVar8);
    }
  }
  return;
}



/* 800850d8 */
/* upstream candidate. Purpose unresolved */


void resident_sim_step8_800850d8(void)

{
  int iVar1;
  
  if (((*puGp000002e0 & 2) != 0) &&
     (resident_water_wake_80082e80(*piGp000002e8 + 8,*piGp000002e8 + 0x38,-*(int *)(iGp0000033c + 4)),
     0 < *(short *)(*piGp000002e8 + 0x4e))) {
    resident_player_exhaust_80084f6c((int)*(short *)(iGp000002ec + 0x38c),(int)*(short *)(iGp000002ec + 0x38e));
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x2a) &&
     (iVar1 = *piGp000002e8, 0 < *(short *)(iVar1 + 0x4e))) {
    resident_sea_spray_80084e6c(iVar1 + 8,iVar1 + 0x38);
  }
  resident_callback_effects_update_80089d70(iGp0000041c + 0x36c4);
  resident_particles_update_80084d04(iGp0000041c + 0x600,3);
  resident_particles_update_80084d04(iGp0000041c + 0x1098,10);
  resident_timed_effects_update_80089ed8(iGp0000041c + 0x33c0);
  resident_entry_80090148(iGp0000041c + 0x3948);
  resident_sparks_update_80091654(iGp0000041c + 0x3964);
  resident_screen_flash_update_800928f4(iGp0000041c + 0x3b28);
  return;
}



/* 800850dc */
/* unresolved. Purpose unresolved */


void resident_entry_800850dc(void)

{
  uint *in_v0;
  int iVar1;
  
  if (((*in_v0 & 2) != 0) &&
     (resident_water_wake_80082e80(*piGp000002e8 + 8,*piGp000002e8 + 0x38,-*(int *)(iGp0000033c + 4)),
     0 < *(short *)(*piGp000002e8 + 0x4e))) {
    resident_player_exhaust_80084f6c((int)*(short *)(iGp000002ec + 0x38c),(int)*(short *)(iGp000002ec + 0x38e));
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x2a) &&
     (iVar1 = *piGp000002e8, 0 < *(short *)(iVar1 + 0x4e))) {
    resident_sea_spray_80084e6c(iVar1 + 8,iVar1 + 0x38);
  }
  resident_callback_effects_update_80089d70(iGp0000041c + 0x36c4);
  resident_particles_update_80084d04(iGp0000041c + 0x600,3);
  resident_particles_update_80084d04(iGp0000041c + 0x1098,10);
  resident_timed_effects_update_80089ed8(iGp0000041c + 0x33c0);
  resident_entry_80090148(iGp0000041c + 0x3948);
  resident_sparks_update_80091654(iGp0000041c + 0x3964);
  resident_screen_flash_update_800928f4(iGp0000041c + 0x3b28);
  return;
}



/* 80085204 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_effects_draw_80085204(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = iGp0000041c;
  _DAT_1f800008 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 4);
  _DAT_1f80000c = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 8);
  _DAT_1f800010 = *(undefined4 *)(*(int *)(iGp000002e0 + 0x28) + 0xc);
  _DAT_1f800014 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x14);
  _DAT_1f800016 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x16);
  _DAT_1f800018 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x18);
  _DAT_1f80001a = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x24);
  _DAT_1f800000 = param_1;
  _DAT_1f800004 = param_2;
  if (((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 0x870) != 0) ||
     ((*puGp000002ec & 0x20000000) != 0)) {
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
  }
  iVar2 = (int)*(short *)(*(int *)(iGp000002e0 + 0x244) + 0x6c);
  if (iVar2 != 0) {
    iVar4 = iGp0000041c + 0x5c8;
    resident_sun_flare_original_8008ba8c(iVar4,iVar2,-*(int *)(iGp0000033c + 4));
    if (*(int *)(*(int *)(iGp000002e0 + 0x244) + 0x70) != 0) {
      if ((*(short *)((int)puGp000002ec + 0x38e) == 0x19) &&
         (*(int *)(*(int *)(iGp000002e0 + 0x28) + 0x50) == 2)) {
        *(uint *)(iVar1 + 0x5c8) = *(uint *)(iVar1 + 0x5c8) | 4;
      }
      else {
        resident_sun_disc_8008b310(iVar4);
      }
    }
  }
  if (*(char *)(*(int *)(iGp000002e0 + 0x244) + 0x6e) != '\0') {
    resident_draw_cloud_layers_8008d9f4();
  }
  uVar3 = (uint)*(byte *)(*(int *)(iGp000002e0 + 0x244) + 0x6f);
  if ((uVar3 != 0) && (uVar3 < 6)) {
    (*(code *)(&PTR_FUN_800b4388)[uVar3 - 1])();
  }
  resident_particle_spray_draw_800854b8(iGp0000041c + 0x600);
  resident_particle_meshes_draw_8008700c(iGp0000041c + 0x1098);
  resident_lights_draw_8008b048(iGp0000041c + 0x33c0);
  resident_entry_8009044c(iGp0000041c + 0x3948);
  resident_draw_effect_segments_80092850(iGp0000041c + 0x3964);
  if ((*(char *)((int)puGp000002ec + 0x3a5) != '\0') ||
     ((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 0x200) != 0)) {
    resident_entry_8008ffac(0x1f800000);
  }
  return _DAT_1f800004;
}



/* 80085208 */
/* unresolved. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_entry_80085208(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int in_v1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar1 = iGp0000041c;
  _DAT_1f800008 = *(undefined4 *)(*(int *)(in_v1 + 0x28) + 4);
  _DAT_1f80000c = *(undefined4 *)(*(int *)(in_v1 + 0x28) + 8);
  _DAT_1f800010 = *(undefined4 *)(*(int *)(in_v1 + 0x28) + 0xc);
  _DAT_1f800014 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x14);
  _DAT_1f800016 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x16);
  _DAT_1f800018 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x18);
  _DAT_1f80001a = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x24);
  _DAT_1f800000 = param_1;
  _DAT_1f800004 = param_2;
  if (((*(uint *)(*(int *)(in_v1 + 0x28) + 0x50) & 0x870) != 0) ||
     ((*puGp000002ec & 0x20000000) != 0)) {
    *(uint *)(iGp0000041c + 0x5c8) = *(uint *)(iGp0000041c + 0x5c8) | 1;
  }
  iVar2 = (int)*(short *)(*(int *)(iGp000002e0 + 0x244) + 0x6c);
  if (iVar2 != 0) {
    iVar4 = iGp0000041c + 0x5c8;
    resident_sun_flare_original_8008ba8c(iVar4,iVar2,-*(int *)(iGp0000033c + 4));
    if (*(int *)(*(int *)(iGp000002e0 + 0x244) + 0x70) != 0) {
      if ((*(short *)((int)puGp000002ec + 0x38e) == 0x19) &&
         (*(int *)(*(int *)(iGp000002e0 + 0x28) + 0x50) == 2)) {
        *(uint *)(iVar1 + 0x5c8) = *(uint *)(iVar1 + 0x5c8) | 4;
      }
      else {
        resident_sun_disc_8008b310(iVar4);
      }
    }
  }
  if (*(char *)(*(int *)(iGp000002e0 + 0x244) + 0x6e) != '\0') {
    resident_draw_cloud_layers_8008d9f4();
  }
  uVar3 = (uint)*(byte *)(*(int *)(iGp000002e0 + 0x244) + 0x6f);
  if ((uVar3 != 0) && (uVar3 < 6)) {
    (*(code *)(&PTR_FUN_800b4388)[uVar3 - 1])();
  }
  resident_particle_spray_draw_800854b8(iGp0000041c + 0x600);
  resident_particle_meshes_draw_8008700c(iGp0000041c + 0x1098);
  resident_lights_draw_8008b048(iGp0000041c + 0x33c0);
  resident_entry_8009044c(iGp0000041c + 0x3948);
  resident_draw_effect_segments_80092850(iGp0000041c + 0x3964);
  if ((*(char *)((int)puGp000002ec + 0x3a5) != '\0') ||
     ((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 0x200) != 0)) {
    resident_entry_8008ffac(0x1f800000);
  }
  return _DAT_1f800004;
}



/* 800854b8 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_rtps_b, gte_stMAC3, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stSXY2, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_particle_spray_draw_800854b8(uint *param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  short *psVar8;
  uint uVar9;
  undefined *puVar10;
  uint *puVar11;
  uint uVar12;
  int iVar13;
  short *psVar14;
  undefined *puVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  
  puVar15 = &DAT_1f80001c;
  iVar16 = 0;
  iVar17 = 0;
  puVar10 = &DAT_1f80001c;
  iVar13 = 0xc;
  puVar11 = param_1;
  do {
    uVar12 = *puVar11;
    *(undefined4 *)(puVar10 + 0x28) = 0;
    if (uVar12 != 0) {
      psVar14 = (short *)((int)param_1 + iVar13);
      uVar9 = 0;
      psVar8 = psVar14 + 0xd;
      puVar7 = &DAT_1f80001c + iVar16 * 8;
      do {
        if (((((uVar12 & 1) != 0) && (-1 < *psVar14)) &&
            (uVar4 = *(int *)(psVar8 + -0xb) - _DAT_1f800008 >> 0xc, uVar4 + 0x8000 < 0x10000)) &&
           ((iVar3 = *(int *)(psVar8 + -9) - _DAT_1f80000c >> 0xc, iVar3 + 0x8000U < 0x10000 &&
            (iVar5 = *(int *)(psVar8 + -7) - _DAT_1f800010 >> 0xc, iVar5 + 0x8000U < 0x10000)))) {
          sVar1 = *psVar8;
          *(short *)(puVar7 + 0x6a) = sVar1;
          if (sVar1 < 0x100) {
            uVar2 = uVar4;
            if ((int)uVar4 < 0) {
              uVar2 = -uVar4;
            }
            iVar18 = iVar3;
            if (iVar3 < 0) {
              iVar18 = -iVar3;
            }
            iVar6 = iVar5;
            if (iVar5 < 0) {
              iVar6 = -iVar5;
            }
            if (0x3ff < (int)(uVar2 + iVar18 + iVar6)) goto LAB_80085638;
            uVar4 = (uVar4 << 0x11) >> 0x10 | iVar3 << 0x11;
            iVar5 = iVar5 << 1;
            iVar3 = 1;
          }
          else {
LAB_80085638:
            uVar4 = uVar4 & 0xffff | iVar3 << 0x10;
            iVar3 = 0;
          }
          gte_ldVXY0(uVar4);
          gte_ldVZ0(iVar5);
          gte_rtps_b();
          iVar18 = (int)sVar1 * (int)_DAT_1f80001a;
          iVar5 = gte_stMAC3();
          iVar3 = iVar5 >> iVar3;
          if (_DAT_1f80001a <= iVar5) {
            iVar5 = iVar18 / iVar3;
            if (iVar3 == 0) {
              trap(0x1c00);
            }
            if ((iVar3 == -1) && (iVar18 == -0x80000000)) {
              trap(0x1800);
            }
            if (iVar5 != 0) {
              iVar6 = gte_stSXY2();
              iVar18 = (int)(short)iVar6;
              if (iVar18 < 0) {
                iVar18 = -iVar18;
              }
              *(short *)(puVar7 + 0x6a) = (short)iVar5;
              if (iVar18 <= iVar5 + 0xa0) {
                iVar18 = iVar6 >> 0x10;
                if (iVar18 < 0) {
                  iVar18 = -iVar18;
                }
                if (iVar18 <= iVar5 + 0x78) {
                  iVar3 = (iVar3 >> 3) + -1;
                  *(int *)(puVar7 + 100) = iVar6;
                  if (iVar3 < 0xfff) {
                    if (iVar3 < 0) {
                      iVar3 = 0;
                    }
                  }
                  else {
                    iVar3 = 0xffe;
                  }
                  *(short *)(puVar7 + 0x68) = (short)iVar3;
                  puVar7 = puVar7 + 8;
                  iVar16 = iVar16 + 1;
                  *(uint *)(puVar10 + 0x28) = *(uint *)(puVar10 + 0x28) | 1 << (uVar9 & 0x1f);
                }
              }
            }
          }
        }
        uVar9 = uVar9 + 1;
        psVar8 = psVar8 + 0xe;
        uVar12 = uVar12 >> 1;
        psVar14 = psVar14 + 0xe;
      } while (uVar12 != 0);
    }
    puVar10 = puVar10 + 4;
    iVar13 = iVar13 + 0x380;
    iVar17 = iVar17 + 1;
    puVar11 = puVar11 + 1;
    if (2 < iVar17) {
      if (iVar16 != 0) {
        _DAT_1f800054 = gte_stR11R12();
        _DAT_1f800058 = gte_stR13R21();
        _DAT_1f80005c = gte_stR22R23();
        _DAT_1f800060 = gte_stR31R32();
        _DAT_1f800064 = gte_stR33();
        gte_ldVZ0(0);
        iVar13 = 0;
        iVar17 = 0;
        iVar16 = 0xc;
        _DAT_1f800074 = 0xffffffff;
        _DAT_1f80001c = _DAT_1f800000;
        _DAT_1f800020 = _DAT_1f800004;
        _DAT_1f80007c = *(uint *)(*(int *)(iGp000002e0 + 0x268) + 0x10) & 0xffffff | 0x2e000000;
        do {
          uVar12 = *(uint *)(puVar15 + 0x28);
          if (uVar12 != 0) {
            iVar5 = (int)param_1 + iVar16;
            iVar3 = iVar13 * 8 + 100;
            do {
              if ((uVar12 & 1) != 0) {
                _DAT_1f80002c = -(int)_DAT_1f800018;
                iVar18 = (uint)*(ushort *)(iVar5 + 0x18) << 0x10;
                _DAT_1f800028 = iVar18 >> 0x10;
                uVar9 = _DAT_1f800028 >> 4 & 0xf;
                puVar10 = &DAT_1f80001c + iVar3;
                if (3 < uVar9) {
                  uVar9 = 3;
                }
                iVar3 = iVar3 + 8;
                iVar13 = iVar13 + 1;
                _DAT_1f800024 = iVar18 >> 0x18 & 3;
                _DAT_1f800028 = _DAT_1f800028 & 0xf;
                (*(code *)(&PTR_FUN_800b439c)[uVar9])(&DAT_1f80001c,puVar10,iVar5);
              }
              uVar12 = uVar12 >> 1;
              iVar5 = iVar5 + 0x1c;
            } while (uVar12 != 0);
          }
          iVar16 = iVar16 + 0x380;
          iVar17 = iVar17 + 1;
          puVar15 = puVar15 + 4;
        } while (iVar17 < 2);
        _DAT_1f800004 = _DAT_1f800020;
        gte_SetRotMatrix((MATRIX *)&DAT_1f800054);
      }
      return;
    }
  } while( true );
}



/* 8008591c */
/* upstream candidate. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldVXY0, gte_rtv0, gte_rtv0_b, gte_stMAC1, gte_stMAC2 */


void resident_particle_quad_8008591c(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  undefined4 uVar6;
  short sVar7;
  uint uVar8;
  undefined4 uVar9;
  short sVar10;
  short sVar11;
  short sVar12;
  
  sVar11 = *(short *)(param_1 + 0x1c);
  sVar12 = *(short *)(param_1 + 0x1e);
  uVar8 = *(int *)(param_1 + 0x10) >> 2 & 0xfff;
  if (uVar8 == 0) {
    sVar11 = sVar11 + *(short *)(param_1 + 0x18);
    sVar12 = sVar12 + *(short *)(param_1 + 0x1a);
    sVar10 = *(short *)(param_1 + 0x14) >> 1;
    sVar4 = *(short *)(param_1 + 0x16) >> 1;
    sVar3 = (short)(1 - *(short *)(param_1 + 0x16) >> 1);
    sVar1 = sVar11 - sVar10;
    sVar7 = sVar10;
  }
  else {
    if (uVar8 != *(uint *)(param_1 + 0x58)) {
      uVar5 = (&DAT_800b7104)[uVar8];
      *(uint *)(param_1 + 0x58) = uVar8;
      gte_ldR11R12(uVar5 >> 0x10 | uVar5 * -0x10000);
      gte_ldR22R23(uVar5 >> 0x10);
      gte_ldR13R21(uVar5 << 0x10);
      gte_ldR31R32(0);
      gte_ldR33(0x1000);
    }
    if (*(int *)(param_1 + 0x18) != 0) {
      gte_ldVXY0(*(int *)(param_1 + 0x18));
      gte_rtv0();
      uVar9 = gte_stMAC1();
      uVar6 = gte_stMAC2();
      sVar11 = sVar11 + (short)uVar9;
      sVar12 = sVar12 + (short)uVar6;
    }
    iVar2 = (uint)*(ushort *)(param_1 + 0x16) << 0x10;
    uVar8 = (int)(uint)*(ushort *)(param_1 + 0x14) >> 1;
    gte_ldVXY0(uVar8 | (iVar2 >> 0x11) << 0x10);
    gte_rtv0_b();
    uVar9 = gte_stMAC1();
    uVar6 = gte_stMAC2();
    sVar4 = (short)uVar6;
    gte_ldVXY0(uVar8 | ((iVar2 >> 0x10) + 1 >> 1) * -0x10000);
    gte_rtv0();
    uVar6 = gte_stMAC1();
    sVar10 = (short)uVar6;
    uVar6 = gte_stMAC2();
    sVar3 = (short)uVar6;
    sVar1 = sVar11 - (short)uVar9;
    sVar7 = (short)uVar9;
  }
  *(short *)(param_2 + 8) = sVar1;
  *(short *)(param_2 + 10) = sVar12 - sVar4;
  *(short *)(param_2 + 0x10) = sVar11 + sVar10;
  *(short *)(param_2 + 0x12) = sVar12 + sVar3;
  *(short *)(param_2 + 0x18) = sVar11 - sVar10;
  *(short *)(param_2 + 0x1a) = sVar12 - sVar3;
  *(short *)(param_2 + 0x20) = sVar11 + sVar7;
  *(short *)(param_2 + 0x22) = sVar12 + sVar4;
  return;
}



/* 80085a94 */
/* upstream candidate. invokes trap */


void resident_particle_puff_80085a94(int *param_1,int *param_2,int *param_3)

{
  short sVar1;
  bool bVar2;
  undefined uVar3;
  char cVar4;
  ushort uVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint *puVar11;
  
  puVar11 = (uint *)param_1[1];
  iVar8 = *param_3 >> 0x10;
  if (iVar8 == 0) {
    iVar8 = 1;
  }
  iVar6 = (short)*param_3 * 10;
  if (iVar8 == 0) {
    trap(0x1c00);
  }
  if ((iVar8 == -1) && (iVar6 == -0x80000000)) {
    trap(0x1800);
  }
  iVar9 = *param_2;
  sVar1 = *(short *)((int)param_2 + 6);
  param_1[6] = 0;
  param_1[7] = iVar9;
  *(short *)((int)param_1 + 0x16) = sVar1;
  uVar10 = iVar6 / iVar8 + 6;
  *(short *)(param_1 + 5) = sVar1;
  if (sVar1 < 8) {
    param_1[4] = 0;
  }
  resident_particle_quad_8008591c(param_1,puVar11);
  bVar2 = sVar1 < 0x11;
  iVar8 = (uVar10 & 3) * 0x40;
  iVar6 = ((int)uVar10 >> 2) * 0x40;
  cVar7 = (char)(iVar8 + 0x40 >> bVar2) + -1;
  uVar3 = (undefined)(iVar6 >> bVar2);
  *(undefined *)((int)puVar11 + 0x15) = uVar3;
  *(undefined *)((int)puVar11 + 0xd) = uVar3;
  cVar4 = (char)(iVar6 + 0x40 >> bVar2) + -1;
  uVar3 = (undefined)(iVar8 >> bVar2);
  *(undefined *)(puVar11 + 7) = uVar3;
  *(undefined *)(puVar11 + 3) = uVar3;
  *(char *)(puVar11 + 9) = cVar7;
  *(char *)(puVar11 + 5) = cVar7;
  *(char *)((int)puVar11 + 0x25) = cVar4;
  *(char *)((int)puVar11 + 0x1d) = cVar4;
  uVar10 = param_1[2];
  puVar11[1] = 0x2e838383;
  if (uVar10 == 0) {
    *(undefined2 *)((int)puVar11 + 0xe) = 0x4056;
    uVar5 = 0x17;
  }
  else {
    *(undefined2 *)((int)puVar11 + 0xe) = 0x4016;
    uVar5 = (ushort)((uVar10 & 3) << 5) | 0x17;
  }
  *(ushort *)((int)puVar11 + 0x16) = uVar5;
  if ((uVar10 & 1) == 0) {
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar11[10] = 0xe1000220;
    *puVar11 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0xa000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar11 & 0xffffff;
    puVar11 = puVar11 + 0xb;
  }
  else {
    *puVar11 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0x9000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar11 & 0xffffff;
    puVar11 = puVar11 + 10;
  }
  param_1[1] = (int)puVar11;
  return;
}



/* 80085c8c */
/* upstream candidate. invokes gte_dpcs_b, gte_gpl12_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldMAC1, gte_ldMAC2, gte_ldRGB, gte_ldfcdir, gte_stMAC1, gte_stMAC2, gte_stRGB2, trap */


void resident_particle_growing_puff_80085c8c(int *param_1,int *param_2,int *param_3)

{
  bool bVar1;
  undefined uVar2;
  char cVar3;
  int iVar4;
  uint *puVar5;
  char cVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  
  puVar7 = (uint *)param_1[1];
  iVar9 = *param_3 >> 0x10;
  if (iVar9 == 0) {
    iVar9 = 1;
  }
  iVar8 = (int)(short)*param_3;
  iVar4 = iVar8 << 0xc;
  if (iVar9 == 0) {
    trap(0x1c00);
  }
  if ((iVar9 == -1) && (iVar4 == -0x80000000)) {
    trap(0x1800);
  }
  iVar10 = (int)*(short *)((int)param_2 + 6);
  gte_ldMAC1(6);
  gte_ldIR1(10);
  gte_ldIR0(iVar4 / iVar9);
  gte_ldMAC2(iVar10);
  if (param_1[3] != 0) {
    iVar10 = iVar10 << 1;
  }
  gte_ldIR2(iVar10);
  param_1[4] = param_1[4] + (iVar8 << (param_1[3] + 5U & 0x1f));
  gte_gpl12_b();
  gte_ldfcdir(0x3c,0x3c,0x3c);
  gte_ldRGB(0x2e535353);
  iVar9 = gte_stMAC2();
  uVar11 = gte_stMAC1();
  *(short *)((int)param_1 + 0x16) = (short)iVar9;
  *(short *)(param_1 + 5) = (short)iVar9;
  gte_dpcs_b();
  if ((param_1[2] & 1U) == 0) {
    *(ushort *)((int)puVar7 + 0x16) = (ushort)((param_1[2] & 3U) << 5) | 0x17;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar7[10] = 0xe1000220;
    *puVar7 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0xa000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar7 & 0xffffff;
    puVar5 = puVar7 + 0xb;
  }
  else {
    *(undefined2 *)((int)puVar7 + 0x16) = 0x37;
    *puVar7 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0x9000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar7 & 0xffffff;
    puVar5 = puVar7 + 10;
  }
  param_1[1] = (int)puVar5;
  if (iVar9 < 8) {
    param_1[4] = 0;
  }
  bVar1 = iVar9 < 0x11;
  iVar9 = (uVar11 & 3) * 0x40;
  iVar4 = ((int)uVar11 >> 2) * 0x40;
  cVar6 = (char)(iVar9 + 0x40 >> bVar1) + -1;
  uVar2 = (undefined)(iVar4 >> bVar1);
  *(undefined *)((int)puVar7 + 0x15) = uVar2;
  *(undefined *)((int)puVar7 + 0xd) = uVar2;
  cVar3 = (char)(iVar4 + 0x40 >> bVar1) + -1;
  *(char *)((int)puVar7 + 0x25) = cVar3;
  *(char *)((int)puVar7 + 0x1d) = cVar3;
  uVar2 = (undefined)(iVar9 >> bVar1);
  *(undefined *)(puVar7 + 7) = uVar2;
  *(undefined *)(puVar7 + 3) = uVar2;
  *(char *)(puVar7 + 9) = cVar6;
  *(char *)(puVar7 + 5) = cVar6;
  *(undefined2 *)((int)puVar7 + 0xe) = 0x40d6;
  gte_stRGB2();
  iVar9 = *param_2;
  param_1[6] = 0;
  param_1[7] = iVar9;
  resident_particle_quad_8008591c(param_1);
  return;
}



/* 80085eac */
/* upstream candidate. invokes trap */


void resident_particle_splash_80085eac(int *param_1,int *param_2,int *param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  
  iVar4 = param_1[3];
  puVar6 = (uint *)param_1[1];
  iVar8 = *param_3 >> 0x10;
  iVar7 = (int)(short)*param_3;
  if (iVar8 == 0) {
    iVar8 = 1;
  }
  *(ushort *)((int)puVar6 + 0xe) = ((short)iVar4 + 0x104) * 0x40 | 0x16;
  if (iVar4 == 3) {
    iVar7 = iVar7 << 3;
  }
  else {
    iVar7 = iVar7 * 6;
  }
  if (iVar8 == 0) {
    trap(0x1c00);
  }
  if ((iVar8 == -1) && (iVar7 == -0x80000000)) {
    trap(0x1800);
  }
  uVar2 = (short)(iVar7 / iVar8) * 0x20;
  uVar9 = 0;
  if ((1 < iVar4) && (uVar9 = 0x20, iVar4 == 3)) {
    uVar9 = 0x40;
  }
  uVar1 = (ushort)(uVar9 << 8);
  *(ushort *)(puVar6 + 5) = uVar1 | uVar2 + 0x1f;
  uVar3 = ((short)uVar9 + 0x1f) * 0x100;
  *(ushort *)(puVar6 + 3) = uVar1 | uVar2;
  *(ushort *)(puVar6 + 7) = uVar3 | uVar2;
  *(ushort *)(puVar6 + 9) = uVar3 | uVar2 + 0x1f;
  uVar5 = param_1[2];
  puVar6[1] = param_1[0x18];
  if ((uVar5 & 1) == 0) {
    *(ushort *)((int)puVar6 + 0x16) = (ushort)((uVar5 & 3) << 5) | 0x18;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    puVar6[10] = 0xe1000220;
    *puVar6 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0xa000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar6 & 0xffffff;
    puVar6 = puVar6 + 0xb;
  }
  else {
    *(undefined2 *)((int)puVar6 + 0x16) = 0x38;
    *puVar6 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0x9000000;
    *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar6 & 0xffffff;
    puVar6 = puVar6 + 10;
  }
  param_1[1] = (int)puVar6;
  iVar7 = (uint)*(ushort *)((int)param_2 + 6) << 0x10;
  iVar4 = iVar7 >> 0x10;
  *(ushort *)(param_1 + 5) = *(ushort *)((int)param_2 + 6);
  if (uVar9 < 0x40) {
    iVar4 = iVar4 + (iVar7 >> 0x11);
  }
  *(short *)((int)param_1 + 0x16) = (short)iVar4;
  *(undefined2 *)(param_1 + 6) = 0;
  *(short *)((int)param_1 + 0x1a) = (short)((iVar4 >> 3) - iVar4 >> 1);
  param_1[7] = *param_2;
  resident_particle_quad_8008591c(param_1);
  return;
}



/* 800860a4 */
/* upstream candidate. invokes gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_stRGB2, trap */


void resident_particle_pulse_800860a4(int *param_1,int *param_2,int *param_3)

{
  ushort uVar1;
  char cVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  uint *puVar9;
  uint uVar10;
  
  iVar8 = *param_3;
  puVar9 = (uint *)param_1[1];
  iVar5 = iVar8 >> 0x10;
  uVar1 = (ushort)((uint)iVar8 >> 0x10);
  *(ushort *)(param_1 + 8) = (short)iVar8 + uVar1 & 2;
  *(ushort *)((int)param_1 + 0x22) = (uVar1 & 1) * 0x40 + 0x80;
  if (iVar5 == 0) {
    iVar5 = 1;
  }
  iVar8 = (int)(short)iVar8 << 0xc;
  uVar10 = iVar8 / iVar5;
  if (iVar5 == 0) {
    trap(0x1c00);
  }
  if ((iVar5 == -1) && (iVar8 == -0x80000000)) {
    trap(0x1800);
  }
  if ((int)uVar10 < 0x800) {
    iVar5 = 0x1000 - *(short *)((int)&DAT_800b7104 + (uVar10 & 0x1ffe) * 2 + 2);
  }
  else {
    iVar5 = (int)*(short *)((int)&DAT_800b7104 + ((uVar10 - 0x800) * 2 & 0x3ffc) + 2);
  }
  uVar4 = param_1[0x18];
  gte_ldIR0(0x1200 - (iVar5 >> 1));
  gte_ldRGB(uVar4);
  gte_ldRFC((uVar4 & 0xff) << 2);
  gte_ldGFC(((int)uVar4 >> 8 & 0xffU) << 2);
  gte_ldBFC((int)uVar4 >> 0xe & 0x3fc);
  sVar7 = *(short *)((int)param_2 + 6);
  iVar8 = (int)sVar7;
  if ((int)uVar10 < 0x800) {
    sVar7 = (short)((int)(iVar8 * (uVar10 + 0x2aa)) / 0xaaa);
  }
  gte_dpcs_b();
  iVar8 = iVar8 * (iVar5 + 0x2aa);
  if (iVar8 < 0) {
    iVar8 = iVar8 + 0xfff;
  }
  iVar6 = iVar8 >> 0xc;
  *(short *)(param_1 + 5) = sVar7;
  uVar10 = (uint)(iVar6 < 0x11);
  *(short *)((int)param_1 + 0x16) = (short)iVar6;
  iVar5 = *param_2;
  *(short *)((int)param_1 + 0x1a) = (short)((iVar8 >> 0xf) - iVar6 >> 1);
  *(undefined2 *)(param_1 + 6) = 0;
  param_1[7] = iVar5;
  *(undefined2 *)((int)puVar9 + 0xe) = 0x40d6;
  *(undefined2 *)((int)puVar9 + 0x16) = 0x37;
  cVar2 = (char)(0x40 >> uVar10) + -1;
  *(undefined *)((int)puVar9 + 0x15) = 0;
  *(undefined *)((int)puVar9 + 0xd) = 0;
  *(char *)((int)puVar9 + 0x25) = cVar2;
  *(char *)((int)puVar9 + 0x1d) = cVar2;
  iVar5 = (int)*(short *)((int)param_1 + 0x22);
  cVar2 = (char)(iVar5 >> uVar10);
  if (*(short *)(param_1 + 8) == 0) {
    cVar3 = (char)(iVar5 + 0x40 >> uVar10) + -1;
    *(char *)(puVar9 + 7) = cVar3;
    *(char *)(puVar9 + 3) = cVar3;
  }
  else {
    *(char *)(puVar9 + 7) = cVar2;
    *(char *)(puVar9 + 3) = cVar2;
    cVar2 = (char)(iVar5 + 0x40 >> uVar10) + -1;
  }
  *(char *)(puVar9 + 9) = cVar2;
  *(char *)(puVar9 + 5) = cVar2;
  gte_stRGB2();
  resident_particle_quad_8008591c(param_1,puVar9);
  *puVar9 = *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) | 0x9000000;
  *(uint *)(*(short *)(param_2 + 1) * 4 + *param_1) = (uint)puVar9 & 0xffffff;
  param_1[1] = (int)(puVar9 + 10);
  return;
}



/* 80086320 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldtr, gte_nclip, gte_rtps_b, gte_rtpt_b, gte_stMAC0, gte_stSXY2, gte_stSZ3, gte_stsxy3_f3, gte_stsxy3_g3, read_mt, trap */


void resident_particle_debris_80086320(short *param_1,int *param_2,MATRIX *param_3)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  u_long uVar4;
  uint *puVar5;
  uint *puVar6;
  u_long *puVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  
  uVar9 = *(int *)(param_1 + 2) - param_2[2] >> 0xc;
  if (((uVar9 + 0x8000 < 0x10000) &&
      (iVar8 = *(int *)(param_1 + 4) - param_2[3] >> 0xc, iVar8 + 0x8000U < 0x10000)) &&
     (iVar10 = *(int *)(param_1 + 6) - param_2[4] >> 0xc, iVar10 + 0x8000U < 0x10000)) {
    gte_SetRotMatrix(param_3);
    gte_ldtr(0,0,0);
    gte_ldVXY0(uVar9 & 0xffff | iVar8 << 0x10);
    gte_ldVZ0(iVar10);
    gte_rtps_b();
    *(undefined4 *)param_3[2].m[0] =
         *(undefined4 *)(((uint)param_1 & 0x1fc) + *(int *)((int)register0x00000070 + 0x41c));
    if ((param_1[0xb] & 0x100U) == 0) {
      param_3[2].m[0][2] = 0;
    }
    else {
      param_3[2].m[0][2] = *param_1 << 8;
    }
    sVar1 = param_1[0xd];
    *(int *)(param_3[3].m[2] + 2) = (int)sVar1;
    iVar8 = (uint)*(ushort *)((int)param_2 + 0x1a) << 0x10;
    iVar11 = (int)sVar1 * (iVar8 >> 0x10);
    iVar10 = gte_stSZ3();
    if (0 < iVar10) {
      iVar12 = iVar11 / iVar10;
      if (iVar10 == 0) {
        trap(0x1c00);
      }
      if ((iVar10 == -1) && (iVar11 == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar8 >> 0x14 <= iVar10 - iVar12) {
        uVar9 = gte_stSXY2();
        iVar8 = (int)uVar9 >> 0x10;
        if (iVar8 < 0) {
          iVar8 = -iVar8;
        }
        if (iVar8 <= iVar12 + 0x78) {
          iVar8 = (int)(short)uVar9;
          if (iVar8 < 0) {
            iVar8 = -iVar8;
          }
          if (iVar8 <= iVar12 + 0xa0) {
            if (iVar12 < 3) {
              iVar10 = iVar10 >> 3;
              puVar6 = (uint *)param_2[1];
              if (iVar10 < 0xfff) {
                if (iVar10 < 0) {
                  iVar10 = 0;
                }
              }
              else {
                iVar10 = 0xffe;
              }
              *puVar6 = *(uint *)(iVar10 * 4 + *param_2) | 0x2000000;
              *(uint *)(iVar10 * 4 + *param_2) = (uint)puVar6 & 0xffffff;
              iVar8 = *(int *)param_3[2].m[0];
              if (((int)param_3[2].m[0][2] + (iVar8 >> 0x10) + iVar8 & 0x800U) == 0) {
                uVar3 = 0x68181818;
              }
              else {
                uVar3 = 0x68636363;
              }
              puVar6[1] = uVar3;
              puVar5 = puVar6 + 3;
              puVar6[2] = uVar9;
            }
            else {
              param_3[3].t[0] = iVar12;
              *(int *)(param_3[3].m[1] + 1) = iVar10;
              if (iVar10 - iVar12 < (int)*(short *)((int)param_2 + 0x1a)) {
                iVar8 = *(int *)(param_3[3].m[2] + 2);
                *(undefined4 *)param_3[3].m[2] = 4;
                *(int *)(param_3[3].m[2] + 2) = iVar8 << 4;
              }
              else {
                *(undefined4 *)param_3[3].m[2] = 0;
              }
              read_mt(iVar12,iVar10,uVar9);
              uVar3 = *(uint *)param_3[3].m[2];
              if (uVar3 != 0) {
                iVar12 = iVar12 << (uVar3 & 0x1f);
                iVar10 = iVar10 << (uVar3 & 0x1f);
                uVar9 = uVar9 << (uVar3 & 0x1f);
              }
              resident_particle_rotation_800867e4(param_3 + 2,*(undefined4 *)(param_3[3].m[2] + 2),param_3 + 1);
              resident_particle_compose_rotation_80086948(param_3 + 1);
              gte_ldtr(iVar12,iVar10,uVar9);
              gte_ldVXY0(0);
              gte_ldVZ0(0xfffff800);
              gte_ldVXY1(0x4000000);
              gte_ldVZ1(0x200);
              gte_ldVXY2(0xfd000000);
              gte_ldVZ2(((ushort)param_3[2].m[0][0] & 7) << 9);
              gte_rtpt_b();
              iVar8 = *(int *)(param_3[3].m[1] + 1) >> 3;
              if (iVar8 < 0xfff) {
                if (iVar8 < 0) {
                  iVar8 = 0;
                }
              }
              else {
                iVar8 = 0xffe;
              }
              iVar10 = 5;
              if (param_3[3].t[0] < 7) {
                uVar9 = 0x20000000;
                puVar7 = (u_long *)param_2[1];
                *puVar7 = *(uint *)(iVar8 * 4 + *param_2) | 0x4000000;
                *(uint *)(iVar8 * 4 + *param_2) = param_2[1] & 0xffffff;
                gte_stsxy3_f3(puVar7);
              }
              else {
                uVar2 = param_3[2].m[0][0];
                puVar7 = (u_long *)param_2[1];
                *puVar7 = *(uint *)(iVar8 * 4 + *param_2) | 0x7000000;
                *(uint *)(iVar8 * 4 + *param_2) = (uint)puVar7 & 0xffffff;
                if ((uVar2 & 1) == 0) {
                  uVar4 = 0x45d61fef;
                }
                else {
                  uVar4 = 0x45d610e0;
                }
                puVar7[3] = uVar4;
                iVar10 = 8;
                uVar9 = 0x24000000;
                puVar7[5] = 0x3810ef;
                *(undefined2 *)(puVar7 + 7) = 0x1fe0;
                gte_stsxy3_g3(puVar7);
              }
              gte_nclip();
              iVar8 = gte_stMAC0();
              if (iVar8 < 0) {
                uVar3 = 0x636363;
              }
              else {
                uVar3 = 0x181818;
              }
              *(uint *)(param_2[1] + 4) = uVar9 | uVar3;
              puVar5 = (uint *)(param_2[1] + iVar10 * 4);
            }
            param_2[1] = (int)puVar5;
          }
        }
      }
    }
  }
  return;
}



/* 800867e4 */
/* upstream candidate. invokes gte_gpf12, gte_gpf12_b, gte_ldIR0, gte_ldIR1, gte_ldIR2, gte_ldsv_, gte_stMAC1, gte_stMAC2, read_mt */


void resident_particle_rotation_800867e4(ushort *param_1,int param_2,short *param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  short *psVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  
  iVar14 = (int)*(short *)((int)&DAT_800b7104 + (*param_1 & 0xfff) * 4 + 2);
  iVar13 = (int)*(short *)(&DAT_800b7104 + (*param_1 & 0xfff));
  gte_ldIR0(param_2);
  gte_ldsv_(iVar13,iVar14,(int)*(short *)((int)&DAT_800b7104 + (param_1[1] & 0xfff) * 4 + 2));
  puVar6 = &DAT_800b7104 + (param_1[1] & 0xfff);
  sVar1 = *(short *)puVar6;
  iVar11 = (int)sVar1;
  gte_gpf12_b();
  psVar10 = (short *)((int)&DAT_800b7104 + (param_1[2] & 0xfff) * 4 + 2);
  puVar5 = &DAT_800b7104 + (param_1[2] & 0xfff);
  iVar7 = (int)*psVar10;
  sVar2 = *(short *)puVar5;
  iVar12 = (int)sVar2;
  read_mt(puVar5,puVar6,psVar10);
  gte_ldIR0(puVar6);
  gte_ldsv_(iVar11,iVar12,iVar7);
  iVar3 = -(int)puVar5;
  sVar4 = (short)iVar3;
  param_3[5] = sVar4;
  gte_gpf12_b();
  read_mt(iVar3,puVar6,param_2);
  gte_ldIR0(psVar10);
  gte_ldsv_(iVar12,iVar7,iVar14);
  param_3[2] = sVar4;
  param_3[3] = (short)puVar6;
  gte_gpf12_b();
  param_3[4] = (short)param_2;
  read_mt(iVar11,psVar10,iVar3);
  gte_ldIR0(param_2 * iVar11 >> 0xc);
  gte_ldIR1(iVar7);
  gte_ldIR2(iVar12);
  param_3[8] = sVar4;
  gte_gpf12_b();
  uVar9 = gte_stMAC1();
  uVar8 = gte_stMAC2();
  gte_ldIR0(iVar13);
  gte_ldsv_(uVar9,iVar11,psVar10);
  gte_gpf12();
  read_mt(iVar3,puVar6,iVar12);
  gte_ldIR0(iVar13);
  gte_ldIR1(uVar8);
  param_3[1] = sVar4 - sVar1;
  gte_gpf12_b();
  param_3[6] = (short)puVar6 - (short)uVar9;
  param_3[7] = (short)uVar8 + sVar2;
  uVar8 = gte_stMAC1();
  *param_3 = (short)psVar10 + (short)uVar8;
  return;
}



/* 80086948 */
/* upstream candidate. invokes gte_ldR11R12, gte_ldR13R21, gte_ldR22R23, gte_ldR31R32, gte_ldR33, gte_ldsv_, gte_rtir_b, gte_stIR1, gte_stIR2, gte_stIR3 */


ulonglong resident_particle_compose_rotation_80086948(short *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined4 uVar9;
  
  gte_ldsv_((int)*param_1,(int)param_1[3],(int)param_1[6]);
  gte_rtir_b();
  uVar6 = gte_stIR1();
  iVar7 = gte_stIR2();
  uVar8 = gte_stIR3();
  gte_ldsv_((int)param_1[1],(int)param_1[4],(int)param_1[7]);
  gte_rtir_b();
  iVar3 = gte_stIR1();
  uVar5 = gte_stIR2();
  iVar1 = gte_stIR3();
  gte_ldsv_((int)param_1[2],(int)param_1[5],(int)param_1[8]);
  gte_rtir_b();
  uVar2 = gte_stIR1();
  iVar4 = gte_stIR2();
  uVar9 = gte_stIR3();
  gte_ldR11R12(uVar6 & 0xffff | iVar3 << 0x10);
  gte_ldR13R21(iVar7 << 0x10 | uVar2 & 0xffff);
  gte_ldR22R23(uVar5 & 0xffff | iVar4 << 0x10);
  gte_ldR31R32(uVar8 & 0xffff | iVar1 << 0x10);
  gte_ldR33(uVar9);
  return CONCAT44(iVar4 << 0x10,uVar2) & 0xffffffff0000ffff;
}



/* 80086a0c */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_dpct_b, gte_ldIR0, gte_ldRGB, gte_ldRGB0, gte_ldRGB1, gte_ldRGB2, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldfcdir, gte_ldtr, gte_rtps_b, gte_rtpt_b, gte_stMAC1, gte_stMAC2, gte_stMAC3, gte_stRGB0, gte_stRGB1, gte_stRGB2, gte_stSXY0, gte_stSXY1, gte_stSXY2, gte_stSZ3, gte_stsxy3_g3, trap */


void resident_particle_smoke_80086a0c(short *param_1,int *param_2,MATRIX *param_3)

{
  short sVar1;
  int iVar2;
  MATRIX *pMVar3;
  uint uVar4;
  u_long *r0;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  uint *puVar10;
  int iVar11;
  
  uVar4 = *(int *)(param_1 + 2) - param_2[2] >> 0xc;
  if (((uVar4 + 0x8000 < 0x10000) &&
      (iVar7 = *(int *)(param_1 + 4) - param_2[3] >> 0xc, iVar7 + 0x8000U < 0x10000)) &&
     (iVar5 = *(int *)(param_1 + 6) - param_2[4] >> 0xc, iVar5 + 0x8000U < 0x10000)) {
    gte_SetRotMatrix(param_3);
    gte_ldtr(0,0,0);
    gte_ldVXY0(uVar4 & 0xffff | iVar7 << 0x10);
    gte_ldVZ0(iVar5);
    iVar7 = *(int *)((int)register0x00000070 + 0x41c);
    gte_rtps_b();
    uVar4 = *(uint *)(((uint)param_1 & 0x1fc) + iVar7);
    *(uint *)param_3[2].m[0] = uVar4;
    uVar8 = (uint)*param_1;
    if ((param_1[0xb] & 0x100U) == 0) {
      param_3[2].m[0][2] = 0;
    }
    else {
      param_3[2].m[0][2] = (short)(uVar8 << 6);
    }
    piVar9 = (int *)(iVar7 + 0x420 + ((int)uVar4 >> 4 & 0x1cU));
    iVar5 = (int)param_1[1];
    sVar1 = param_1[0xd];
    puVar10 = (uint *)(iVar7 + (uVar4 & 0x3f) * 4);
    if (iVar5 == 0) {
      iVar5 = 1;
    }
    iVar7 = (int)(uVar8 << 0xc) / iVar5;
    if (iVar5 == 0) {
      trap(0x1c00);
    }
    if ((iVar5 == -1) && (uVar8 << 0xc == -0x80000000)) {
      trap(0x1800);
    }
    *(int *)(param_3[4].m[2] + 2) = iVar7;
    if (0xaaa < iVar7) {
      puVar10 = (uint *)((int)puVar10 + (uVar8 & 6) * 2);
    }
    iVar7 = (int)sVar1 * (int)*(short *)(&DAT_800b7104 + (iVar7 >> 2));
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    iVar5 = gte_stSZ3();
    *(int *)(param_3[3].m[2] + 2) = iVar7 >> 0xc;
    if (0 < iVar5) {
      iVar2 = (uint)*(ushort *)((int)param_2 + 0x1a) << 0x10;
      iVar7 = (iVar7 >> 0xc) * (iVar2 >> 0x10);
      iVar11 = iVar7 / iVar5;
      if (iVar5 == 0) {
        trap(0x1c00);
      }
      if ((iVar5 == -1) && (iVar7 == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar2 >> 0x14 <= iVar5 - iVar11) {
        iVar2 = gte_stSXY2();
        iVar7 = iVar2 >> 0x10;
        if (iVar7 < 0) {
          iVar7 = -iVar7;
        }
        if (iVar7 <= iVar11 + 0x78) {
          iVar7 = (int)(short)iVar2;
          if (iVar7 < 0) {
            iVar7 = -iVar7;
          }
          if ((iVar7 <= iVar11 + 0xa0) && (iVar7 = iVar5 + -0x400 >> 2, iVar7 < 0x1000)) {
            if (iVar7 < 0) {
              iVar7 = 0;
            }
            gte_ldIR0(iVar7);
            gte_stMAC1();
            gte_stMAC2();
            gte_stMAC3();
            gte_ldfcdir(0x30,0x30,0x30);
            gte_ldRGB(0x6a000000);
            uVar4 = (ushort)param_1[0xc] & 0xff;
            iVar7 = uVar4 << 1;
            if (6 < uVar4) {
              uVar4 = 6;
              iVar7 = 0xc;
            }
            iVar7 = (iVar7 + uVar4) * 4;
            gte_ldRGB0(iVar7 + -0x7ff4bc54);
            gte_ldRGB1(iVar7 + -0x7ff4bc50);
            gte_ldRGB2(iVar7 + -0x7ff4bc4c);
            uVar4 = (int)((uint)(ushort)param_1[0xc] << 0x10) >> 0x18;
            gte_dpct_b();
            if (iVar5 - iVar11 < (int)*(short *)((int)param_2 + 0x1a)) {
              iVar7 = *(int *)(param_3[3].m[2] + 2);
              *(undefined4 *)param_3[3].m[2] = 4;
              *(int *)(param_3[3].m[2] + 2) = iVar7 << 4;
            }
            else {
              *(undefined4 *)param_3[3].m[2] = 0;
            }
            uVar8 = uVar4 & 0x1f;
            if ((uVar4 & 0x10) != 0) {
              uVar6 = iVar11 + -4 >> 1;
              if ((int)uVar6 < 1) {
                uVar6 = 1;
              }
              uVar8 = uVar4 & 0xf;
              if ((int)uVar6 < (int)(uVar4 & 0xf)) {
                uVar8 = uVar6;
              }
            }
            iVar5 = iVar5 >> 3;
            if (iVar5 < 0xfff) {
              if (iVar5 < 0) {
                iVar5 = 0;
              }
            }
            else {
              iVar5 = 0xffe;
            }
            *(int *)(param_3[3].m[1] + 1) = iVar5;
            gte_stRGB0();
            gte_stRGB1();
            gte_stRGB2();
            pMVar3 = param_3 + 1;
            resident_particle_rotation_800867e4(param_3 + 2,*(int *)(param_3[3].m[2] + 2) << 2,pMVar3);
            resident_particle_compose_rotation_80086948();
            uVar6 = param_3[2].t[1];
            iVar5 = param_3[2].t[2];
            uVar4 = *(uint *)param_3[3].m[2];
            iVar7 = *(int *)param_3[3].m[0];
            if (uVar4 != 0) {
              uVar6 = uVar6 << (uVar4 & 0x1f);
              iVar5 = iVar5 << (uVar4 & 0x1f);
              iVar7 = iVar7 << (uVar4 & 0x1f);
            }
            gte_ldtr(uVar6,iVar5,iVar7);
            iVar7 = *(int *)(param_3[4].m[2] + 2) + -0x200;
            iVar5 = iVar7 + (uVar6 & 0x3ff);
            r0 = (u_long *)param_2[1];
            for (; 0 < (int)uVar8; uVar8 = uVar8 - 1) {
              puVar10 = puVar10 + 1;
              gte_ldIR0(iVar5);
              gte_ldRGB0(param_3[4].t);
              gte_ldRGB1(param_3[4].t + 1);
              gte_ldRGB2(param_3[4].t + 2);
              iVar5 = *piVar9;
              gte_dpct_b();
              *(short *)((int)param_3[3].t + 6) = (short)((iVar5 << 0x15) >> 0x15);
              *(short *)(param_3[3].t + 2) = (short)(iVar5 >> 0x15);
              *(short *)(param_3[3].t + 1) = (short)((iVar5 << 0xb) >> 0x15);
              iVar5 = piVar9[1];
              param_3[4].m[0][0] = (short)((iVar5 << 0x15) >> 0x15);
              param_3[4].m[0][1] = (short)(iVar5 >> 0x15);
              param_3[4].m[0][2] = (short)((iVar5 << 0xb) >> 0x15);
              iVar5 = piVar9[2];
              param_3[4].m[1][1] = (short)(iVar5 >> 0x15);
              param_3[4].m[1][2] = (short)((iVar5 << 0xb) >> 0x15);
              param_3[4].m[2][0] = (short)((iVar5 << 0x15) >> 0x15);
              gte_stRGB0();
              gte_stRGB0();
              gte_stRGB1();
              gte_stRGB1();
              gte_stRGB2();
              gte_stRGB2();
              gte_ldVXY0(param_3[3].t + 1);
              gte_ldVZ0(param_3[3].t + 2);
              gte_ldVXY1(param_3 + 4);
              gte_ldVZ1(param_3[4].m[0] + 2);
              gte_ldVXY2(param_3[4].m[1] + 1);
              gte_ldVZ2(param_3[4].m + 2);
              iVar5 = piVar9[3];
              gte_rtpt_b();
              *(short *)((int)param_3[3].t + 6) = (short)((iVar5 << 0xb) >> 0x15);
              *(short *)(param_3[3].t + 2) = (short)((iVar5 << 0x15) >> 0x15);
              *(short *)(param_3[3].t + 1) = (short)(iVar5 >> 0x15);
              iVar5 = piVar9[4];
              param_3[4].m[0][0] = (short)((iVar5 << 0xb) >> 0x15);
              param_3[4].m[0][1] = (short)((iVar5 << 0x15) >> 0x15);
              param_3[4].m[0][2] = (short)(iVar5 >> 0x15);
              iVar5 = piVar9[5];
              piVar9 = piVar9 + 6;
              param_3[4].m[1][1] = (short)((iVar5 << 0x15) >> 0x15);
              param_3[4].m[1][2] = (short)(iVar5 >> 0x15);
              param_3[4].m[2][0] = (short)((iVar5 << 0xb) >> 0x15);
              gte_stsxy3_g3(r0);
              gte_ldVXY0(param_3[3].t + 1);
              gte_ldVZ0(param_3[3].t + 2);
              gte_ldVXY1(param_3 + 4);
              gte_ldVZ1(param_3[4].m[0] + 2);
              gte_ldVXY2(param_3[4].m[1] + 1);
              gte_ldVZ2(param_3[4].m + 2);
              pMVar3 = (MATRIX *)(r0 + 0xd);
              *r0 = (uint)pMVar3 & 0xffffff | 0xc000000;
              gte_rtpt_b();
              iVar5 = iVar7 + (*puVar10 & 0x3ff);
              gte_stSXY0();
              gte_stSXY1();
              gte_stSXY2();
              r0 = (u_long *)pMVar3;
            }
            iVar5 = *(int *)(param_3[3].m[1] + 1) * 4 + *param_2;
            iVar7 = param_2[1];
            uVar4 = iVar5 + 2;
            uVar8 = uVar4 & 3;
            uVar6 = (int)r0 - 0x32U & 3;
            puVar10 = (uint *)(((int)r0 - 0x32U) - uVar6);
            *puVar10 = *puVar10 & -1 << (uVar6 + 1) * 8 |
                       (*(int *)(uVar4 - uVar8) << (3 - uVar8) * 8 |
                       (uint)pMVar3 & 0xffffffffU >> (uVar8 + 1) * 8) >> (3 - uVar6) * 8;
            uVar4 = iVar5 + 2;
            uVar8 = uVar4 & 3;
            puVar10 = (uint *)(uVar4 - uVar8);
            *puVar10 = *puVar10 & -1 << (uVar8 + 1) * 8 | (uint)(iVar7 << 8) >> (3 - uVar8) * 8;
            param_2[1] = (int)r0;
          }
        }
      }
    }
  }
  return;
}



/* 8008700c */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldtr, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33 */


/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_particle_meshes_draw_8008700c(uint *param_1)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  undefined auStack_38 [16];
  
  _DAT_1f8003fc = auStack_38;
  _DAT_1f80001c = gte_stR11R12();
  _DAT_1f800020 = gte_stR13R21();
  _DAT_1f800024 = gte_stR22R23();
  _DAT_1f800028 = gte_stR31R32();
  _DAT_1f80002c = gte_stR33();
  iVar5 = 0;
  iVar4 = 0x28;
  puVar3 = param_1;
  do {
    uVar2 = *puVar3;
    if (uVar2 != 0) {
      iVar1 = (int)param_1 + iVar4;
      do {
        if ((uVar2 & 1) != 0) {
          if (*(short *)(iVar1 + 0x18) == 0) {
            resident_particle_debris_80086320(iVar1,0x1f800000,&DAT_1f80001c);
          }
          else {
            resident_particle_smoke_80086a0c(iVar1,0x1f800000,&DAT_1f80001c);
          }
        }
        iVar1 = iVar1 + 0x1c;
        uVar2 = uVar2 >> 1;
      } while (uVar2 != 0);
    }
    iVar4 = iVar4 + 0x380;
    iVar5 = iVar5 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar5 < 10);
  gte_SetRotMatrix((MATRIX *)&DAT_1f80001c);
  gte_ldtr(0,0,0);
  return;
}



/* 80087168 */
/* upstream candidate. invokes rand */


void resident_fx_light_at_80087168(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar1 != (undefined2 *)0x0) {
    iVar2 = rand();
    puVar1[1] = ((ushort)param_4 & 0xff) + ((ushort)iVar2 & 3);
    *puVar1 = 1;
    *(undefined4 *)(puVar1 + 2) = param_1;
    *(undefined4 *)(puVar1 + 4) = param_2;
    *(undefined4 *)(puVar1 + 6) = param_3;
    puVar1[10] = 1;
    puVar1[0xb] = (short)((uint)param_4 >> 0x10) + ((ushort)iVar2 & 0xff);
    *(undefined4 *)(puVar1 + 8) = 0x400;
  }
  return;
}



/* 8008721c */
/* upstream candidate. loop / invokes rand */


void resident_fx_8008721C_8008721c(int param_1,int param_2,int param_3)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  uint uVar5;
  int iVar6;
  short sVar7;
  
  puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  sVar7 = -100;
  if (puVar2 != (undefined4 *)0x0) {
    iVar3 = rand();
    *puVar2 = 0x28ffff;
    *(undefined2 *)((int)puVar2 + 0x16) = 0x86;
    *(ushort *)(puVar2 + 4) = ((ushort)(iVar3 >> 2) & 0x7f) - 0x40;
    *(undefined2 *)((int)puVar2 + 0x12) = 0xff10;
    *(ushort *)(puVar2 + 5) = ((ushort)(iVar3 >> 5) & 0x7f) - 0x40;
    *(undefined2 *)(puVar2 + 6) = 0x210;
    puVar2[1] = param_1;
    puVar2[2] = param_2;
    puVar2[3] = param_3;
    *(ushort *)((int)puVar2 + 0x1a) = ((ushort)iVar3 & 0x7f) + 0x1b4;
  }
  iVar3 = 0;
  do {
    puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar4 == (undefined2 *)0x0) {
      return;
    }
    uVar5 = rand();
    *puVar4 = 0xffff;
    sVar1 = (short)iVar3;
    puVar4[1] = sVar1 + ((ushort)uVar5 & 1) + 0x12;
    *(uint *)(puVar4 + 2) = param_1 + ((uVar5 & 0xff) - 0x80) * 0x800;
    *(uint *)(puVar4 + 4) = param_2 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x800;
    *(uint *)(puVar4 + 6) = param_3 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x800;
    iVar6 = rand();
    puVar4[9] = sVar7;
    sVar7 = sVar7 + -0x50;
    iVar3 = iVar3 + 1;
    puVar4[8] = ((ushort)iVar6 & 0xff) - 0x80;
    puVar4[10] = ((ushort)(iVar6 >> 7) & 0xff) - 0x80;
    puVar4[0xb] = 0x85;
    puVar4[0xc] = 0x100;
    puVar4[0xd] = sVar1 * 0x40 + ((ushort)(iVar6 >> 4) & 0x7f) + 0x74;
  } while (iVar3 < 5);
  return;
}



/* 800873e0 */
/* upstream candidate. loop / invokes rand */


void resident_fx_800873E0_800873e0(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar4 = rand();
    iVar7 = (uVar4 & 0xff) - 0x80;
    iVar8 = ((int)uVar4 >> 6 & 0xffU) - 0x80;
    uVar5 = (int)uVar4 >> 3 & 0xff;
    sVar6 = ((short)uVar5 + -0xe0) * 4;
    *(int *)(puVar3 + 4) = param_2 + iVar7 * 0x100;
    puVar3[8] = (short)iVar7 * 4;
    *(int *)(puVar3 + 2) = param_1 + iVar8 * 0x100;
    puVar3[10] = (short)iVar8 * 4;
    *(uint *)(puVar3 + 6) = param_3 + (uVar5 - 0x80) * 0x100;
    if (iVar9 < 8) {
      sVar6 = sVar6 + -0x180;
      uVar1 = (ushort)uVar4 & 0xf;
      puVar3[1] = uVar1 + 0x18;
      puVar3[0xc] = 0x1604;
      uVar2 = 0x8b;
      *puVar3 = 0;
      puVar3[0xd] = uVar1 * 4 + 600;
    }
    else {
      uVar1 = (ushort)uVar4 & 0xf;
      puVar3[0xd] = uVar1 + 0x19;
      uVar2 = 0x195;
      *puVar3 = 0;
      puVar3[1] = uVar1 + 0x1e;
      puVar3[0xc] = 0;
    }
    puVar3[0xb] = uVar2;
    iVar9 = iVar9 + 1;
    puVar3[9] = sVar6;
  } while (iVar9 < 0x10);
  return;
}



/* 80087520 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80087520_80087520(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  resident_fx_8008721C_8008721c();
  resident_fx_800873E0_800873e0(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0x5140010);
  return;
}



/* 80087584 */
/* upstream candidate. invokes rand */


void resident_fx_80087584_80087584(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 *puVar1;
  int iVar2;
  
  resident_fx_8008721C_8008721c();
  resident_fx_800873E0_800873e0(param_1,param_2,param_3);
  puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar1 != (undefined2 *)0x0) {
    iVar2 = rand();
    *puVar1 = 0;
    puVar1[1] = ((ushort)iVar2 & 3) + 0xc;
    *(undefined4 *)(puVar1 + 2) = param_1;
    *(undefined4 *)(puVar1 + 4) = param_2;
    *(undefined4 *)(puVar1 + 6) = param_3;
    puVar1[10] = 0;
    puVar1[0xb] = ((ushort)iVar2 & 0xff) + 0x4b0;
  }
  return;
}



/* 8008762c */
/* upstream candidate. loop / invokes rand */


void resident_fx_8008762C_8008762c(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = 0;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar4 = rand();
    iVar6 = (uVar4 & 0xff) - 0x80;
    puVar3[8] = (short)iVar6;
    iVar7 = ((int)uVar4 >> 6 & 0xffU) - 0x80;
    uVar5 = (int)uVar4 >> 3 & 0xff;
    puVar3[10] = (short)iVar7;
    *(int *)(puVar3 + 4) = param_2 + iVar6 * 0x100;
    *(int *)(puVar3 + 2) = param_1 + iVar7 * 0x100;
    *(uint *)(puVar3 + 6) = param_3 + (uVar5 - 0x80) * 0x100;
    uVar1 = (ushort)uVar4;
    if (iVar8 < 4) {
      puVar3[1] = (uVar1 & 0xf) + 0x1a;
      puVar3[0xc] = 0x1804;
      puVar3[0xd] = (uVar1 & 0x7f) + 0x118;
      uVar2 = 0x8d;
      *puVar3 = 0;
    }
    else {
      puVar3[0xd] = (uVar1 & 0xf) + 0x19;
      uVar2 = 400;
      *puVar3 = 0;
      puVar3[1] = (uVar1 & 0xf) + 0x1e;
      puVar3[0xc] = 0;
    }
    puVar3[0xb] = uVar2;
    iVar8 = iVar8 + 1;
    puVar3[9] = (short)uVar5 + -0x110;
  } while (iVar8 < 8);
  return;
}



/* 8008775c */
/* upstream candidate. invokes rand */


void resident_fx_8008775C_8008775c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar1 != (undefined2 *)0x0) {
    iVar2 = rand();
    *puVar1 = 0xffff;
    puVar1[1] = ((ushort)iVar2 & 7) + 0x14;
    *(undefined4 *)(puVar1 + 2) = param_1;
    *(undefined4 *)(puVar1 + 4) = param_2;
    *(undefined4 *)(puVar1 + 6) = param_3;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0x100;
    puVar1[0xd] = ((ushort)iVar2 & 0x7f) + 0xdc;
  }
  return;
}



/* 800877fc */
/* upstream candidate. invokes rand */


void resident_fx_800877FC_800877fc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  undefined2 *puVar2;
  int iVar3;
  
  resident_fx_8008775C_8008775c();
  resident_fx_8008762C_8008762c(param_1,param_2,param_3);
  puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar2 != (undefined2 *)0x0) {
    iVar3 = rand();
    uVar1 = (ushort)iVar3;
    puVar2[1] = (uVar1 & 3) + 10;
    puVar2[10] = 1;
    *puVar2 = 0;
    *(undefined4 *)(puVar2 + 2) = param_1;
    *(undefined4 *)(puVar2 + 4) = param_2;
    *(undefined4 *)(puVar2 + 6) = param_3;
    puVar2[0xb] = (uVar1 & 0x7f) + 600;
    puVar2[8] = uVar1;
    iVar3 = rand();
    puVar2[9] = (short)iVar3;
  }
  return;
}



/* 800878b4 */
/* upstream candidate. loop / invokes rand */


void resident_fx_800878B4_800878b4(int param_1,int param_2,int param_3)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  undefined2 *puVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  short sVar9;
  int iVar10;
  
  sVar9 = 0;
  iVar8 = 0;
  iVar10 = param_2;
  do {
    puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar4 == (undefined2 *)0x0) {
      return;
    }
    iVar5 = rand();
    puVar4[9] = sVar9;
    sVar9 = sVar9 + -0xdc;
    *(int *)(puVar4 + 4) = iVar10;
    iVar10 = iVar10 + -0x100000;
    sVar1 = (short)iVar8;
    iVar8 = iVar8 + 1;
    *puVar4 = 0xffff;
    puVar4[1] = sVar1 * 2 + ((ushort)iVar5 & 7) + 0x28;
    uVar2 = (ushort)iVar5 & 0xff;
    puVar4[8] = uVar2 - 0x80;
    puVar4[10] = ((ushort)(iVar5 >> 7) & 0xff) - 0x80;
    puVar4[0xb] = 0x87;
    puVar4[0xc] = 0x210;
    *(int *)(puVar4 + 2) = param_1;
    *(int *)(puVar4 + 6) = param_3;
    puVar4[0xd] = sVar1 * 0x100 + uVar2 + 500;
  } while (iVar8 < 3);
  sVar9 = -0x8c;
  iVar10 = 0;
  do {
    puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar4 == (undefined2 *)0x0) {
      return;
    }
    uVar6 = rand();
    uVar7 = (int)uVar6 >> 8 | uVar6 << 7;
    sVar3 = sVar9 + -0x80;
    sVar9 = sVar9 + -0x6e;
    iVar8 = param_2 + (((int)uVar6 >> 3 & 0xffU) - 0x80) * 0x2000;
    param_2 = param_2 + -0x50000;
    sVar1 = (short)iVar10;
    iVar10 = iVar10 + 1;
    *puVar4 = 0xffff;
    puVar4[8] = ((ushort)uVar7 & 0xff) - 0x80;
    puVar4[10] = ((ushort)((int)uVar7 >> 6) & 0xff) - 0x80;
    puVar4[0xb] = 0x85;
    puVar4[0xc] = 0x100;
    puVar4[1] = sVar1 + ((ushort)uVar6 & 3) + 0x16;
    *(uint *)(puVar4 + 2) = param_1 + ((uVar6 & 0xff) - 0x80) * 0x2000;
    *(int *)(puVar4 + 4) = iVar8;
    *(uint *)(puVar4 + 6) = param_3 + (((int)uVar6 >> 6 & 0xffU) - 0x80) * 0x2000;
    puVar4[9] = sVar3 + ((ushort)((int)uVar7 >> 3) & 0xff);
    puVar4[0xd] = sVar1 * 0x80 + ((ushort)((int)uVar7 >> 4) & 0x7f) + 0x104;
  } while (iVar10 < 8);
  return;
}



/* 80087ad0 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80087AD0_80087ad0(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  uint uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar4 = rand();
    iVar6 = (uVar4 & 0xff) - 0x80;
    iVar7 = ((int)uVar4 >> 6 & 0xffU) - 0x80;
    iVar8 = ((int)uVar4 >> 3 & 0xffU) - 0x80;
    sVar5 = (short)iVar8 * 4 + -0x180;
    *(int *)(puVar3 + 4) = param_2 + iVar6 * 0x100;
    puVar3[8] = (short)iVar6 * 4;
    *(int *)(puVar3 + 2) = param_1 + iVar7 * 0x100;
    puVar3[10] = (short)iVar7 * 4;
    *(int *)(puVar3 + 6) = param_3 + iVar8 * 0x100;
    if (iVar9 < 0xf) {
      sVar5 = sVar5 - ((short)iVar9 * 0x40 + 400);
      puVar3[1] = ((ushort)uVar4 & 0xf) + (short)iVar9 + 0x18;
      puVar3[0xc] = 0x1804;
      puVar3[0xd] = (short)(uVar4 & 0xff) + 700;
      uVar2 = 0x8d;
      *puVar3 = 0;
    }
    else {
      uVar1 = (ushort)uVar4 & 0xf;
      puVar3[0xd] = uVar1 + 0x19;
      uVar2 = 0x195;
      *puVar3 = 0;
      puVar3[1] = uVar1 + 0x1e;
      puVar3[0xc] = 0;
    }
    puVar3[0xb] = uVar2;
    iVar9 = iVar9 + 1;
    puVar3[9] = sVar5;
  } while (iVar9 < 0x14);
  return;
}



/* 80087c18 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80087C18_80087c18(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  resident_fx_800878B4_800878b4();
  resident_fx_80087AD0_80087ad0(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0x7080018);
  return;
}



/* 80087c7c */
/* upstream candidate. loop / invokes rand */


void resident_fx_80087C7C_80087c7c(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  short sVar2;
  undefined2 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  
  sVar7 = -0x180;
  iVar6 = 0;
  iVar8 = param_2;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar4 = rand();
    *puVar3 = 0xffff;
    puVar3[1] = (short)iVar6 + 0x2a;
    *(uint *)(puVar3 + 2) = param_1 + ((uVar4 & 0xff) - 0x80) * 0x2000;
    *(uint *)(puVar3 + 4) = iVar8 + (((int)uVar4 >> 3 & 0xffU) - 0x80) * 0x2000;
    *(uint *)(puVar3 + 6) = param_3 + (((int)uVar4 >> 6 & 0xffU) - 0x80) * 0x2000;
    iVar5 = rand();
    sVar2 = sVar7 + -0x80;
    sVar7 = sVar7 + -100;
    iVar8 = iVar8 + -0x100000;
    iVar6 = iVar6 + 1;
    uVar1 = (ushort)iVar5 & 0xff;
    puVar3[8] = uVar1 - 0x80;
    puVar3[10] = ((ushort)(iVar5 >> 6) & 0xff) - 0x80;
    puVar3[0xb] = 0x86;
    puVar3[0xc] = 0x210;
    puVar3[9] = sVar2 + ((ushort)(iVar5 >> 3) & 0xff);
    puVar3[0xd] = uVar1 + 900;
  } while (iVar6 < 3);
  iVar6 = -0x154;
  param_2 = param_2 + 0x1f4000;
  iVar8 = 0;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar4 = rand();
    sVar7 = (short)iVar8;
    *puVar3 = 0xffff;
    *(uint *)(puVar3 + 2) = param_1 + ((uVar4 & 0xff) - 0x80) * 0x4000;
    *(uint *)(puVar3 + 4) = param_2 + (((int)uVar4 >> 3 & 0xffU) - 0x80) * 0x4000;
    puVar3[1] = sVar7 * 2 + ((ushort)uVar4 & 7) + 0x18;
    *(uint *)(puVar3 + 6) = param_3 + (((int)uVar4 >> 6 & 0xffU) - 0x80) * 0x4000;
    uVar4 = rand();
    puVar3[9] = (short)iVar6;
    iVar6 = (iVar6 + -0x62) - (uVar4 & 7);
    param_2 = param_2 + -0x50000;
    iVar8 = iVar8 + 1;
    puVar3[8] = (((ushort)uVar4 & 0xff) - 0x80) * 2;
    puVar3[10] = (((ushort)((int)uVar4 >> 7) & 0xff) - 0x80) * 2;
    puVar3[0xb] = 0x85;
    puVar3[0xc] = 0x100;
    puVar3[0xd] = sVar7 * 0x80 + ((ushort)((int)uVar4 >> 2) & 0x7f) + 0x1f0;
  } while (iVar8 < 9);
  return;
}



/* 80087ee0 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80087EE0_80087ee0(int param_1,int param_2,int param_3)

{
  short sVar1;
  undefined2 *puVar2;
  uint uVar3;
  short sVar4;
  uint uVar5;
  int iVar6;
  short sVar7;
  
  sVar7 = -300;
  iVar6 = 0;
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) break;
    uVar3 = rand();
    uVar5 = (int)uVar3 >> 8 | uVar3 << 7;
    sVar4 = sVar7 + (((ushort)((int)uVar5 >> 3) & 0xff) - 0x80) * 4;
    sVar7 = sVar7 + -100;
    sVar1 = (short)iVar6;
    iVar6 = iVar6 + 1;
    *puVar2 = 10;
    puVar2[8] = (((ushort)uVar5 & 0xff) - 0x80) * 4;
    puVar2[10] = (((ushort)((int)uVar5 >> 6) & 0xff) - 0x80) * 4;
    puVar2[0xb] = 0x96;
    puVar2[0xc] = 0x1c04;
    puVar2[1] = sVar1 + 0x4a;
    *(uint *)(puVar2 + 2) = param_1 + ((uVar3 & 0xff) - 0x80) * 0x1000;
    *(uint *)(puVar2 + 4) = param_2 + (((int)uVar3 >> 3 & 0xffU) - 0x80) * 0x1000;
    *(uint *)(puVar2 + 6) = param_3 + (((int)uVar3 >> 6 & 0xffU) - 0x80) * 0x1000;
    puVar2[9] = sVar4;
    puVar2[0xd] = sVar1 * 0x20 + ((ushort)((int)uVar5 >> 1) & 0xff) + 0x4b0;
  } while (iVar6 < 0x10);
  iVar6 = 0;
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) {
      return;
    }
    uVar3 = rand();
    uVar5 = (int)uVar3 >> 8 | uVar3 << 7;
    sVar7 = (short)iVar6;
    iVar6 = iVar6 + 1;
    puVar2[1] = sVar7 + 0x32;
    puVar2[8] = (((ushort)uVar5 & 0xff) - 0x80) * 2;
    puVar2[9] = (((ushort)((int)uVar5 >> 3) & 0xff) - 0x80) * 2 + -0x100;
    puVar2[10] = (((ushort)((int)uVar5 >> 6) & 0xff) - 0x80) * 2;
    puVar2[0xb] = 0x95;
    *puVar2 = 0;
    *(uint *)(puVar2 + 2) = param_1 + ((uVar3 & 0xff) - 0x80) * 0x1000;
    *(uint *)(puVar2 + 4) = param_2 + (((int)uVar3 >> 3 & 0xffU) - 0x80) * 0x1000;
    *(uint *)(puVar2 + 6) = param_3 + (((int)uVar3 >> 6 & 0xffU) - 0x80) * 0x1000;
    puVar2[0xc] = 0;
    puVar2[0xd] = sVar7 * 2 + ((ushort)(uVar3 >> 8) & 0x1f) + 0x28;
  } while (iVar6 < 8);
  return;
}


