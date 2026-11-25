/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80044034 */
/* upstream candidate. Purpose unresolved */


bool resident_turn_level_80044034(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar2 = iGp0000034c + param_1 * 0xb8;
  sVar1 = -*(short *)(iVar3 + 0x1c);
  *(short *)(iVar2 + 0x84) = sVar1;
  if (sVar1 == 0) {
    sVar1 = -*(short *)(iVar3 + 0x18);
    *(short *)(iVar2 + 0x80) = sVar1;
    return sVar1 != 0;
  }
  return true;
}



/* 8004409c */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_level_off_8004409c(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar3 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  iVar1 = iGp0000034c + param_1 * 0xb8;
  *(undefined2 *)(iVar1 + 0x84) = 0;
  *(undefined2 *)(iVar1 + 0x82) = 0;
  *(undefined2 *)(iVar1 + 0x80) = 0;
  iVar1 = -(int)*(short *)(iVar2 + 0x1c);
  if (*(short *)(iVar2 + 0x1c) != 0) {
    iVar3 = (int)*(short *)(iVar3 + 0x18);
    if (iVar3 < iVar1) {
      iVar1 = iVar3;
    }
    if (iVar1 < -iVar3) {
      iVar1 = -iVar3;
    }
    *(short *)(iVar2 + 0x1c) = *(short *)(iVar2 + 0x1c) + (short)iVar1;
    return 1;
  }
  iVar1 = -(int)*(short *)(iVar2 + 0x18);
  if (*(short *)(iVar2 + 0x18) != 0) {
    if (*(short *)(iVar3 + 0x1a) < iVar1) {
      iVar1 = (int)*(short *)(iVar3 + 0x1a);
    }
    if (iVar1 < *(short *)(iVar3 + 0x1c)) {
      iVar1 = (int)*(short *)(iVar3 + 0x1c);
    }
    *(short *)(iVar2 + 0x18) = *(short *)(iVar2 + 0x18) + (short)iVar1;
    return 1;
  }
  return 0;
}



/* 80044188 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_turn_toward_80044188(int param_1,undefined4 *param_2,short param_3,ushort *param_4)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  if (param_3 < 0x80) {
    uVar2 = 0;
  }
  else {
    uVar1 = resident_ratan2_80030d54(-param_2[1],param_2[2]);
    *param_4 = uVar1;
    uVar1 = resident_ratan2_80030d54(*param_2,param_2[2]);
    param_4[1] = uVar1;
    if (param_3 < 0x300) {
      param_4[2] = -*(short *)(iVar3 + 0x1c);
    }
    else if (param_3 < 0x1fff) {
      uVar1 = resident_ratan2_80030d54(*param_2,-param_2[1]);
      param_4[2] = uVar1;
      if (((((short)*param_4 < 0) && (-0x400 < (short)*param_4)) && ((short)param_4[1] < 0x200)) &&
         (-0x200 < (short)param_4[1])) {
        param_4[2] = uVar1 + 0x2000;
      }
      param_4[2] = param_4[2] & 0x3fff;
      *param_4 = *param_4 & 0x3fff;
      if (0x1fff < (short)param_4[2]) {
        param_4[2] = param_4[2] + 0xc000;
      }
      if (0x1fff < (short)*param_4) {
        *param_4 = *param_4 + 0xc000;
      }
    }
    else {
      param_4[2] = 0;
    }
    *(ushort *)(iVar4 + 0x84) = param_4[2];
    uVar2 = 1;
    if ((ushort)(param_4[2] + 0x7f) < 0xff) {
      *(ushort *)(iVar4 + 0x80) = *param_4;
      uVar2 = 1;
      if ((ushort)(*param_4 + 0x7f) < 0xff) {
        *(ushort *)(iVar4 + 0x82) = param_4[1];
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* 80044360 */
/* upstream candidate. visible returns 1 */


undefined4 resident_climb_toward_80044360(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = *(int *)(param_1 * 4 + iGp000002e8);
  sVar1 = *(short *)(iVar4 + 0x1c);
  iVar5 = iGp0000034c + param_1 * 0xb8;
  *(short *)(iVar5 + 0x84) = -sVar1;
  if (-sVar1 == 0) {
    iVar2 = resident_ratan2_80030d54(-(*(int *)(param_2 + 4) - *(int *)(iVar4 + 0xc) >> 0xc),0x800);
    iVar3 = (int)*(short *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x14) + 0x16);
    if (iVar3 == 0) {
      iVar3 = 0xe38;
    }
    if (iVar3 < iVar2) {
      iVar2 = iVar3;
    }
    if (iVar2 < -iVar3) {
      iVar2 = -iVar3;
    }
    if (iVar2 - 1U < 7) {
      iVar2 = 8;
    }
    if ((iVar2 < 0) && (-8 < iVar2)) {
      iVar2 = -8;
    }
    *(short *)(iVar5 + 0x80) = (short)iVar2 - *(short *)(iVar4 + 0x18);
  }
  return 1;
}



/* 80044474 */
/* upstream candidate. Purpose unresolved */


undefined4 resident_heading_toward_80044474(int param_1,int *param_2)

{
  short sVar1;
  ushort uVar2;
  undefined4 uVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  uVar2 = *(ushort *)(iVar7 + 0x14);
  iVar6 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar8 = iGp0000034c + param_1 * 0xb8;
  if (0x1000 < *(short *)(iVar7 + 0x14)) {
    uVar2 = 0x1000;
  }
  if (uVar2 == 0) {
    uVar2 = 0x1000;
  }
  sVar1 = resident_ratan2_80030d54(*param_2 - *(int *)(iVar6 + 8) >> 0xc,
                       param_2[2] - *(int *)(iVar6 + 0x10) >> 0xc);
  uVar4 = sVar1 - *(short *)(iVar6 + 0x1a) & 0x3fff;
  if (uVar4 == 0) {
    uVar3 = 0;
  }
  else {
    if (0x1fff < uVar4) {
      uVar4 = uVar4 | 0xc000;
    }
    if ((int)(short)uVar4 < -(int)(short)uVar2) {
      uVar4 = -uVar2;
    }
    else if ((int)(short)uVar2 < (int)(short)uVar4) {
      uVar4 = uVar2;
    }
    *(ushort *)(iVar8 + 0x84) = uVar4 - *(short *)(iVar6 + 0x1c);
    uVar2 = (ushort)((int)*(short *)(iVar7 + 0x1a) * (int)*(short *)(iVar6 + 0x1c) >> 0xc);
    iVar5 = (int)(short)uVar2;
    iVar8 = iVar5;
    if (iVar5 < 0) {
      iVar8 = -iVar5;
    }
    if ((iVar8 < *(short *)(iVar7 + 0x1e)) && (uVar2 = *(ushort *)(iVar7 + 0x1e), iVar5 < 0)) {
      uVar2 = -*(ushort *)(iVar7 + 0x1e);
    }
    iVar7 = (int)(short)uVar4;
    if (iVar7 < 0) {
      iVar7 = -iVar7;
    }
    iVar8 = (int)(short)uVar2;
    if (iVar8 < 0) {
      iVar8 = -iVar8;
    }
    if (iVar7 < iVar8) {
      uVar2 = uVar4;
    }
    uVar3 = 1;
    *(ushort *)(iVar6 + 0x1a) = *(short *)(iVar6 + 0x1a) + uVar2;
  }
  return uVar3;
}



/* 8004463c */
/* upstream candidate. Purpose unresolved */


void resident_angles_wrap_8004463c(short *param_1)

{
  if (0x1000 < *param_1) {
    *param_1 = 0x2000 - *param_1;
    param_1[1] = param_1[1] + 0x2000;
    param_1[2] = param_1[2] + 0x2000;
  }
  if (*param_1 < -0x1000) {
    *param_1 = -0x2000 - *param_1;
    param_1[1] = param_1[1] + 0x2000;
    param_1[2] = param_1[2] + 0x2000;
  }
  if (0x1fff < param_1[1]) {
    param_1[1] = param_1[1] + -0x4000;
  }
  if (param_1[1] < -0x2000) {
    param_1[1] = param_1[1] + 0x4000;
  }
  if (0x1fff < param_1[2]) {
    param_1[2] = param_1[2] + -0x4000;
  }
  if (param_1[2] < -0x2000) {
    param_1[2] = param_1[2] + 0x4000;
  }
  return;
}



/* 8004470c */
/* upstream candidate. Purpose unresolved */


int resident_turn_roll_8004470c(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = param_1 * 0x40 + iGp00000384;
  iVar6 = (int)*(short *)(*(int *)(iVar5 + 0x14) + 0x18);
  iVar7 = *(byte *)(*(int *)(iVar5 + 0x18) + 1) + 1;
  iVar5 = iGp0000034c + param_1 * 0xb8;
  sVar4 = (short)(param_2 >> 1);
  sVar2 = (short)(iVar6 * 3 + (iVar6 * iVar7 >> 3) >> 2);
  if (param_2 < 0) {
    sVar1 = *(short *)(iVar5 + 8);
    if (sVar1 < 1) {
      if (param_2 < (int)sVar1 << 1) {
        sVar4 = (short)((uint)(-(int)sVar2 * iVar7) >> 8);
        if (-(int)sVar2 < param_2) {
          sVar4 = (short)((uint)(param_2 * iVar7) >> 8);
        }
        sVar4 = sVar1 + sVar4;
      }
    }
    else {
      sVar4 = sVar1 >> 1;
    }
    *(short *)(iVar5 + 8) = sVar4;
    if ((int)*(short *)(iVar5 + 8) < -(int)sVar2) {
      *(short *)(iVar5 + 8) = -sVar2;
    }
  }
  else {
    sVar1 = *(short *)(iVar5 + 8);
    sVar3 = sVar1 >> 1;
    if ((-2 < sVar1) && (sVar3 = sVar4, (int)sVar1 << 1 < param_2)) {
      sVar4 = (short)((uint)(param_2 * iVar7) >> 8);
      if (sVar2 <= param_2) {
        sVar4 = (short)((uint)(sVar2 * iVar7) >> 8);
      }
      sVar3 = sVar1 + 1 + sVar4;
    }
    *(short *)(iVar5 + 8) = sVar3;
    if (sVar2 < *(short *)(iVar5 + 8)) {
      *(short *)(iVar5 + 8) = sVar2;
    }
  }
  return (int)*(short *)(iVar5 + 8);
}



/* 80044884 */
/* upstream candidate. Purpose unresolved */


int resident_turn_pitch_80044884(int param_1,int param_2)

