/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800401ac */
/* upstream candidate. Purpose unresolved */


uint resident_lock_draw_cross_800401ac(int param_1,uint param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  
  iVar8 = *(int *)(&DAT_800c67a0 + param_1 * 4);
  param_2 = param_2 | 0x42000000;
  if ((iVar8 == 0) || (puVar9 = *(uint **)(&DAT_800c6ed0 + param_1 * 4), puVar9 == (uint *)0x0)) {
    uVar6 = 1;
  }
  else {
    sVar1 = *(short *)(iVar8 + 6);
    sVar2 = *(short *)(iVar8 + 8) - sVar1;
    sVar3 = *(short *)(iVar8 + 8) + *(short *)(iVar8 + 6);
    sVar4 = *(short *)(iVar8 + 10) - *(short *)(iVar8 + 6);
    sVar5 = *(short *)(iVar8 + 10) + *(short *)(iVar8 + 6);
    iVar7 = iGp00000448 + *(int *)(iGp00000444 + 8) * 0x10 + 8;
    *(uint *)(iVar7 + 4) = param_2;
    *(short *)(iVar7 + 8) = sVar2;
    sVar1 = sVar1 >> 2;
    *(short *)(iVar7 + 0xc) = sVar2 + sVar1;
    *(short *)(iVar7 + 10) = sVar4;
    *(short *)(iVar7 + 0xe) = sVar4 + sVar1;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    *(uint *)(iVar7 + 0x14) = param_2;
    *(short *)(iVar7 + 0x18) = sVar3;
    *(short *)(iVar7 + 0x1c) = sVar3 - sVar1;
    *(short *)(iVar7 + 0x1a) = sVar4;
    *(short *)(iVar7 + 0x1e) = sVar4 + sVar1;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    *(uint *)(iVar7 + 0x24) = param_2;
    *(short *)(iVar7 + 0x28) = sVar2;
    *(short *)(iVar7 + 0x2c) = sVar2 + sVar1;
    *(short *)(iVar7 + 0x2a) = sVar5;
    *(short *)(iVar7 + 0x2e) = sVar5 - sVar1;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    *(uint *)(iVar7 + 0x34) = param_2;
    *(short *)(iVar7 + 0x38) = sVar3;
    *(short *)(iVar7 + 0x3c) = sVar3 - sVar1;
    *(short *)(iVar7 + 0x3a) = sVar5;
    *(short *)(iVar7 + 0x3e) = sVar5 - sVar1;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    uVar6 = *puVar9 & 0x20;
    if (uVar6 != 0) {
      sVar1 = *(short *)(iVar8 + 6);
      *(uint *)(iVar7 + 0x44) = param_2;
      sVar1 = sVar1 >> 3;
      *(short *)(iVar7 + 0x48) = sVar2 - sVar1;
      *(short *)(iVar7 + 0x4c) = sVar2 + sVar1;
      *(short *)(iVar7 + 0x4a) = sVar4 + sVar1;
      *(short *)(iVar7 + 0x4e) = sVar4 - sVar1;
      *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
      *(uint *)(iVar7 + 0x54) = param_2;
      *(short *)(iVar7 + 0x58) = sVar3 - sVar1;
      *(short *)(iVar7 + 0x5c) = sVar3 + sVar1;
      *(short *)(iVar7 + 0x5a) = sVar4 - sVar1;
      *(short *)(iVar7 + 0x5e) = sVar4 + sVar1;
      *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
      *(uint *)(iVar7 + 100) = param_2;
      *(short *)(iVar7 + 0x68) = sVar2 - sVar1;
      *(short *)(iVar7 + 0x6c) = sVar2 + sVar1;
      *(short *)(iVar7 + 0x6a) = sVar5 - sVar1;
      *(short *)(iVar7 + 0x6e) = sVar5 + sVar1;
      *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
      *(uint *)(iVar7 + 0x74) = param_2;
      *(short *)(iVar7 + 0x78) = sVar3 - sVar1;
      *(short *)(iVar7 + 0x7c) = sVar3 + sVar1;
      *(short *)(iVar7 + 0x7a) = sVar5 + sVar1;
      *(short *)(iVar7 + 0x7e) = sVar5 - sVar1;
      *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
      *(uint *)(iVar7 + 0x84) = param_2;
      *(undefined4 *)(iVar7 + 0x88) = *(undefined4 *)(iVar8 + 8);
      *(undefined4 *)(iVar7 + 0x8c) = *(undefined4 *)(iVar8 + 8);
      uVar6 = *(int *)(iGp00000444 + 8) + 1;
      *(uint *)(iGp00000444 + 8) = uVar6;
    }
  }
  return uVar6;
}



/* 80040530 */
/* upstream candidate. loop */


undefined4 resident_lock_draw_heading_80040530(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short asStack_10 [5];
  short sStack_6;
  
  iVar6 = *(int *)(&DAT_800c67a0 + param_1 * 4);
  psVar4 = asStack_10;
  uVar2 = 1;
  if (iVar6 != 0) {
    uVar3 = (uint)*(ushort *)(*(int *)(param_1 * 4 + iGp000002e8) + 0x1a) -
            (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x16) & 0x3fff;
    iVar9 = (int)(short)(&DAT_800104ac)[uVar3];
    iVar8 = (int)(short)(&DAT_800104ac)[uVar3 + 0x1000];
    iVar5 = (int)((uint)*(ushort *)(iVar6 + 6) << 0x10) >> 0x11;
    iVar7 = 0;
    asStack_10[0] = 0;
    asStack_10[2] = 4;
    asStack_10[1] = *(short *)(iVar6 + 6) + -4;
    asStack_10[4] = 0xfffc;
    asStack_10[3] = *(short *)(iVar6 + 6) + 4;
    sStack_6 = *(short *)(iVar6 + 6) + 4;
    do {
      sVar1 = *psVar4;
      iVar7 = iVar7 + 1;
      *psVar4 = *(short *)(iVar6 + 8) + (short)(iVar8 * sVar1 - iVar9 * psVar4[1] >> 0xe) +
                (short)((iVar8 - iVar9) * iVar5 >> 0xe);
      psVar4[1] = *(short *)(iVar6 + 10) + (short)(iVar9 * sVar1 + iVar8 * psVar4[1] >> 0xe) +
                  (short)((iVar9 + iVar8) * iVar5 >> 0xe);
      psVar4 = psVar4 + 2;
    } while (iVar7 < 3);
    iVar6 = iGp00000448 + *(int *)(iGp00000444 + 8) * 0x10 + 8;
    *(undefined *)(iVar6 + 4) = 0;
    *(undefined *)(iVar6 + 5) = 0xff;
    *(undefined *)(iVar6 + 6) = 0;
    *(short *)(iVar6 + 8) = asStack_10[0];
    *(short *)(iVar6 + 10) = asStack_10[1];
    *(short *)(iVar6 + 0xc) = asStack_10[2];
    *(short *)(iVar6 + 0xe) = asStack_10[3];
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    *(undefined *)(iVar6 + 0x14) = 0;
    *(undefined *)(iVar6 + 0x15) = 0xff;
    *(undefined *)(iVar6 + 0x16) = 0;
    *(short *)(iVar6 + 0x18) = asStack_10[0];
    *(short *)(iVar6 + 0x1a) = asStack_10[1];
    *(short *)(iVar6 + 0x1c) = asStack_10[4];
    *(short *)(iVar6 + 0x1e) = sStack_6;
    uVar2 = 0;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  }
  return uVar2;
}



/* 80040544 */
/* unresolved. loop */


undefined4 resident_entry_80040544(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  short *psVar4;
  int iVar5;
  int in_t0;
  int iVar6;
  int iVar7;
  int iVar8;
  short local_10 [5];
  short local_6;
  
  psVar4 = local_10;
  uVar2 = 1;
  if (in_t0 != 0) {
    uVar3 = (uint)*(ushort *)(*(int *)(param_1 + iGp000002e8) + 0x1a) -
            (uint)*(ushort *)(*(int *)(iGp000002e0 + 0x28) + 0x16) & 0x3fff;
    iVar8 = (int)(short)(&DAT_800104ac)[uVar3];
    iVar7 = (int)(short)(&DAT_800104ac)[uVar3 + 0x1000];
    iVar5 = (int)((uint)*(ushort *)(in_t0 + 6) << 0x10) >> 0x11;
    iVar6 = 0;
    local_10[0] = 0;
    local_10[2] = 4;
    local_10[1] = *(short *)(in_t0 + 6) + -4;
    local_10[4] = 0xfffc;
    local_10[3] = *(short *)(in_t0 + 6) + 4;
    local_6 = *(short *)(in_t0 + 6) + 4;
    do {
      sVar1 = *psVar4;
      iVar6 = iVar6 + 1;
      *psVar4 = *(short *)(in_t0 + 8) + (short)(iVar7 * sVar1 - iVar8 * psVar4[1] >> 0xe) +
                (short)((iVar7 - iVar8) * iVar5 >> 0xe);
      psVar4[1] = *(short *)(in_t0 + 10) + (short)(iVar8 * sVar1 + iVar7 * psVar4[1] >> 0xe) +
                  (short)((iVar8 + iVar7) * iVar5 >> 0xe);
      psVar4 = psVar4 + 2;
    } while (iVar6 < 3);
    iVar5 = iGp00000448 + *(int *)(iGp00000444 + 8) * 0x10 + 8;
    *(undefined *)(iVar5 + 4) = 0;
    *(undefined *)(iVar5 + 5) = 0xff;
    *(undefined *)(iVar5 + 6) = 0;
    *(short *)(iVar5 + 8) = local_10[0];
    *(short *)(iVar5 + 10) = local_10[1];
    *(short *)(iVar5 + 0xc) = local_10[2];
    *(short *)(iVar5 + 0xe) = local_10[3];
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
    *(undefined *)(iVar5 + 0x14) = 0;
    *(undefined *)(iVar5 + 0x15) = 0xff;
    *(undefined *)(iVar5 + 0x16) = 0;
    *(short *)(iVar5 + 0x18) = local_10[0];
    *(short *)(iVar5 + 0x1a) = local_10[1];
    *(short *)(iVar5 + 0x1c) = local_10[4];
    *(short *)(iVar5 + 0x1e) = local_6;
    uVar2 = 0;
    *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  }
  return uVar2;
}



/* 80040740 */
/* upstream candidate. Purpose unresolved */


void resident_lock_draw_status_80040740(uint param_1,short param_2,undefined2 param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  param_1 = param_1 & 0xff;
  if (param_1 != 0) {
    iVar2 = param_1 * 4;
    bVar1 = (&DAT_800b10ce)[iVar2];
    iVar3 = iGp00000448 + *(int *)(iGp00000444 + 0x10) * 0x14 + 0x1008;
    *(undefined2 *)(iVar3 + 10) = param_3;
    *(ushort *)(iVar3 + 8) = (param_2 - (ushort)bVar1) + -2;
    *(undefined *)(iVar3 + 0xc) = (&DAT_800b10cc)[iVar2];
    *(undefined *)(iVar3 + 0xd) = (&DAT_800b10cd)[iVar2];
    *(ushort *)(iVar3 + 0x10) = (ushort)(byte)(&DAT_800b10ce)[iVar2];
    *(ushort *)(iVar3 + 0x12) = (ushort)(byte)(&DAT_800b10cf)[iVar2];
    if (param_1 == 2) {
      *(undefined *)(iVar3 + 4) = 0x83;
      *(undefined *)(iVar3 + 5) = 0x83;
      *(undefined *)(iVar3 + 6) = 0;
    }
    else if (param_1 < 3) {
      if (param_1 == 1) {
        *(undefined *)(iVar3 + 4) = 0x83;
        *(undefined *)(iVar3 + 5) = 0;
        *(undefined *)(iVar3 + 6) = 0;
      }
    }
    else if (param_1 == 3) {
      *(undefined *)(iVar3 + 5) = 0x23;
      *(undefined *)(iVar3 + 4) = 0;
      *(undefined *)(iVar3 + 6) = 0x83;
    }
    *(int *)(iGp00000444 + 0x10) = *(int *)(iGp00000444 + 0x10) + 1;
  }
  return;
}



/* 8004084c */
/* upstream candidate. Purpose unresolved */


void resident_lock_draw_type_8004084c(int param_1,short param_2,undefined2 param_3)

{
  byte bVar1;
  int iVar2;
  
  param_1 = param_1 * 4;
  if ((&DAT_800b10de)[param_1] != '\0') {
    iVar2 = iGp00000448 + *(int *)(iGp00000444 + 0x10) * 0x14 + 0x1008;
    *(undefined *)(iVar2 + 4) = 0;
    *(undefined *)(iVar2 + 5) = 0x83;
    *(undefined *)(iVar2 + 6) = 0;
    bVar1 = (&DAT_800b10de)[param_1];
    *(undefined2 *)(iVar2 + 10) = param_3;
    *(ushort *)(iVar2 + 8) = (param_2 - (ushort)bVar1) + -2;
    *(undefined *)(iVar2 + 0xc) = (&DAT_800b10dc)[param_1];
    *(undefined *)(iVar2 + 0xd) = (&DAT_800b10dd)[param_1];
    *(ushort *)(iVar2 + 0x10) = (ushort)(byte)(&DAT_800b10de)[param_1];
    *(ushort *)(iVar2 + 0x12) = (ushort)(byte)(&DAT_800b10df)[param_1];
    *(int *)(iGp00000444 + 0x10) = *(int *)(iGp00000444 + 0x10) + 1;
  }
  return;
}



/* 80040900 */
/* upstream candidate. Purpose unresolved */


void resident_lock_draw_character_80040900(int param_1,short param_2,undefined2 param_3)

{
  int iVar1;
  
  param_1 = param_1 * 4;
  if ((&DAT_800b1236)[param_1] != '\0') {
    iVar1 = iGp00000448 + *(int *)(iGp00000444 + 0x10) * 0x14 + 0x1008;
    *(undefined *)(iVar1 + 5) = 0x83;
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 6) = 0;
    *(short *)(iVar1 + 8) = param_2 + 2;
    *(undefined2 *)(iVar1 + 10) = param_3;
    *(undefined *)(iVar1 + 0xc) = (&DAT_800b1234)[param_1];
    *(undefined *)(iVar1 + 0xd) = (&DAT_800b1235)[param_1];
    *(ushort *)(iVar1 + 0x10) = (ushort)(byte)(&DAT_800b1236)[param_1];
    *(ushort *)(iVar1 + 0x12) = (ushort)(byte)(&DAT_800b1237)[param_1];
    *(int *)(iGp00000444 + 0x10) = *(int *)(iGp00000444 + 0x10) + 1;
  }
  return;
}



/* 800409ac */
/* upstream candidate. Purpose unresolved */


void resident_radar_center_reset_800409ac(void)

{
  uGp00000358 = 0xa0;
  uGp0000035a = 0x78;
  uGp00000354 = 0;
  uGp00000355 = 0;
  uGp00000356 = 0x40;
  return;
}



/* 800409d4 */
/* upstream candidate. visible returns 0, 1 */


undefined4 resident_lock_start_800409d4(undefined param_1)

{
  if (cGp00000354 != '\0') {
    return 0;
  }
  cGp00000354 = 1;
  uGp00000358 = 0xa0;
  uGp0000035a = 0x78;
  uGp00000355 = param_1;
  uGp00000356 = 2;
  return 1;
}



/* 80040a18 */
/* upstream candidate. visible returns 0xff / body: uGp00000354 = 0; return 0xff; */


undefined4 resident_lock_clear_80040a18(void)

{
  uGp00000354 = 0;
  return 0xff;
}



/* 80040a24 */
/* upstream candidate. visible returns 0 */


int resident_lock_box_update_80040a24(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  
  iVar2 = (uint)bGp00000355 * 4;
  pcVar5 = *(char **)(&DAT_800c67a0 + iVar2);
  if (pcVar5 == (char *)0x0) {
    return 0;
  }
  if (cGp00000354 == '\0') {
    return 0;
  }
  if (*pcVar5 == '\0') {
    resident_lock_clear_80040a18(0);
  }
  else {
    if ((*(uint *)(&DAT_800c6fd0 + iVar2) & 1) == 0) {
      cGp00000354 = 0;
      return 0;
    }
    if (*(uint **)(&DAT_800c6ed0 + iVar2) != (uint *)0x0) {
      if ((**(uint **)(&DAT_800c6ed0 + iVar2) & 8) == 0) {
        cGp00000354 = 0;
        return 0;
      }
      if ((cGp00000354 == '\x01') && ((*(uint *)(iGp000002e0 + 0xc) & 7) == 0)) {
        resident_voice_for_repeat_8002dbe0(0x2d);
      }
      if (cGp00000354 == '\x02') {
        if ((*(uint *)(iGp000002e0 + 0xc) & 7) == 0) {
          resident_voice_for_repeat_8002dbe0(0x32);
        }
        if (cGp00000354 == '\x02') {
          sGp00000356 = *(undefined2 *)(pcVar5 + 6);
          sGp00000358 = *(undefined2 *)(pcVar5 + 8);
          sGp0000035a = *(undefined2 *)(pcVar5 + 10);
          return 0;
        }
      }
      iVar4 = (int)*(short *)(pcVar5 + 10) - (int)sGp0000035a;
      iVar3 = (int)*(short *)(pcVar5 + 8) - (int)sGp00000358;
      iVar2 = (int)*(short *)(pcVar5 + 6) - (int)sGp00000356;
      if (((iVar3 != 0) || (iVar4 != 0)) || (iVar2 != 0)) {
        if (sGp00000356 < iVar3) {
          sGp00000358 = sGp00000358 + sGp00000356;
        }
        else if (iVar3 < -(int)sGp00000356) {
          sGp00000358 = sGp00000358 - sGp00000356;
        }
        else {
          sGp00000358 = sGp00000358 + (short)iVar3;
        }
        if (sGp00000356 < iVar4) {
          sGp0000035a = sGp0000035a + sGp00000356;
        }
        else if (iVar4 < -(int)sGp00000356) {
          sGp0000035a = sGp0000035a - sGp00000356;
        }
        else {
          sGp0000035a = sGp0000035a + (short)iVar4;
        }
        if (iVar2 < 5) {
          if (iVar2 < -4) {
            sGp00000356 = sGp00000356 + -4;
          }
          else {
            sGp00000356 = sGp00000356 + (short)iVar2;
          }
        }
        else {
          sGp00000356 = sGp00000356 + 4;
        }
        iVar2 = (int)sGp00000356;
        if (*(short *)(pcVar5 + 8) != sGp00000358) {
          return iVar2;
        }
        if (*(short *)(pcVar5 + 10) != sGp0000035a) {
          return iVar2;
        }
        if (*(short *)(pcVar5 + 6) == iVar2) {
          if ((cGp00000354 != '\x02') &&
             ((((sVar1 = *(short *)(iGp000002ec + 0x38c), sVar1 == 4 || (sVar1 == 8)) ||
               ((sVar1 == 0xf || (sVar1 == 0x1e)))) &&
              ((**(uint **)((uint)bGp00000355 * 4 + iGp000002e8) & 0x100) != 0)))) {
            resident_message_show_8004ceb0(0xe);
          }
          if ((*(uint *)(&DAT_800c6fd0 + (uint)bGp00000355 * 4) & 0x800000) != 0) {
            resident_radio_call_80048c0c(8,0,*(undefined *)
                              (*(int *)((uint)bGp00000355 * 0x40 + iGp00000384 + 0x10) + 3));
          }
          cGp00000354 = 2;
          return 0;
        }
        return iVar2;
      }
      if ((cGp00000354 != '\x02') &&
         ((((sVar1 = *(short *)(iGp000002ec + 0x38c), sVar1 == 4 || (sVar1 == 8)) ||
           ((sVar1 == 0xf || (sVar1 == 0x1e)))) &&
          ((**(uint **)((uint)bGp00000355 * 4 + iGp000002e8) & 0x100) != 0)))) {
        resident_message_show_8004ceb0(0xe);
      }
      if ((*(uint *)(&DAT_800c6fd0 + (uint)bGp00000355 * 4) & 0x800000) != 0) {
        resident_radio_call_80048c0c(8,0,*(undefined *)(*(int *)((uint)bGp00000355 * 0x40 + iGp00000384 + 0x10) + 3)
                    );
      }
      cGp00000354 = '\x02';
    }
  }
  return 0;
}



/* 80040e70 */
/* upstream candidate. visible returns 0 */


int resident_lock_draw_acquisition_80040e70(void)

{
  int iVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  
  if (cGp00000354 == '\0') {
    return 0;
  }
  if (bGp00000355 < 0x20) {
    sVar2 = sGp00000356 + (sGp00000356 >> 3);
    iVar1 = iGp00000448 + *(int *)(iGp00000444 + 0xc) * 0x18 + 0x408;
    *(undefined *)(iVar1 + 4) = 0xff;
    *(undefined *)(iVar1 + 5) = 0;
    *(undefined *)(iVar1 + 6) = 0;
    *(short *)(iVar1 + 8) = sGp00000358;
    *(short *)(iVar1 + 10) = sGp0000035a - sVar2;
    *(short *)(iVar1 + 0xc) = sGp00000358 + sVar2;
    *(short *)(iVar1 + 0xe) = sGp0000035a;
    *(short *)(iVar1 + 0x10) = sGp00000358;
    *(short *)(iVar1 + 0x12) = sGp0000035a + sVar2;
    *(int *)(iGp00000444 + 0xc) = *(int *)(iGp00000444 + 0xc) + 1;
    *(undefined *)(iVar1 + 0x1c) = 0xff;
    *(undefined *)(iVar1 + 0x1d) = 0;
    *(undefined *)(iVar1 + 0x1e) = 0;
    *(short *)(iVar1 + 0x20) = sGp00000358;
    *(short *)(iVar1 + 0x22) = sGp0000035a - sVar2;
    *(short *)(iVar1 + 0x24) = sGp00000358 - sVar2;
    *(short *)(iVar1 + 0x26) = sGp0000035a;
    *(short *)(iVar1 + 0x28) = sGp00000358;
    *(short *)(iVar1 + 0x2a) = sGp0000035a + sVar2;
    iVar1 = *(int *)(iGp00000444 + 0xc) + 1;
    *(int *)(iGp00000444 + 0xc) = iVar1;
    return iVar1;
  }
  sVar7 = sGp0000035a - sGp00000356;
  sVar2 = sGp00000356 >> 2;
  sVar9 = sGp0000035a - sVar2;
  sVar6 = sGp0000035a + sGp00000356;
  sVar8 = sGp0000035a + sVar2;
  iVar1 = iGp00000448 + *(int *)(iGp00000444 + 8) * 0x10 + 8;
  *(undefined *)(iVar1 + 4) = 0xff;
  *(undefined *)(iVar1 + 5) = 0;
  *(undefined *)(iVar1 + 6) = 0;
  sVar5 = sGp00000358 - sGp00000356;
  *(short *)(iVar1 + 0xc) = sGp00000358;
  *(short *)(iVar1 + 8) = sGp00000358;
  *(short *)(iVar1 + 10) = sVar7;
  *(short *)(iVar1 + 0xe) = sVar9;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x14) = 0xff;
  *(undefined *)(iVar1 + 0x15) = 0;
  *(undefined *)(iVar1 + 0x16) = 0;
  sVar3 = sGp00000358 - sVar2;
  *(short *)(iVar1 + 0x1c) = sGp00000358;
  *(short *)(iVar1 + 0x18) = sGp00000358;
  *(short *)(iVar1 + 0x1a) = sVar6;
  *(short *)(iVar1 + 0x1e) = sVar8;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x24) = 0xff;
  *(undefined *)(iVar1 + 0x25) = 0;
  *(undefined *)(iVar1 + 0x26) = 0;
  sVar4 = sGp00000358 + sGp00000356;
  *(short *)(iVar1 + 0x28) = sVar5;
  *(short *)(iVar1 + 0x2c) = sVar3;
  *(short *)(iVar1 + 0x2e) = sGp0000035a;
  *(short *)(iVar1 + 0x2a) = sGp0000035a;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x34) = 0xff;
  *(undefined *)(iVar1 + 0x35) = 0;
  *(undefined *)(iVar1 + 0x36) = 0;
  sVar2 = sGp00000358 + sVar2;
  *(short *)(iVar1 + 0x38) = sVar4;
  *(short *)(iVar1 + 0x3c) = sVar2;
  *(short *)(iVar1 + 0x3e) = sGp0000035a;
  *(short *)(iVar1 + 0x3a) = sGp0000035a;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x44) = 0xff;
  *(undefined *)(iVar1 + 0x45) = 0;
  *(undefined *)(iVar1 + 0x46) = 0;
  *(short *)(iVar1 + 0x48) = sVar3;
  *(short *)(iVar1 + 0x4c) = sVar2;
  *(short *)(iVar1 + 0x4e) = sVar7;
  *(short *)(iVar1 + 0x4a) = sVar7;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x54) = 0xff;
  *(undefined *)(iVar1 + 0x55) = 0;
  *(undefined *)(iVar1 + 0x56) = 0;
  *(short *)(iVar1 + 0x58) = sVar3;
  *(short *)(iVar1 + 0x5c) = sVar2;
  *(short *)(iVar1 + 0x5e) = sVar6;
  *(short *)(iVar1 + 0x5a) = sVar6;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 100) = 0xff;
  *(undefined *)(iVar1 + 0x65) = 0;
  *(undefined *)(iVar1 + 0x66) = 0;
  *(short *)(iVar1 + 0x6c) = sVar5;
  *(short *)(iVar1 + 0x68) = sVar5;
  *(short *)(iVar1 + 0x6a) = sVar9;
  *(short *)(iVar1 + 0x6e) = sVar8;
  *(int *)(iGp00000444 + 8) = *(int *)(iGp00000444 + 8) + 1;
  *(undefined *)(iVar1 + 0x74) = 0xff;
  *(undefined *)(iVar1 + 0x75) = 0;
  *(undefined *)(iVar1 + 0x76) = 0;
  *(short *)(iVar1 + 0x7c) = sVar4;
  *(short *)(iVar1 + 0x78) = sVar4;
  *(short *)(iVar1 + 0x7a) = sVar9;
  *(short *)(iVar1 + 0x7e) = sVar8;
  iVar1 = *(int *)(iGp00000444 + 8) + 1;
  *(int *)(iGp00000444 + 8) = iVar1;
  return iVar1;
}



/* 80041120 */
/* upstream candidate. loop */


void resident_hud_warning_templates_80041120(void)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iGp00000450 = resident_mem_alloc_80027410(0x10);
  iVar5 = 0;
  do {
    iGp00000454 = resident_mem_alloc_80027410(0x278);
    iVar4 = 0;
    iVar3 = 0;
    *(int *)(iGp00000450 + iVar5 * 4) = iGp00000454;
    do {
      *(undefined *)(iVar3 + iGp00000454 + 0x6b) = 4;
                    /* Possible PsyQ macro: setSprt() */
      *(undefined *)(iVar3 + iGp00000454 + 0x6f) = 100;
      iVar4 = iVar4 + 1;
      *(byte *)(iVar3 + iGp00000454 + 0x6f) = *(byte *)(iVar3 + iGp00000454 + 0x6f) | 2;
      iVar3 = iVar3 + 0x14;
    } while (iVar4 < 0x10);
    iVar4 = 0;
    iVar3 = 0;
    do {
      iVar4 = iVar4 + 1;
      iVar2 = iGp00000454 + iVar3;
                    /* Probable PsyQ macro: setSprt() */
      *(undefined *)(iVar2 + 7) = 100;
      iVar3 = iVar3 + 0x14;
                    /* Probable PsyQ macro: setSprt() + setSemiTrans(sprt, 1) */
      *(undefined *)(iVar2 + 7) = 0x66;
      *(undefined *)(iVar2 + 3) = 4;
      *(undefined *)(iVar2 + 4) = 0;
      *(undefined *)(iVar2 + 5) = 0x83;
      *(undefined *)(iVar2 + 6) = 0;
      *(undefined2 *)(iVar2 + 0xe) = 0x7f98;
    } while (iVar4 < 3);
    iVar4 = 0;
    iVar3 = 0x28;
    *(undefined *)(iGp00000454 + 0xc) = 0xaa;
    *(undefined *)(iGp00000454 + 0xd) = 0;
    *(undefined2 *)(iGp00000454 + 0x10) = 0x31;
    *(undefined2 *)(iGp00000454 + 0x12) = 0xf;
    *(undefined *)(iGp00000454 + 0x20) = 0xcc;
    *(undefined *)(iGp00000454 + 0x21) = 0x10;
    *(undefined2 *)(iGp00000454 + 0x24) = 0xe;
    *(undefined2 *)(iGp00000454 + 0x26) = 0x28;
    do {
      iVar4 = iVar4 + 1;
      *(undefined *)(iGp00000454 + iVar3 + 3) = 3;
                    /* Probable PsyQ macro: setTile() + setSemiTrans(tile, 1) */
      *(undefined *)(iGp00000454 + iVar3 + 7) = 0x62;
      iVar3 = iVar3 + 0x10;
    } while (iVar4 < 3);
    iVar3 = 0;
    *(undefined *)(iGp00000454 + 0x5b) = 1;
    *(undefined *)(iGp00000454 + 99) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000454 + 0x5c) = 0xe1000636;
    puVar1 = (undefined *)(iGp00000454 + 0x1ef);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000454 + 100) = 0xe1000616;
    do {
      *puVar1 = 0x2c;
      iVar3 = iVar3 + 1;
      puVar1[-4] = 9;
      puVar1[-3] = 0x83;
      puVar1[-2] = 0x83;
      puVar1[-1] = 0x83;
      *puVar1 = 0x2e;
      puVar1 = puVar1 + 0x28;
    } while (iVar3 < 2);
    iVar3 = 0;
    *(undefined2 *)(iGp00000454 + 0x1fe) = 0x25;
    *(undefined2 *)(iGp00000454 + 0x226) = 0x36;
    *(undefined *)(iGp00000454 + 0x21d) = 0x57;
    *(undefined *)(iGp00000454 + 0x225) = 0x57;
    *(undefined *)(iGp00000454 + 0x21c) = 0x50;
    *(undefined *)(iGp00000454 + 0x224) = 0x7b;
    *(undefined *)(iGp00000454 + 0x22c) = 0x50;
    *(undefined *)(iGp00000454 + 0x22d) = 0x80;
    *(undefined *)(iGp00000454 + 0x234) = 0x7b;
    *(undefined *)(iGp00000454 + 0x235) = 0x80;
    *(undefined2 *)(iGp00000454 + 0x21e) = 0x7f98;
    puVar1 = (undefined *)(iGp00000454 + 0x23f);
    do {
                    /* Possible PsyQ macro: setTile() */
      *puVar1 = 0x60;
      iVar3 = iVar3 + 1;
      puVar1[-4] = 3;
      puVar1[-3] = 0;
      puVar1[-2] = 0;
      puVar1[-1] = 0;
      *puVar1 = 0x62;
      puVar1 = puVar1 + 0x10;
    } while (iVar3 < 3);
    *(undefined *)(iGp00000454 + 0x26b) = 1;
    *(undefined *)(iGp00000454 + 0x273) = 1;
    iVar5 = iVar5 + 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000454 + 0x26c) = 0xe1000616;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
    *(undefined4 *)(iGp00000454 + 0x274) = 0xe1000616;
  } while (iVar5 < 2);
  resident_radio_hold_reset_80041640();
  resident_subtitle_reset_80041900();
  resident_warning_reset_80042524();
  resident_prompt_reset_800428ec();
  return;
}



/* 800413fc */
/* upstream candidate. Purpose unresolved */


void resident_hud_warnings_800413fc(undefined4 param_1)