{
  short sVar1;
  bool bVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = iGp0000034c + param_1 * 0xb8;
  iVar6 = param_1 * 0x40 + iGp00000384;
  iVar8 = *(int *)(iVar6 + 0x14);
  sVar4 = (short)(param_2 >> 1);
  if (param_2 < 0) {
    sVar1 = *(short *)(iVar7 + 4);
    if (sVar1 < 1) {
      if ((int)sVar1 << 1 <= param_2) goto LAB_800449ac;
      if (param_2 <= *(short *)(iVar8 + 0x1c)) {
        param_2 = (int)*(short *)(iVar8 + 0x1c);
      }
      if ((*(uint *)(iGp000002e0 + 0xc) & 3) <= (uint)*(byte *)(*(int *)(iVar6 + 0x18) + 1)) {
        sVar4 = sVar1 + (short)(param_2 >> 4);
        goto LAB_800449ac;
      }
    }
    else {
      sVar4 = sVar1 >> 1;
LAB_800449ac:
      *(short *)(iVar7 + 4) = sVar4;
    }
    bVar2 = *(short *)(iVar7 + 4) < *(short *)(iVar8 + 0x1c);
    uVar5 = *(undefined2 *)(iVar8 + 0x1c);
    goto LAB_800449c4;
  }
  sVar1 = *(short *)(iVar7 + 4);
  sVar3 = sVar1 >> 1;
  if ((sVar1 < -1) || (sVar3 = sVar4, param_2 <= (int)sVar1 << 1)) {
LAB_80044924:
    *(short *)(iVar7 + 4) = sVar3;
  }
  else {
    if (*(short *)(iVar8 + 0x1a) <= param_2) {
      param_2 = (int)*(short *)(iVar8 + 0x1a);
    }
    if ((*(uint *)(iGp000002e0 + 0xc) & 3) <= (uint)*(byte *)(*(int *)(iVar6 + 0x18) + 1)) {
      sVar3 = sVar1 + 1 + (short)(param_2 >> 4);
      goto LAB_80044924;
    }
  }
  bVar2 = *(short *)(iVar8 + 0x1a) < *(short *)(iVar7 + 4);
  uVar5 = *(undefined2 *)(iVar8 + 0x1a);
LAB_800449c4:
  if (bVar2) {
    *(undefined2 *)(iVar7 + 4) = uVar5;
  }
  return (int)*(short *)(iVar7 + 4);
}



/* 800449dc */
/* upstream candidate. Purpose unresolved */


int resident_turn_yaw_800449dc(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = iGp0000034c + param_1 * 0xb8;
  iVar2 = *(int *)(param_1 * 0x40 + iGp00000384 + 0x14);
  if (param_2 == 0) {
    *(undefined2 *)(iVar1 + 6) = 0;
  }
  else {
    if (param_2 < 1) {
      if (param_2 <= -(int)*(short *)(iVar2 + 0x1e)) {
        *(short *)(iVar1 + 6) = -*(short *)(iVar2 + 0x1e);
        goto LAB_80044a60;
      }
    }
    else if (*(short *)(iVar2 + 0x1e) <= param_2) {
      *(undefined2 *)(iVar1 + 6) = *(undefined2 *)(iVar2 + 0x1e);
      goto LAB_80044a60;
    }
    *(short *)(iVar1 + 6) = (short)param_2;
  }
LAB_80044a60:
  return (int)*(short *)(iVar1 + 6);
}



/* 80044a6c */
/* upstream candidate. Purpose unresolved */


void resident_ai_steer_80044a6c(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = iGp0000034c + param_1 * 0xb8;
  iVar2 = *(int *)(param_1 * 4 + iGp000002e8);
  if ((*(int *)(&DAT_800c6ed0 + param_1 * 4) != 0) &&
     (*(int *)(*(int *)(&DAT_800c6ed0 + param_1 * 4) + 4) < 0x4000)) {
    if (0x7ff < *(short *)(iVar3 + 0x80)) {
      *(byte *)(iVar2 + 5) = *(byte *)(iVar2 + 5) | 8;
    }
    iVar1 = (int)*(short *)(iVar3 + 0x84);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    if (0xfff < iVar1) {
      *(byte *)(iVar2 + 5) = *(byte *)(iVar2 + 5) | 8;
    }
    if ((*(short *)(iVar3 + 0x80) != 0) || (*(short *)(iVar3 + 0x84) != 0)) goto LAB_80044b60;
  }
  *(byte *)(iVar2 + 5) = *(byte *)(iVar2 + 5) & 0xf7;
LAB_80044b60:
  iVar1 = resident_turn_pitch_80044884(param_1,(int)*(short *)(iVar3 + 0x80));
  if (iVar1 != 0) {
    *(short *)(iVar2 + 0x30) = (short)iVar1;
    *(uint *)(iVar2 + 0x54) = *(uint *)(iVar2 + 0x54) | 0x800000;
    *(short *)(iVar3 + 0x80) = *(short *)(iVar3 + 0x80) - (short)iVar1;
  }
  iVar1 = resident_turn_roll_8004470c(param_1,(int)*(short *)(iVar3 + 0x84));
  if (iVar1 != 0) {
    *(short *)(iVar2 + 0x1c) = *(short *)(iVar2 + 0x1c) + (short)iVar1;
    *(short *)(iVar3 + 0x84) = *(short *)(iVar3 + 0x84) - (short)iVar1;
  }
  iVar1 = resident_turn_yaw_800449dc(param_1,(int)*(short *)(iVar3 + 0x82));
  if (iVar1 != 0) {
    *(short *)(iVar2 + 0x32) = (short)iVar1;
    *(uint *)(iVar2 + 0x54) = *(uint *)(iVar2 + 0x54) | 0x800000;
    *(short *)(iVar3 + 0x82) = *(short *)(iVar3 + 0x82) - (short)iVar1;
  }
  resident_angles_wrap_8004463c(iVar2 + 0x18);
  return;
}



/* 80044c28 */
/* upstream candidate. switch dispatch / visible returns 1, 0 */


undefined4 resident_ai_speed_80044c28(int param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  undefined auStack_28 [4];
  uint local_24;
  undefined auStack_20 [8];
  
  iVar8 = iGp0000034c + param_1 * 0xb8;
  puVar9 = *(uint **)(param_1 * 4 + iGp000002e8);
  iVar4 = param_1 * 0x40 + iGp00000384;
  iVar7 = *(int *)(iVar4 + 0x14);
  if (*(int *)(&DAT_800c6ed0 + param_1 * 4) == 0) {
    return 1;
  }
  iVar10 = *(int *)(iVar7 + 0x10);
  iVar4 = *(byte *)(*(int *)(iVar4 + 0x18) + 1) + 1;
  resident_speed_limits_8006ec70(puVar9[3],auStack_28,&local_24,auStack_20);
  uVar5 = *(uint *)(iVar7 + 0xc);
  uVar6 = *(uint *)(iVar7 + 8);
  uVar3 = *(uint *)(iVar7 + 4);
  switch(*(undefined *)(iVar8 + 0x61)) {
  case 0:
    goto switchD_80044cf0_caseD_0;
  case 1:
    local_24 = *(uint *)(iVar7 + 8);
    bVar1 = (int)uVar6 < (int)local_24;
    break;
  case 2:
    local_24 = *(uint *)(iVar7 + 0xc);
    bVar1 = (int)uVar6 < (int)local_24;
    break;
  case 3:
switchD_80044cf0_caseD_3:
    bVar1 = (int)uVar6 < (int)local_24;
    break;
  case 4:
    if ((*(byte *)(iVar8 + 0x3f) == 0) || (*(char *)(iVar8 + 0x60) == '\0')) {
      if (-1 < *(int *)(iVar8 + 0x94)) {
        iVar7 = *(int *)(iVar8 + 0x88);
        goto LAB_80044d98;
      }
      goto switchD_80044cf0_caseD_3;
    }
    if (((*puVar9 & 0x40) != 0) && (-1 < *(int *)(iVar8 + 0x94))) {
      iVar7 = *(int *)(iVar8 + 0x88);
      local_24 = *(uint *)(*(int *)((uint)*(byte *)(iVar8 + 0x3f) * 4 + iGp000002e8) + 0x28);
LAB_80044d98:
      uVar3 = local_24 + iVar7 * 8;
      goto switchD_80044cf0_caseD_b;
    }
    goto switchD_80044cf0_caseD_0;
  case 5:
    iVar10 = 0x100;
    iVar4 = 8;
    if (*(byte *)(iVar8 + 0x3f) != 0) {
      local_24 = *(uint *)(*(int *)((uint)*(byte *)(iVar8 + 0x3f) * 4 + iGp000002e8) + 0x28);
    }
    if (*(int *)(iVar8 + 0x94) < 0) goto LAB_80044e60;
LAB_80044e6c:
    iVar7 = *(int *)(iVar8 + 0x88);
    iVar2 = *(int *)(iVar8 + 0x88);
    goto code_r0x80044e78;
  case 6:
    if (-1 < *(int *)(iVar8 + 0x94)) {
      uVar3 = *(int *)(*(int *)((uint)*(byte *)(iVar8 + 0x3f) * 4 + iGp000002e8) + 0x28) +
              *(int *)(iVar8 + 0x88);
      goto switchD_80044cf0_caseD_b;
    }
switchD_80044cf0_caseD_0:
    local_24 = *(uint *)(iVar7 + 4);
    bVar1 = (int)uVar6 < (int)local_24;
    break;
  case 7:
    if (*(byte *)(iVar8 + 0x3f) != 0) {
      local_24 = *(uint *)(*(int *)((uint)*(byte *)(iVar8 + 0x3f) * 4 + iGp000002e8) + 0x28);
    }
    if (-1 < *(int *)(iVar8 + 0x94)) goto LAB_80044e6c;
LAB_80044e60:
    iVar2 = *(int *)(iVar8 + 0x88);
    iVar7 = -iVar2;
code_r0x80044e78:
    if (0x4000 < iVar2) {
      iVar7 = iVar7 << 3;
    }
    uVar3 = local_24 + iVar7;
  default:
switchD_80044cf0_caseD_b:
    bVar1 = (int)uVar6 < (int)uVar3;
    local_24 = uVar3;
    break;
  case 8:
    iVar10 = 0x100;
    iVar4 = 8;
    uVar3 = local_24 - ((int)local_24 >> 3);
    goto switchD_80044cf0_caseD_b;
  case 9:
    goto LAB_80044f74;
  case 10:
    iVar10 = 0x100;
    iVar4 = 8;
    uVar3 = uVar5;
    uVar5 = 0;
    goto switchD_80044cf0_caseD_b;
  }
  uVar3 = uVar6;
  if ((!bVar1) && (uVar3 = local_24, (int)local_24 < (int)uVar5)) {
    uVar3 = uVar5;
  }
  iVar7 = *(int *)(iVar8 + 0x14);
  if ((iVar7 < (int)(uVar3 - puVar9[10])) || (iVar4 = -iVar4, (int)(uVar3 - puVar9[10]) < iVar7)) {
    *(int *)(iVar8 + 0x14) = iVar7 + iVar4;
    iVar7 = *(int *)(iVar8 + 0x14);
  }
  if (iVar10 < iVar7) {
    *(int *)(iVar8 + 0x14) = iVar10;
  }
  else if (iVar7 < -iVar10) {
    *(int *)(iVar8 + 0x14) = -iVar10;
  }
  puVar9[0x15] = puVar9[0x15] | 0x200000;
  uVar3 = puVar9[10] + *(int *)(iVar8 + 0x14);
  puVar9[10] = uVar3;
  if ((int)uVar6 < (int)uVar3) {
    puVar9[10] = uVar6;
  }
  else {
    if ((int)uVar5 <= (int)uVar3) {
      return 0;
    }
    puVar9[10] = uVar5;
  }
LAB_80044f74:
  return 0;
}



/* 80044f94 */
/* upstream candidate. invokes ApplyMatrixLV */


void resident_to_local_80044f94(int *param_1,int *param_2,VECTOR *param_3)

{
  MATRIX MStack_40;
  VECTOR local_20;
  
  resident_rot_matrix_yxz_t_800308f0(param_1 + 4,&MStack_40);
  local_20.vx = *param_2 - *param_1 >> 0xc;
  local_20.vy = param_2[1] - param_1[1] >> 0xc;
  local_20.vz = param_2[2] - param_1[2] >> 0xc;
  ApplyMatrixLV(&MStack_40,&local_20,param_3);
  return;
}