{
  resident_hud_warn_begin_800414a4();
  if (((*(uint *)(iGp000002e0 + 4) & 4) != 0) && ((~*puGp000002ec & 0x20000000) != 0)) {
    resident_warning_select_80042544(param_1);
  }
  if ((*(uint *)(iGp000002e0 + 4) & 0x2c00) != 0) {
    resident_prompt_blink_800428f8();
  }
  resident_radio_hold_draw_80041794((int)sGp00000462);
  resident_subtitle_panel_draw_80041adc();
  resident_hud_warn_link_800414d8();
  return;
}



/* 800414a4 */
/* upstream candidate. Purpose unresolved */


void resident_hud_warn_begin_800414a4(void)

{
  *(undefined4 *)(iGp00000450 + 0xc) = 0;
  *(undefined4 *)(iGp00000450 + 8) = 0;
  uGp00000454 = *(undefined4 *)(iGp00000450 + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 800414d8 */
/* upstream candidate. Purpose unresolved */


void resident_hud_warn_link_800414d8(void)

{
  uint *puVar1;
  
  puVar1 = *(uint **)(iGp000002e0 + 0x10);
                    /* Probable PsyQ macro: addPrim(). */
  *puGp00000454 = *puGp00000454 & 0xff000000 | *puVar1 & 0xffffff;
  *puVar1 = *puVar1 & 0xff000000 | (uint)puGp00000454 & 0xffffff;
  if (cGp00000460 != '\0') {
    puGp00000454[5] = puGp00000454[5] & 0xff000000 | (uint)puGp00000454 & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 5) & 0xffffff;
    puGp00000454[10] = puGp00000454[10] & 0xff000000 | (uint)(puGp00000454 + 5) & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 10) & 0xffffff;
    puGp00000454[0x12] = puGp00000454[0x12] & 0xff000000 | (uint)(puGp00000454 + 10) & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 0x12) & 0xffffff;
    puGp00000454[0x16] = puGp00000454[0x16] & 0xff000000 | (uint)(puGp00000454 + 0x12) & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 0x16) & 0xffffff;
    puGp00000454[0xe] = puGp00000454[0xe] & 0xff000000 | (uint)(puGp00000454 + 0x16) & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 0xe) & 0xffffff;
    puGp00000454[0x18] = puGp00000454[0x18] & 0xff000000 | (uint)(puGp00000454 + 0xe) & 0xffffff;
    *puVar1 = *puVar1 & 0xff000000 | (uint)(puGp00000454 + 0x18) & 0xffffff;
  }
  return;
}



/* 80041640 */
/* upstream candidate. Purpose unresolved */


void resident_radio_hold_reset_80041640(void)

{
  uGp00000460 = 0;
  uGp0000045c = 0;
  uGp00000462 = 0;
  return;
}



/* 80041654 */
/* upstream candidate. Purpose unresolved */


void resident_radio_hold_80041654(void)

{
  if (cGp00000460 != '\x02') {
    cGp00000460 = '\x01';
  }
  return;
}



/* 80041670 */
/* upstream candidate. body: return uGp00000460; */


undefined resident_radio_hold_state_80041670(void)

{
  return uGp00000460;
}



/* 8004167c */
/* upstream candidate. Purpose unresolved */


void resident_radio_unhold_8004167c(void)

{
  if (cGp00000460 == '\x02') {
    cGp00000460 = '\x03';
  }
  return;
}



/* 80041698 */
/* upstream candidate. visible returns 0 */


undefined4 resident_radio_hold_update_80041698(void)

{
  if ((*puGp000002ec & 0x20000000) == 0) {
    if (bGp00000460 == 1) {
      if (uGp00000462 == 0) {
        resident_sound_play_8002db4c(0x3e);
      }
      uGp00000462 = uGp00000462 + 0x10;
      if (199 < (short)uGp00000462) {
        bGp00000460 = 2;
        uGp00000462 = 200;
        uGp0000045c = 0;
      }
    }
    else if (((1 < bGp00000460) && (bGp00000460 != 2)) && (bGp00000460 == 3)) {
      if (uGp00000462 == 200) {
        resident_sound_play_8002db4c(0x36);
      }
      uGp00000462 = uGp00000462 - 0x20;
      if ((int)((uint)uGp00000462 << 0x10) < 1) {
        uGp00000462 = 0;
        bGp00000460 = 0;
      }
    }
  }
  return 0;
}



/* 8004169c */
/* unresolved. visible returns 0 */


undefined4 resident_entry_8004169c(void)

{
  uint *in_v0;
  
  if ((*in_v0 & 0x20000000) == 0) {
    if (bGp00000460 == 1) {
      if (uGp00000462 == 0) {
        resident_sound_play_8002db4c(0x3e);
      }
      uGp00000462 = uGp00000462 + 0x10;
      if (199 < (short)uGp00000462) {
        bGp00000460 = 2;
        uGp00000462 = 200;
        uGp0000045c = 0;
      }
    }
    else if (((1 < bGp00000460) && (bGp00000460 != 2)) && (bGp00000460 == 3)) {
      if (uGp00000462 == 200) {
        resident_sound_play_8002db4c(0x36);
      }
      uGp00000462 = uGp00000462 - 0x20;
      if ((int)((uint)uGp00000462 << 0x10) < 1) {
        uGp00000462 = 0;
        bGp00000460 = 0;
      }
    }
  }
  return 0;
}



/* 80041794 */
/* upstream candidate. Purpose unresolved */


void resident_radio_hold_draw_80041794(int param_1)

{
  short sVar1;
  undefined uVar2;
  short sVar3;
  
  *(undefined *)(iGp00000454 + 4) = DAT_800c6d6b;
  *(undefined *)(iGp00000454 + 5) = DAT_800c6d6c;
  uVar2 = DAT_800c6d6d;
  sVar1 = (short)param_1;
  *(short *)(iGp00000454 + 8) = 0x10f - sVar1;
  *(undefined2 *)(iGp00000454 + 10) = 0xe;
  *(undefined *)(iGp00000454 + 6) = uVar2;
  if (param_1 == 0) {
    uVar2 = 0xaa;
  }
  else {
    uVar2 = 0x78;
  }
  *(undefined *)(iGp00000454 + 0xc) = uVar2;
  *(undefined *)(iGp00000454 + 0x18) = DAT_800c6d6b;
  *(undefined *)(iGp00000454 + 0x19) = DAT_800c6d6c;
  uVar2 = DAT_800c6d6d;
  *(short *)(iGp00000454 + 0x1c) = 0x140 - sVar1;
  *(undefined2 *)(iGp00000454 + 0x1e) = 0xe;
  *(undefined *)(iGp00000454 + 0x1a) = uVar2;
  sVar3 = 0;
  if (0xe < param_1) {
    sVar3 = sVar1 + -0xe;
  }
  *(short *)(iGp00000454 + 0x30) = 0x14e - sVar1;
  *(undefined2 *)(iGp00000454 + 0x32) = 0xe;
  *(short *)(iGp00000454 + 0x34) = sVar3;
  *(undefined2 *)(iGp00000454 + 0x36) = 3;
  *(undefined *)(iGp00000454 + 0x2c) = DAT_800c6d68;
  *(undefined *)(iGp00000454 + 0x2d) = DAT_800c6d69;
  *(undefined *)(iGp00000454 + 0x2e) = DAT_800c6d6a;
  *(undefined *)(iGp00000454 + 0x3c) = 0;
  *(undefined *)(iGp00000454 + 0x3d) = 0;
  *(undefined *)(iGp00000454 + 0x3e) = 0;
  *(short *)(iGp00000454 + 0x40) = 0x149 - sVar1;
  *(undefined2 *)(iGp00000454 + 0x42) = 0x11;
  *(short *)(iGp00000454 + 0x44) = sVar3 + 5;
  *(undefined2 *)(iGp00000454 + 0x46) = 0x22;
  *(short *)(iGp00000454 + 0x50) = 0x14e - sVar1;
  *(undefined2 *)(iGp00000454 + 0x52) = 0x33;
  *(short *)(iGp00000454 + 0x54) = sVar3;
  *(undefined2 *)(iGp00000454 + 0x56) = 3;
  *(undefined *)(iGp00000454 + 0x4c) = DAT_800c6d68;
  *(undefined *)(iGp00000454 + 0x4d) = DAT_800c6d69;
  *(undefined *)(iGp00000454 + 0x4e) = DAT_800c6d6a;
  return;
}



/* 80041900 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_subtitle_reset_80041900(void)

{
  DAT_800c7173 = 0xff;
  DAT_800c7174 = 0xff;
  DAT_800c7172 = 0;
  _DAT_800c7170 = 0;
  return;
}



/* 80041920 */
/* reviewed. Sets panel state, atlas index and screen coordinates for the subtitle display. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radio_set_panel_80041920(int param_1,undefined2 param_2,undefined2 param_3)

{
  if (param_1 == 0) {
    resident_radio_close_panel_8004197c(1);
  }
  else if ((uint)DAT_800c7173 != param_1 - 1U) {
    DAT_800c7172 = 1;
    _DAT_800c7170 = 0;
    DAT_800c7173 = (byte)(param_1 - 1U);
    _DAT_800c7178 = param_2;
    _DAT_800c717a = param_3;
  }
  return;
}



/* 8004197c */
/* reviewed. Resets the panel counter and selects animated or immediate closure. */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_radio_close_panel_8004197c(int param_1)

{
  _DAT_800c7170 = 0;
  if (DAT_800c7172 != '\0') {
    if (param_1 == 1) {
      DAT_800c7172 = '\x03';
    }
    else {
      DAT_800c7172 = '\0';
    }
    DAT_800c7173 = 0xff;
  }
  return;
}



/* 800419c0 */
/* upstream candidate. visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_hud_panel_update_800419c0(void)

{
  if ((*puGp000002ec & 0x20000000) != 0) {
    return 0;
  }
  if (DAT_800c7172 == 1) {
    if (_DAT_800c7170 == 0) {
      DAT_800c7176 = 0x2b;
      DAT_800c7177 = 6;
    }
    else if (_DAT_800c7170 == 1) {
      DAT_800c7176 = 0xc;
      DAT_800c7177 = 0x29;
    }
    else if (_DAT_800c7170 == 2) {
      DAT_800c7176 = 0x15;
      DAT_800c7177 = 0x14;
    }
    else if (_DAT_800c7170 == 3) {
      DAT_800c7176 = 0x2b;
      DAT_800c7177 = 0x29;
      DAT_800c7172 = 2;
    }
    _DAT_800c7170 = _DAT_800c7170 + 1;
  }
  else if (DAT_800c7172 < 2) {
    if (DAT_800c7172 == 0) {
      return 0;
    }
  }
  else if ((DAT_800c7172 != 2) && (DAT_800c7172 == 3)) {
    DAT_800c7176 = 0x2b;
    DAT_800c7177 = DAT_800c7177 >> 2;
    if (DAT_800c7177 == 0) {
      DAT_800c7172 = 0;
    }
  }
  return 0;
}



/* 80041adc */
/* upstream candidate. visible returns 0 / invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_subtitle_panel_draw_80041adc(void)

{
  ushort uVar1;
  short sVar2;
  undefined uVar3;
  byte bVar4;
  short sVar5;
  short sVar6;
  undefined2 uVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  short sVar11;
  
  if (DAT_800c7172 != '\0') {
    iVar8 = DAT_800c7176 - 0xb;
    iVar9 = DAT_800c7177 - 5;
    sVar10 = _DAT_800c7178 + (short)((int)(0x2b - (uint)DAT_800c7176) / 2);
    sVar2 = _DAT_800c717a + (short)((int)(0x29 - (uint)DAT_800c7177) / 2);
    sVar11 = sVar2 + 3;
    if (iVar8 < 1) {
      iVar8 = 1;
    }
    if (iVar9 < 1) {
      iVar9 = 1;
    }
    *(undefined *)(iGp00000454 + 0x214) = DAT_800c6d6b;
    *(undefined *)(iGp00000454 + 0x215) = DAT_800c6d6c;
    uVar3 = DAT_800c6d6d;
    *(short *)(iGp00000454 + 0x218) = sVar10;
    *(short *)(iGp00000454 + 0x21a) = sVar2;
    *(undefined *)(iGp00000454 + 0x216) = uVar3;
    bVar4 = DAT_800c7176;
    *(short *)(iGp00000454 + 0x222) = sVar2;
    *(short *)(iGp00000454 + 0x228) = sVar10;
    *(ushort *)(iGp00000454 + 0x220) = sVar10 + (ushort)bVar4;
    *(ushort *)(iGp00000454 + 0x22a) = sVar2 + (ushort)DAT_800c7177;
    *(ushort *)(iGp00000454 + 0x230) = sVar10 + (ushort)DAT_800c7176;
    sVar6 = (short)iVar8 + sVar10 + 5;
    *(ushort *)(iGp00000454 + 0x232) = sVar2 + (ushort)DAT_800c7177;
    sVar5 = (short)iVar9 + sVar2 + 2;
    uVar1 = (ushort)DAT_800c7173;
    *(short *)(iGp00000454 + 0x1f0) = sVar10 + 6;
    *(short *)(iGp00000454 + 0x1f2) = sVar11;
    *(short *)(iGp00000454 + 0x1f8) = sVar6;
    *(short *)(iGp00000454 + 0x1fa) = sVar11;
    *(short *)(iGp00000454 + 0x200) = sVar10 + 6;
    *(short *)(iGp00000454 + 0x202) = sVar5;
    *(short *)(iGp00000454 + 0x208) = sVar6;
    *(short *)(iGp00000454 + 0x20a) = sVar5;
    *(ushort *)(iGp00000454 + 0x1f6) = uVar1 * 0x40 + 0x3216;
    *(char *)(iGp00000454 + 500) = (char)((DAT_800c7173 & 7) << 5);
    *(byte *)(iGp00000454 + 0x1f5) = (DAT_800c7173 >> 3) * '$' + -0x80;
    *(byte *)(iGp00000454 + 0x1fc) = DAT_800c7173 * ' ' + '\x1f';
    *(byte *)(iGp00000454 + 0x1fd) = (DAT_800c7173 >> 3) * '$' + -0x80;
    *(char *)(iGp00000454 + 0x204) = (char)((DAT_800c7173 & 7) << 5);
    uVar7 = (undefined2)(iVar8 + -2);
    *(byte *)(iGp00000454 + 0x205) = (DAT_800c7173 >> 3) * '$' + -0x5d;
    *(byte *)(iGp00000454 + 0x20c) = DAT_800c7173 * ' ' + '\x1f';
    *(byte *)(iGp00000454 + 0x20d) = (DAT_800c7173 >> 3) * '$' + -0x5d;
    if ((iVar8 + -2) * 0x10000 < 1) {
      uVar7 = 1;
    }
    sVar5 = (short)(iVar9 + -3);
    if ((iVar9 + -3) * 0x10000 < 1) {
      sVar5 = 1;
    }
    sVar10 = sVar10 + 7;
    *(short *)(iGp00000454 + 0x240) = sVar10;
    *(short *)(iGp00000454 + 0x242) = sVar2 + 4;
    *(undefined2 *)(iGp00000454 + 0x244) = uVar7;
    *(short *)(iGp00000454 + 0x246) = sVar5;
    *(short *)(iGp00000454 + 0x250) = sVar10;
    iVar9 = (int)sVar5;
    iVar8 = *(int *)(iGp000002e0 + 0xc) << 2;
    if (iVar9 == 0) {
      trap(0x1c00);
    }
    if ((iVar9 == -1) && (iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    *(undefined2 *)(iGp00000454 + 0x254) = uVar7;
    *(undefined2 *)(iGp00000454 + 0x256) = 1;
    *(short *)(iGp00000454 + 0x252) = sVar11 + (short)(iVar8 % iVar9);
    *(short *)(iGp00000454 + 0x260) = sVar10;
    iVar8 = *(int *)(iGp000002e0 + 0xc) * 5;
    if (iVar9 == 0) {
      trap(0x1c00);
    }
    if ((iVar9 == -1) && (iVar8 == -0x80000000)) {
      trap(0x1800);
    }
    *(undefined2 *)(iGp00000454 + 0x266) = 1;
    *(undefined2 *)(iGp00000454 + 0x264) = uVar7;
    *(short *)(iGp00000454 + 0x262) = sVar11 + (short)(iVar8 % iVar9);
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x210) =
         *(uint *)(iGp00000454 + 0x210) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x210U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x1e8) =
         *(uint *)(iGp00000454 + 0x1e8) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x1e8U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x248) =
         *(uint *)(iGp00000454 + 0x248) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x248U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 600) =
         *(uint *)(iGp00000454 + 600) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 600U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x268) =
         *(uint *)(iGp00000454 + 0x268) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x268U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x238) =
         *(uint *)(iGp00000454 + 0x238) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x238U & 0xffffff;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000454 + 0x270) =
         *(uint *)(iGp00000454 + 0x270) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000454 + 0x270U & 0xffffff;
    return 0;
  }
  return 0;
}



/* 80041f88 */
/* upstream candidate. Purpose unresolved */