/* 80045024 */
/* upstream candidate. invokes ApplyMatrixLV */


void resident_to_frame_80045024(int *param_1,MATRIX *param_2,int *param_3,VECTOR *param_4)

{
  VECTOR local_18;
  
  local_18.vx = *param_3 - *param_1 >> 0xc;
  local_18.vy = param_3[1] - param_1[1] >> 0xc;
  local_18.vz = param_3[2] - param_1[2] >> 0xc;
  ApplyMatrixLV(param_2,&local_18,param_4);
  return;
}



/* 80045090 */
/* upstream candidate. invokes SquareRoot0 */


int resident_off_axis_angle_80045090(int *param_1)

{
  long lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = *param_1;
  iVar5 = param_1[1];
  iVar2 = iVar4;
  if (iVar4 < 0) {
    iVar2 = -iVar4;
  }
  iVar3 = iVar5;
  if (iVar5 < 0) {
    iVar3 = -iVar5;
  }
  if (iVar2 + iVar3 < 0x58000) {
    iVar6 = 3;
    if (iVar2 + iVar3 < 0xb000) {
      iVar6 = 0;
    }
    lVar1 = SquareRoot0((iVar4 >> iVar6) * (iVar4 >> iVar6) + (iVar5 >> iVar6) * (iVar5 >> iVar6));
    iVar6 = lVar1 << iVar6;
  }
  else {
    iVar6 = 0x100000;
  }
  iVar2 = resident_ratan2_80030d54(iVar6,param_1[2]);
  if (iVar2 < 0) {
    iVar2 = -iVar2;
  }
  return iVar2;
}



/* 80045148 */
/* upstream candidate. Purpose unresolved */


int resident_off_axis_angle_max_80045148(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1[1];
  iVar2 = *param_1;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  if (iVar2 < 0) {
    iVar2 = -iVar2;
  }
  if (iVar1 < iVar2) {
    iVar1 = iVar2;
  }
  iVar1 = resident_ratan2_80030d54(iVar1,param_1[2]);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}



/* 800451ac */
/* upstream candidate. visible returns 0 / invokes ApplyMatrixLV */


undefined4 resident_from_local_800451ac(int *param_1,VECTOR *param_2,VECTOR *param_3)

{
  MATRIX MStack_30;
  
  resident_rot_matrix_yxz_80030778(param_1 + 4,&MStack_30);
  ApplyMatrixLV(&MStack_30,param_2,param_3);
  param_3->vx = param_3->vx + *param_1;
  param_3->vy = param_3->vy + param_1[1];
  param_3->vz = param_3->vz + param_1[2];
  return 0;
}



/* 80045240 */
/* upstream candidate. Purpose unresolved */


void resident_relations_update_80045240(void)

{
  resident_relations_to_player_80045278();
  resident_relations_follow_links_8004c5b8();
  resident_ai_targets_update_800455b8();
  resident_relations_timers_80045768();
  return;
}



/* 80045278 */
/* upstream candidate. loop / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_relations_to_player_80045278(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  
  uVar6 = 2;
  iVar7 = *piGp000002e8;
  resident_rot_matrix_yxz_t_800308f0(iVar7 + 0x18);
  iVar3 = 8;
  do {
    puVar5 = *(uint **)(iVar3 + (int)piGp000002e8);
    uVar2 = *puVar5;
    puVar4 = *(uint **)(&DAT_800c6ed0 + iVar3);
    *puVar5 = uVar2 & 0xffffdfff;
    if (((~(uVar2 & 0xffffdfff) & 0x4000) == 0) &&
       ((*(uint *)(&DAT_800c6fd0 + iVar3) & 0x400000) == 0)) {
      *puVar4 = 0;
      if (puVar4[1] == 0x100000) {
        if (uVar6 == (*(uint *)(iGp000002e0 + 0xc) & 0x3f)) {
LAB_80045388:
          uVar2 = resident_distance_80083dfc(puVar5 + 2,iVar7 + 8);
          puVar4[1] = uVar2;
          if ((int)uVar6 < 0x20) {
            if ((int)uVar2 < 34000) {
LAB_800453c4:
              *puVar4 = *puVar4 | 0x80;
            }
          }
          else if ((int)uVar2 < 0x3000) goto LAB_800453c4;
          if ((int)puVar4[1] < 0x8000) {
            *puVar4 = *puVar4 | 1;
            *puVar5 = *puVar5 | 0x2000;
            if ((int)puVar4[1] < 0x8000) {
              *puVar4 = *puVar4 | 0x1000000;
              resident_to_frame_80045024(iVar7 + 8,0x800c6ea0,puVar5 + 2,puVar4 + 2);
              sVar1 = resident_off_axis_angle_80045090(puVar4 + 2);
              *(short *)(puVar4 + 6) = sVar1;
              if (sVar1 < 0x600) {
                *puVar4 = *puVar4 | 2;
              }
              if (((int)puVar4[1] < 0x3000) && (*(short *)(puVar4 + 6) < 0x600)) {
                *puVar4 = *puVar4 | 0x40;
              }
              if (((int)puVar4[1] < 0x2000) && (*(short *)(puVar4 + 6) < 0x600)) {
                *puVar4 = *puVar4 | 4;
              }
              if ((int)puVar4[1] < _DAT_800c6ec4) {
                uVar2 = *puVar4;
                *puVar4 = uVar2 | 0x100;
                if (*(short *)(puVar4 + 6) < _DAT_800c6ec0) {
                  *puVar4 = uVar2 | 0x108;
                }
                if (*(short *)(puVar4 + 6) < 0x600) {
                  *puVar4 = *puVar4 | 0x10;
                }
              }
              if (((int)puVar4[1] < _DAT_800c6ec8) && ((*puVar4 & 2) != 0)) {
                *puVar4 = *puVar4 | 0x20;
              }
            }
          }
        }
      }
      else if (((int)puVar4[1] < 0x84d1) || ((uVar6 & 0xf) == (*(uint *)(iGp000002e0 + 0xc) & 0xf)))
      goto LAB_80045388;
    }
    uVar6 = uVar6 + 1;
    iVar3 = uVar6 * 4;
    if (0x3f < (int)uVar6) {
      return 0;
    }
  } while( true );
}



/* 800455b8 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_ai_targets_update_800455b8(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = 2;
  puVar6 = (uint *)&DAT_800c6fd8;
  iVar8 = 0x170;
  do {
    puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
    iVar3 = iGp0000034c + iVar8;
    if ((~*puVar5 & 0xc000) == 0) {
      if ((*puVar6 & 0x20) != 0) {
        uVar2 = resident_distance_80083dfc(puVar5 + 2,iVar3 + 0x68);
        *(undefined4 *)(iVar3 + 0x88) = uVar2;
        resident_to_local_80044f94(puVar5 + 2,iVar3 + 0x68,iVar3 + 0x8c);
        uVar1 = resident_off_axis_angle_80045090(iVar3 + 0x8c);
        *(undefined2 *)(iVar3 + 0x9c) = uVar1;
        *puVar6 = *puVar6 & 0xffffffdf;
      }
      if (*(byte *)(iVar3 + 0x60) == 0xff) {
        *(undefined4 *)(iVar3 + 0xa0) = *(undefined4 *)(iVar3 + 0x88);
        *(undefined4 *)(iVar3 + 0xa4) = *(undefined4 *)(iVar3 + 0x8c);
        *(undefined4 *)(iVar3 + 0xa8) = *(undefined4 *)(iVar3 + 0x90);
        *(undefined4 *)(iVar3 + 0xac) = *(undefined4 *)(iVar3 + 0x94);
        *(undefined4 *)(iVar3 + 0xb0) = *(undefined4 *)(iVar3 + 0x98);
        *(undefined2 *)(iVar3 + 0xb6) = 0;
        *(undefined2 *)(iVar3 + 0xb4) = *(undefined2 *)(iVar3 + 0x9c);
      }
      else {
        iVar4 = *(int *)((uint)*(byte *)(iVar3 + 0x60) * 4 + iGp000002e8) + 8;
        uVar2 = resident_distance_80083dfc(puVar5 + 2,iVar4);
        *(undefined4 *)(iVar3 + 0xa0) = uVar2;
        resident_to_local_80044f94(puVar5 + 2,iVar4,iVar3 + 0xa4);
        uVar1 = resident_off_axis_angle_80045090(iVar3 + 0xa4);
        *(undefined2 *)(iVar3 + 0xb4) = uVar1;
        if (*(int *)(iVar3 + 0xa0) < 0x2000) {
          *(short *)(iVar3 + 0xb6) = *(short *)(iVar3 + 0xb6) + 0x10;
        }
      }
    }
    puVar6 = puVar6 + 1;
    iVar7 = iVar7 + 1;
    iVar8 = iVar8 + 0xb8;
  } while (iVar7 < 0x20);
  return 0;
}



/* 80045768 */
/* upstream candidate. loop / visible returns 0 */


undefined4 resident_relations_timers_80045768(void)

{
  short sVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint **ppuVar5;
  int iVar6;
  uint **ppuVar7;
  
  iVar4 = 2;
  ppuVar7 = (uint **)&DAT_800c6ed8;
  iVar6 = iGp00000384 + 0x80;
  ppuVar5 = (uint **)(iGp000002e8 + 8);
  do {
    puVar3 = *ppuVar7;
    if (((~**ppuVar5 & 0xc000) == 0) && (puVar3 != (uint *)0x0)) {
      if ((*puVar3 & 0x40) == 0) {
        *(undefined2 *)((int)puVar3 + 0x1e) = 0;
      }
      else if (*(short *)((int)puVar3 + 0x1e) < 0x7fff) {
        *(short *)((int)puVar3 + 0x1e) = *(short *)((int)puVar3 + 0x1e) + 1;
      }
      if ((*puVar3 & 8) == 0) {
        *(undefined2 *)(puVar3 + 7) = 0;
      }
      else if (*(short *)(puVar3 + 7) < 0x7fff) {
        *(short *)(puVar3 + 7) = *(short *)(puVar3 + 7) + 1;
      }
      if (iVar4 < 0x20) {
        if ((*puVar3 & 4) == 0) {
          *(undefined2 *)((int)puVar3 + 0x1a) = 0;
        }
        else {
          iVar2 = *(int *)(iVar6 + 0x18);
          sVar1 = *(short *)((int)puVar3 + 0x1a) + 1;
          *(short *)((int)puVar3 + 0x1a) = sVar1;
          if (*(short *)(iVar2 + 0xc) <= sVar1) {
            *puVar3 = *puVar3 | 0x2000000;
          }
        }
      }
    }
    iVar6 = iVar6 + 0x40;
    ppuVar7 = ppuVar7 + 1;
    iVar4 = iVar4 + 1;
    ppuVar5 = ppuVar5 + 1;
  } while (iVar4 < 0x40);
  return 0;
}



/* 80045898 */
/* upstream candidate. Purpose unresolved */


void resident_sim_step2_80045898(void)

{
  resident_death_timers_800458d0();
  resident_damage_apply_80045a40();
  resident_links_propagate_8004c3c4();
  resident_pairs_cleanup_80046030();
  return;
}



/* 800458d0 */
/* upstream candidate. loop */


void resident_death_timers_800458d0(void)

{
  char cVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  
  iVar4 = 2;
  puVar3 = (uint *)&DAT_800c6fd8;
  do {
    puVar2 = *(uint **)(iVar4 * 4 + iGp000002e8);
    if (((~*puVar3 & 4) == 0) &&
       ((cVar1 = *(char *)(iVar4 + -0x7ff38f30), cVar1 == '\0' ||
        (*(char *)(iVar4 + -0x7ff38f30) = cVar1 + -1, cVar1 == '\x01')))) {
      *puVar3 = *puVar3 & 0xfffffffb;
      *puVar2 = *puVar2 & 0xffffbfff;
    }
    iVar4 = iVar4 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar4 < 0x40);
  return;
}



/* 8004596c */
/* upstream candidate. loop */


void resident_wrecks_clear_8004596c(void)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  
  iVar2 = 2;
  puVar3 = (uint *)&DAT_800c6fd8;
  do {
    if ((*puVar3 & 2) != 0) {
      resident_entity_destroy_80038320(iVar2);
    }
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x20);
  iVar2 = 2;
  puVar3 = (uint *)&DAT_800c6fd8;
  do {
    puVar1 = *(uint **)(iVar2 * 4 + iGp000002e8);
    if ((*puVar3 & 4) != 0) {
      *(undefined *)(iVar2 + -0x7ff38f30) = 0;
      *puVar3 = *puVar3 & 0xfffffffb;
      *puVar1 = *puVar1 & 0xffffbfff;
    }
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x40);
  return;
}



/* 80045a40 */
/* upstream candidate. loop */


void resident_damage_apply_80045a40(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  
  iVar7 = 2;
  puVar8 = (uint *)&DAT_800c6fd8;
  iVar9 = 8;
  do {
    puVar5 = *(uint **)(iVar9 + iGp000002e8);
    if ((((~*puVar5 & 0x200) == 0) && ((~*puVar8 & 1) == 0)) &&
       (*(short *)((int)puVar5 + 0x4e) < 10000)) {
      uVar3 = puVar5[0x15];
      uVar6 = puVar5[0x14] & 0x3f;
      if ((uVar3 & 0x3f) != 0) {
        if ((((*(uint *)(iGp000002e0 + 4) & 4) != 0) && (*(short *)(iGp000002ec + 0x38c) != 0xd)) &&
           ((*(short *)(iGp000002ec + 0x38c) != 0x16 || (*(short *)(puVar5 + 0x12) != 0x46)))) {
          if (uVar6 == 0) {
            iVar2 = 0;
            if ((uVar3 & 1) == 0) {
              if ((uVar3 & 2) == 0) {
                if ((uVar3 & 4) == 0) {
                  if ((uVar3 & 8) == 0) {
                    if ((uVar3 & 0x10) == 0) {
                      if ((uVar3 & 0x20) != 0) {
                        iVar2 = 0x82;
                      }
                    }
                    else {
                      iVar2 = 0x20;
                    }
                  }
                  else {
                    iVar2 = 0x12;
                  }
                }
                else {
                  iVar2 = 0x32;
                }
              }
              else {
                iVar2 = 0x10;
              }
            }
            else {
              iVar2 = 10;
            }
            sVar1 = (short)iVar2;
            if (*(int *)(iGp000002ec + 0x394) == 0) {
              sVar1 = (short)(iVar2 << 1);
            }
            sVar1 = *(short *)((int)puVar5 + 0x4e) - sVar1;
          }
          else {
            if (uVar6 < 0x20) {
              iVar2 = *(int *)(uVar6 * 0x40 + iGp00000384 + 0x20);
            }
            else {
              if (0x3f < uVar6) goto LAB_80045c20;
              iVar2 = *(int *)(uVar6 * 0x28 + iGp00000388 + -0x4f0);
            }
            if (iVar2 == 0) goto LAB_80045c20;
            sVar1 = *(short *)((int)puVar5 + 0x4e) - *(short *)(iVar2 + 2);
          }
          *(short *)((int)puVar5 + 0x4e) = sVar1;
        }
LAB_80045c20:
        if (*(short *)((int)puVar5 + 0x4e) < 1) {
          if (*(short *)(iGp000002ec + 0x38c) == 0x2a) {
            uVar4 = 0x58;
          }
          else {
            uVar4 = 0x1d;
            if (iVar7 < 0x20) {
              uVar4 = 0x1b;
            }
          }
          resident_sound_at_8002f3c0(uVar4,puVar5 + 2,0);
        }
        uVar3 = puVar5[0x15];
      }
      if ((uVar3 & 0x7fc0) != 0) {
        if (((*(uint *)(iGp000002e0 + 4) & 4) != 0) &&
           (((*(short *)(iGp000002ec + 0x38c) != 0x16 || (*(short *)(puVar5 + 0x12) != 0x46)) ||
            ((~uVar3 & 0x4000) == 0)))) {
          if (uVar6 == 0) {
            uVar3 = puVar5[0x15];
            iVar2 = 0;
            if ((uVar3 & 0x40) == 0) {
              if ((uVar3 & 0x80) == 0) {
                if ((uVar3 & 0x100) == 0) {
                  if ((uVar3 & 0x200) == 0) {
                    if (((uVar3 & 0x400) == 0) && ((uVar3 & 0x800) == 0)) {
                      if (((uVar3 & 0x1000) != 0) || ((uVar3 & 0x2000) != 0)) goto LAB_80045d3c;
                      if ((uVar3 & 0x4000) == 0) goto LAB_80045d50;
                    }
                    iVar2 = (int)*(short *)((int)puVar5 + 0x4e);
                  }
                  else {
                    iVar2 = 0xd2;
                  }
                }
                else {
                  iVar2 = 0x28;
                }
              }
              else {
                iVar2 = 0x5a;
              }
            }
            else {
LAB_80045d3c:
              iVar2 = 0x46;
            }
LAB_80045d50:
            sVar1 = (short)iVar2;
            if (*(int *)(iGp000002ec + 0x394) == 0) {
              sVar1 = (short)(iVar2 << 1);
            }
            sVar1 = *(short *)((int)puVar5 + 0x4e) - sVar1;
          }
          else {
            if (uVar6 < 0x20) {
              iVar2 = *(int *)(uVar6 * 0x40 + iGp00000384 + 0x1c);
            }
            else {
              if (0x3f < uVar6) goto LAB_80045dd8;
              iVar2 = *(int *)(uVar6 * 0x28 + iGp00000388 + -0x4f0);
            }
            if (iVar2 == 0) goto LAB_80045dd8;
            sVar1 = *(short *)((int)puVar5 + 0x4e) - *(short *)(iVar2 + 2);
          }
          *(short *)((int)puVar5 + 0x4e) = sVar1;
        }
LAB_80045dd8:
        if ((puVar5[0x15] & 0x4000) == 0) {
          if (*(short *)(iGp000002ec + 0x38c) == 0x2a) {
            uVar4 = 0x58;
          }
          else {
            uVar4 = 0x1d;
            if (iVar7 < 0x20) {
              uVar4 = 0x1b;
            }
          }
          resident_sound_at_8002f3c0(uVar4,puVar5 + 2,0);
        }
      }
      if ((puVar5[0x15] & 0x8000) == 0) {
LAB_80045e6c:
        if (((((*puVar8 & 0x800000) != 0) && (0 < *(short *)((int)puVar5 + 0x4e))) &&
            ((puVar5[0x15] & 0x7fc0) != 0)) && ((*puVar5 & 0x80) != 0)) {
          resident_radio_call_80048c0c(9,0,*(undefined *)(*(int *)(uVar6 * 0x40 + iGp00000384 + 0x10) + 3));
        }
      }
      else if ((*puVar8 & 0x800000) != 0) {
        resident_radio_call_80048c0c(5,0,*(undefined *)(*(int *)(iVar7 * 0x40 + iGp00000384 + 0x10) + 3));
        goto LAB_80045e6c;
      }
      if ((puVar5[0x15] & 0x7fff) != 0) {
        if (((uVar6 < 0x20) && ((*(uint *)(&DAT_800c6fd0 + uVar6 * 4) & 0x800000) != 0)) &&
           (*(short *)((int)puVar5 + 0x4e) < 1)) {
          resident_radio_call_80048c0c(4,0,*(undefined *)(*(int *)(uVar6 * 0x40 + iGp00000384 + 0x10) + 3));
        }
        sVar1 = *(short *)(iGp000002ec + 0x38c);
        if ((((sVar1 == 9) || (sVar1 == 0x29)) || (sVar1 == 0x2b)) && ((*puVar5 & 0x40) != 0)) {
          uVar4 = 8;
          if ((*(short *)((int)puVar5 + 0x4e) < 0x15) ||
             (uVar4 = 0x24, *(short *)((int)puVar5 + 0x4e) < 0x3c)) {
            resident_message_show_8004ceb0(uVar4);
          }
        }
      }
      puVar5[0x15] = puVar5[0x15] & 0xffff8000;
    }
    puVar8 = puVar8 + 1;
    iVar7 = iVar7 + 1;
    iVar9 = iVar9 + 4;
    if (0x3f < iVar7) {
      return;
    }
  } while( true );
}



/* 80045ff0 */
/* upstream candidate. loop */


void resident_pairs_reset_80045ff0(void)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = &DAT_800c6d80;
  do {
    *puVar1 = 0;
    puVar1[3] = 0xff;
    puVar1[2] = 0xff;
    puVar1[1] = 0xff;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 < 0x40);
  DAT_800c6d80 = 0xff;
  return;
}



/* 80046030 */
/* upstream candidate. loop */


void resident_pairs_cleanup_80046030(void)

{
  char *pcVar1;
  uint *puVar2;
  int iVar3;
  
  iVar3 = 2;
  puVar2 = (uint *)&DAT_800c6fd8;
  pcVar1 = &DAT_800c6d88;
  do {
    if (*pcVar1 == '\0') {
      if ((*puVar2 & 1) != 0) {
        *pcVar1 = -1;
      }
    }
    else if ((~*puVar2 & 1) != 0) {
      resident_pair_remove_8004651c(iVar3);
    }
    puVar2 = puVar2 + 1;
    iVar3 = iVar3 + 1;
    pcVar1 = pcVar1 + 4;
  } while (iVar3 < 0x40);
  if (DAT_800c6d81 != -1) {
    if (DAT_800c6d81 == DAT_800c6d82) {
      resident_pair_drop_target_800464b0(DAT_800c6d82);
    }
    if (DAT_800c6d81 == DAT_800c6d83) {
      resident_pair_drop_target_800464b0(DAT_800c6d83);
    }
  }
  return;
}



/* 80046124 */
/* upstream candidate. loop */