char resident_alert_blink_80041f88(char *param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined uVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint *puVar13;
  uint *puVar14;
  
  puVar14 = *(uint **)(iGp000002e0 + 0x10);
  if (*param_1 == '\0') {
    return '\0';
  }
  if (param_1[1] == -1) {
    return '\0';
  }
  iVar9 = (uint)(byte)param_1[1] * 0x10;
  if ((~*puGp000002ec & 0x20000000) != 0) {
    if ((*(short *)(param_1 + 2) == *(short *)(&DAT_800b1262 + iVar9)) &&
       (iVar8 = resident_message_shown_8004c858(), iVar8 == 0xff)) {
      resident_sound_play_8002db4c((int)*(short *)(&DAT_800b1260 + iVar9));
    }
    sVar7 = *(short *)(param_1 + 2);
    *(short *)(param_1 + 2) = sVar7 + 1;
    if (*(short *)(&DAT_800b1256 + iVar9) <= (short)(sVar7 + 1)) {
      *param_1 = '\0';
    }
  }
  bVar1 = (&DAT_800b1254)[iVar9];
  if ((bVar1 & 0xf) == 1) {
    uVar5 = *(ushort *)(param_1 + 2) & 6;
joined_r0x800420a4:
    if (uVar5 == 0) goto LAB_80042504;
  }
  else if ((bVar1 & 0xf) == 2) {
    uVar5 = *(ushort *)(param_1 + 2) & 2;
    goto joined_r0x800420a4;
  }
  bVar2 = (&DAT_800b125c)[iVar9];
  puVar10 = (uint *)(iGp00000454 + *(int *)(iGp00000450 + 8) * 0x14 + 0x68);
  *(undefined *)(puVar10 + 1) = 0x50;
  *(undefined *)((int)puVar10 + 5) = 0x50;
  *(undefined *)((int)puVar10 + 6) = 0x50;
  *(undefined2 *)((int)puVar10 + 0xe) = 0x7f9b;
  iVar8 = (uint)bVar2 * 4;
  *(ushort *)(puVar10 + 2) =
       *(short *)(&DAT_800b1258 + iVar9) + (ushort)(byte)(&DAT_800b125d)[iVar9];
  *(short *)((int)puVar10 + 10) = *(short *)(&DAT_800b125a + iVar9) + 2;
  *(undefined *)(puVar10 + 3) = (&DAT_800b1424)[iVar8];
  *(undefined *)((int)puVar10 + 0xd) = (&DAT_800b1425)[iVar8];
  *(ushort *)(puVar10 + 4) = (ushort)(byte)(&DAT_800b1426)[iVar8];
  *(ushort *)((int)puVar10 + 0x12) = (ushort)(byte)(&DAT_800b1427)[iVar8];
  *puVar10 = *puVar10 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  puVar11 = puVar10;
  if ((byte)(&DAT_800b125e)[iVar9] != 0xff) {
    puVar11 = puVar10 + 5;
    iVar8 = (uint)(byte)(&DAT_800b125e)[iVar9] * 4;
    *(undefined *)(puVar10 + 6) = 0x50;
    *(undefined *)((int)puVar10 + 0x19) = 0x50;
    *(undefined *)((int)puVar10 + 0x1a) = 0x50;
    *(undefined2 *)((int)puVar10 + 0x22) = 0x7f9b;
    *(ushort *)(puVar10 + 7) =
         *(short *)(&DAT_800b1258 + iVar9) + (ushort)(byte)(&DAT_800b125f)[iVar9];
    *(short *)((int)puVar10 + 0x1e) = *(short *)(&DAT_800b125a + iVar9) + 2;
    *(undefined *)(puVar10 + 8) = (&DAT_800b1424)[iVar8];
    *(undefined *)((int)puVar10 + 0x21) = (&DAT_800b1425)[iVar8];
    *(ushort *)(puVar10 + 9) = (ushort)(byte)(&DAT_800b1426)[iVar8];
    *(ushort *)((int)puVar10 + 0x26) = (ushort)(byte)(&DAT_800b1427)[iVar8];
    *puVar11 = *puVar11 & 0xff000000 | *puVar14 & 0xffffff;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  }
  puVar10 = puVar11;
  if ((bVar1 & 0xf0) != 0) {
    cVar3 = (&DAT_800b1255)[iVar9];
    puVar10 = puVar11 + 5;
    if (cVar3 == '\0') {
      *(undefined *)(puVar11 + 6) = 0x80;
      *(undefined *)((int)puVar11 + 0x19) = 0;
      *(undefined *)((int)puVar11 + 0x1a) = 0;
    }
    else if (cVar3 == '\x01') {
      *(undefined *)(puVar11 + 6) = 0x80;
      *(undefined *)((int)puVar11 + 0x19) = 0x40;
      *(undefined *)((int)puVar11 + 0x1a) = 0;
    }
    else if (cVar3 == '\x02') {
      *(undefined *)(puVar11 + 6) = 0;
      *(undefined *)((int)puVar11 + 0x19) = 0;
      *(undefined *)((int)puVar11 + 0x1a) = 0x80;
    }
    else {
      *(undefined *)(puVar11 + 6) = 0xff;
      *(undefined *)((int)puVar11 + 0x19) = 0xff;
      *(undefined *)((int)puVar11 + 0x1a) = 0xff;
    }
    *(undefined2 *)((int)puVar11 + 0x22) = 0x7f9b;
    *(short *)(puVar11 + 7) = *(short *)(&DAT_800b1258 + iVar9) + 0x1c;
    if ((bVar1 & 0xf0) == 0x10) {
      sVar7 = *(short *)(&DAT_800b125a + iVar9) + -10;
    }
    else {
      sVar7 = *(short *)(&DAT_800b125a + iVar9) + 10;
    }
    *(short *)((int)puVar11 + 0x1e) = sVar7;
    *(undefined *)(puVar11 + 8) = 0x1c;
    *(undefined2 *)(puVar11 + 9) = 0x4a;
    *(undefined *)((int)puVar11 + 0x21) = 0;
    *(undefined2 *)((int)puVar11 + 0x26) = 9;
    *puVar10 = *puVar10 & 0xff000000 | *puVar14 & 0xffffff;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar10 & 0xffffff;
    *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  }
  puVar12 = (uint *)(iGp00000454 + *(int *)(iGp00000450 + 0xc) * 8 + 0x1a8);
  puVar12[1] = 0xe1000636;
  *(undefined *)((int)puVar12 + 3) = 1;
  *puVar12 = *puVar12 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar12 & 0xffffff;
  *(int *)(iGp00000450 + 0xc) = *(int *)(iGp00000450 + 0xc) + 1;
  cVar3 = (&DAT_800b1255)[iVar9];
  puVar11 = puVar10 + 5;
  if (cVar3 == '\0') {
    *(undefined *)(puVar10 + 6) = 0x80;
    *(undefined *)((int)puVar10 + 0x19) = 0;
    *(undefined *)((int)puVar10 + 0x1a) = 0;
  }
  else if (cVar3 == '\x01') {
    *(undefined *)(puVar10 + 6) = 0x80;
    *(undefined *)((int)puVar10 + 0x19) = 0x40;
    *(undefined *)((int)puVar10 + 0x1a) = 0;
  }
  else {
    uVar6 = 0xff;
    if (cVar3 == '\x02') {
      uVar6 = 0x80;
      *(undefined *)(puVar10 + 6) = 0;
      *(undefined *)((int)puVar10 + 0x19) = 0;
    }
    else {
      *(undefined *)(puVar10 + 6) = 0xff;
      *(undefined *)((int)puVar10 + 0x19) = 0xff;
    }
    *(undefined *)((int)puVar10 + 0x1a) = uVar6;
  }
  puVar13 = puVar12 + 2;
  *(undefined2 *)((int)puVar10 + 0x22) = 0x7f9b;
  *(undefined2 *)(puVar10 + 7) = *(undefined2 *)(&DAT_800b1258 + iVar9);
  uVar4 = *(undefined2 *)(&DAT_800b125a + iVar9);
  *(undefined *)(puVar10 + 8) = 0;
  *(undefined *)((int)puVar10 + 0x21) = 10;
  *(undefined2 *)(puVar10 + 9) = 0x84;
  *(undefined2 *)((int)puVar10 + 0x26) = 9;
  *(undefined2 *)((int)puVar10 + 0x1e) = uVar4;
  *puVar11 = *puVar11 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar11 & 0xffffff;
  *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  *(undefined *)((int)puVar12 + 0xb) = 1;
  puVar12[3] = 0xe1000616;
  *puVar13 = *puVar13 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *(int *)(iGp00000450 + 0xc) = *(int *)(iGp00000450 + 0xc) + 1;
LAB_80042504:
  return *param_1;
}



/* 80041f8c */
/* unresolved. Purpose unresolved */


char resident_entry_80041f8c(char *param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined uVar6;
  short sVar7;
  int in_v0;
  int iVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint *puVar13;
  uint *puVar14;
  
  puVar14 = *(uint **)(in_v0 + 0x10);
  if (*param_1 == '\0') {
    return '\0';
  }
  if (param_1[1] == -1) {
    return '\0';
  }
  iVar9 = (uint)(byte)param_1[1] * 0x10;
  if ((~*puGp000002ec & 0x20000000) != 0) {
    if ((*(short *)(param_1 + 2) == *(short *)(&DAT_800b1262 + iVar9)) &&
       (iVar8 = resident_message_shown_8004c858(), iVar8 == 0xff)) {
      resident_sound_play_8002db4c((int)*(short *)(&DAT_800b1260 + iVar9));
    }
    sVar7 = *(short *)(param_1 + 2);
    *(short *)(param_1 + 2) = sVar7 + 1;
    if (*(short *)(&DAT_800b1256 + iVar9) <= (short)(sVar7 + 1)) {
      *param_1 = '\0';
    }
  }
  bVar1 = (&DAT_800b1254)[iVar9];
  if ((bVar1 & 0xf) == 1) {
    uVar5 = *(ushort *)(param_1 + 2) & 6;
joined_r0x800420a4:
    if (uVar5 == 0) goto LAB_80042504;
  }
  else if ((bVar1 & 0xf) == 2) {
    uVar5 = *(ushort *)(param_1 + 2) & 2;
    goto joined_r0x800420a4;
  }
  bVar2 = (&DAT_800b125c)[iVar9];
  puVar10 = (uint *)(iGp00000454 + *(int *)(iGp00000450 + 8) * 0x14 + 0x68);
  *(undefined *)(puVar10 + 1) = 0x50;
                    /* Possible PsyQ macro: setLineG2() */
  *(undefined *)((int)puVar10 + 5) = 0x50;
  *(undefined *)((int)puVar10 + 6) = 0x50;
  *(undefined2 *)((int)puVar10 + 0xe) = 0x7f9b;
  iVar8 = (uint)bVar2 * 4;
  *(ushort *)(puVar10 + 2) =
       *(short *)(&DAT_800b1258 + iVar9) + (ushort)(byte)(&DAT_800b125d)[iVar9];
  *(short *)((int)puVar10 + 10) = *(short *)(&DAT_800b125a + iVar9) + 2;
  *(undefined *)(puVar10 + 3) = (&DAT_800b1424)[iVar8];
  *(undefined *)((int)puVar10 + 0xd) = (&DAT_800b1425)[iVar8];
  *(ushort *)(puVar10 + 4) = (ushort)(byte)(&DAT_800b1426)[iVar8];
  *(ushort *)((int)puVar10 + 0x12) = (ushort)(byte)(&DAT_800b1427)[iVar8];
  *puVar10 = *puVar10 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar10 & 0xffffff;
  *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  puVar11 = puVar10;
  if ((byte)(&DAT_800b125e)[iVar9] != 0xff) {
    puVar11 = puVar10 + 5;
    iVar8 = (uint)(byte)(&DAT_800b125e)[iVar9] * 4;
    *(undefined *)(puVar10 + 6) = 0x50;
                    /* Possible PsyQ macro: setLineG2() */
    *(undefined *)((int)puVar10 + 0x19) = 0x50;
    *(undefined *)((int)puVar10 + 0x1a) = 0x50;
    *(undefined2 *)((int)puVar10 + 0x22) = 0x7f9b;
    *(ushort *)(puVar10 + 7) =
         *(short *)(&DAT_800b1258 + iVar9) + (ushort)(byte)(&DAT_800b125f)[iVar9];
    *(short *)((int)puVar10 + 0x1e) = *(short *)(&DAT_800b125a + iVar9) + 2;
    *(undefined *)(puVar10 + 8) = (&DAT_800b1424)[iVar8];
    *(undefined *)((int)puVar10 + 0x21) = (&DAT_800b1425)[iVar8];
    *(ushort *)(puVar10 + 9) = (ushort)(byte)(&DAT_800b1426)[iVar8];
    *(ushort *)((int)puVar10 + 0x26) = (ushort)(byte)(&DAT_800b1427)[iVar8];
    *puVar11 = *puVar11 & 0xff000000 | *puVar14 & 0xffffff;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar11 & 0xffffff;
    *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  }
  puVar10 = puVar11;
  if ((bVar1 & 0xf0) != 0) {
    cVar3 = (&DAT_800b1255)[iVar9];
    puVar10 = puVar11 + 5;
    if (cVar3 == '\0') {
      *(undefined *)(puVar11 + 6) = 0x80;
      *(undefined *)((int)puVar11 + 0x19) = 0;
      *(undefined *)((int)puVar11 + 0x1a) = 0;
    }
    else if (cVar3 == '\x01') {
      *(undefined *)(puVar11 + 6) = 0x80;
                    /* Possible PsyQ macro: setLineF2() */
      *(undefined *)((int)puVar11 + 0x19) = 0x40;
      *(undefined *)((int)puVar11 + 0x1a) = 0;
    }
    else if (cVar3 == '\x02') {
      *(undefined *)(puVar11 + 6) = 0;
      *(undefined *)((int)puVar11 + 0x19) = 0;
      *(undefined *)((int)puVar11 + 0x1a) = 0x80;
    }
    else {
      *(undefined *)(puVar11 + 6) = 0xff;
      *(undefined *)((int)puVar11 + 0x19) = 0xff;
      *(undefined *)((int)puVar11 + 0x1a) = 0xff;
    }
    *(undefined2 *)((int)puVar11 + 0x22) = 0x7f9b;
    *(short *)(puVar11 + 7) = *(short *)(&DAT_800b1258 + iVar9) + 0x1c;
    if ((bVar1 & 0xf0) == 0x10) {
      sVar7 = *(short *)(&DAT_800b125a + iVar9) + -10;
    }
    else {
      sVar7 = *(short *)(&DAT_800b125a + iVar9) + 10;
    }
    *(short *)((int)puVar11 + 0x1e) = sVar7;
    *(undefined *)(puVar11 + 8) = 0x1c;
    *(undefined2 *)(puVar11 + 9) = 0x4a;
    *(undefined *)((int)puVar11 + 0x21) = 0;
    *(undefined2 *)((int)puVar11 + 0x26) = 9;
                    /* Probable PsyQ macro: addPrim(). */
    *puVar10 = *puVar10 & 0xff000000 | *puVar14 & 0xffffff;
    *puVar14 = *puVar14 & 0xff000000 | (uint)puVar10 & 0xffffff;
    *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  }
  puVar12 = (uint *)(iGp00000454 + *(int *)(iGp00000450 + 0xc) * 8 + 0x1a8);
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar12[1] = 0xe1000636;
  *(undefined *)((int)puVar12 + 3) = 1;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar12 = *puVar12 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar12 & 0xffffff;
  *(int *)(iGp00000450 + 0xc) = *(int *)(iGp00000450 + 0xc) + 1;
  cVar3 = (&DAT_800b1255)[iVar9];
  puVar11 = puVar10 + 5;
  if (cVar3 == '\0') {
    *(undefined *)(puVar10 + 6) = 0x80;
    *(undefined *)((int)puVar10 + 0x19) = 0;
    *(undefined *)((int)puVar10 + 0x1a) = 0;
  }
  else if (cVar3 == '\x01') {
    *(undefined *)(puVar10 + 6) = 0x80;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)((int)puVar10 + 0x19) = 0x40;
    *(undefined *)((int)puVar10 + 0x1a) = 0;
  }
  else {
    uVar6 = 0xff;
    if (cVar3 == '\x02') {
      uVar6 = 0x80;
      *(undefined *)(puVar10 + 6) = 0;
      *(undefined *)((int)puVar10 + 0x19) = 0;
    }
    else {
      *(undefined *)(puVar10 + 6) = 0xff;
      *(undefined *)((int)puVar10 + 0x19) = 0xff;
    }
    *(undefined *)((int)puVar10 + 0x1a) = uVar6;
  }
  puVar13 = puVar12 + 2;
  *(undefined2 *)((int)puVar10 + 0x22) = 0x7f9b;
  *(undefined2 *)(puVar10 + 7) = *(undefined2 *)(&DAT_800b1258 + iVar9);
  uVar4 = *(undefined2 *)(&DAT_800b125a + iVar9);
  *(undefined *)(puVar10 + 8) = 0;
  *(undefined *)((int)puVar10 + 0x21) = 10;
  *(undefined2 *)(puVar10 + 9) = 0x84;
  *(undefined2 *)((int)puVar10 + 0x26) = 9;
  *(undefined2 *)((int)puVar10 + 0x1e) = uVar4;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar11 = *puVar11 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar11 & 0xffffff;
  *(int *)(iGp00000450 + 8) = *(int *)(iGp00000450 + 8) + 1;
  *(undefined *)((int)puVar12 + 0xb) = 1;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  puVar12[3] = 0xe1000616;
                    /* Probable PsyQ macro: addPrim(). */
  *puVar13 = *puVar13 & 0xff000000 | *puVar14 & 0xffffff;
  *puVar14 = *puVar14 & 0xff000000 | (uint)puVar13 & 0xffffff;
  *(int *)(iGp00000450 + 0xc) = *(int *)(iGp00000450 + 0xc) + 1;
LAB_80042504:
  return *param_1;
}



/* 80042524 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_warning_reset_80042524(void)

{
  _DAT_800c7180 = 0xffffffff;
  _DAT_800c7184 = 0;
  DAT_800c7188 = 0;
  DAT_800c718c = 0;
  return;
}



/* 80042544 */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_warning_select_80042544(uint *param_1)

{
  short sVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = *piGp000002e8;
  bVar3 = false;
  if ((_DAT_800c6ecc & 2) == 0) {
    uVar5 = 2;
    if ((_DAT_800c6ecc & 1) == 0) {
      bVar2 = bVar3;
      if ((*param_1 & 7) != 0) {
        resident_warning_raise_8004287c(0);
        if ((*param_1 & 2) != 0) {
          resident_radio_call_80048c0c(1,0x3c,0);
        }
        if ((*param_1 & 4) != 0) {
          resident_radio_call_80048c0c(2,0x3c,0);
          bVar2 = false;
        }
        goto LAB_80042794;
      }
      iVar4 = resident_ai_out_of_area_800476f0(0);
      if ((((iVar4 != 1) || (sVar1 = *(short *)(puGp000002ec + 0xe3), sVar1 == 0x20)) ||
          (sVar1 == 0x2f)) || (uVar5 = 3, sVar1 == 0x35)) {
        uVar5 = 4;
        if ((*(int *)(iGp0000033c + 8) <= *(int *)(iVar6 + 0xc)) &&
           (uVar5 = 5, (*param_1 & 0x18) == 0)) {
          if (((int)param_1[0xc] < -*(int *)(iGp0000033c + 0xc)) ||
             (((*(short *)(puGp000002ec + 0xe3) == 0x2a || (*(short *)(puGp000002ec + 0xe3) == 0x3a)
               ) && (*(int *)(iGp0000033c + 0xc) < *(int *)(iVar6 + 0xc))))) {
            bGp0000044c = bGp0000044c + 1;
            bVar3 = true;
            bVar2 = bVar3;
            if (bGp0000044c < 0x1e) goto LAB_80042794;
            uVar5 = 6;
          }
          else if ((param_1[7] != 0) || (uVar5 = 7, (puGp000002ec[0x4b] & 0x1000) == 0)) {
            uVar5 = 8;
            if ((*puGp00000340 & 8) == 0) {
              if ((int)puGp000002ec[0x4a] < 0) {
                uVar5 = 9;
                if ((puGp000002ec[0x4b] & 0x80000000) != 0) {
                  resident_sound_play_8002db4c(0x37);
                  uVar5 = 9;
                }
              }
              else {
                if ((((*puGp00000340 & 0x10) == 0) ||
                    (bVar2 = false, *(short *)(puGp000002ec + 0xe3) != 3)) ||
                   (bVar2 = false, *(int *)(iGp000002e0 + 8) != 0)) goto LAB_80042794;
                uVar5 = 10;
              }
            }
          }
        }
      }
    }
  }
  else {
    uVar5 = 1;
  }
  resident_warning_raise_8004287c(uVar5);
  bVar2 = bVar3;
LAB_80042794:
  if (!bVar2) {
    bGp0000044c = 0;
  }
  if (param_1[7] == 0) {
    *puGp00000340 = *puGp00000340 | 0x20;
  }
  else {
    *puGp00000340 = *puGp00000340 & 0xffffffdf;
  }
  if (_DAT_800c7180 != -1) {
    iVar6 = resident_alert_blink_80041f88(&DAT_800c7188);
    iVar4 = resident_alert_blink_80041f88(&DAT_800c718c);
    if ((~*puGp000002ec & 0x20000000) != 0) {
      _DAT_800c7184 = _DAT_800c7184 + -1;
    }
    if (((iVar6 == 0) && (iVar4 == 0)) && (_DAT_800c7184 == 0)) {
      _DAT_800c7180 = -1;
    }
  }
  return;
}



/* 8004287c */
/* upstream candidate. Purpose unresolved */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_warning_raise_8004287c(int param_1)

{
  int iVar1;
  
  if ((_DAT_800c7180 == -1) || (param_1 < _DAT_800c7180)) {
    iVar1 = param_1 * 4;
    _DAT_800c7184 = (int)*(short *)(&DAT_800b149c + iVar1);
    DAT_800c7188 = 1;
    DAT_800c7189 = (&DAT_800b149e)[iVar1];
    _DAT_800c718a = 0;
    DAT_800c718c = 1;
    DAT_800c718d = (&DAT_800b149f)[iVar1];
    _DAT_800c718e = 0;
    _DAT_800c7180 = param_1;
  }
  return;
}



/* 800428ec */
/* upstream candidate. body: uGp00000464 = 0; return; */


void resident_prompt_reset_800428ec(void)

{
  uGp00000464 = 0;
  return;
}



/* 800428f8 */
/* upstream candidate. body: FUN_80041f88(&gp0x00000464); return; */


void resident_prompt_blink_800428f8(void)

{
  resident_alert_blink_80041f88(&gp0x00000464);
  return;
}



/* 8004291c */
/* upstream candidate. Purpose unresolved */


void resident_hud_message_8004291c(char param_1)

{
  uGp00000464 = 1;
  cGp00000465 = param_1 + '\f';
  uGp00000466 = 0;
  return;
}



/* 80042938 */
/* upstream candidate. loop */


void resident_hud_ladder_templates_80042938(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iGp0000046c = resident_mem_alloc_80027410(0x14);
  iVar3 = 0;
  do {
    iGp00000470 = resident_mem_alloc_80027410(0x1450);
    iVar2 = 0;
    iVar1 = 0;
    *(int *)(iGp0000046c + iVar3 * 4) = iGp00000470;
    do {
      *(undefined *)(iVar1 + iGp00000470 + 3) = 5;
                    /* Probable PsyQ macro: setLineF3() */
      *(undefined *)(iVar1 + iGp00000470 + 7) = 0x48;
      *(undefined *)(iVar1 + iGp00000470 + 4) = 0;
      *(undefined4 *)(iVar1 + iGp00000470 + 0x14) = 0x55555555;
      *(undefined *)(iVar1 + iGp00000470 + 5) = 0xff;
      *(undefined *)(iVar1 + iGp00000470 + 6) = 0;
      iVar2 = iVar2 + 1;
      *(byte *)(iVar1 + iGp00000470 + 7) = *(byte *)(iVar1 + iGp00000470 + 7) | 2;
      iVar1 = iVar1 + 0x18;
    } while (iVar2 < 0x80);
    iVar1 = 0;
    do {
      iVar2 = iVar1 * 0x10;
      *(undefined *)(iVar2 + iGp00000470 + 0xc03) = 3;
                    /* Possible PsyQ macro: setLineF2() */
      *(undefined *)(iVar2 + iGp00000470 + 0xc07) = 0x40;
      iVar1 = iVar1 + 1;
      *(byte *)(iVar2 + iGp00000470 + 0xc07) = *(byte *)(iVar2 + iGp00000470 + 0xc07) | 2;
    } while (iVar1 < 0x80);
    iVar2 = 0;
    iVar1 = 0;
    do {
      *(undefined *)(iVar1 + iGp00000470 + 0x1403) = 4;
                    /* Possible PsyQ macro: setPolyF3() */
      *(undefined *)(iVar1 + iGp00000470 + 0x1407) = 0x20;
      *(undefined *)(iVar1 + iGp00000470 + 0x1404) = 0;
      *(undefined *)(iVar1 + iGp00000470 + 0x1405) = 0xff;
      *(undefined *)(iVar1 + iGp00000470 + 0x1406) = 0;
      iVar2 = iVar2 + 1;
      *(byte *)(iVar1 + iGp00000470 + 0x1407) = *(byte *)(iVar1 + iGp00000470 + 0x1407) | 2;
      iVar1 = iVar1 + 0x14;
    } while (iVar2 < 4);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 2);
  return;
}



/* 80042b20 */
/* upstream candidate. Purpose unresolved */


void resident_landing_guidance_80042b20(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = iGp00000334 * 4;
  resident_landing_draw_begin_80042bf4();
  uVar3 = resident_player_mode_8006cb30();
  if ((uVar3 & 0x240) == 0) {
    bVar1 = (&DAT_800b1fc4)[iVar2];
    if (bVar1 < 2) {
      resident_landing_prompts_runway_80042d98(param_1);
    }
    else if ((byte)(bVar1 - 2) < 2) {
      resident_landing_prompts_carrier_8004357c(param_1);
    }
    else if ((byte)(bVar1 - 5) < 2) {
      resident_landing_draw_none_80043bf0(param_1);
    }
    else if (bVar1 == 4) {
      resident_landing_draw_attitude_80043bf8(param_1);
    }
  }
  resident_landing_draw_link_80042c2c();
  return;
}



/* 80042bf4 */
/* upstream candidate. Purpose unresolved */


void resident_landing_draw_begin_80042bf4(void)

{
  *(undefined4 *)(iGp0000046c + 0x10) = 0;
  *(undefined4 *)(iGp0000046c + 0xc) = 0;
  *(undefined4 *)(iGp0000046c + 8) = 0;
  uGp00000470 = *(undefined4 *)(iGp0000046c + *(int *)(iGp000002ec + 4) * 4);
  return;
}



/* 80042c2c */
/* upstream candidate. loop */


void resident_landing_draw_link_80042c2c(void)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  
  puVar4 = *(uint **)(iGp000002e0 + 0x10);
  iVar3 = 0;
  puVar1 = puGp00000470;
  if (0 < *(int *)(iGp0000046c + 8)) {
    do {
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      *puVar1 = *puVar1 & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | (uint)puVar1 & 0xffffff;
      puVar1 = puVar1 + 6;
    } while (iVar3 < *(int *)(iGp0000046c + 8));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp0000046c + 0xc)) {
    iVar5 = 0xc00;
    puVar1 = puGp00000470;
    do {
      uVar2 = (int)puGp00000470 + iVar5;
      iVar5 = iVar5 + 0x10;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar1[0x300] = puVar1[0x300] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar2 & 0xffffff;
      puVar1 = puVar1 + 4;
    } while (iVar3 < *(int *)(iGp0000046c + 0xc));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp0000046c + 0x10)) {
    iVar5 = 0x1400;
    puVar1 = puGp00000470;
    do {
      uVar2 = (int)puGp00000470 + iVar5;
      iVar5 = iVar5 + 0x14;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar1[0x500] = puVar1[0x500] & 0xff000000 | *puVar4 & 0xffffff;
      *puVar4 = *puVar4 & 0xff000000 | uVar2 & 0xffffff;
      puVar1 = puVar1 + 5;
    } while (iVar3 < *(int *)(iGp0000046c + 0x10));
  }
  return;
}



/* 80042d98 */
/* upstream candidate. loop / invokes ApplyMatrixLV, RotTransPers, SetMulMatrix, SetTransMatrix, rcos, rsin */