undefined4 resident_ground_pick_target_80046124(uint param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  undefined *puVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  
  puVar11 = *(uint **)(param_1 * 4 + iGp000002e8);
  uVar2 = 0xff;
  if (param_1 == (*(uint *)(iGp000002e0 + 0xc) & 0x3f)) {
    iVar10 = 0x100000;
    uVar13 = *puVar11 & 0x1c0;
    uVar9 = 0xff;
    if (((*puVar11 & 0x80) != 0) &&
       ((((cVar1 = DAT_800c6d82, *(int *)(iGp000002ec + 0x394) != 0 &&
          (cVar1 = DAT_800c6d83, DAT_800c6d82 == -1)) || (cVar1 == -1)) && (DAT_800c6d81 != param_1)
        ))) {
      uVar9 = 0;
    }
    if (uVar9 == 0xff) {
      uVar7 = 2;
      puVar8 = &DAT_800c6d88;
      puVar12 = (uint *)&DAT_800c6fd8;
      do {
        if (param_1 != uVar7) {
          puVar6 = *(uint **)(uVar7 * 4 + iGp000002e8);
          if ((((((~*puVar6 & 0x4000) == 0) && (uVar5 = *puVar12, (uVar5 & 1) != 0)) &&
               ((uVar4 = *puVar6 & 0x1c0, (uVar5 & 0x800000) == 0 &&
                ((uVar4 != uVar13 && (uVar4 != 0x100)))))) &&
              ((puVar8[2] == -1 || (puVar8[3] == -1)))) &&
             ((((byte)(&DAT_800c6d82)[param_1 * 4] != uVar7 &&
               ((byte)(&DAT_800c6d83)[param_1 * 4] != uVar7)) &&
              ((uVar13 != 0x40 ||
               (((uVar5 & 0x100) == 0 || (*(short *)(iGp000002ec + 0x38c) == 0x1e)))))))) {
            iVar3 = (int)(puVar11[2] - puVar6[2]) >> 0xc;
            if (iVar3 < 0) {
              iVar3 = -iVar3;
            }
            if (iVar3 <= iVar10) {
              iVar3 = (int)(puVar11[4] - puVar6[4]) >> 0xc;
              if (iVar3 < 0) {
                iVar3 = -iVar3;
              }
              if ((iVar3 <= iVar10) &&
                 (iVar3 = resident_distance_80083dfc(puVar11 + 2,puVar6 + 2), iVar3 < iVar10)) {
                uVar9 = uVar7;
                iVar10 = iVar3;
              }
            }
          }
        }
        puVar8 = puVar8 + 4;
        uVar7 = uVar7 + 1;
        puVar12 = puVar12 + 1;
      } while ((int)uVar7 < 0x40);
    }
    uVar2 = resident_pair_add_800463b8(param_1,uVar9);
  }
  return uVar2;
}



/* 800463b8 */
/* upstream candidate. visible returns 0xff, param_2 */


int resident_pair_add_800463b8(uint param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0xff) {
    return 0xff;
  }
  if ((param_2 == 0) && (DAT_800c6d81 == param_1)) {
LAB_80046468:
    param_2 = 0xff;
  }
  else {
    iVar1 = param_2 * 4;
    if ((&DAT_800c6d82)[iVar1] == -1) {
      (&DAT_800c6d82)[iVar1] = (char)param_1;
    }
    else if ((&DAT_800c6d83)[iVar1] == -1) {
      if ((*(int *)(iGp000002ec + 0x394) == 0) && (param_2 == 0)) {
        return 0xff;
      }
      (&DAT_800c6d83)[param_2 * 4] = (char)param_1;
    }
    else {
      if (param_1 != 0) goto LAB_80046468;
      resident_pair_drop_target_800464b0((&DAT_800c6d83)[iVar1]);
      (&DAT_800c6d83)[iVar1] = 0;
    }
    (&DAT_800c6d81)[param_1 * 4] = (char)param_2;
  }
  return param_2;
}



/* 800464b0 */
/* upstream candidate. visible returns 0xff */


undefined4 resident_pair_drop_target_800464b0(uint param_1)

{
  byte bVar1;
  int iVar2;
  
  if (param_1 != 0xff) {
    bVar1 = (&DAT_800c6d81)[param_1 * 4];
    (&DAT_800c6d81)[param_1 * 4] = 0xff;
    if (bVar1 != 0xff) {
      iVar2 = (uint)bVar1 * 4;
      if ((byte)(&DAT_800c6d82)[iVar2] == param_1) {
        (&DAT_800c6d82)[iVar2] = 0xff;
      }
      else if ((byte)(&DAT_800c6d83)[iVar2] == param_1) {
        (&DAT_800c6d83)[iVar2] = 0xff;
      }
      return 0xff;
    }
  }
  return 0xff;
}



/* 8004651c */
/* upstream candidate. visible returns 0xff */


undefined4 resident_pair_remove_8004651c(int param_1)

{
  byte bVar1;
  
  param_1 = param_1 * 4;
  bVar1 = (&DAT_800c6d82)[param_1];
  (&DAT_800c6d80)[param_1] = 0;
  (&DAT_800c6d82)[param_1] = 0xff;
  if (bVar1 != 0xff) {
    (&DAT_800c6d81)[(uint)bVar1 * 4] = 0xff;
  }
  bVar1 = (&DAT_800c6d83)[param_1];
  (&DAT_800c6d83)[param_1] = 0xff;
  if (bVar1 != 0xff) {
    (&DAT_800c6d81)[(uint)bVar1 * 4] = 0xff;
  }
  resident_pair_drop_target_800464b0();
  return 0xff;
}



/* 8004658c */
/* upstream candidate. Purpose unresolved */


void resident_sim_step5_8004658c(void)

{
  resident_entity_links_update_8004bed4();
  resident_relations_update_80045240();
  if (((*(uint *)(iGp000002e0 + 4) & 4) != 0) &&
     ((*(short *)(iGp000002ec + 0x38c) != 9 || (*(int *)(iGp000002e0 + 8) < 1)))) {
    resident_track_record_80048658();
  }
  return;
}



/* 80046600 */
/* upstream candidate. loop */


void resident_ai_deaths_80046600(void)

{
  uint uVar1;
  undefined4 uVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = 2;
  iVar6 = 0x80;
  puVar4 = (uint *)&DAT_800c6fd8;
  do {
    puVar3 = *(uint **)(iVar5 * 4 + iGp000002e8);
    if (((~*puVar4 & 1) == 0) && (*(short *)((int)puVar3 + 0x4e) < 1)) {
      if ((*puVar4 & 0x100) != 0) {
        *(char *)(iGp00000340 + 0x20) = *(char *)(iGp00000340 + 0x20) + '\x01';
      }
      if ((*puVar4 & 0x200) != 0) {
        *(char *)(iGp00000340 + 0x21) = *(char *)(iGp00000340 + 0x21) + '\x01';
      }
      if ((*puVar4 & 0x80000) == 0) {
        if (((((*puVar4 & 0x800) != 0) && ((puVar3[0x14] & 0x3f) == 0)) && ((~*puVar3 & 0x40) != 0))
           && (*(short *)(puVar3 + 0x12) != 0x2c)) {
          if ((*(byte *)(iGp000002ec + 0x39d) & 1) != 0) {
            resident_kill_camera_800797fc();
          }
          if ((*puVar3 & 0x80) != 0) {
            uVar2 = 7;
            if ((*(uint *)(iGp000002e0 + 0xc) & 7) == 0) {
              uVar2 = 6;
            }
            resident_message_show_8004ceb0(uVar2);
          }
        }
        resident_mission_log_kill_80048758(iVar5);
        resident_ai_slot_dead_800382d4(iVar5);
        if (*(int *)(iVar6 + iGp00000384 + 0x34) != 0) {
          resident_script_dispatch_80054ebc();
        }
      }
      else {
        resident_script_dispatch_80054ebc(*(undefined4 *)(iGp00000338 + 0x154));
        *(undefined2 *)((int)puVar3 + 0x4e) = **(undefined2 **)(iVar6 + iGp00000384 + 0x10);
        uVar1 = *puVar4;
        *puVar4 = uVar1 & 0xfff7ffff;
        if ((*(short *)(puVar3 + 0x12) == 0x1b) &&
           ((*(short *)(iGp000002ec + 0x38c) == 0x21 || (*(short *)(iGp000002ec + 0x38c) == 0x3a))))
        {
          *puVar4 = uVar1 & 0xfff7ffff | 0x800;
          resident_mission_log_kill_80048758(iVar5);
        }
      }
    }
    iVar6 = iVar6 + 0x40;
    iVar5 = iVar5 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar5 < 0x20);
  return;
}



/* 80046854 */
/* upstream candidate. loop */


void resident_ai_routes_80046854(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 2;
  iVar4 = 0x170;
  do {
    iVar2 = iGp0000034c + iVar4;
    if ((((~**(uint **)(iVar3 * 4 + iGp000002e8) & 0xc000) == 0) && (*(char *)(iVar2 + 0x1c) == -1))
       && (iVar1 = resident_route_next_80046928(iVar3), iVar1 == 0)) {
      *(undefined *)(iVar2 + 0x3d) = 0xff;
      *(undefined *)(iVar2 + 0x3c) = 0xff;
      *(undefined *)(iVar2 + 99) = 0xff;
      *(undefined *)(iVar2 + 0x62) = 0xff;
    }
    iVar3 = iVar3 + 1;
    iVar4 = iVar4 + 0xb8;
  } while (iVar3 < 0x20);
  if ((*(uint *)(iGp000002e0 + 4) & 0xe) != 0) {
    resident_formations_update_8004ba0c();
  }
  resident_link_flags_update_8004be34();
  return;
}



/* 80046928 */
/* upstream candidate. visible returns 1, 0 */


undefined4 resident_route_next_80046928(int param_1)

{
  undefined uVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  iVar5 = iGp00000384 + param_1 * 0x40;
  iVar4 = iGp0000034c + param_1 * 0xb8;
  iVar6 = *(int *)(iVar5 + 0x24) + 1;
  if (6 < *(int *)(iVar5 + 0x24)) {
    return 1;
  }
  uVar3 = (uint)*(byte *)(iVar5 + iVar6 + 0x28);
  if (uVar3 != 0xff) {
    *(int *)(iVar5 + 0x24) = iVar6;
    puVar2 = (undefined *)(iGp000003d4 + uVar3 * 0x20);
    *(undefined **)(iVar5 + 0x30) = puVar2;
    uVar1 = *puVar2;
    *(undefined *)(iVar4 + 0x1d) = 0;
    *(undefined *)(iVar4 + 0x1e) = 0;
    *(undefined *)(iVar4 + 0x1c) = uVar1;
    *(undefined *)(iVar4 + 0x1f) = puVar2[1];
    uVar7 = *(undefined4 *)(puVar2 + 0xc);
    uVar8 = *(undefined4 *)(puVar2 + 0x10);
    uVar9 = *(undefined4 *)(puVar2 + 0x14);
    *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(puVar2 + 8);
    *(undefined4 *)(iVar4 + 0x24) = uVar7;
    *(undefined4 *)(iVar4 + 0x28) = uVar8;
    *(undefined4 *)(iVar4 + 0x2c) = uVar9;
    *(undefined4 *)(iVar4 + 0x30) = *(undefined4 *)(puVar2 + 0x18);
    *(undefined4 *)(iVar4 + 0x34) = *(undefined4 *)(puVar2 + 0x1c);
    return 0;
  }
  return 1;
}