void resident_landing_prompts_runway_80042d98(int param_1)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  short sVar6;
  uint in_t3;
  uint uVar7;
  uint in_t4;
  uint uVar8;
  int iVar9;
  short *psVar10;
  short *psVar11;
  short sVar12;
  int *piVar13;
  MATRIX MStack_98;
  SVECTOR SStack_78;
  long alStack_70 [4];
  VECTOR VStack_60;
  VECTOR VStack_50;
  undefined auStack_40 [4];
  undefined auStack_3c [4];
  long lStack_38;
  int iStack_34;
  int iStack_30;
  
  piVar13 = *(int **)(param_1 + 0x38);
  iStack_30 = *piGp000002e8;
  VStack_60.vx = *piVar13 - *(int *)(*(int *)(iGp000002e0 + 0x28) + 4) >> 0xc;
  VStack_60.vy = piVar13[1] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 8) >> 0xc;
  VStack_60.vz = piVar13[2] - *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc) >> 0xc;
  if (*(short *)(iGp000002ec + 0x38c) == 0x19) {
    iVar2 = rsin((int)*(short *)((int)piVar13 + 0x12));
    VStack_60.vx = VStack_60.vx + (iVar2 >> 3);
    iVar2 = rcos((int)*(short *)((int)piVar13 + 0x12));
    iVar2 = iVar2 >> 3;
  }
  else {
    iVar2 = rsin((int)*(short *)((int)piVar13 + 0x12));
    VStack_60.vx = VStack_60.vx + (iVar2 >> 8);
    iVar2 = rcos((int)*(short *)((int)piVar13 + 0x12));
    iVar2 = iVar2 >> 8;
  }
  VStack_60.vz = VStack_60.vz + iVar2;
  iVar2 = 0;
  sVar12 = 0;
  ApplyMatrixLV((MATRIX *)(iGp000002e0 + 0x4c),&VStack_60,&VStack_50);
  MStack_98.t[0] = VStack_50.vx;
  MStack_98.t[1] = VStack_50.vy;
  MStack_98.t[2] = VStack_50.vz;
  resident_rot_matrix_yxz_80030778(piVar13 + 4,&MStack_98);
  SetMulMatrix((MATRIX *)(iGp000002e0 + 0x4c),&MStack_98);
  SetTransMatrix(&MStack_98);
  do {
    iVar9 = 0;
    psVar10 = &DAT_800b14c8;
    psVar11 = &DAT_800b14d8;
    do {
      SStack_78.vx = *psVar10;
      SStack_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      SStack_78.vz = (&DAT_800b14e0)[iVar9] + sVar12;
      RotTransPers(&SStack_78,alStack_70 + iVar9,&lStack_38,&iStack_34);
      psVar11 = psVar11 + 1;
      if (iStack_34 < 0) goto LAB_80042fac;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 3);
    resident_landing_draw_chevron_80043e0c(alStack_70[0],alStack_70[1],alStack_70[2],iVar2);
LAB_80042fac:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  iVar2 = 0;
  sVar12 = 0;
  do {
    iVar9 = 0;
    psVar10 = &DAT_800b14d0;
    psVar11 = &DAT_800b14d8;
    do {
      SStack_78.vx = *psVar10;
      SStack_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      SStack_78.vz = (&DAT_800b14e0)[iVar9] + sVar12;
      RotTransPers(&SStack_78,alStack_70 + iVar9,&lStack_38,&iStack_34);
      psVar11 = psVar11 + 1;
      if (iStack_34 < 0) goto LAB_8004306c;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 3);
    resident_landing_draw_chevron_80043e0c(alStack_70[0],alStack_70[1],alStack_70[2],iVar2);
LAB_8004306c:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  iVar2 = 0;
  sVar12 = 0;
  do {
    iVar9 = 0;
    psVar11 = &DAT_800b14f0;
    psVar10 = &DAT_800b14e8;
    do {
      SStack_78.vx = *psVar10;
      SStack_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      SStack_78.vz = sVar12;
      RotTransPers(&SStack_78,alStack_70 + iVar9,&lStack_38,&iStack_34);
      if (iStack_34 < 0) goto LAB_80043118;
      psVar11 = psVar11 + 1;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 4);
    resident_landing_draw_rectangle_80043e74(alStack_70[0],alStack_70[1],alStack_70[2],alStack_70[3]);
LAB_80043118:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  uVar3 = (int)piVar13 + 0x13U & 3;
  uVar8 = (uint)(piVar13 + 4) & 3;
  uVar7 = (*(int *)(((int)piVar13 + 0x13U) - uVar3) << (3 - uVar3) * 8 |
          in_t3 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
          *(uint *)((int)(piVar13 + 4) - uVar8) >> uVar8 * 8;
  uVar3 = (int)piVar13 + 0x17U & 3;
  uVar8 = (uint)(piVar13 + 5) & 3;
  uVar8 = (*(int *)(((int)piVar13 + 0x17U) - uVar3) << (3 - uVar3) * 8 |
          in_t4 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
          *(uint *)((int)(piVar13 + 5) - uVar8) >> uVar8 * 8;
  puVar1 = auStack_40 + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar7 >> (3 - uVar3) * 8;
  puVar1 = auStack_3c + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar8 >> (3 - uVar3) * 8;
  auStack_40._2_2_ = (undefined2)(uVar7 >> 0x10);
  auStack_40 = (undefined  [4])CONCAT22(0x4000 - auStack_40._2_2_,(undefined2)uVar7);
  VStack_60.vx = *(int *)(*piGp000002e8 + 8) - *piVar13 >> 0xc;
  VStack_60.vy = *(int *)(*piGp000002e8 + 0xc) - piVar13[1] >> 0xc;
  VStack_60.vz = *(int *)(*piGp000002e8 + 0x10) - piVar13[2] >> 0xc;
  auStack_3c = (undefined  [4])uVar8;
  resident_rot_matrix_yxz_80030778(auStack_40,&MStack_98);
  ApplyMatrixLV(&MStack_98,&VStack_60,&VStack_50);
  iVar2 = resident_ratan2_80030d54(piVar13[7] >> 0xc,-piVar13[9] >> 0xc);
  uVar3 = iVar2 * 2 + (uint)*(ushort *)((int)piVar13 + 0x2e) & 0x3fff;
  if (uVar3 - 0x201 < 0x1dff) {
    uVar4 = 0;
    if (0x800 < uVar3) {
      uVar5 = 0x50;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043278;
      resident_hud_message_8004291c(0xd,0x50);
    }
    uVar4 = 0;
    uVar5 = 0x50;
LAB_80043278:
    resident_landing_draw_arrow_80043efc(uVar4,uVar5,0x78);
  }
  else if (uVar3 - 0x2000 < 0x1e00) {
    uVar4 = 1;
    if (uVar3 < 0x3800) {
      uVar5 = 0xf0;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043278;
      resident_hud_message_8004291c(0xc,0xf0);
    }
    uVar4 = 1;
    uVar5 = 0xf0;
    goto LAB_80043278;
  }
  if (piVar13[0xd] == 1) {
    if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0) {
      resident_hud_message_8004291c(3);
    }
  }
  else {
    iVar2 = resident_ratan2_80030d54(piVar13[8] >> 0xc,-piVar13[9] >> 0xc);
    iVar2 = (uint)*(ushort *)(iStack_30 + 0x18) - iVar2;
    iVar9 = iVar2 * 0x10000 >> 0x10;
    if (((iVar9 < 0x201) || (piVar13[6] < 0x801)) || (0x3fff < piVar13[6])) {
      if ((0xfffff < *(int *)(param_1 + 0x30)) && (-0x201 < (short)iVar2)) goto LAB_800433d0;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40) {
        resident_hud_message_8004291c(10);
      }
      uVar4 = 2;
      uVar5 = 0x3c;
    }
    else {
      if (((piVar13[9] < 0) && (0x800 < iVar9)) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40))
      {
        resident_hud_message_8004291c(0xb,0xa0);
      }
      uVar4 = 3;
      uVar5 = 0xb4;
    }
    resident_landing_draw_arrow_80043efc(uVar4,0xa0,uVar5);
  }
LAB_800433d0:
  iVar2 = -VStack_50.vx / 100;
  iVar9 = iVar2;
  if (0x40 < iVar2) {
    iVar9 = 0x40;
  }
  sVar12 = (short)iVar9;
  if (iVar2 < -0x40) {
    sVar12 = -0x40;
  }
  iVar2 = (-0x46 - VStack_50.vy) / 100;
  iVar9 = iVar2;
  if (0x40 < iVar2) {
    iVar9 = 0x40;
  }
  sVar6 = (short)iVar9;
  if (iVar2 < -0x40) {
    sVar6 = -0x40;
  }
  iVar2 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  *(undefined *)(iVar2 + 4) = 0;
  *(undefined *)(iVar2 + 5) = 0xff;
  *(undefined *)(iVar2 + 6) = 0;
  *(short *)(iVar2 + 0xc) = sVar12 + 0xa0;
  *(short *)(iVar2 + 8) = sVar12 + 0xa0;
  *(undefined2 *)(iVar2 + 10) = 100;
  *(undefined2 *)(iVar2 + 0xe) = 0x8c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x14) = 0;
  *(undefined *)(iVar2 + 0x15) = 0xff;
  *(undefined *)(iVar2 + 0x16) = 0;
  *(undefined2 *)(iVar2 + 0x18) = 0x8c;
  *(undefined2 *)(iVar2 + 0x1c) = 0xb4;
  *(short *)(iVar2 + 0x1e) = sVar6 + 0x78;
  *(short *)(iVar2 + 0x1a) = sVar6 + 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x24) = 0;
  *(undefined *)(iVar2 + 0x25) = 0x40;
  *(undefined *)(iVar2 + 0x26) = 0;
  *(undefined2 *)(iVar2 + 0x2c) = 0xa0;
  *(undefined2 *)(iVar2 + 0x28) = 0xa0;
  *(undefined2 *)(iVar2 + 0x2a) = 100;
  *(undefined2 *)(iVar2 + 0x2e) = 0x8c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x34) = 0;
  *(undefined *)(iVar2 + 0x35) = 0x40;
  *(undefined *)(iVar2 + 0x36) = 0;
  *(undefined2 *)(iVar2 + 0x38) = 0x8c;
  *(undefined2 *)(iVar2 + 0x3c) = 0xb4;
  *(undefined2 *)(iVar2 + 0x3e) = 0x78;
  *(undefined2 *)(iVar2 + 0x3a) = 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return;
}



/* 80042d9c */
/* unresolved. loop / invokes ApplyMatrixLV, RotTransPers, SetMulMatrix, SetTransMatrix, rcos, rsin */


void resident_entry_80042d9c(int param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  short sVar6;
  uint in_t3;
  uint uVar7;
  uint in_t4;
  uint uVar8;
  int iVar9;
  short *psVar10;
  short *psVar11;
  short sVar12;
  int *piVar13;
  MATRIX MStack_98;
  SVECTOR local_78;
  long local_70 [4];
  VECTOR local_60;
  VECTOR local_50;
  undefined auStack_40 [4];
  undefined auStack_3c [4];
  long lStack_38;
  int local_34;
  int local_30;
  
  piVar13 = *(int **)(param_1 + 0x38);
  local_30 = *piGp000002e8;
  local_60.vx = *piVar13 - *(int *)(*(int *)(param_2 + 0x28) + 4) >> 0xc;
  local_60.vy = piVar13[1] - *(int *)(*(int *)(param_2 + 0x28) + 8) >> 0xc;
  local_60.vz = piVar13[2] - *(int *)(*(int *)(param_2 + 0x28) + 0xc) >> 0xc;
  if (*(short *)(iGp000002ec + 0x38c) == 0x19) {
    iVar2 = rsin((int)*(short *)((int)piVar13 + 0x12));
    local_60.vx = local_60.vx + (iVar2 >> 3);
    iVar2 = rcos((int)*(short *)((int)piVar13 + 0x12));
    iVar2 = iVar2 >> 3;
  }
  else {
    iVar2 = rsin((int)*(short *)((int)piVar13 + 0x12));
    local_60.vx = local_60.vx + (iVar2 >> 8);
    iVar2 = rcos((int)*(short *)((int)piVar13 + 0x12));
    iVar2 = iVar2 >> 8;
  }
  local_60.vz = local_60.vz + iVar2;
  iVar2 = 0;
  sVar12 = 0;
  ApplyMatrixLV((MATRIX *)(iGp000002e0 + 0x4c),&local_60,&local_50);
  MStack_98.t[0] = local_50.vx;
  MStack_98.t[1] = local_50.vy;
  MStack_98.t[2] = local_50.vz;
  resident_rot_matrix_yxz_80030778(piVar13 + 4,&MStack_98);
  SetMulMatrix((MATRIX *)(iGp000002e0 + 0x4c),&MStack_98);
  SetTransMatrix(&MStack_98);
  do {
    iVar9 = 0;
    psVar10 = &DAT_800b14c8;
    psVar11 = &DAT_800b14d8;
    do {
      local_78.vx = *psVar10;
      local_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      local_78.vz = (&DAT_800b14e0)[iVar9] + sVar12;
      RotTransPers(&local_78,local_70 + iVar9,&lStack_38,&local_34);
      psVar11 = psVar11 + 1;
      if (local_34 < 0) goto LAB_80042fac;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 3);
    resident_landing_draw_chevron_80043e0c(local_70[0],local_70[1],local_70[2],iVar2);
LAB_80042fac:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  iVar2 = 0;
  sVar12 = 0;
  do {
    iVar9 = 0;
    psVar10 = &DAT_800b14d0;
    psVar11 = &DAT_800b14d8;
    do {
      local_78.vx = *psVar10;
      local_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      local_78.vz = (&DAT_800b14e0)[iVar9] + sVar12;
      RotTransPers(&local_78,local_70 + iVar9,&lStack_38,&local_34);
      psVar11 = psVar11 + 1;
      if (local_34 < 0) goto LAB_8004306c;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 3);
    resident_landing_draw_chevron_80043e0c(local_70[0],local_70[1],local_70[2],iVar2);
LAB_8004306c:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  iVar2 = 0;
  sVar12 = 0;
  do {
    iVar9 = 0;
    psVar11 = &DAT_800b14f0;
    psVar10 = &DAT_800b14e8;
    do {
      local_78.vx = *psVar10;
      local_78.vy = *psVar11 + (short)iVar2 * (short)iVar2 * -8;
      local_78.vz = sVar12;
      RotTransPers(&local_78,local_70 + iVar9,&lStack_38,&local_34);
      if (local_34 < 0) goto LAB_80043118;
      psVar11 = psVar11 + 1;
      iVar9 = iVar9 + 1;
      psVar10 = psVar10 + 1;
    } while (iVar9 < 4);
    resident_landing_draw_rectangle_80043e74(local_70[0],local_70[1],local_70[2],local_70[3]);
LAB_80043118:
    iVar2 = iVar2 + 1;
    sVar12 = sVar12 + -0x400;
  } while (iVar2 < 0x10);
  uVar3 = (int)piVar13 + 0x13U & 3;
  uVar8 = (uint)(piVar13 + 4) & 3;
  uVar7 = (*(int *)(((int)piVar13 + 0x13U) - uVar3) << (3 - uVar3) * 8 |
          in_t3 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
          *(uint *)((int)(piVar13 + 4) - uVar8) >> uVar8 * 8;
  uVar3 = (int)piVar13 + 0x17U & 3;
  uVar8 = (uint)(piVar13 + 5) & 3;
  uVar8 = (*(int *)(((int)piVar13 + 0x17U) - uVar3) << (3 - uVar3) * 8 |
          in_t4 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar8) * 8 |
          *(uint *)((int)(piVar13 + 5) - uVar8) >> uVar8 * 8;
  puVar1 = auStack_40 + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar7 >> (3 - uVar3) * 8;
  puVar1 = auStack_3c + 3;
  uVar3 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar3) =
       *(uint *)(puVar1 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar8 >> (3 - uVar3) * 8;
  auStack_40._2_2_ = (undefined2)(uVar7 >> 0x10);
  auStack_40 = (undefined  [4])CONCAT22(0x4000 - auStack_40._2_2_,(undefined2)uVar7);
  local_60.vx = *(int *)(*piGp000002e8 + 8) - *piVar13 >> 0xc;
  local_60.vy = *(int *)(*piGp000002e8 + 0xc) - piVar13[1] >> 0xc;
  local_60.vz = *(int *)(*piGp000002e8 + 0x10) - piVar13[2] >> 0xc;
  auStack_3c = (undefined  [4])uVar8;
  resident_rot_matrix_yxz_80030778(auStack_40,&MStack_98);
  ApplyMatrixLV(&MStack_98,&local_60,&local_50);
  iVar2 = resident_ratan2_80030d54(piVar13[7] >> 0xc,-piVar13[9] >> 0xc);
  uVar3 = iVar2 * 2 + (uint)*(ushort *)((int)piVar13 + 0x2e) & 0x3fff;
  if (uVar3 - 0x201 < 0x1dff) {
    uVar4 = 0;
    if (0x800 < uVar3) {
      uVar5 = 0x50;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043278;
      resident_hud_message_8004291c(0xd,0x50);
    }
    uVar4 = 0;
    uVar5 = 0x50;
LAB_80043278:
    resident_landing_draw_arrow_80043efc(uVar4,uVar5,0x78);
  }
  else if (uVar3 - 0x2000 < 0x1e00) {
    uVar4 = 1;
    if (uVar3 < 0x3800) {
      uVar5 = 0xf0;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043278;
      resident_hud_message_8004291c(0xc,0xf0);
    }
    uVar4 = 1;
    uVar5 = 0xf0;
    goto LAB_80043278;
  }
  if (piVar13[0xd] == 1) {
    if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0) {
      resident_hud_message_8004291c(3);
    }
  }
  else {
    iVar2 = resident_ratan2_80030d54(piVar13[8] >> 0xc,-piVar13[9] >> 0xc);
    iVar2 = (uint)*(ushort *)(local_30 + 0x18) - iVar2;
    iVar9 = iVar2 * 0x10000 >> 0x10;
    if (((iVar9 < 0x201) || (piVar13[6] < 0x801)) || (0x3fff < piVar13[6])) {
      if ((0xfffff < *(int *)(param_1 + 0x30)) && (-0x201 < (short)iVar2)) goto LAB_800433d0;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40) {
        resident_hud_message_8004291c(10);
      }
      uVar4 = 2;
      uVar5 = 0x3c;
    }
    else {
      if (((piVar13[9] < 0) && (0x800 < iVar9)) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40))
      {
        resident_hud_message_8004291c(0xb,0xa0);
      }
      uVar4 = 3;
      uVar5 = 0xb4;
    }
    resident_landing_draw_arrow_80043efc(uVar4,0xa0,uVar5);
  }
LAB_800433d0:
  iVar2 = -local_50.vx / 100;
  iVar9 = iVar2;
  if (0x40 < iVar2) {
    iVar9 = 0x40;
  }
  sVar12 = (short)iVar9;
  if (iVar2 < -0x40) {
    sVar12 = -0x40;
  }
  iVar2 = (-0x46 - local_50.vy) / 100;
  iVar9 = iVar2;
  if (0x40 < iVar2) {
    iVar9 = 0x40;
  }
  sVar6 = (short)iVar9;
  if (iVar2 < -0x40) {
    sVar6 = -0x40;
  }
  iVar2 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  *(undefined *)(iVar2 + 4) = 0;
  *(undefined *)(iVar2 + 5) = 0xff;
  *(undefined *)(iVar2 + 6) = 0;
  *(short *)(iVar2 + 0xc) = sVar12 + 0xa0;
  *(short *)(iVar2 + 8) = sVar12 + 0xa0;
  *(undefined2 *)(iVar2 + 10) = 100;
  *(undefined2 *)(iVar2 + 0xe) = 0x8c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x14) = 0;
  *(undefined *)(iVar2 + 0x15) = 0xff;
  *(undefined *)(iVar2 + 0x16) = 0;
  *(undefined2 *)(iVar2 + 0x18) = 0x8c;
  *(undefined2 *)(iVar2 + 0x1c) = 0xb4;
  *(short *)(iVar2 + 0x1e) = sVar6 + 0x78;
  *(short *)(iVar2 + 0x1a) = sVar6 + 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x24) = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)(iVar2 + 0x25) = 0x40;
  *(undefined *)(iVar2 + 0x26) = 0;
  *(undefined2 *)(iVar2 + 0x2c) = 0xa0;
  *(undefined2 *)(iVar2 + 0x28) = 0xa0;
  *(undefined2 *)(iVar2 + 0x2a) = 100;
  *(undefined2 *)(iVar2 + 0x2e) = 0x8c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar2 + 0x34) = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)(iVar2 + 0x35) = 0x40;
  *(undefined *)(iVar2 + 0x36) = 0;
  *(undefined2 *)(iVar2 + 0x38) = 0x8c;
  *(undefined2 *)(iVar2 + 0x3c) = 0xb4;
  *(undefined2 *)(iVar2 + 0x3e) = 0x78;
  *(undefined2 *)(iVar2 + 0x3a) = 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return;
}