/* 800469ec */
/* upstream candidate. switch dispatch / loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_ai_goals_800469ec(void)

{
  char cVar1;
  undefined uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  
  uVar6 = 2;
  iVar9 = 8;
  puVar8 = (uint *)&DAT_800c6fd8;
  iVar10 = 0x170;
  do {
    puVar7 = *(uint **)(iVar9 + iGp000002e8);
    iVar5 = iGp0000034c + iVar10;
    if ((~*puVar7 & 0xc000) == 0) {
      uVar4 = *puVar8;
      if ((uVar4 & 2) == 0) {
        cVar1 = *(char *)(iVar5 + 0x1c);
        if (cVar1 == '\x05') {
          *puVar8 = uVar4 & 0xffefffff;
          resident_ai_follow_path_80050de8(uVar6);
        }
        else if (cVar1 == '\x06') {
          *puVar8 = uVar4 & 0xffefffff;
          resident_ai_follow_track_80051010(uVar6);
        }
        else if (cVar1 == '\a') {
          resident_ai_special_80051304(uVar6);
        }
        else if (cVar1 == '\b') {
          resident_ai_wait_end_800513d8(uVar6);
        }
        else if (((uVar4 & 0x100000) == 0) && (resident_ai_check_home_8004781c(uVar6), *(char *)(iVar5 + 0x3c) != '\v')
                ) {
          iVar3 = resident_ai_out_of_area_800476f0(uVar6);
          if (iVar3 == 0) {
            if (*(char *)(iVar5 + 0x3c) != '\n') {
              iVar3 = resident_ai_near_ceiling_800475b0(uVar6);
              if ((iVar3 == 0) && (iVar3 = resident_ai_near_floor_80047470(uVar6), iVar3 == 0)) {
                if (*(char *)(iVar5 + 0x3c) != '\a') {
                  if ((*_DAT_800bd080 & 1 << (uVar6 & 0x1f)) == 0) {
                    if (*(char *)(iVar5 + 0x3c) != '\x05') {
                      if ((((*puVar7 & 0x1c0) != 0x40) &&
                          ((**(uint **)(&DAT_800c6ed0 + iVar9) & 0x2000000) != 0)) &&
                         (*(int *)(iGp000002ec + 0x394) != 3)) {
                        *(undefined *)(iVar5 + 0x3d) = 5;
                        goto LAB_80046d30;
                      }
                      switch(*(undefined *)(iVar5 + 0x1c)) {
                      default:
                        resident_ai_goal_default_80050720(uVar6);
                        break;
                      case 2:
                      case 4:
                        resident_ai_goal_escort_800508d0(uVar6);
                        break;
                      case 9:
                      case 10:
                        resident_ai_goal_chase_80050bb4(uVar6);
                      }
                      if ((*(char *)(iVar5 + 0x60) != -1) && (1 < *(byte *)(iVar5 + 0x1c) - 9)) {
                        if (*(short *)(*(int *)(uVar6 * 0x40 + iGp00000384 + 0x18) + 0x14) <
                            *(short *)(iVar5 + 0xb6)) goto LAB_80046d30;
                        if ((*(char *)(iVar5 + 0x60) == '\0') ||
                           ((~*(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar5 + 0x60) * 4) & 1) == 0
                           )) {
                          if ((&DAT_800c6d81)[iVar9] == -1) {
                            *(undefined *)(iVar5 + 0x60) = 0xff;
                          }
                          else {
                            *(uint *)(&DAT_800c6fd0 + iVar9) =
                                 *(uint *)(&DAT_800c6fd0 + iVar9) | 0x10000;
                          }
                        }
                        else {
                          *(undefined *)(iVar5 + 0x60) = 0xff;
                        }
                      }
                    }
                  }
                  else {
                    *(undefined *)(iVar5 + 0x3d) = 7;
LAB_80046d30:
                    uVar2 = resident_pair_drop_target_800464b0(uVar6);
                    *(undefined *)(iVar5 + 0x60) = uVar2;
                  }
                }
              }
              else {
                *(undefined *)(iVar5 + 0x3d) = 10;
                uVar2 = resident_pair_drop_target_800464b0(uVar6);
                *(undefined *)(iVar5 + 0x60) = uVar2;
                *(undefined *)(iVar5 + 0x3f) = *(undefined *)(iVar5 + 0x1f);
              }
            }
          }
          else {
            *(undefined *)(iVar5 + 0x3d) = 0xb;
            uVar2 = resident_pair_drop_target_800464b0(uVar6);
            *(undefined *)(iVar5 + 0x60) = uVar2;
            *(undefined *)(iVar5 + 0x3f) = *(undefined *)(iVar5 + 0x1f);
            *(undefined4 *)(iVar5 + 0x44) = *(undefined4 *)(iVar5 + 0x20);
            *(undefined4 *)(iVar5 + 0x48) = *(undefined4 *)(iVar5 + 0x24);
            *(undefined4 *)(iVar5 + 0x4c) = *(undefined4 *)(iVar5 + 0x28);
            *(undefined4 *)(iVar5 + 0x50) = *(undefined4 *)(iVar5 + 0x2c);
          }
        }
      }
      else {
        *puVar8 = uVar4 & 0xffefffff;
        *(undefined *)(iVar5 + 0x3d) = 0xc;
        if (*(char *)(iVar5 + 0x1c) == '\x06') {
          *(undefined *)(iVar5 + 0x1c) = 0;
        }
      }
    }
    iVar9 = iVar9 + 4;
    puVar8 = puVar8 + 1;
    uVar6 = uVar6 + 1;
    iVar10 = iVar10 + 0xb8;
    if (0x1f < (int)uVar6) {
      return;
    }
  } while( true );
}



/* 80046dfc */
/* upstream candidate. switch dispatch / loop */


void resident_ai_behaviours_80046dfc(void)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  
  iVar1 = 2;
  iVar3 = 0x170;
  do {
    puVar2 = (uint *)(iGp0000034c + iVar3);
    if (((~**(uint **)(iVar1 * 4 + iGp000002e8) & 0xc000) == 0) && (*(char *)(puVar2 + 7) != '\x06')
       ) {
      if (*(char *)(puVar2 + 0xf) != *(char *)((int)puVar2 + 0x3d)) {
        *(char *)(puVar2 + 0xf) = *(char *)((int)puVar2 + 0x3d);
        *(undefined *)((int)puVar2 + 0x3e) = 0;
      }
      switch(*(undefined *)(puVar2 + 0xf)) {
      case 0:
        resident_beh_patrol_8004f4d8(iVar1);
        break;
      case 1:
        resident_beh_pursue_8004ed9c(iVar1);
        break;
      case 2:
        resident_beh_station_8004ee68(iVar1);
        break;
      case 3:
        resident_beh_formation_8004ef80(iVar1);
        break;
      case 4:
        resident_beh_attack_8004f034(iVar1);
        break;
      case 5:
        resident_beh_attack_player_8004f0c8(iVar1);
        break;
      case 7:
        resident_beh_evade_8004f570(iVar1);
        break;
      case 10:
        resident_beh_level_out_8004fb28(iVar1);
        break;
      case 0xb:
        resident_beh_return_8004fba4(iVar1);
        break;
      case 0xc:
        resident_beh_leave_8004fc04(iVar1);
        break;
      case 0xe:
        resident_beh_dive_8004fcf0(iVar1);
        break;
      case 0xf:
        resident_beh_drop_8004fd38(iVar1);
        break;
      case 0x10:
        resident_beh_arrive_8004fd9c(iVar1);
        break;
      case 0x11:
        resident_beh_close_in_8004ff88(iVar1);
        break;
      case 0x12:
        resident_beh_ghost_800500ec(iVar1);
        break;
      case 0x13:
        resident_beh_hold_80050134(iVar1);
        break;
      case 0x14:
        resident_beh_timed_exit_80050184(iVar1);
        break;
      case 0x15:
        resident_beh_escort_count_800502d4(iVar1);
        break;
      case 0x16:
        resident_beh_turn_away_80050534(iVar1);
      }
      if (*(char *)((int)puVar2 + 0x3d) == -1) {
        *(undefined *)(puVar2 + 0xf) = 0xff;
        *puVar2 = *puVar2 | 0x200000;
      }
    }
    iVar1 = iVar1 + 1;
    iVar3 = iVar3 + 0xb8;
  } while (iVar1 < 0x20);
  return;
}



/* 8004701c */
/* upstream candidate. switch dispatch / loop */


void resident_ai_states_8004701c(void)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;
  
  iVar4 = 2;
  iVar7 = 0x170;
  do {
    puVar6 = *(uint **)(iVar4 * 4 + iGp000002e8);
    puVar5 = (uint *)(iGp0000034c + iVar7);
    if (((~*puVar6 & 0xc000) == 0) && (*(char *)(puVar5 + 7) != '\x06')) {
      cVar2 = *(char *)((int)puVar5 + 0x62);
      if (cVar2 != *(char *)((int)puVar5 + 99)) {
        *(undefined *)(puVar5 + 0x19) = 0;
        *(undefined2 *)((int)puVar5 + 0x66) = 0;
        *puVar5 = *puVar5 & 0xffbfffff;
        *(undefined *)((int)puVar5 + 0x62) = *(undefined *)((int)puVar5 + 99);
        *(undefined2 *)(puVar6 + 0xc) = 0;
        *(undefined2 *)((int)puVar6 + 0x32) = 0;
        *(undefined2 *)(puVar6 + 0xd) = 0;
        cVar2 = *(char *)((int)puVar5 + 0x62);
      }
      switch(cVar2) {
      case '\0':
        resident_st_level_80049e28(iVar4);
        break;
      case '\x04':
        iVar3 = iVar4 * 0x40 + iGp00000384;
        if (**(int **)(iVar3 + 0x14) == 1) goto switchD_800470e0_caseD_6;
        if ((((*(char *)(puVar5 + 0xf) == '\x03') || (**(char **)(iVar3 + 0x18) != '\0')) &&
            (sVar1 = *(short *)(iGp000002ec + 0x38c), sVar1 != 0x20)) &&
           ((sVar1 != 0x2f && (sVar1 != 0x35)))) {
          resident_st_track_8004960c(iVar4);
        }
        else {
          resident_st_fly_to_8004966c(iVar4);
        }
        break;
      case '\x05':
        iVar3 = **(int **)(iVar4 * 0x40 + iGp00000384 + 0x14);
        if (iVar3 == 1) goto switchD_800470e0_caseD_6;
        if (iVar3 == 3) {
          resident_st_climb_to_80049c4c(iVar4);
        }
        else {
          resident_st_turn_toward_80049a1c(iVar4);
        }
        break;
      case '\x06':
switchD_800470e0_caseD_6:
        resident_st_approach_80049af8(iVar4);
        break;
      case '\a':
        resident_st_formation_8004986c(iVar4);
        break;
      case '\b':
        resident_st_scripted_80049ec4(iVar4);
        break;
      case '\t':
        resident_st_attack_turn_80049f38(iVar4);
        break;
      case '\n':
        resident_st_loop_8004a2d8(iVar4);
        break;
      case '\v':
        resident_st_half_loop_8004a394(iVar4);
        break;
      case '\f':
        resident_st_break_8004a678(iVar4);
        break;
      case '\r':
        resident_st_roll_away_8004a474(iVar4);
        break;
      case '\x0e':
        resident_st_roll_drop_8004a56c(iVar4);
        break;
      case '\x0f':
      case '\x10':
      case '\x11':
        resident_st_split_8004a7e8(iVar4);
        break;
      case '\x19':
        resident_st_circle_8004aa3c(iVar4);
        break;
      case '\x1a':
        resident_st_fall_8004ac90(iVar4);
        break;
      case '\x1b':
        resident_st_ghost_8004ad98(iVar4);
        break;
      case '\x1e':
        resident_st_level_band_8004afac(iVar4);
        break;
      case '\x1f':
        resident_st_turn_back_8004b108(iVar4);
        break;
      case '(':
        resident_st_explode_8004b308(iVar4);
        break;
      case ')':
        resident_st_crash_smoke_8004b3c8(iVar4);
        break;
      case '*':
        resident_st_crash_spin_8004b4d8(iVar4);
        break;
      case '+':
        resident_st_crash_dive_8004b6e4(iVar4);
        break;
      case '2':
        resident_st_park_8004a018(iVar4);
        break;
      case '3':
        resident_st_taxi_8004a0c0(iVar4);
        break;
      case '4':
        resident_st_takeoff_8004b88c(iVar4);
      }
      *(short *)((int)puVar5 + 0x66) = *(short *)((int)puVar5 + 0x66) + 1;
      if (*(char *)((int)puVar5 + 99) == -1) {
        *puVar5 = *puVar5 | 0x400000;
        *(undefined *)((int)puVar5 + 0x62) = *(undefined *)((int)puVar5 + 99);
        *(undefined2 *)(puVar6 + 0xc) = 0;
        *(undefined2 *)((int)puVar6 + 0x32) = 0;
        *(undefined2 *)(puVar6 + 0xd) = 0;
      }
    }
    iVar4 = iVar4 + 1;
    iVar7 = iVar7 + 0xb8;
    if (0x1f < iVar4) {
      iVar4 = 2;
      iVar7 = 0x170;
      do {
        if (((~**(uint **)(iVar4 * 4 + iGp000002e8) & 0xc000) == 0) &&
           (*(char *)(iVar7 + iGp0000034c + 0x1c) != '\x06')) {
          resident_ai_steer_80044a6c(iVar4);
        }
        iVar4 = iVar4 + 1;
        iVar7 = iVar7 + 0xb8;
      } while (iVar4 < 0x20);
      iVar4 = 2;
      iVar7 = 0x170;
      do {
        if (((~**(uint **)(iVar4 * 4 + iGp000002e8) & 0xc000) == 0) &&
           (*(char *)(iVar7 + iGp0000034c + 0x1c) != '\x06')) {
          resident_ai_speed_80044c28(iVar4);
        }
        iVar4 = iVar4 + 1;
        iVar7 = iVar7 + 0xb8;
      } while (iVar4 < 0x20);
      return;
    }
  } while( true );
}