/* 8004357c */
/* upstream candidate. visible returns 0 */


undefined4 resident_landing_prompts_carrier_8004357c(int param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = *(int *)(param_1 + 0x38);
  iVar9 = *piGp000002e8;
  uVar2 = resident_player_mode_8006cb30();
  if ((uVar2 & 0x80) != 0) {
    return 0;
  }
  if (*(int *)(iVar8 + 0x18) < 0x2001) goto LAB_8004374c;
  sVar1 = resident_ratan2_80030d54(*(int *)(iVar8 + 0x1c) >> 0xc,-*(int *)(iVar8 + 0x24) >> 0xc);
  uVar4 = *(short *)(iVar9 + 0x1a) + sVar1 & 0x3fff;
  if (0x1fff < uVar4) {
    uVar4 = uVar4 | 0xc000;
  }
  if ((short)uVar4 < 0x101) {
    if ((short)uVar4 < -0x100) {
      uVar5 = 1;
      if ((short)uVar4 < -0x400) {
        uVar6 = 0xf0;
        if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043684;
        resident_hud_message_8004291c(0xc,0xf0);
      }
      uVar5 = 1;
      uVar6 = 0xf0;
      goto LAB_80043684;
    }
  }
  else {
    uVar5 = 0;
    if (0x400 < (short)uVar4) {
      uVar6 = 0x50;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043684;
      resident_hud_message_8004291c(0xd,0x50);
    }
    uVar5 = 0;
    uVar6 = 0x50;
LAB_80043684:
    resident_landing_draw_arrow_80043efc(uVar5,uVar6,0x78);
  }
  iVar3 = *(int *)(iVar8 + 0x20);
  if (0 < iVar3) {
    if (*(short *)(iVar9 + 0x18) < 0) {
      if ((*(short *)(iVar9 + 0x18) < -0x800) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40)) {
        resident_hud_message_8004291c(10);
      }
      resident_landing_draw_arrow_80043efc(2,0xa0,0x3c);
    }
    iVar3 = *(int *)(iVar8 + 0x20);
  }
  if ((iVar3 < -1) && (0 < *(short *)(iVar9 + 0x18))) {
    if ((0x800 < *(short *)(iVar9 + 0x18)) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40)) {
      resident_hud_message_8004291c(0xb,0xa0);
    }
    resident_landing_draw_arrow_80043efc(3,0xa0,0xb4);
  }
LAB_8004374c:
  iVar9 = -((*(int *)(iVar8 + 0x1c) >> 0xc) / 0x32);
  iVar3 = iVar9;
  if (0x40 < iVar9) {
    iVar3 = 0x40;
  }
  if (iVar9 < -0x40) {
    iVar3 = -0x40;
  }
  iVar9 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 4) = 0;
    *(undefined *)(iVar9 + 5) = 0;
    *(undefined *)(iVar9 + 6) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 4) = 0;
    *(undefined *)(iVar9 + 5) = 0xff;
    *(undefined *)(iVar9 + 6) = 0;
  }
  sVar1 = (short)iVar3 + 0xa0;
  *(short *)(iVar9 + 8) = sVar1;
  *(short *)(iVar9 + 0xc) = sVar1;
  *(undefined2 *)(iVar9 + 10) = 0x9c;
  *(undefined2 *)(iVar9 + 0xe) = 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  iVar3 = -((*(int *)(iVar8 + 0x20) >> 0xc) / 0x50);
  iVar7 = iVar3;
  if (0x40 < iVar3) {
    iVar7 = 0x40;
  }
  if (iVar3 < -0x40) {
    iVar7 = -0x40;
  }
  if (iVar7 == 0) {
    *(undefined *)(iVar9 + 0x14) = 0;
    *(undefined *)(iVar9 + 0x15) = 0;
    *(undefined *)(iVar9 + 0x16) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x14) = 0;
    *(undefined *)(iVar9 + 0x15) = 0xff;
    *(undefined *)(iVar9 + 0x16) = 0;
  }
  sVar1 = (short)iVar7 + 0xb4;
  *(undefined2 *)(iVar9 + 0x18) = 0x88;
  *(short *)(iVar9 + 0x1a) = sVar1;
  *(undefined2 *)(iVar9 + 0x1c) = 0xb8;
  *(short *)(iVar9 + 0x1e) = sVar1;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  iVar8 = -((*(int *)(iVar8 + 0x24) >> 0xc) / 0x96);
  iVar3 = iVar8;
  if (0x18 < iVar8) {
    iVar3 = 0x18;
  }
  if (iVar8 < -0x18) {
    iVar3 = -0x18;
  }
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x24) = 0;
    *(undefined *)(iVar9 + 0x25) = 0;
    *(undefined *)(iVar9 + 0x26) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x24) = 0;
    *(undefined *)(iVar9 + 0x25) = 0xff;
    *(undefined *)(iVar9 + 0x26) = 0;
  }
  *(undefined2 *)(iVar9 + 0x28) = 0xa0;
  sVar1 = (short)iVar3;
  *(short *)(iVar9 + 0x2a) = 0x9c - sVar1;
  *(short *)(iVar9 + 0x2c) = sVar1 + 0xb8;
  *(undefined2 *)(iVar9 + 0x2e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x34) = 0;
    *(undefined *)(iVar9 + 0x35) = 0;
    *(undefined *)(iVar9 + 0x36) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x34) = 0;
    *(undefined *)(iVar9 + 0x35) = 0xff;
    *(undefined *)(iVar9 + 0x36) = 0;
  }
  *(short *)(iVar9 + 0x38) = sVar1 + 0xb8;
  *(undefined2 *)(iVar9 + 0x3a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x3c) = 0xa0;
  *(short *)(iVar9 + 0x3e) = sVar1 + 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x44) = 0;
    *(undefined *)(iVar9 + 0x45) = 0;
    *(undefined *)(iVar9 + 0x46) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x44) = 0;
    *(undefined *)(iVar9 + 0x45) = 0xff;
    *(undefined *)(iVar9 + 0x46) = 0;
  }
  *(undefined2 *)(iVar9 + 0x48) = 0xa0;
  *(short *)(iVar9 + 0x4a) = sVar1 + 0xcc;
  *(short *)(iVar9 + 0x4c) = 0x88 - sVar1;
  *(undefined2 *)(iVar9 + 0x4e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x54) = 0;
    *(undefined *)(iVar9 + 0x55) = 0;
    *(undefined *)(iVar9 + 0x56) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x54) = 0;
    *(undefined *)(iVar9 + 0x55) = 0xff;
    *(undefined *)(iVar9 + 0x56) = 0;
  }
  *(short *)(iVar9 + 0x58) = 0x88 - sVar1;
  *(undefined2 *)(iVar9 + 0x5a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x5c) = 0xa0;
  *(short *)(iVar9 + 0x5e) = 0x9c - sVar1;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 100) = 0;
    *(undefined *)(iVar9 + 0x65) = 0;
    *(undefined *)(iVar9 + 0x66) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 100) = 0;
    *(undefined *)(iVar9 + 0x65) = 0xff;
    *(undefined *)(iVar9 + 0x66) = 0;
  }
  *(undefined2 *)(iVar9 + 0x68) = 0xa0;
  *(undefined2 *)(iVar9 + 0x6a) = 0x9c;
  *(undefined2 *)(iVar9 + 0x6c) = 0xb8;
  *(undefined2 *)(iVar9 + 0x6e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x74) = 0;
    *(undefined *)(iVar9 + 0x75) = 0;
    *(undefined *)(iVar9 + 0x76) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x74) = 0;
    *(undefined *)(iVar9 + 0x75) = 0xff;
    *(undefined *)(iVar9 + 0x76) = 0;
  }
  *(undefined2 *)(iVar9 + 0x78) = 0xb8;
  *(undefined2 *)(iVar9 + 0x7a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x7c) = 0xa0;
  *(undefined2 *)(iVar9 + 0x7e) = 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x84) = 0;
    *(undefined *)(iVar9 + 0x85) = 0;
    *(undefined *)(iVar9 + 0x86) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x84) = 0;
    *(undefined *)(iVar9 + 0x85) = 0xff;
    *(undefined *)(iVar9 + 0x86) = 0;
  }
  *(undefined2 *)(iVar9 + 0x88) = 0xa0;
  *(undefined2 *)(iVar9 + 0x8a) = 0xcc;
  *(undefined2 *)(iVar9 + 0x8c) = 0x88;
  *(undefined2 *)(iVar9 + 0x8e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x94) = 0;
    *(undefined *)(iVar9 + 0x95) = 0;
    *(undefined *)(iVar9 + 0x96) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x94) = 0;
    *(undefined *)(iVar9 + 0x95) = 0xff;
    *(undefined *)(iVar9 + 0x96) = 0;
  }
  *(undefined2 *)(iVar9 + 0x98) = 0x88;
  *(undefined2 *)(iVar9 + 0x9a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x9c) = 0xa0;
  *(undefined2 *)(iVar9 + 0x9e) = 0x9c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return 0;
}