/* 80047470 */
/* upstream candidate. visible returns 2 / invokes trap */


undefined resident_ai_near_floor_80047470(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar2 = param_1 * 0x40 + iGp00000384;
  iVar4 = *(int *)(*(int *)(iVar2 + 0x18) + 8);
  iVar2 = *(int *)(iVar2 + 0x14);
  if (*(int *)(iVar3 + 0xc) <= iVar4) {
    iVar1 = *(int *)(iVar3 + 0x3c);
    iVar4 = iVar4 - *(int *)(iVar3 + 0xc);
    if (iVar1 < 1) {
      return false;
    }
    iVar5 = iVar4 / iVar1;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    if (-1 < iVar5) {
      iVar1 = (int)((uint)*(ushort *)(iVar2 + 0x18) << 0x10) >> 0x11;
      iVar4 = (int)*(short *)(iVar3 + 0x1c) / iVar1;
      if (iVar1 == 0) {
        trap(0x1c00);
      }
      if ((iVar1 == -1) && (*(short *)(iVar3 + 0x1c) == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      iVar2 = (int)((uint)*(ushort *)(iVar2 + 0x1a) << 0x10) >> 0x11;
      iVar1 = -(int)*(short *)(iVar3 + 0x18) / iVar2;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (-(int)*(short *)(iVar3 + 0x18) == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      return iVar5 <= iVar4 + 2 + iVar1;
    }
  }
  return 2;
}



/* 800475b0 */
/* upstream candidate. visible returns 2 / invokes trap */


undefined resident_ai_near_ceiling_800475b0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar2 = param_1 * 0x40 + iGp00000384;
  iVar4 = *(int *)(*(int *)(iVar2 + 0x18) + 4);
  iVar2 = *(int *)(iVar2 + 0x14);
  if (iVar4 <= *(int *)(iVar3 + 0xc)) {
    iVar1 = *(int *)(iVar3 + 0x3c);
    iVar4 = iVar4 - *(int *)(iVar3 + 0xc);
    if (-1 < iVar1) {
      return false;
    }
    iVar5 = iVar4 / iVar1;
    if (iVar1 == 0) {
      trap(0x1c00);
    }
    if ((iVar1 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
    if (-1 < iVar5) {
      iVar1 = (int)((uint)*(ushort *)(iVar2 + 0x18) << 0x10) >> 0x11;
      iVar4 = (int)*(short *)(iVar3 + 0x1c) / iVar1;
      if (iVar1 == 0) {
        trap(0x1c00);
      }
      if ((iVar1 == -1) && (*(short *)(iVar3 + 0x1c) == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      iVar2 = (int)((uint)*(ushort *)(iVar2 + 0x1c) << 0x10) >> 0x11;
      iVar1 = -(int)*(short *)(iVar3 + 0x18) / iVar2;
      if (iVar2 == 0) {
        trap(0x1c00);
      }
      if ((iVar2 == -1) && (-(int)*(short *)(iVar3 + 0x18) == -0x80000000)) {
        trap(0x1800);
      }
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      return iVar5 <= iVar4 + 2 + iVar1;
    }
  }
  return 2;
}



/* 800476f0 */
/* upstream candidate. visible returns 1, 2 */


undefined4 resident_ai_out_of_area_800476f0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(param_1 * 4 + iGp000002e8);
  iVar4 = *(int *)(iVar2 + 8);
  if ((*(int *)(iGp0000033c + 0x10) <= iVar4) && (iVar4 <= *(int *)(iGp0000033c + 0x14))) {
    iVar3 = *(int *)(iVar2 + 0x10);
    if ((*(int *)(iGp0000033c + 0x18) <= iVar3) && (iVar3 <= *(int *)(iGp0000033c + 0x1c))) {
      iVar4 = iVar4 + *(int *)(iVar2 + 0x38) * 0x100;
      iVar3 = iVar3 + *(int *)(iVar2 + 0x40) * 0x100;
      if (((((*(int *)(iGp0000033c + 0x10) <= iVar4) && (iVar4 <= *(int *)(iGp0000033c + 0x14))) &&
           (*(int *)(iGp0000033c + 0x18) <= iVar3)) && (iVar3 <= *(int *)(iGp0000033c + 0x1c))) &&
         ((iVar2 = *(int *)(iVar2 + 0xc) + *(int *)(iVar2 + 0x3c) * 0x100,
          *(short *)(iGp000002ec + 0x38c) != 0x2a || ((iVar2 < 0x3a98001 && (-0xea60001 < iVar2)))))
         ) {
        uVar1 = 0;
        if ((*(short *)(iGp000002ec + 0x38c) == 0x3a) && (uVar1 = 1, iVar2 < -0x2fffff)) {
          uVar1 = 0;
        }
        return uVar1;
      }
      return 1;
    }
  }
  return 2;
}



/* 8004781c */
/* upstream candidate. visible returns 0 */


undefined4 resident_ai_check_home_8004781c(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  uint uStack_10;
  uint uStack_c;
  uint uStack_8;
  
  puVar4 = (uint *)(iGp0000034c + param_1 * 0xb8);
  iVar5 = *(int *)(param_1 * 4 + iGp000002e8);
  cVar1 = *(char *)(puVar4 + 7);
  *puVar4 = *puVar4 | 0x3000000;
  if ((((cVar1 == '\x02') || (cVar1 == '\x04')) || (cVar1 == '\t')) || (cVar1 == '\n')) {
    iVar2 = *(int *)((uint)*(byte *)((int)puVar4 + 0x1f) * 4 + iGp000002e8);
    uStack_10 = *(uint *)(iVar2 + 8);
    uStack_c = *(uint *)(iVar2 + 0xc);
    uStack_8 = *(uint *)(iVar2 + 0x10);
  }
  else {
    uStack_10 = puVar4[8];
    uStack_c = puVar4[9];
    uStack_8 = puVar4[10];
  }
  uVar3 = puVar4[0xc];
  if ((*(int *)(iVar5 + 8) <= (int)(uStack_10 + uVar3)) &&
     ((int)(uStack_10 - uVar3) <= *(int *)(iVar5 + 8))) {
    if ((*(int *)(iVar5 + 0x10) <= (int)(uStack_8 + uVar3)) &&
       ((int)(uStack_8 - uVar3) <= *(int *)(iVar5 + 0x10))) {
      *puVar4 = *puVar4 & 0xfeffffff;
    }
  }
  cVar1 = *(char *)(puVar4 + 7);
  if (((cVar1 == '\x02') || (cVar1 == '\x04')) || ((cVar1 == '\t' || (cVar1 == '\n')))) {
    uVar3 = puVar4[0xd];
    if ((int)(uStack_10 + uVar3) < *(int *)(iVar5 + 8)) {
      return 0;
    }
    if (*(int *)(iVar5 + 8) < (int)(uStack_10 - uVar3)) {
      return 0;
    }
    if ((int)(uStack_8 + uVar3) < *(int *)(iVar5 + 0x10)) {
      return 0;
    }
    if (*(int *)(iVar5 + 0x10) < (int)(uStack_8 - uVar3)) {
      return 0;
    }
    iVar5 = *(int *)(iVar5 + 0xc);
    if ((int)(uStack_c + 0x800000) < iVar5) {
      return 0;
    }
    iVar2 = uStack_c - 0x800000;
  }
  else {
    uVar3 = puVar4[0xd];
    if ((int)(uStack_10 + uVar3) < *(int *)(iVar5 + 8)) {
      return 0;
    }
    if (*(int *)(iVar5 + 8) < (int)(uStack_10 - uVar3)) {
      return 0;
    }
    iVar5 = *(int *)(iVar5 + 0x10);
    if ((int)(uStack_8 + uVar3) < iVar5) {
      return 0;
    }
    iVar2 = uStack_8 - uVar3;
  }
  if (iVar2 <= iVar5) {
    *puVar4 = *puVar4 & 0xfdffffff;
  }
  return 0;
}



/* 80047864 */
/* unresolved. visible returns 0 */


undefined4 resident_entry_80047864(uint *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int in_v1;
  uint uVar4;
  uint local_10;
  uint local_c;
  uint local_8;
  
  if (((in_v1 == 4) || (in_v1 == 9)) || (in_v1 == 10)) {
    iVar2 = *(int *)((uint)*(byte *)((int)param_1 + 0x1f) * 4 + iGp000002e8);
    local_10 = *(uint *)(iVar2 + 8);
    local_c = *(uint *)(iVar2 + 0xc);
    local_8 = *(uint *)(iVar2 + 0x10);
  }
  else {
    local_10 = param_1[8];
    local_c = param_1[9];
    local_8 = param_1[10];
  }
  uVar4 = param_1[0xc];
  if ((*(int *)(param_2 + 8) <= (int)(local_10 + uVar4)) &&
     ((int)(local_10 - uVar4) <= *(int *)(param_2 + 8))) {
    if ((*(int *)(param_2 + 0x10) <= (int)(local_8 + uVar4)) &&
       ((int)(local_8 - uVar4) <= *(int *)(param_2 + 0x10))) {
      *param_1 = *param_1 & 0xfeffffff;
    }
  }
  cVar1 = *(char *)(param_1 + 7);
  if (((cVar1 == '\x02') || (cVar1 == '\x04')) || ((cVar1 == '\t' || (cVar1 == '\n')))) {
    uVar4 = param_1[0xd];
    if ((int)(local_10 + uVar4) < *(int *)(param_2 + 8)) {
      return 0;
    }
    if (*(int *)(param_2 + 8) < (int)(local_10 - uVar4)) {
      return 0;
    }
    if ((int)(local_8 + uVar4) < *(int *)(param_2 + 0x10)) {
      return 0;
    }
    if (*(int *)(param_2 + 0x10) < (int)(local_8 - uVar4)) {
      return 0;
    }
    iVar2 = *(int *)(param_2 + 0xc);
    if ((int)(local_c + 0x800000) < iVar2) {
      return 0;
    }
    iVar3 = local_c - 0x800000;
  }
  else {
    uVar4 = param_1[0xd];
    if ((int)(local_10 + uVar4) < *(int *)(param_2 + 8)) {
      return 0;
    }
    if (*(int *)(param_2 + 8) < (int)(local_10 - uVar4)) {
      return 0;
    }
    iVar2 = *(int *)(param_2 + 0x10);
    if ((int)(local_8 + uVar4) < iVar2) {
      return 0;
    }
    iVar3 = local_8 - uVar4;
  }
  if (iVar3 <= iVar2) {
    *param_1 = *param_1 & 0xfdffffff;
  }
  return 0;
}



/* 80047a54 */
/* upstream candidate. loop */


bool resident_ai_weapons_80047a54(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  
  iVar2 = 2;
  puVar3 = (uint *)&DAT_800c6fd8;
  iVar4 = 0x170;
  do {
    if ((~*puVar3 & 0x10000) == 0) {
      *puVar3 = *puVar3 & 0xfffeffff;
      if (*(char *)(iGp0000034c + iVar4 + 0x60) == -1) {
        return false;
      }
      iVar1 = resident_ai_gun_80047b00(iVar2);
      if (iVar1 == 1) {
        resident_ai_missile_80047d68(iVar2);
      }
    }
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + 1;
    iVar4 = iVar4 + 0xb8;
  } while (iVar2 < 0x20);
  return iVar2 < 0x20;
}



/* 80047b00 */
/* upstream candidate. switch dispatch / visible returns 1, 0 */


undefined4 resident_ai_gun_80047b00(int param_1)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  ushort *puVar9;
  
  iVar6 = 0;
  iVar7 = iGp0000034c + param_1 * 0xb8;
  iVar5 = param_1 * 0x40 + iGp00000384;
  puVar9 = *(ushort **)(iVar5 + 0x20);
  puVar8 = *(undefined4 **)(param_1 * 4 + iGp000002e8);
  if (puVar9 == (ushort *)0x0) {
    return 1;
  }
  if (*(uint *)(puVar9 + 2) <= *(uint *)(iVar7 + 0xa0)) {
    *(undefined2 *)(iVar7 + 0x5c) = 0;
    return 1;
  }
  bVar1 = **(byte **)(iVar5 + 0x18);
  if (bVar1 == 1) {
    bVar2 = *(ushort *)(iVar7 + 0xb4) - 0x101 < 0xeff;
LAB_80047c00:
    if (bVar2) {
      iVar6 = 1;
    }
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      bVar2 = *(ushort *)(iVar7 + 0xb4) - 0x801 < 0x17ff;
      goto LAB_80047c00;
    }
  }
  else if ((bVar1 == 2) || (bVar1 == 3)) {
    bVar2 = *(short *)(iVar7 + 0xb4) < 0x1000;
    goto LAB_80047c00;
  }
  switch(*puVar9) {
  case 1:
    uVar4 = 0x40;
    uVar3 = *(uint *)(iVar7 + 0x5c) & 0x41;
    break;
  case 2:
    uVar4 = 0x40;
    uVar3 = *(uint *)(iVar7 + 0x5c) & 0x43;
    break;
  case 3:
    uVar4 = 0x20;
    uVar3 = *(uint *)(iVar7 + 0x5c) & 0x27;
    break;
  case 4:
    uVar4 = 0x40;
    uVar3 = *(uint *)(iVar7 + 0x5c) & 0x41;
    break;
  case 5:
    if ((*(uint *)(iVar7 + 0x5c) & 0x50) == 0x50) {
      if ((*(ushort *)(iVar7 + 0x5c) & 1) != 0) {
        iVar6 = iVar6 + 1;
      }
      resident_gun_ray_800831d0(puVar8 + 2,puVar8 + 6,(*(ushort *)(iVar7 + 0x5c) & 0xf) << 6,0);
      if ((*(ushort *)(iVar7 + 0x5c) & 0xf) == 0) {
        resident_sound_at_8002f3c0(0xd,puVar8 + 2,0);
      }
    }
    goto switchD_80047c38_caseD_6;
  case 6:
    uVar4 = 0x10;
    uVar3 = *(uint *)(iVar7 + 0x5c) & 0x13;
    break;
  default:
    goto switchD_80047c38_caseD_6;
  }
  if (uVar3 == uVar4) {
    iVar6 = iVar6 + 1;
  }
switchD_80047c38_caseD_6:
  if (iVar6 == 2) {
    resident_bullet_request_8006b034(*puVar8,puVar8 + 2,puVar8 + 0xe,*puVar9 - 1);
  }
  *(short *)(iVar7 + 0x5c) = *(short *)(iVar7 + 0x5c) + 1;
  return 0;
}



/* 80047d68 */
/* upstream candidate. switch dispatch / visible returns 0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int resident_ai_missile_80047d68(int param_1)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  ushort *puVar6;
  undefined uVar7;
  undefined4 *puVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = iGp0000034c + param_1 * 0xb8;
  iVar1 = param_1 * 0x40 + iGp00000384;
  puVar9 = *(uint **)(param_1 * 4 + iGp000002e8);
  puVar8 = *(undefined4 **)((uint)*(byte *)(iVar10 + 0x60) * 4 + iGp000002e8);
  puVar6 = *(ushort **)(iVar1 + 0x1c);
  iVar1 = *(int *)(iVar1 + 0x18);
  if (puVar6 == (ushort *)0x0) {
    return 0;
  }
  if (*puVar6 == 0) {
    return 0;
  }
  if ((*(short *)(iGp000002ec + 0x38c) == 0x17) && (*(int *)(iGp000002e0 + 8) == 0)) {
    if (-0x3c00000 < (int)puVar9[3]) {
      return 0;
    }
    uVar2 = puVar9[2];
    if ((int)uVar2 < 0) {
      uVar2 = -uVar2;
    }
    if ((int)uVar2 < 0x9470000) {
      return 0;
    }
    uVar2 = puVar9[4];
    if ((int)uVar2 < 0) {
      uVar2 = -uVar2;
    }
    if ((int)uVar2 < 0x9470000) {
      return 0;
    }
  }
  if (*(byte *)(iVar10 + 0x60) < 0x20) {
    if ((*_DAT_800bd080 & 1 << (*(byte *)(iVar10 + 0x60) & 0x1f)) != 0) {
      *(undefined2 *)(iVar10 + 0x5e) = 0;
      return 0;
    }
  }
  else if ((_DAT_800bd080[1] & 1 << (*(byte *)(iVar10 + 0x60) - 0x20 & 0x1f)) != 0)
  goto LAB_80047f28;
  if ((*(int *)(puVar6 + 2) <= (int)*(short *)(iVar10 + 0xb4)) ||
     (*(uint *)(puVar6 + 4) < *(uint *)(iVar10 + 0xa0))) {
LAB_80047f28:
    *(undefined2 *)(iVar10 + 0x5e) = 0;
    return 0;
  }
  *(short *)(iVar10 + 0x5e) = *(short *)(iVar10 + 0x5e) + 1;
  iVar11 = (int)*(short *)(iVar1 + 0x16);
  if ((*puVar9 & 0x80) != 0) {
    if (*(int *)(iGp000002ec + 0x394) == 0) {
      iVar11 = iVar11 << 1;
    }
    if ((1 < *(int *)(iGp000002ec + 0x394)) && (iVar11 = iVar11 >> 1, iVar11 < 0x3c)) {
      iVar11 = 0x3c;
    }
  }
  if (*(short *)(iVar10 + 0x5e) < iVar11) {
    if (*(byte *)(iVar10 + 0x60) == 0) goto LAB_8004826c;
    if ((~*(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar10 + 0x60) * 4) & 0x400) != 0)
    goto LAB_80047fc8;
  }
  else {
LAB_80047fc8:
    iVar4 = *puVar6 - 1;
    if ((*puVar6 == 3) &&
       (iVar4 = 2, (*(uint *)(&DAT_800c6fd0 + (uint)*(byte *)(iVar10 + 0x60) * 4) & 0x400) != 0)) {
      iVar4 = 0;
    }
    switch(iVar4) {
    case 0:
    case 3:
      if ((*(int *)(iGp000002ec + 0x394) != 0) || (bVar3 = 0, (*puVar9 & 0x80) == 0)) {
        bVar3 = **(byte **)(param_1 * 0x40 + iGp00000384 + 0x18);
      }
      if (bVar3 == 1) {
        uVar2 = 0x102;
      }
      else if (bVar3 < 2) {
        if (bVar3 != 0) {
          uVar2 = 0x10000;
          goto LAB_80048104;
        }
        uVar2 = 0x8000002;
      }
      else if (bVar3 == 2) {
        uVar2 = 0x10102;
      }
      else if (bVar3 == 3) {
        if ((*puVar9 & 0x40) == 0) {
          uVar2 = 0x10202;
          if (*(int *)(iGp000002ec + 0x394) != 3) goto LAB_80048108;
          uVar2 = 0x20000;
        }
        else {
          uVar2 = 0x20000;
        }
LAB_80048104:
        uVar2 = uVar2 | 0x202;
      }
      else {
        uVar2 = 0x10202;
      }
LAB_80048108:
      resident_spawn_weapon_80068800(*puVar9,puVar9 + 2,puVar9 + 0xe,*puVar8,uVar2);
      break;
    case 1:
      resident_launch_sam_12_80068c0c(*puVar9,puVar9 + 2,puVar9 + 0xe,*puVar8);
      break;
    case 2:
      resident_launch_sam_13_80068c80(*puVar9,puVar9 + 2,puVar9 + 0xe,*puVar8);
      break;
    case 7:
      resident_launch_rocket_18_80068ba8(*puVar9,puVar9 + 2,puVar9 + 0xe,*puVar8);
      break;
    case 8:
      resident_launch_rocket_19_800689e8(*puVar9,puVar9 + 2,puVar9 + 0xe,*puVar8);
    }
    *(undefined2 *)(iVar10 + 0x5e) = 0;
    if ((*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x800000) != 0) {
      if (((**(uint **)(param_1 * 4 + iGp000002e8) & 0x40) != 0) &&
         (*(byte *)(iVar10 + 0x60) < 0x20)) {
        resident_radio_call_80048c0c(3,0,*(undefined *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x10) + 3));
      }
      if ((**(uint **)(param_1 * 4 + iGp000002e8) & 0x80) != 0) {
        resident_radio_call_80048c0c(7,0,*(undefined *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x10) + 3));
      }
    }
  }
  if (*(char *)(iVar10 + 0x60) != '\0') {
    return 0;
  }
LAB_8004826c:
  iVar4 = (int)*(short *)(iVar10 + 0x5e);
  if (iVar11 >> 1 < iVar4) {
    if (iVar4 < *(short *)(iVar1 + 0x16)) {
      _DAT_800c6ecc = _DAT_800c6ecc | 1;
    }
    iVar4 = (int)*(short *)(iVar10 + 0x5e);
  }
  if (iVar4 == iVar11 >> 2) {
    uVar5 = 0;
    if (((*(uint *)(&DAT_800c6fd0 + param_1 * 4) & 0x800000) == 0) || ((*puVar9 & 0x80) == 0)) {
      uVar7 = 0;
    }
    else {
      uVar5 = 6;
      uVar7 = *(undefined *)(*(int *)(param_1 * 0x40 + iGp00000384 + 0x10) + 3);
    }
    iVar1 = resident_radio_call_80048c0c(uVar5,0,uVar7);
    return iVar1;
  }
  return iVar11 >> 2;
}