/* 80043580 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_80043580(int param_1)

{
  short sVar1;
  int *in_v0;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = *(int *)(param_1 + 0x38);
  iVar9 = *in_v0;
  uVar2 = resident_player_mode_8006cb30();
  if ((uVar2 & 0x80) != 0) {
    return 0;
  }
  if (*(int *)(iVar8 + 0x18) < 0x2001) goto LAB_8004374c;
  sVar1 = resident_ratan2_80030d54(*(int *)(iVar8 + 0x1c) >> 0xc,-*(int *)(iVar8 + 0x24) >> 0xc);
  uVar4 = *(short *)(iVar9 + 0x1a) + sVar1 & 0x3fff;
  if (0x1fff < uVar4) {
    uVar4 = uVar4 | 0xc000;
  }
  if ((short)uVar4 < 0x101) {
    if ((short)uVar4 < -0x100) {
      uVar5 = 1;
      if ((short)uVar4 < -0x400) {
        uVar6 = 0xf0;
        if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043684;
        resident_hud_message_8004291c(0xc,0xf0);
      }
      uVar5 = 1;
      uVar6 = 0xf0;
      goto LAB_80043684;
    }
  }
  else {
    uVar5 = 0;
    if (0x400 < (short)uVar4) {
      uVar6 = 0x50;
      if ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) != 0) goto LAB_80043684;
      resident_hud_message_8004291c(0xd,0x50);
    }
    uVar5 = 0;
    uVar6 = 0x50;
LAB_80043684:
    resident_landing_draw_arrow_80043efc(uVar5,uVar6,0x78);
  }
  iVar3 = *(int *)(iVar8 + 0x20);
  if (0 < iVar3) {
    if (*(short *)(iVar9 + 0x18) < 0) {
      if ((*(short *)(iVar9 + 0x18) < -0x800) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40)) {
        resident_hud_message_8004291c(10);
      }
      resident_landing_draw_arrow_80043efc(2,0xa0,0x3c);
    }
    iVar3 = *(int *)(iVar8 + 0x20);
  }
  if ((iVar3 < -1) && (0 < *(short *)(iVar9 + 0x18))) {
    if ((0x800 < *(short *)(iVar9 + 0x18)) && ((*(uint *)(iGp000002e0 + 0xc) & 0x7f) == 0x40)) {
      resident_hud_message_8004291c(0xb,0xa0);
    }
    resident_landing_draw_arrow_80043efc(3,0xa0,0xb4);
  }
LAB_8004374c:
  iVar9 = -((*(int *)(iVar8 + 0x1c) >> 0xc) / 0x32);
  iVar3 = iVar9;
  if (0x40 < iVar9) {
    iVar3 = 0x40;
  }
  if (iVar9 < -0x40) {
    iVar3 = -0x40;
  }
  iVar9 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 4) = 0;
    *(undefined *)(iVar9 + 5) = 0;
    *(undefined *)(iVar9 + 6) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 4) = 0;
    *(undefined *)(iVar9 + 5) = 0xff;
    *(undefined *)(iVar9 + 6) = 0;
  }
  sVar1 = (short)iVar3 + 0xa0;
  *(short *)(iVar9 + 8) = sVar1;
  *(short *)(iVar9 + 0xc) = sVar1;
  *(undefined2 *)(iVar9 + 10) = 0x9c;
  *(undefined2 *)(iVar9 + 0xe) = 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  iVar3 = -((*(int *)(iVar8 + 0x20) >> 0xc) / 0x50);
  iVar7 = iVar3;
  if (0x40 < iVar3) {
    iVar7 = 0x40;
  }
  if (iVar3 < -0x40) {
    iVar7 = -0x40;
  }
  if (iVar7 == 0) {
    *(undefined *)(iVar9 + 0x14) = 0;
    *(undefined *)(iVar9 + 0x15) = 0;
    *(undefined *)(iVar9 + 0x16) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x14) = 0;
    *(undefined *)(iVar9 + 0x15) = 0xff;
    *(undefined *)(iVar9 + 0x16) = 0;
  }
  sVar1 = (short)iVar7 + 0xb4;
  *(undefined2 *)(iVar9 + 0x18) = 0x88;
  *(short *)(iVar9 + 0x1a) = sVar1;
  *(undefined2 *)(iVar9 + 0x1c) = 0xb8;
  *(short *)(iVar9 + 0x1e) = sVar1;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  iVar8 = -((*(int *)(iVar8 + 0x24) >> 0xc) / 0x96);
  iVar3 = iVar8;
  if (0x18 < iVar8) {
    iVar3 = 0x18;
  }
  if (iVar8 < -0x18) {
    iVar3 = -0x18;
  }
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x24) = 0;
    *(undefined *)(iVar9 + 0x25) = 0;
    *(undefined *)(iVar9 + 0x26) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x24) = 0;
    *(undefined *)(iVar9 + 0x25) = 0xff;
    *(undefined *)(iVar9 + 0x26) = 0;
  }
  *(undefined2 *)(iVar9 + 0x28) = 0xa0;
  sVar1 = (short)iVar3;
  *(short *)(iVar9 + 0x2a) = 0x9c - sVar1;
  *(short *)(iVar9 + 0x2c) = sVar1 + 0xb8;
  *(undefined2 *)(iVar9 + 0x2e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x34) = 0;
    *(undefined *)(iVar9 + 0x35) = 0;
    *(undefined *)(iVar9 + 0x36) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x34) = 0;
    *(undefined *)(iVar9 + 0x35) = 0xff;
    *(undefined *)(iVar9 + 0x36) = 0;
  }
  *(short *)(iVar9 + 0x38) = sVar1 + 0xb8;
  *(undefined2 *)(iVar9 + 0x3a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x3c) = 0xa0;
  *(short *)(iVar9 + 0x3e) = sVar1 + 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x44) = 0;
    *(undefined *)(iVar9 + 0x45) = 0;
    *(undefined *)(iVar9 + 0x46) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x44) = 0;
    *(undefined *)(iVar9 + 0x45) = 0xff;
    *(undefined *)(iVar9 + 0x46) = 0;
  }
  *(undefined2 *)(iVar9 + 0x48) = 0xa0;
  *(short *)(iVar9 + 0x4a) = sVar1 + 0xcc;
  *(short *)(iVar9 + 0x4c) = 0x88 - sVar1;
  *(undefined2 *)(iVar9 + 0x4e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x54) = 0;
    *(undefined *)(iVar9 + 0x55) = 0;
    *(undefined *)(iVar9 + 0x56) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x54) = 0;
    *(undefined *)(iVar9 + 0x55) = 0xff;
    *(undefined *)(iVar9 + 0x56) = 0;
  }
  *(short *)(iVar9 + 0x58) = 0x88 - sVar1;
  *(undefined2 *)(iVar9 + 0x5a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x5c) = 0xa0;
  *(short *)(iVar9 + 0x5e) = 0x9c - sVar1;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 100) = 0;
    *(undefined *)(iVar9 + 0x65) = 0;
    *(undefined *)(iVar9 + 0x66) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 100) = 0;
    *(undefined *)(iVar9 + 0x65) = 0xff;
    *(undefined *)(iVar9 + 0x66) = 0;
  }
  *(undefined2 *)(iVar9 + 0x68) = 0xa0;
  *(undefined2 *)(iVar9 + 0x6a) = 0x9c;
  *(undefined2 *)(iVar9 + 0x6c) = 0xb8;
  *(undefined2 *)(iVar9 + 0x6e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x74) = 0;
    *(undefined *)(iVar9 + 0x75) = 0;
    *(undefined *)(iVar9 + 0x76) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x74) = 0;
    *(undefined *)(iVar9 + 0x75) = 0xff;
    *(undefined *)(iVar9 + 0x76) = 0;
  }
  *(undefined2 *)(iVar9 + 0x78) = 0xb8;
  *(undefined2 *)(iVar9 + 0x7a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x7c) = 0xa0;
  *(undefined2 *)(iVar9 + 0x7e) = 0xcc;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x84) = 0;
    *(undefined *)(iVar9 + 0x85) = 0;
    *(undefined *)(iVar9 + 0x86) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x84) = 0;
    *(undefined *)(iVar9 + 0x85) = 0xff;
    *(undefined *)(iVar9 + 0x86) = 0;
  }
  *(undefined2 *)(iVar9 + 0x88) = 0xa0;
  *(undefined2 *)(iVar9 + 0x8a) = 0xcc;
  *(undefined2 *)(iVar9 + 0x8c) = 0x88;
  *(undefined2 *)(iVar9 + 0x8e) = 0xb4;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  if (iVar3 == 0) {
    *(undefined *)(iVar9 + 0x94) = 0;
    *(undefined *)(iVar9 + 0x95) = 0;
    *(undefined *)(iVar9 + 0x96) = 0xff;
  }
  else {
    *(undefined *)(iVar9 + 0x94) = 0;
    *(undefined *)(iVar9 + 0x95) = 0xff;
    *(undefined *)(iVar9 + 0x96) = 0;
  }
  *(undefined2 *)(iVar9 + 0x98) = 0x88;
  *(undefined2 *)(iVar9 + 0x9a) = 0xb4;
  *(undefined2 *)(iVar9 + 0x9c) = 0xa0;
  *(undefined2 *)(iVar9 + 0x9e) = 0x9c;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return 0;
}



/* 80043bf0 */
/* upstream candidate. body: return; */


void resident_landing_draw_none_80043bf0(void)

{
  return;
}



/* 80043bf8 */
/* upstream candidate. Purpose unresolved */


void resident_landing_draw_attitude_80043bf8(void)

{
  undefined2 uVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *piGp000002e8;
  sVar2 = *(short *)(iVar4 + 0x1c);
  if (0x1c7 < sVar2) {
    resident_landing_draw_arrow_80043efc(2,0x50,0x78);
    resident_landing_draw_arrow_80043efc(3,0xf0,0x78);
  }
  if (sVar2 < -0x1c7) {
    resident_landing_draw_arrow_80043efc(3,0x50,0x78);
    resident_landing_draw_arrow_80043efc(2,0xf0,0x78);
  }
  iVar4 = -(uint)*(ushort *)(iVar4 + 0x18);
  iVar3 = (iVar4 + 0x71c) * 0x10000 >> 0x10;
  if (0xe3 < iVar3) {
    resident_landing_draw_arrow_80043efc(2,0xa0,0x3c);
  }
  if (iVar3 < -0xe3) {
    resident_landing_draw_arrow_80043efc(3,0xa0,0xb4);
  }
  uVar1 = (&DAT_800104ac)[-iVar3 & 0x3fff];
  iVar3 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  if ((iVar4 + 0x7ffU & 0xffff) < 0x1c7) {
    *(undefined *)(iVar3 + 4) = 0;
    *(undefined *)(iVar3 + 5) = 0x80;
  }
  else {
    *(undefined *)(iVar3 + 4) = 0x80;
    *(undefined *)(iVar3 + 5) = 0;
  }
  *(undefined *)(iVar3 + 6) = 0;
  sVar2 = (char)((ushort)uVar1 >> 8) + 0x78;
  *(undefined2 *)(iVar3 + 8) = 0x8c;
  *(short *)(iVar3 + 10) = sVar2;
  *(undefined2 *)(iVar3 + 0xc) = 0xb4;
  *(short *)(iVar3 + 0xe) = sVar2;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x14) = 0;
  *(undefined *)(iVar3 + 0x15) = 0x40;
  *(undefined *)(iVar3 + 0x16) = 0;
  *(undefined2 *)(iVar3 + 0x18) = 0x8c;
  *(undefined2 *)(iVar3 + 0x1a) = 0x78;
  *(undefined2 *)(iVar3 + 0x1c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x1e) = 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x24) = 0;
  *(undefined *)(iVar3 + 0x25) = 0x20;
  *(undefined *)(iVar3 + 0x26) = 0;
  *(undefined2 *)(iVar3 + 0x28) = 0x8c;
  *(undefined2 *)(iVar3 + 0x2a) = 0x73;
  *(undefined2 *)(iVar3 + 0x2c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x2e) = 0x73;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x34) = 0;
  *(undefined *)(iVar3 + 0x35) = 0x20;
  *(undefined *)(iVar3 + 0x36) = 0;
  *(undefined2 *)(iVar3 + 0x38) = 0x8c;
  *(undefined2 *)(iVar3 + 0x3a) = 0x7d;
  *(undefined2 *)(iVar3 + 0x3c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x3e) = 0x7d;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return;
}



/* 80043bfc */
/* unresolved. Purpose unresolved */


void resident_entry_80043bfc(void)

{
  undefined2 uVar1;
  short sVar2;
  int *in_v0;
  int iVar3;
  int iVar4;
  
  iVar4 = *in_v0;
  sVar2 = *(short *)(iVar4 + 0x1c);
  if (0x1c7 < sVar2) {
    resident_landing_draw_arrow_80043efc(2,0x50,0x78);
    resident_landing_draw_arrow_80043efc(3,0xf0,0x78);
  }
  if (sVar2 < -0x1c7) {
    resident_landing_draw_arrow_80043efc(3,0x50,0x78);
    resident_landing_draw_arrow_80043efc(2,0xf0,0x78);
  }
  iVar4 = -(uint)*(ushort *)(iVar4 + 0x18);
  iVar3 = (iVar4 + 0x71c) * 0x10000 >> 0x10;
  if (0xe3 < iVar3) {
    resident_landing_draw_arrow_80043efc(2,0xa0,0x3c);
  }
  if (iVar3 < -0xe3) {
    resident_landing_draw_arrow_80043efc(3,0xa0,0xb4);
  }
  uVar1 = (&DAT_800104ac)[-iVar3 & 0x3fff];
  iVar3 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  if ((iVar4 + 0x7ffU & 0xffff) < 0x1c7) {
    *(undefined *)(iVar3 + 4) = 0;
    *(undefined *)(iVar3 + 5) = 0x80;
  }
  else {
    *(undefined *)(iVar3 + 4) = 0x80;
    *(undefined *)(iVar3 + 5) = 0;
  }
  *(undefined *)(iVar3 + 6) = 0;
  sVar2 = (char)((ushort)uVar1 >> 8) + 0x78;
  *(undefined2 *)(iVar3 + 8) = 0x8c;
  *(short *)(iVar3 + 10) = sVar2;
  *(undefined2 *)(iVar3 + 0xc) = 0xb4;
  *(short *)(iVar3 + 0xe) = sVar2;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x14) = 0;
                    /* Possible PsyQ macro: setLineF2() */
  *(undefined *)(iVar3 + 0x15) = 0x40;
  *(undefined *)(iVar3 + 0x16) = 0;
  *(undefined2 *)(iVar3 + 0x18) = 0x8c;
  *(undefined2 *)(iVar3 + 0x1a) = 0x78;
  *(undefined2 *)(iVar3 + 0x1c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x1e) = 0x78;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x24) = 0;
                    /* Possible PsyQ macro: setPolyF3() */
  *(undefined *)(iVar3 + 0x25) = 0x20;
  *(undefined *)(iVar3 + 0x26) = 0;
  *(undefined2 *)(iVar3 + 0x28) = 0x8c;
  *(undefined2 *)(iVar3 + 0x2a) = 0x73;
  *(undefined2 *)(iVar3 + 0x2c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x2e) = 0x73;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  *(undefined *)(iVar3 + 0x34) = 0;
                    /* Possible PsyQ macro: setPolyF3() */
  *(undefined *)(iVar3 + 0x35) = 0x20;
  *(undefined *)(iVar3 + 0x36) = 0;
  *(undefined2 *)(iVar3 + 0x38) = 0x8c;
  *(undefined2 *)(iVar3 + 0x3a) = 0x7d;
  *(undefined2 *)(iVar3 + 0x3c) = 0xb4;
  *(undefined2 *)(iVar3 + 0x3e) = 0x7d;
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return;
}



/* 80043e0c */
/* upstream candidate. Purpose unresolved */


void resident_landing_draw_chevron_80043e0c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(iGp000002e0 + 0xc);
  iVar2 = iGp00000470 + *(int *)(iGp0000046c + 8) * 0x18;
  *(undefined *)(iVar2 + 4) = 0;
  *(undefined *)(iVar2 + 6) = 0;
  *(undefined4 *)(iVar2 + 8) = param_1;
  *(undefined4 *)(iVar2 + 0xc) = param_2;
  *(undefined4 *)(iVar2 + 0x10) = param_3;
  *(char *)(iVar2 + 5) = (char)((iVar1 + param_4 & 0xfU) << 4);
  *(int *)(iGp0000046c + 8) = *(int *)(iGp0000046c + 8) + 1;
  return;
}



/* 80043e74 */
/* upstream candidate. Purpose unresolved */


void resident_landing_draw_rectangle_80043e74(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = iGp00000470 + *(int *)(iGp0000046c + 8) * 0x18;
  *(undefined *)(iVar1 + 4) = 0;
  *(undefined *)(iVar1 + 5) = 0xff;
  *(undefined *)(iVar1 + 6) = 0;
  *(undefined4 *)(iVar1 + 8) = param_1;
  *(undefined4 *)(iVar1 + 0xc) = param_2;
  *(undefined4 *)(iVar1 + 0x10) = param_4;
  *(int *)(iGp0000046c + 8) = *(int *)(iGp0000046c + 8) + 1;
  *(undefined *)(iVar1 + 0x1c) = 0;
  *(undefined *)(iVar1 + 0x1d) = 0xff;
  *(undefined *)(iVar1 + 0x1e) = 0;
  *(undefined4 *)(iVar1 + 0x20) = param_1;
  *(undefined4 *)(iVar1 + 0x24) = param_3;
  *(undefined4 *)(iVar1 + 0x28) = param_4;
  *(int *)(iGp0000046c + 8) = *(int *)(iGp0000046c + 8) + 1;
  return;
}



/* 80043efc */
/* upstream candidate. Purpose unresolved */


void resident_landing_draw_arrow_80043efc(int param_1,short param_2,short param_3)

{
  int iVar1;
  
  param_1 = param_1 * 8;
  iVar1 = iGp00000470 + *(int *)(iGp0000046c + 0x10) * 0x14 + 0x1400;
  *(short *)(iVar1 + 8) = param_2;
  *(short *)(iVar1 + 10) = param_3;
  *(short *)(iVar1 + 0xc) = param_2 + (char)(&DAT_800b14f8)[param_1];
  *(short *)(iVar1 + 0xe) = param_3 + (char)(&DAT_800b14f9)[param_1];
  *(short *)(iVar1 + 0x10) = param_2 + (char)(&DAT_800b14fa)[param_1];
  *(short *)(iVar1 + 0x12) = param_3 + (char)(&DAT_800b14fb)[param_1];
  iVar1 = iGp00000470 + *(int *)(iGp0000046c + 0xc) * 0x10 + 0xc00;
  *(int *)(iGp0000046c + 0x10) = *(int *)(iGp0000046c + 0x10) + 1;
  *(undefined *)(iVar1 + 4) = 0;
  *(undefined *)(iVar1 + 5) = 0xff;
  *(undefined *)(iVar1 + 6) = 0;
  *(short *)(iVar1 + 8) = param_2 + (char)(&DAT_800b14fc)[param_1];
  *(short *)(iVar1 + 10) = param_3 + (char)(&DAT_800b14fd)[param_1];
  *(short *)(iVar1 + 0xc) = param_2 + (char)(&DAT_800b14fe)[param_1];
  *(short *)(iVar1 + 0xe) = param_3 + (char)(&DAT_800b14ff)[param_1];
  *(int *)(iGp0000046c + 0xc) = *(int *)(iGp0000046c + 0xc) + 1;
  return;
}


