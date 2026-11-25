/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 8008812c */
/* upstream candidate. Purpose unresolved */


void resident_cb_8008812C_8008812c(int param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  
  if (((0x18 - param_1) * 0xa00) / 0x18 < 0x100) {
    *param_2 = param_2[1];
  }
  else {
    uVar1 = resident_entry_80093c90(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14));
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
    *(undefined4 *)(iGp0000041c + 0x5c8) = 1;
  }
  return;
}



/* 80088150 */
/* unresolved. Purpose unresolved */


void resident_entry_80088150(void)

{
  int in_v0;
  undefined4 uVar1;
  undefined2 *in_a3;
  int in_hi;
  
  if ((in_hi >> 2) - (in_v0 >> 0x1f) < 0x100) {
    *in_a3 = in_a3[1];
  }
  else {
    uVar1 = resident_entry_80093c90(*(int *)(iGp000002e0 + 0x10) + 8,*(undefined4 *)(iGp000002e0 + 0x14));
    *(undefined4 *)(iGp000002e0 + 0x14) = uVar1;
    *(undefined4 *)(iGp0000041c + 0x5c8) = 1;
  }
  return;
}



/* 800881bc */
/* upstream candidate. Purpose unresolved */


void resident_fx_800881BC_800881bc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087C7C_80087c7c();
  resident_fx_80087EE0_80087ee0(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0xbb8001e);
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x18ffff;
    puVar1[4] = resident_cb_8008812C_8008812c;
  }
  return;
}



/* 80088254 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80088254_80088254(int param_1,int param_2,int param_3)

{
  ushort *puVar1;
  uint uVar2;
  int iVar3;
  undefined2 *puVar4;
  uint uVar5;
  int iVar6;
  
  puVar1 = (ushort *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  iVar6 = 0;
  if (puVar1 != (ushort *)0x0) {
    uVar2 = rand();
    *puVar1 = ~((ushort)uVar2 & 3);
    puVar1[1] = ((ushort)uVar2 & 0x1f) + 0x20;
    *(uint *)(puVar1 + 2) = param_1 + ((uVar2 & 0xff) - 0x80) * 0x1000;
    *(uint *)(puVar1 + 4) = param_2 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x1000;
    *(uint *)(puVar1 + 6) = param_3 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x1000;
    iVar3 = rand();
    puVar1[8] = ((ushort)iVar3 & 0x7f) - 0x40;
    puVar1[9] = ((ushort)(iVar3 >> 3) & 0x7f) - 0x140;
    puVar1[10] = ((ushort)(iVar3 >> 6) & 0x7f) - 0x40;
    puVar1[0xb] = 0x84;
    puVar1[0xc] = 0x210;
    puVar1[0xd] = ((ushort)iVar3 & 0xff) + 600;
  }
  do {
    puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar4 == (undefined2 *)0x0) {
      return;
    }
    iVar6 = iVar6 + 1;
    uVar2 = rand();
    uVar5 = (int)uVar2 >> 8 | uVar2 << 7;
    *puVar4 = 8;
    puVar4[8] = ((ushort)(uVar2 >> 8) & 0x7f) - 0x40;
    puVar4[9] = ((ushort)((int)uVar5 >> 3) & 0x7f) - 0x230;
    puVar4[10] = ((ushort)((int)uVar5 >> 6) & 0x7f) - 0x40;
    puVar4[0xb] = 0x8d;
    puVar4[0xc] = 0x1804;
    puVar4[0xd] = ((ushort)uVar5 & 0xff) + 700;
    puVar4[1] = ((ushort)uVar2 & 0x1f) + 0x30;
    *(uint *)(puVar4 + 2) = param_1 + ((uVar2 & 0xff) - 0x80) * 0x1000;
    *(uint *)(puVar4 + 4) = param_2 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x1000;
    *(uint *)(puVar4 + 6) = param_3 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x1000;
  } while (iVar6 < 3);
  return;
}



/* 80088454 */
/* upstream candidate. loop / invokes rand */


void resident_cb_80088454_80088454(uint param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  if (((int)param_1 < 0x26) && ((param_1 & 3) == 0)) {
    iVar2 = rand();
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 != (undefined2 *)0x0) {
      *puVar3 = 0;
      puVar3[1] = ((ushort)iVar2 & 0x1f) + 0x1e;
      *(int *)(puVar3 + 2) = *(int *)(param_2 + 4) + -0x800000;
      uVar1 = (ushort)iVar2 & 0xff;
      *(undefined4 *)(puVar3 + 4) = *(undefined4 *)(param_2 + 8);
      uVar4 = *(undefined4 *)(param_2 + 0xc);
      puVar3[8] = uVar1 - 0x80;
      puVar3[9] = ((ushort)(iVar2 >> 3) & 0xff) - 0x90;
      puVar3[10] = ((ushort)(iVar2 >> 6) & 0xff) - 0x80;
      puVar3[0xb] = 0x88;
      puVar3[0xc] = 0x1704;
      puVar3[0xd] = uVar1 + 200;
      *(undefined4 *)(puVar3 + 6) = uVar4;
    }
  }
  if (param_1 == 0x5a) {
    iVar6 = 0;
    uVar4 = *(undefined4 *)(param_2 + 0xc);
    iVar5 = *(int *)(param_2 + 4) + -0x200000;
    iVar2 = *(int *)(param_2 + 8) + 0x5e6000;
    do {
      resident_fx_80088254_80088254(iVar5,iVar2,uVar4);
      iVar5 = iVar5 + -0x140000;
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + -0x78000;
    } while (iVar6 < 5);
    if ((*puGp000002e0 & 2) != 0) {
      resident_sound_at_repeat_8002f460(0x18,param_2 + 4,1);
    }
  }
  return;
}



/* 800885dc */
/* upstream candidate. loop / invokes rand */


void resident_fx_800885DC_800885dc(int param_1,int param_2,undefined4 param_3)

{
  ushort uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  
  resident_fx_80087584_80087584(param_1 + 0x1e000,param_2 + 0x17c000);
  uVar5 = 0;
  do {
    iVar2 = rand();
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 == (undefined2 *)0x0) break;
    puVar3[1] = ((ushort)iVar2 & 0xf) + 0x28;
    *puVar3 = 0;
    if ((uVar5 & 1) == 0) {
      *(int *)(puVar3 + 2) = param_1 + -0x800000;
    }
    else {
      *(int *)(puVar3 + 2) = param_1 + 0x400000;
    }
    uVar5 = uVar5 + 1;
    uVar1 = (ushort)iVar2 & 0xff;
    puVar3[8] = uVar1 - 0x80;
    puVar3[9] = ((ushort)(iVar2 >> 3) & 0xff) - 0xb0;
    puVar3[10] = ((ushort)(iVar2 >> 6) & 0xff) - 0x80;
    puVar3[0xb] = 0x88;
    puVar3[0xc] = 0x1804;
    *(int *)(puVar3 + 4) = param_2;
    *(undefined4 *)(puVar3 + 6) = param_3;
    puVar3[0xd] = uVar1 + 300;
  } while ((int)uVar5 < 8);
  puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar4 != (undefined4 *)0x0) {
    *puVar4 = 0x5bffff;
    puVar4[1] = param_1;
    puVar4[2] = param_2;
    puVar4[3] = param_3;
    puVar4[4] = resident_cb_80088454_80088454;
  }
  return;
}



/* 80088748 */
/* upstream candidate. loop / invokes rand */


void resident_cb_80088748_80088748(uint param_1,int param_2)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  
  if ((param_1 == 0x50) && ((*puGp000002e0 & 2) != 0)) {
    resident_sound_at_repeat_8002f460(0x18,param_2 + 4,1);
  }
  uVar4 = param_1 - 0x50;
  if (uVar4 < 0x10) {
    uVar7 = 0;
    iVar6 = *(int *)(param_2 + 0xc);
    iVar5 = *(int *)(param_2 + 8);
    iVar8 = *(int *)(param_2 + 4) + uVar4 * -0x70800;
    do {
      puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
      if (puVar1 == (undefined2 *)0x0) break;
      uVar2 = rand();
      *puVar1 = 0xffff;
      puVar1[1] = ((ushort)uVar2 & 0xf) + 0x14;
      *(uint *)(puVar1 + 6) = iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x800;
      puVar1[0xc] = 0x130;
      *(uint *)(puVar1 + 2) = iVar8 + ((uVar2 & 0xff) - 0x80) * 0x800;
      *(int *)(puVar1 + 4) = iVar5 + 0x3e8000;
      puVar1[0xb] = 0;
      puVar1[0xd] = (short)(uVar2 & 0xff) + 0x140;
      if (uVar7 == 1) {
        iVar8 = iVar8 + uVar4 * 0xe1000;
      }
      if ((uVar7 & 1) == 0) {
        iVar3 = -0x5dc000;
      }
      else {
        iVar3 = 0x5dc000;
      }
      iVar6 = iVar6 + iVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 4);
  }
  if ((int)param_1 < 0x50) {
    uVar4 = rand();
    iVar6 = *(int *)(param_2 + 0xc);
    iVar5 = *(int *)(param_2 + 8) + param_1 * 0xc000;
    if ((uVar4 & 1) != 0) {
      iVar6 = iVar6 + -0x5dc000;
    }
    iVar8 = *(int *)(param_2 + 4) + ((uVar4 & 0xfff) - 0x800) * 0x800;
    if ((uVar4 & 2) == 0) {
      if ((param_1 & 3) == 0) {
        resident_fx_800873E0_800873e0(iVar8,iVar5 + 0x50000,iVar6);
      }
      else {
        resident_fx_8008762C_8008762c(iVar8,iVar5);
      }
    }
    else {
      resident_fx_8008775C_8008775c(iVar8,iVar5);
    }
  }
  return;
}



/* 80088968 */
/* upstream candidate. loop */


void resident_fx_80088968_80088968(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = param_3;
  do {
    resident_fx_80087584_80087584(param_1,param_2 + 0x190000,iVar2);
    resident_fx_8008721C_8008721c(param_1 + -0x708000,param_2 + 0xc8000,iVar2);
    resident_fx_8008721C_8008721c(param_1 + 0x708000,param_2 + 0xc8000,iVar2);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + -0x5dc000;
  } while (iVar3 < 2);
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x61ffff;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_cb_80088748_80088748;
  }
  return;
}



/* 80088a84 */
/* upstream candidate. loop */


void resident_cb_80088A84_80088a84(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  if (param_1 == *(short *)(param_2 + 2) + -1) {
    iVar2 = 0;
    uVar4 = *(undefined4 *)(param_2 + 8);
    uVar3 = *(undefined4 *)(param_2 + 0xc);
    iVar1 = *(int *)(param_2 + 4) + -0x1f4000;
    do {
      resident_fx_80088254_80088254(iVar1,uVar4,uVar3);
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0xfa000;
    } while (iVar2 < 4);
    if ((*puGp000002e0 & 2) != 0) {
      resident_sound_at_repeat_8002f460(0x18,param_2 + 4,1);
    }
  }
  return;
}



/* 80088b48 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80088B48_80088b48(int param_1,int param_2,int param_3)

{
  short sVar1;
  ushort uVar2;
  undefined2 *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  
  sVar8 = -100;
  iVar7 = 0;
  iVar9 = param_2;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    iVar4 = rand();
    puVar3[9] = sVar8;
    sVar8 = sVar8 + -0xdc;
    *(int *)(puVar3 + 4) = iVar9;
    iVar9 = iVar9 + -0x100000;
    sVar1 = (short)iVar7;
    iVar7 = iVar7 + 1;
    *puVar3 = 0xffff;
    puVar3[1] = sVar1 * 2 + ((ushort)iVar4 & 7) + 0x28;
    uVar2 = (ushort)iVar4 & 0xff;
    puVar3[8] = uVar2 - 0x80;
    puVar3[10] = ((ushort)(iVar4 >> 7) & 0xff) - 0x80;
    puVar3[0xb] = 0x87;
    puVar3[0xc] = 0x210;
    *(int *)(puVar3 + 2) = param_1;
    *(int *)(puVar3 + 6) = param_3;
    puVar3[0xd] = sVar1 * 0x100 + uVar2 + 500;
  } while (iVar7 < 2);
  iVar7 = -100;
  iVar9 = 0;
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    uVar5 = rand();
    uVar6 = (int)uVar5 >> 8 | uVar5 << 7;
    puVar3[9] = (short)iVar7;
    iVar7 = (iVar7 + -0x6e) - ((int)uVar5 >> 8 & 7U);
    iVar4 = param_2 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x1000;
    param_2 = param_2 + -0x5a000;
    sVar8 = (short)iVar9;
    iVar9 = iVar9 + 1;
    *puVar3 = 0xffff;
    puVar3[8] = ((ushort)uVar6 & 0xff) - 0x80;
    puVar3[10] = ((ushort)((int)uVar6 >> 7) & 0xff) - 0x80;
    puVar3[0xb] = 0x85;
    puVar3[0xc] = 0x100;
    puVar3[1] = sVar8 + ((ushort)uVar5 & 3) + 0x18;
    *(uint *)(puVar3 + 2) = param_1 + ((uVar5 & 0xff) - 0x80) * 0x1000;
    *(int *)(puVar3 + 4) = iVar4;
    *(uint *)(puVar3 + 6) = param_3 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x1000;
    puVar3[0xd] = sVar8 * 0x80 + ((ushort)((int)uVar6 >> 4) & 0x7f) + 0xf0;
  } while (iVar9 < 5);
  return;
}



/* 80088d60 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80088D60_80088d60(int param_1,int param_2,int param_3)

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
    if (iVar9 < 0xc) {
      sVar5 = sVar5 + (short)iVar9 * -0x20;
      *puVar3 = 8;
      puVar3[1] = ((ushort)uVar4 & 0xf) + (short)iVar9 + 0x2c;
      puVar3[0xc] = 0x1804;
      puVar3[0xd] = (short)(uVar4 & 0xff) + 600;
      uVar2 = 0x8d;
    }
    else {
      uVar1 = (ushort)uVar4 & 0xf;
      puVar3[0xd] = uVar1 + 0x19;
      uVar2 = 0x195;
      *puVar3 = 0;
      puVar3[1] = uVar1 + 0x24;
      puVar3[0xc] = 0;
    }
    puVar3[0xb] = uVar2;
    iVar9 = iVar9 + 1;
    puVar3[9] = sVar5;
  } while (iVar9 < 0x12);
  return;
}



/* 80088ea8 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80088EA8_80088ea8(int param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80088B48_80088b48();
  resident_fx_80088D60_80088d60(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0x7080018);
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_1 + 0x384000;
    *puVar1 = 0x79ffff;
    puVar1[2] = param_2 + 0x3e8000;
    puVar1[3] = param_3;
    puVar1[4] = resident_cb_80088A84_80088a84;
  }
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x3840001;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089c40;
  }
  return;
}



/* 80088fbc */
/* upstream candidate. Purpose unresolved */


void resident_fx_80088FBC_80088fbc(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  
  resident_fx_8008721C_8008721c();
  resident_fx_800873E0_800873e0(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0x7080018);
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_1 + -0x258000;
    puVar1[3] = param_3 + 0x190000;
    *puVar1 = 0x8dffff;
    puVar1[2] = param_2 + 0x3e8000;
    puVar1[4] = resident_cb_80088A84_80088a84;
  }
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar2 != (undefined2 *)0x0)) {
    puVar2[1] = 0xe10;
    *puVar2 = 0;
    *(int *)(puVar2 + 2) = param_1;
    *(int *)(puVar2 + 4) = param_2;
    *(int *)(puVar2 + 6) = param_3;
    *(code **)(puVar2 + 8) = resident_entry_80089c40;
  }
  return;
}



/* 800890d8 */
/* upstream candidate. Purpose unresolved */


void resident_fx_800890D8_800890d8(undefined4 param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  
  resident_fx_8008721C_8008721c();
  resident_fx_800873E0_800873e0(param_1,param_2,param_3);
  resident_fx_light_at_80087168(param_1,param_2,param_3,0x7080018);
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[2] = param_2 + 0x1ea000;
    *puVar1 = 0x97ffff;
    puVar1[1] = param_1;
    puVar1[3] = param_3 + -0x258000;
    puVar1[4] = resident_cb_80088A84_80088a84;
  }
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar2 != (undefined2 *)0x0)) {
    puVar2[1] = 0xe10;
    *puVar2 = 0;
    *(undefined4 *)(puVar2 + 2) = param_1;
    *(int *)(puVar2 + 4) = param_2;
    *(int *)(puVar2 + 6) = param_3;
    *(code **)(puVar2 + 8) = resident_entry_80089c40;
  }
  return;
}



/* 800891ec */
/* unresolved. invokes rand */


void resident_entry_800891ec(uint param_1,int param_2)

{
  uint uVar1;
  
  if (((int)param_1 < 0x28) && ((param_1 & 3) == 0)) {
    uVar1 = rand();
    if (((int)param_1 < 0x14) || ((uVar1 & 1) != 0)) {
      resident_fx_8008762C_8008762c(*(int *)(param_2 + 4) + ((uVar1 & 0xff) - 0x80) * 0x800,
                   *(undefined4 *)(param_2 + 8),*(int *)(param_2 + 0xc) + (uVar1 & 1) * 0x400000);
    }
  }
  if ((param_1 == 0x52) && ((*puGp000002e0 & 2) != 0)) {
    resident_sound_at_repeat_8002f460(0x18,param_2 + 4,1);
  }
  if ((param_1 - 0x52 < 0xb) && ((param_1 & 1) != 0)) {
    resident_fx_80088254_80088254(*(undefined4 *)(param_2 + 4),*(int *)(param_2 + 8) + 0x2d0000,
                 *(int *)(param_2 + 0xc) + (int)((param_1 - 0x52) * 0x400000) / 10);
  }
  return;
}



/* 800892fc */
/* upstream candidate. Purpose unresolved */


void resident_fx_800892FC_800892fc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x5dffff;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_800891ec;
  }
  return;
}



/* 80089378 */
/* unresolved. invokes rand */


void resident_entry_80089378(uint param_1,int param_2)

{
  uint uVar1;
  
  if (((int)param_1 < 0x28) && ((param_1 & 3) == 0)) {
    uVar1 = rand();
    if (((int)param_1 < 0x14) || ((uVar1 & 1) != 0)) {
      resident_fx_8008762C_8008762c(*(int *)(param_2 + 4) + (uVar1 & 1) * 0x400000,*(undefined4 *)(param_2 + 8),
                   *(int *)(param_2 + 0xc) + ((uVar1 & 0xff) - 0x80) * 0x800);
    }
  }
  if ((param_1 == 0x52) && ((*puGp000002e0 & 2) != 0)) {
    resident_sound_at_repeat_8002f460(0x18,param_2 + 4,1);
  }
  if ((param_1 - 0x52 < 0xb) && ((param_1 & 1) != 0)) {
    resident_fx_80088254_80088254(*(int *)(param_2 + 4) + (int)((param_1 - 0x52) * 0x400000) / 10,
                 *(int *)(param_2 + 8) + 0x2d0000,*(undefined4 *)(param_2 + 0xc));
  }
  return;
}



/* 80089488 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089488_80089488(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x5dffff;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089378;
  }
  return;
}



/* 80089504 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80089504_80089504(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  uint uVar4;
  undefined2 *puVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  short sVar9;
  
  iVar8 = 0;
  do {
    puVar3 = (ushort *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar3 == (ushort *)0x0) break;
    uVar4 = rand();
    uVar7 = uVar4 << 8 | (int)uVar4 >> 7;
    uVar1 = (ushort)iVar8;
    iVar8 = iVar8 + 1;
    *(uint *)(puVar3 + 2) = param_1 + ((uVar4 & 0xff) - 0x80) * 0x800;
    uVar2 = (ushort)((int)uVar4 >> 7) & 0xff;
    *puVar3 = ~uVar1;
    puVar3[8] = (uVar2 - 0x80) * 2;
    puVar3[9] = (((ushort)((int)uVar7 >> 3) & 0xff) - 0x80) * 2;
    puVar3[10] = (((ushort)((int)uVar7 >> 6) & 0xff) - 0x80) * 2;
    puVar3[0xb] = 0x85;
    puVar3[0xc] = 0x100;
    puVar3[1] = ((ushort)uVar4 & 7) + 0x18;
    *(uint *)(puVar3 + 4) = param_2 + (((int)uVar4 >> 3 & 0xffU) - 0x80) * 0x800;
    *(uint *)(puVar3 + 6) = param_3 + (((int)uVar4 >> 6 & 0xffU) - 0x80) * 0x800;
    puVar3[0xd] = uVar2 + 300;
  } while (iVar8 < 6);
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  uVar4 = 0;
  if (puVar5 != (undefined2 *)0x0) {
    iVar8 = rand();
    *puVar5 = 0;
    puVar5[1] = ((ushort)iVar8 & 3) + 0x14;
    *(int *)(puVar5 + 2) = param_1;
    *(int *)(puVar5 + 4) = param_2;
    *(int *)(puVar5 + 6) = param_3;
    puVar5[10] = 0;
    puVar5[0xb] = ((ushort)iVar8 & 0xff) + 0x640;
  }
  sVar9 = 0x244;
  do {
    puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar5 == (undefined2 *)0x0) {
      return;
    }
    *puVar5 = 0;
    puVar5[1] = (short)uVar4 + 0x32;
    uVar7 = rand();
    uVar6 = (int)uVar7 >> 8 | uVar7 << 7;
    puVar5[8] = ((ushort)uVar6 & 0xff) - 0x80;
    puVar5[9] = ((ushort)((int)uVar6 >> 3) & 0xff) - 0x80;
    puVar5[10] = ((ushort)((int)uVar6 >> 6) & 0xff) - 0x80;
    *(uint *)(puVar5 + 2) = param_1 + ((uVar7 & 0xff) - 0x80) * 0x800;
    *(uint *)(puVar5 + 4) = param_2 + (((int)uVar7 >> 3 & 0xffU) - 0x80) * 0x800;
    *(uint *)(puVar5 + 6) = param_3 + (((int)uVar7 >> 6 & 0xffU) - 0x80) * 0x800;
    if ((uVar4 & 1) == 0) {
      puVar5[0xb] = 0x180;
      puVar5[0xc] = 0;
      puVar5[0xd] = (short)uVar4 + 0x1e;
    }
    else {
      puVar5[0xb] = 0x87;
      puVar5[0xc] = 0x1804;
      puVar5[0xd] = sVar9;
    }
    uVar4 = uVar4 + 1;
    sVar9 = sVar9 + 0x20;
  } while ((int)uVar4 < 0x18);
  return;
}



/* 8008978c */
/* upstream candidate. Purpose unresolved */


void resident_fx_8008978C_8008978c(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_1 + 0xc8000;
    puVar1[3] = param_3 + -0x190000;
    *puVar1 = 0x5bffff;
    puVar1[2] = param_2 + 0xb4000;
    puVar1[4] = resident_cb_80088A84_80088a84;
  }
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x12c0001;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089c40;
  }
  return;
}



/* 80089880 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089880_80089880(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5);
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[1] = param_1 + 0xfa000;
    puVar1[3] = param_3 + -0x190000;
    *puVar1 = 0x59ffff;
    puVar1[2] = param_2 + 0x226000;
    puVar1[4] = resident_cb_80088A84_80088a84;
  }
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x3840001;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089c40;
  }
  return;
}



/* 80089974 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089974_80089974(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_800877FC_800877fc();
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x3840000;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089c40;
  }
  return;
}



/* 80089a04 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089A04_80089a04(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x3840000;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089cd8;
  }
  return;
}



/* 80089a94 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089A94_80089a94(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087520_80087520();
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x23280000;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089c40;
  }
  return;
}



/* 80089b24 */
/* upstream candidate. Purpose unresolved */


void resident_fx_80089B24_80089b24(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  
  resident_fx_80087C18_80087c18();
  if (((*puGp000002e0 & 2) != 0) &&
     (puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x36c4,1,5), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = 0x15180000;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[4] = resident_entry_80089cd8;
  }
  return;
}



/* 80089bb4 */
/* upstream candidate. loop / indirect call expression */


void resident_destroy_effect_80089bb4(undefined4 *param_1,uint param_2)

{
  undefined **ppuVar1;
  code **ppcVar2;
  code *pcVar3;
  code *pcVar4;
  code *pcVar5;
  code *local_60 [22];
  
  ppcVar2 = local_60;
  ppuVar1 = &PTR_FUN_80024874;
  do {
    pcVar3 = ((code **)ppuVar1)[1];
    pcVar4 = ((code **)ppuVar1)[2];
    pcVar5 = ((code **)ppuVar1)[3];
    *ppcVar2 = (code *)*ppuVar1;
    ppcVar2[1] = pcVar3;
    ppcVar2[2] = pcVar4;
    ppcVar2[3] = pcVar5;
    ppuVar1 = (code **)ppuVar1 + 4;
    ppcVar2 = ppcVar2 + 4;
  } while (ppuVar1 != &PTR_FUN_800248c4);
  *ppcVar2 = (code *)PTR_FUN_800248c4;
  if (param_2 < 0x15) {
    (*local_60[param_2])(*param_1,param_1[1],param_1[2]);
  }
  return;
}



/* 80089c40 */
/* unresolved. Purpose unresolved */


void resident_entry_80089c40(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  if ((param_1 & 7) == 0) {
    uVar2 = (int)param_1 >> 3 & 1;
    if ((*puGp000002e0 & 2) == 0) {
      resident_scenery_effect_80083c3c(param_2 + 4,uVar2,3);
    }
    else {
      iVar1 = resident_distance_80083dfc(param_2 + 4,*piGp000002e8 + 8);
      if (iVar1 < 0x8000) {
        resident_scenery_effect_timed_80083ca4(param_2 + 4,uVar2,3);
      }
    }
  }
  return;
}



/* 80089cd8 */
/* unresolved. Purpose unresolved */


void resident_entry_80089cd8(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  if ((param_1 & 7) == 0) {
    uVar2 = (int)param_1 >> 3 & 1;
    if ((*puGp000002e0 & 2) == 0) {
      resident_scenery_effect_80083c3c(param_2 + 4,uVar2,2);
    }
    else {
      iVar1 = resident_distance_80083dfc(param_2 + 4,*piGp000002e8 + 8);
      if (iVar1 < 0x8000) {
        resident_scenery_effect_timed_80083ca4(param_2 + 4,uVar2,2);
      }
    }
  }
  return;
}



/* 80089d70 */
/* upstream candidate. loop / indirect call expression */


void resident_callback_effects_update_80089d70(uint *param_1)

{
  short sVar1;
  uint *puVar2;
  code **ppcVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = *param_1;
  puVar2 = param_1 + 1;
  if (uVar4 != 0) {
    uVar5 = 0;
    ppcVar3 = (code **)(param_1 + 5);
    do {
      if ((uVar4 & 1) != 0) {
        sVar1 = *(short *)puVar2 + 1;
        *(short *)puVar2 = sVar1;
        if ((int)sVar1 < (int)*(short *)((int)ppcVar3 + -0xe)) {
          if (*ppcVar3 != (code *)0x0) {
            (**ppcVar3)((int)sVar1,puVar2);
          }
        }
        else {
          *param_1 = *param_1 & ~(1 << (uVar5 & 0x1f));
        }
      }
      uVar4 = uVar4 >> 1;
      uVar5 = uVar5 + 1;
      ppcVar3 = ppcVar3 + 5;
      puVar2 = puVar2 + 5;
    } while (uVar4 != 0);
  }
  return;
}



/* 80089e48 */
/* upstream candidate. invokes gte_ldIR1, gte_ldIR2, gte_sqr0_b, gte_stMAC1, gte_stMAC2, ratan2 */


uint resident_surface_angles_80089e48(short *param_1)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  long x;
  int iVar4;
  long lVar5;
  
  iVar2 = (int)*param_1;
  iVar4 = (int)param_1[2];
  sVar1 = param_1[1];
  if ((iVar2 == 0) && (lVar5 = 0, iVar4 == 0)) {
    uVar3 = 0x400;
    if (0 < sVar1) {
      uVar3 = 0xfffffc00;
    }
  }
  else {
    gte_ldIR1(iVar2);
    gte_ldIR2(iVar4);
    lVar5 = ratan2(iVar2,iVar4);
    gte_sqr0_b(0);
    iVar2 = gte_stMAC1();
    iVar4 = gte_stMAC2();
    x = resident_isqrt_80083d88(iVar2 + iVar4);
    uVar3 = ratan2(-(int)sVar1,x);
  }
  return lVar5 << 0x10 | uVar3 & 0xffff;
}



/* 80089ed8 */
/* upstream candidate. loop */


void resident_timed_effects_update_80089ed8(uint *param_1)

{
  short sVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = param_1 + 1;
  uVar4 = 0;
  for (uVar3 = *param_1; uVar3 != 0; uVar3 = uVar3 >> 1) {
    if ((uVar3 & 1) != 0) {
      sVar1 = *(short *)puVar2;
      *(short *)puVar2 = sVar1 + 1;
      if (*(short *)((int)puVar2 + 2) <= (short)(sVar1 + 1)) {
        *param_1 = *param_1 & ~(1 << (uVar4 & 0x1f));
      }
    }
    uVar4 = uVar4 + 1;
    puVar2 = puVar2 + 6;
  }
  return;
}



/* 80089f44 */
/* upstream candidate. loop / invokes gte_ldv0, gte_rtps, gte_stFLAG, gte_stSXY2, gte_stSZ3, rsin, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_light_glow_80089f44(short *param_1,uint *param_2)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  short sVar6;
  uint uVar7;
  uint *puVar8;
  uint uVar9;
  uint *puVar10;
  sbyte sVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  
  piVar14 = (int *)&DAT_1f800000;
  iVar13 = *(int *)(param_1 + 2) - _DAT_1f800008 >> 0xc;
  iVar4 = iVar13;
  if (iVar13 < 0) {
    iVar4 = -iVar13;
  }
  *(short *)(param_2 + 4) = (short)iVar13;
  if (0x7fff < iVar4) {
    return;
  }
  iVar13 = *(int *)(param_1 + 4) - _DAT_1f80000c >> 0xc;
  iVar4 = iVar13;
  if (iVar13 < 0) {
    iVar4 = -iVar13;
  }
  *(short *)((int)param_2 + 0x12) = (short)iVar13;
  if (0x7fff < iVar4) {
    return;
  }
  iVar13 = *(int *)(param_1 + 6) - _DAT_1f800010 >> 0xc;
  iVar4 = iVar13;
  if (iVar13 < 0) {
    iVar4 = -iVar13;
  }
  *(short *)(param_2 + 5) = (short)iVar13;
  if (0x7fff < iVar4) {
    return;
  }
  gte_ldv0((SVECTOR *)(param_2 + 4));
  gte_rtps();
  iVar13 = (int)param_1[1];
  iVar12 = (int)*param_1;
  iVar4 = iVar13 >> 1;
  if (iVar13 < 1) {
    iVar13 = 1;
    iVar4 = 0;
  }
  if (iVar4 < iVar12) {
    iVar4 = (iVar13 - iVar12) * 0x48;
    uVar5 = iVar4 / iVar13;
    if (iVar13 == 0) {
      trap(0x1c00);
    }
    if ((iVar13 == -1) && (iVar4 == -0x80000000)) {
      trap(0x1800);
    }
  }
  else {
    uVar5 = 0x24;
  }
  *param_2 = uVar5;
  iVar4 = gte_stFLAG();
  if (iVar4 < 0) {
    return;
  }
  iVar4 = gte_stSZ3();
  gte_stSXY2();
  if (iVar4 == 0) {
    iVar4 = 1;
  }
  if (iVar13 == 0) {
    trap(0x1c00);
  }
  if ((iVar13 == -1) && (iVar12 << 10 == -0x80000000)) {
    trap(0x1800);
  }
  iVar15 = (int)param_1[0xb] * (int)*(short *)((int)piVar14 + 0x1a);
  if (iVar4 == 0) {
    trap(0x1c00);
  }
  if ((iVar4 == -1) && (iVar15 == -0x80000000)) {
    trap(0x1800);
  }
  iVar13 = rsin((iVar12 << 10) / iVar13);
  iVar13 = iVar13 * (iVar15 / iVar4);
  if (iVar13 < 0) {
    iVar13 = iVar13 + 0xfff;
  }
  iVar12 = (int)*(short *)(param_2 + 6);
  iVar13 = iVar13 >> 0xc;
  if (iVar12 < 0) {
    iVar12 = -iVar12;
  }
  if (iVar13 + 0xa0 < iVar12) {
    return;
  }
  iVar12 = (int)*(short *)((int)param_2 + 0x1a);
  if (iVar12 < 0) {
    iVar12 = -iVar12;
  }
  if (iVar13 + 0x78 < iVar12) {
    return;
  }
  *(short *)(param_2 + 1) = (short)iVar13;
  iVar13 = (iVar4 >> 3) + -0xc;
  if (iVar13 < 0xfff) {
    iVar12 = iVar13 * 4;
    if (-1 < iVar13) goto LAB_8008a198;
    iVar12 = 0;
  }
  else {
    iVar12 = 0xffe;
  }
  iVar12 = iVar12 << 2;
LAB_8008a198:
  uVar5 = *param_2;
  param_2[3] = *piVar14 + iVar12;
  if (10000 < iVar4) {
    uVar5 = (int)(uVar5 * (46000 - iVar4)) / 46000 & 0xff;
  }
  *param_2 = uVar5 | uVar5 << 8 | uVar5 << 0x10;
  if (*(short *)(param_2 + 1) < 2) {
    puVar8 = (uint *)piVar14[1];
    *puVar8 = *(uint *)param_2[3] | 0x2000000;
    *(uint *)param_2[3] = (uint)puVar8 & 0xffffff;
    puVar8[1] = *param_2 | 0x6a000000;
    puVar8[2] = param_2[6];
    piVar14[1] = (int)(puVar8 + 3);
  }
  else {
    puVar8 = (uint *)piVar14[1];
    *puVar8 = (uint)(puVar8 + 2) & 0xffffff | 0x1000000;
    puVar8[1] = 0xe6000001;
    sVar6 = *(short *)(param_2 + 1);
    sVar11 = 3;
    if ((4 < sVar6) && (sVar11 = 2, 9 < sVar6)) {
      sVar11 = sVar6 < 0x2c;
    }
    iVar4 = 0x20 >> sVar11;
    puVar10 = puVar8 + 2;
    if (*(short *)(param_2 + 1) < 0x19) {
      uVar1 = *(undefined2 *)(param_2 + 6);
      *(undefined2 *)(puVar10 + iVar4 * 7 + -1) = uVar1;
      *(undefined2 *)(puVar8 + 6) = uVar1;
      iVar13 = 1;
      sVar6 = *(short *)((int)param_2 + 0x1a) + *(short *)(param_2 + 1);
      *(short *)((int)puVar10 + iVar4 * 0x1c + -2) = sVar6;
      *(short *)((int)puVar8 + 0x1a) = sVar6;
      puVar8 = puVar10;
      if (1 < iVar4) {
        do {
          puVar10 = puVar8 + 7;
          *puVar8 = (uint)puVar10 & 0xffffff | 0x6000000;
          puVar8[1] = 0x32000000;
          uVar5 = *param_2;
          puVar8[5] = uVar5;
          puVar8[3] = uVar5;
          puVar8[2] = param_2[6];
          iVar12 = (int)*(short *)((int)param_2 + (iVar13 << sVar11) * 2 + 0x24) *
                   (int)*(short *)(param_2 + 1);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          sVar6 = *(short *)(param_2 + 6) + (short)(iVar12 >> 0xc);
          *(short *)(puVar8 + 0xb) = sVar6;
          *(short *)(puVar8 + 6) = sVar6;
          iVar12 = (int)*(short *)((int)param_2 + ((iVar13 << sVar11) + 8) * 2 + 0x24) *
                   (int)*(short *)(param_2 + 1);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          iVar13 = iVar13 + 1;
          sVar6 = *(short *)((int)param_2 + 0x1a) + (short)(iVar12 >> 0xc);
          *(short *)((int)puVar8 + 0x2e) = sVar6;
          *(short *)((int)puVar8 + 0x1a) = sVar6;
          puVar8 = puVar10;
        } while (iVar13 < iVar4);
      }
      puVar8 = puVar10 + 7;
      uVar7 = 0x6000000;
      *puVar10 = (uint)puVar8 & 0xffffff | 0x6000000;
      puVar10[1] = 0x32000000;
      uVar5 = *param_2;
      puVar10[5] = uVar5;
      puVar10[3] = uVar5;
      puVar10[2] = param_2[6];
    }
    else {
      *(short *)((int)param_2 + 6) = *(short *)(param_2 + 1) + -0x18;
      uVar1 = *(undefined2 *)(param_2 + 6);
      *(undefined2 *)(puVar10 + iVar4 * 9 + -1) = uVar1;
      *(undefined2 *)(puVar10 + iVar4 * 9 + -3) = uVar1;
      *(undefined2 *)(puVar8 + 6) = uVar1;
      *(undefined2 *)(puVar8 + 4) = uVar1;
      sVar6 = *(short *)((int)param_2 + 0x1a) + *(short *)((int)param_2 + 6);
      *(short *)((int)puVar10 + iVar4 * 0x24 + -10) = sVar6;
      *(short *)((int)puVar8 + 0x12) = sVar6;
      iVar13 = 1;
      sVar6 = *(short *)((int)param_2 + 0x1a) + *(short *)(param_2 + 1);
      *(short *)((int)puVar10 + iVar4 * 0x24 + -2) = sVar6;
      *(short *)((int)puVar8 + 0x1a) = sVar6;
      puVar8 = puVar8 + 0xb;
      if (1 < iVar4) {
        do {
          puVar8 = puVar10;
          puVar10 = puVar8 + 9;
          *puVar8 = (uint)puVar10 & 0xffffff | 0x8000000;
          puVar8[1] = 0x3a000000;
          puVar8[5] = 0;
          uVar5 = *param_2;
          iVar15 = iVar13 << sVar11;
          puVar8[7] = uVar5;
          puVar8[3] = uVar5;
          iVar12 = (int)*(short *)((int)param_2 + iVar15 * 2 + 0x24) *
                   (int)*(short *)((int)param_2 + 6);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          sVar6 = *(short *)(param_2 + 6) + (short)(iVar12 >> 0xc);
          *(short *)(puVar8 + 0xb) = sVar6;
          *(short *)(puVar8 + 6) = sVar6;
          iVar12 = (int)*(short *)((int)param_2 + (iVar15 + 8) * 2 + 0x24) *
                   (int)*(short *)((int)param_2 + 6);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          sVar6 = *(short *)((int)param_2 + 0x1a) + (short)(iVar12 >> 0xc);
          *(short *)((int)puVar8 + 0x2e) = sVar6;
          *(short *)((int)puVar8 + 0x1a) = sVar6;
          iVar12 = (int)*(short *)((int)param_2 + iVar15 * 2 + 0x24) * (int)*(short *)(param_2 + 1);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          sVar6 = *(short *)(param_2 + 6) + (short)(iVar12 >> 0xc);
          *(short *)(puVar8 + 0xd) = sVar6;
          *(short *)(puVar8 + 8) = sVar6;
          iVar12 = (int)*(short *)((int)param_2 + (iVar15 + 8) * 2 + 0x24) *
                   (int)*(short *)(param_2 + 1);
          if (iVar12 < 0) {
            iVar12 = iVar12 + 0xfff;
          }
          iVar13 = iVar13 + 1;
          sVar6 = *(short *)((int)param_2 + 0x1a) + (short)(iVar12 >> 0xc);
          *(short *)((int)puVar8 + 0x36) = sVar6;
          *(short *)((int)puVar8 + 0x22) = sVar6;
        } while (iVar13 < iVar4);
        puVar8 = puVar8 + 0x12;
      }
      uVar7 = 0x8000000;
      *puVar10 = (uint)puVar8 & 0xffffff | 0x8000000;
      puVar10[1] = 0x3a000000;
      puVar10[5] = 0;
      uVar5 = *param_2;
      puVar10[7] = uVar5;
      puVar10[3] = uVar5;
    }
    *puVar8 = 0x1000000;
    puVar8[1] = param_2[0x1e];
    uVar9 = param_2[3];
    iVar4 = piVar14[1];
    uVar5 = uVar9 + 2;
    uVar2 = uVar5 & 3;
    uVar3 = (int)puVar8 + 2U & 3;
    puVar10 = (uint *)(((int)puVar8 + 2U) - uVar3);
    *puVar10 = *puVar10 & -1 << (uVar3 + 1) * 8 |
               (*(int *)(uVar5 - uVar2) << (3 - uVar2) * 8 | uVar7 & 0xffffffffU >> (uVar2 + 1) * 8)
               >> (3 - uVar3) * 8;
    uVar9 = uVar9 + 2;
    uVar5 = uVar9 & 3;
    puVar10 = (uint *)(uVar9 - uVar5);
    *puVar10 = *puVar10 & -1 << (uVar5 + 1) * 8 | (uint)(iVar4 << 8) >> (3 - uVar5) * 8;
    piVar14[1] = (int)(puVar8 + 2);
  }
  return;
}



/* 8008a61c */
/* upstream candidate. loop / invokes RotMatrixYXZ, ScaleMatrix, SetMulMatrix, gte_SetRotMatrix, gte_ldVXY0, gte_ldVXY1, gte_ldVXY2, gte_ldVZ0, gte_ldVZ1, gte_ldVZ2, gte_ldtr, gte_ldv0, gte_mvlvtr, gte_rtpt, gte_rtpt_b, gte_rtv0, gte_stSZ3, gte_stflg, gte_stsxy, gte_stsxy1, rsin, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_light_ring_8008a61c(short *param_1,uint *param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  uint *r0;
  uint *r0_00;
  uint *r0_01;
  int iVar9;
  int iVar10;
  MATRIX *m;
  int *piVar11;
  
  piVar11 = (int *)&DAT_1f800000;
  iVar9 = *(int *)(param_1 + 2) - _DAT_1f800008 >> 0xc;
  iVar10 = iVar9;
  if (iVar9 < 0) {
    iVar10 = -iVar9;
  }
  *(short *)(param_2 + 4) = (short)iVar9;
  if (iVar10 < 0x8000) {
    iVar9 = *(int *)(param_1 + 4) - _DAT_1f80000c >> 0xc;
    iVar10 = iVar9;
    if (iVar9 < 0) {
      iVar10 = -iVar9;
    }
    *(short *)((int)param_2 + 0x12) = (short)iVar9;
    if (iVar10 < 0x8000) {
      iVar9 = *(int *)(param_1 + 6) - _DAT_1f800010 >> 0xc;
      iVar10 = iVar9;
      if (iVar9 < 0) {
        iVar10 = -iVar9;
      }
      *(short *)(param_2 + 5) = (short)iVar9;
      if (iVar10 < 0x8000) {
        gte_ldv0((SVECTOR *)(param_2 + 4));
        gte_rtv0();
        iVar9 = (int)param_1[1];
        iVar10 = (int)*param_1;
        if (iVar9 < 1) {
          iVar9 = 1;
        }
        gte_mvlvtr();
        m = (MATRIX *)(param_2 + 0x2a);
        *(short *)(param_2 + 0x32) = param_1[8];
        sVar1 = param_1[9];
        *(short *)(param_2 + 0x33) = (short)(iVar10 << 7);
        *(short *)((int)param_2 + 0xca) = sVar1;
        RotMatrixYXZ((SVECTOR *)(param_2 + 0x32),m);
        if (iVar9 == 0) {
          trap(0x1c00);
        }
        if ((iVar9 == -1) && (iVar10 << 10 == -0x80000000)) {
          trap(0x1800);
        }
        iVar2 = rsin((iVar10 << 10) / iVar9);
        iVar2 = iVar2 * param_1[0xb];
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0xfff;
        }
        uVar3 = iVar2 >> 0xc;
        param_2[0x36] = uVar3;
        param_2[0x35] = uVar3;
        param_2[0x34] = uVar3;
        ScaleMatrix(m,(VECTOR *)(param_2 + 0x34));
        SetMulMatrix((MATRIX *)(param_2 + 0x22),m);
        gte_ldVXY0(0);
        gte_ldVZ0(0);
        gte_ldVXY1(0xc000000);
        gte_ldVZ1(0);
        gte_ldVXY2(0x10000000);
        gte_ldVZ2(0);
        puVar7 = (uint *)piVar11[1];
        gte_rtpt_b();
        if (iVar9 >> 1 < iVar10) {
          iVar10 = (iVar9 - iVar10) * 0x48;
          uVar3 = iVar10 / iVar9;
          if (iVar9 == 0) {
            trap(0x1c00);
          }
          if ((iVar9 == -1) && (iVar10 == -0x80000000)) {
            trap(0x1800);
          }
        }
        else {
          uVar3 = 0x24;
        }
        *param_2 = uVar3;
        gte_stflg((long *)(param_2 + 2));
        if (-1 < (int)param_2[2]) {
          puVar4 = param_2 + 8;
          gte_stsxy1((long *)(param_2 + 7));
          gte_stsxy((long *)puVar4);
          param_2[0x1f] = param_2[7];
          param_2[0x20] = param_2[8];
          iVar10 = gte_stSZ3();
          iVar9 = (iVar10 >> 3) + -0xc;
          if (iVar9 < 0xfff) {
            if (iVar9 < 0) {
              iVar9 = 0;
            }
          }
          else {
            iVar9 = 0xffe;
          }
          param_2[3] = *piVar11 + iVar9 * 4;
          if (10000 < iVar9) {
            *param_2 = (*param_2 * (46000 - iVar10)) / 46000 & 0xff;
          }
        }
        iVar9 = 1;
        r0_01 = param_2 + 2;
        r0_00 = param_2 + 7;
        r0 = param_2 + 8;
        iVar10 = 0x14;
        uVar3 = *param_2;
        puVar6 = puVar7 + 9;
        param_2[0x21] = param_2[2];
        *param_2 = uVar3 | uVar3 << 8 | uVar3 << 0x10;
        puVar4 = param_2;
        do {
          puVar8 = puVar4 + 1;
          iVar2 = *(short *)(puVar4 + 10) * 3;
          if (iVar2 < 0) {
            iVar2 = iVar2 + 3;
          }
          sVar1 = *(short *)((int)param_2 + iVar10 + 0x24);
          iVar5 = sVar1 * 3;
          if (iVar5 < 0) {
            iVar5 = iVar5 + 3;
          }
          gte_ldVXY1(iVar2 >> 2 & 0xffffU | (iVar5 >> 2) << 0x10);
          gte_ldVXY2(CONCAT22(sVar1,*(short *)(puVar4 + 10)));
          gte_rtpt();
          if ((int)param_2[2] < 0) {
            gte_stflg((long *)r0_01);
            if (-1 < (int)param_2[2]) {
              gte_stsxy1((long *)r0_00);
              gte_stsxy((long *)r0);
              iVar2 = gte_stSZ3();
              iVar2 = (iVar2 >> 3) + -0xc;
              puVar4 = puVar7;
              if (0xffe < iVar2) goto LAB_8008aab0;
LAB_8008aab8:
              puVar4 = puVar7;
              if (iVar2 < 0) {
                iVar2 = 0;
              }
LAB_8008aac4:
              param_2[3] = *piVar11 + iVar2 * 4;
              puVar7 = puVar4;
            }
          }
          else {
            puVar6[-7] = 0x3a000000;
            puVar6[-3] = 0;
            puVar6[-6] = param_2[7];
            uVar3 = param_2[8];
            puVar6[-8] = 0xe6000001;
            puVar6[1] = 0xe6000000;
            puVar6[-4] = uVar3;
            gte_stflg((long *)r0_01);
            if (-1 < (int)param_2[2]) {
              puVar6[-5] = *param_2;
              puVar6[-1] = *param_2;
              gte_stsxy1((long *)r0_00);
              gte_stsxy((long *)r0);
              puVar6[-2] = param_2[7];
              *puVar6 = param_2[8];
              puVar6 = puVar6 + 0xb;
              *puVar7 = *(uint *)param_2[3] | 0xa000000;
              puVar4 = puVar7 + 0xb;
              *(uint *)param_2[3] = (uint)puVar7 & 0xffffff;
              iVar2 = gte_stSZ3();
              iVar2 = (iVar2 >> 3) + -0xc;
              puVar7 = puVar4;
              if (iVar2 < 0xfff) goto LAB_8008aab8;
LAB_8008aab0:
              iVar2 = 0xffe;
              goto LAB_8008aac4;
            }
          }
          iVar10 = iVar10 + 4;
          iVar9 = iVar9 + 1;
          puVar4 = puVar8;
        } while (iVar9 < 0x10);
        puVar4 = puVar7;
        if ((-1 < (int)param_2[2]) && (-1 < (int)param_2[0x21])) {
          puVar7[2] = 0x3a000000;
          puVar7[6] = 0;
          uVar3 = *param_2;
          puVar7[1] = 0xe6000001;
          puVar7[8] = uVar3;
          puVar7[4] = uVar3;
          puVar7[10] = param_2[0x1e];
          puVar7[3] = param_2[7];
          puVar7[5] = param_2[8];
          puVar7[7] = param_2[0x1f];
          puVar7[9] = param_2[0x20];
          *puVar7 = *(uint *)param_2[3] | 0xa000000;
          puVar4 = puVar7 + 0xb;
          *(uint *)param_2[3] = (uint)puVar7 & 0xffffff;
        }
        gte_SetRotMatrix((MATRIX *)(param_2 + 0x22));
        gte_ldtr(0,0,0);
        piVar11[1] = (int)puVar4;
      }
    }
  }
  return;
}



/* 8008abf0 */
/* upstream candidate. loop / invokes gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldVXY0, gte_ldVZ0, gte_ldfcdir, gte_rtps_b, gte_stFLAG, gte_stRGB2, gte_stSXY2, gte_stSZ3, rsin, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_light_flash_8008abf0(short *param_1,int param_2)

{
  undefined2 uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  short sVar5;
  uint *puVar6;
  undefined4 uVar7;
  uint uVar8;
  sbyte sVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  
  uVar8 = *(int *)(param_1 + 2) - _DAT_1f800008 >> 0xc;
  puVar3 = (uint *)(uint)(0xffff < uVar8 + 0x8000);
  if (puVar3 == (uint *)0x0) {
    iVar10 = *(int *)(param_1 + 4) - _DAT_1f80000c >> 0xc;
    puVar3 = (uint *)(uint)(0xffff < iVar10 + 0x8000U);
    if (puVar3 == (uint *)0x0) {
      iVar11 = *(int *)(param_1 + 6) - _DAT_1f800010 >> 0xc;
      puVar3 = (uint *)(uVar8 & 0xffff);
      if (iVar11 + 0x8000U < 0x10000) {
        gte_ldVXY0((uint)puVar3 | iVar10 << 0x10);
        gte_ldVZ0(iVar11);
        iVar10 = (int)param_1[1];
        gte_rtps_b();
        if (iVar10 < 1) {
          iVar10 = 1;
        }
        iVar11 = ((int)*param_1 << 0xc) / iVar10;
        if (iVar10 == 0) {
          trap(0x1c00);
        }
        if ((iVar10 == -1) && ((int)*param_1 << 0xc == -0x80000000)) {
          trap(0x1800);
        }
        sVar5 = param_1[0xb];
        iVar4 = (int)_DAT_1f80001a;
        iVar10 = iVar11;
        if (iVar11 < 0) {
          iVar10 = iVar11 + 3;
        }
        iVar10 = rsin(iVar10 >> 2);
        iVar10 = sVar5 * iVar4 * iVar10;
        if (iVar10 < 0) {
          iVar10 = iVar10 + 0xfff;
        }
        puVar3 = (uint *)gte_stFLAG();
        if (-1 < (int)puVar3) {
          iVar4 = gte_stSZ3();
          uVar8 = gte_stSXY2();
          if (iVar4 == 0) {
            iVar4 = 1;
          }
          iVar13 = (iVar10 >> 0xc) / iVar4;
          if (iVar4 == 0) {
            trap(0x1c00);
          }
          if ((iVar4 == -1) && (iVar10 >> 0xc == -0x80000000)) {
            trap(0x1800);
          }
          puVar3 = (uint *)(uint)(iVar13 < 0xb5);
          if (0 < iVar13) {
            iVar10 = (int)uVar8 >> 0x10;
            if (puVar3 == (uint *)0x0) {
              iVar13 = 0xb4;
            }
            if (iVar10 < 0) {
              iVar10 = -iVar10;
            }
            puVar3 = (uint *)(uVar8 << 0x10);
            if (iVar10 - iVar13 < 0x79) {
              iVar10 = (int)puVar3 >> 0x10;
              if (iVar10 < 0) {
                iVar10 = -iVar10;
              }
              puVar3 = (uint *)(uint)(iVar10 - iVar13 < 0xa1);
              if (puVar3 != (uint *)0x0) {
                gte_ldfcdir(0x30,0x30,0x30);
                gte_ldRGB(0x326f2faf);
                gte_dpcs_b();
                iVar10 = ((iVar4 >> 3) + -0xc >> 3) + -0xc;
                if (iVar10 < 0xfff) {
                  if (iVar10 < 0) {
                    iVar10 = 0;
                  }
                }
                else {
                  iVar10 = 0xffe;
                }
                *(int *)(param_2 + 0xc) = _DAT_1f800000 + iVar10 * 4;
                uVar7 = gte_stRGB2();
                gte_ldIR0(iVar11);
                gte_ldRGB(uVar7);
                *(uint *)(param_2 + 0x18) = uVar8;
                *(short *)(param_2 + 4) = (short)iVar13;
                puVar6 = _DAT_1f800004;
                gte_dpcs_b();
                if (iVar13 < 5) {
                  sVar9 = 3;
                }
                else {
                  sVar9 = iVar13 < 0x2c;
                  if (iVar13 < 10) {
                    sVar9 = 2;
                  }
                }
                iVar11 = 0x20 >> sVar9;
                uVar12 = gte_stRGB2();
                puVar3 = _DAT_1f800004 + 4;
                *_DAT_1f800004 = (uint)(_DAT_1f800004 + 2) & 0xffffff | 0x1000000;
                puVar6[2] = (uint)puVar3 & 0xffffff | 0x1000000;
                puVar6[1] = 0xe6000001;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
                puVar6[3] = 0xe1000240;
                uVar1 = *(undefined2 *)(param_2 + 0x18);
                *(undefined2 *)(puVar3 + iVar11 * 7 + -1) = uVar1;
                *(undefined2 *)(puVar6 + 8) = uVar1;
                iVar10 = 1;
                sVar5 = *(short *)(param_2 + 0x1a) + *(short *)(param_2 + 4);
                *(short *)((int)puVar3 + iVar11 * 0x1c + -2) = sVar5;
                *(short *)((int)puVar6 + 0x22) = sVar5;
                puVar6 = puVar3;
                if (1 < iVar11) {
                  do {
                    puVar3 = puVar6 + 7;
                    *puVar6 = (uint)puVar3 & 0xffffff | 0x6000000;
                    puVar6[1] = uVar12;
                    puVar6[5] = 0x30303;
                    puVar6[3] = 0x30303;
                    puVar6[2] = uVar8;
                    iVar4 = (int)*(short *)(param_2 + (iVar10 << sVar9) * 2 + 0x24) *
                            (int)*(short *)(param_2 + 4);
                    if (iVar4 < 0) {
                      iVar4 = iVar4 + 0xfff;
                    }
                    sVar5 = *(short *)(param_2 + 0x18) + (short)(iVar4 >> 0xc);
                    *(short *)(puVar6 + 0xb) = sVar5;
                    *(short *)(puVar6 + 6) = sVar5;
                    iVar4 = (int)*(short *)(param_2 + ((iVar10 << sVar9) + 8) * 2 + 0x24) *
                            (int)*(short *)(param_2 + 4);
                    if (iVar4 < 0) {
                      iVar4 = iVar4 + 0xfff;
                    }
                    iVar10 = iVar10 + 1;
                    sVar5 = *(short *)(param_2 + 0x1a) + (short)(iVar4 >> 0xc);
                    *(short *)((int)puVar6 + 0x2e) = sVar5;
                    *(short *)((int)puVar6 + 0x1a) = sVar5;
                    puVar6 = puVar3;
                  } while (iVar10 < iVar11);
                }
                *puVar3 = (uint)(puVar3 + 7) & 0xffffff | 0x6000000;
                puVar3[1] = uVar12;
                puVar3[5] = 0x30303;
                puVar3[3] = 0x30303;
                puVar3[2] = uVar8;
                puVar3[7] = (uint)(puVar3 + 9) & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
                puVar3[8] = 0xe1000220;
                puVar3[9] = 0x1000000;
                puVar3[10] = *(uint *)(param_2 + 0x78);
                iVar10 = *(int *)(param_2 + 0xc);
                uVar8 = iVar10 + 2;
                uVar12 = uVar8 & 3;
                uVar2 = (int)puVar3 + 0x26U & 3;
                puVar6 = (uint *)(((int)puVar3 + 0x26U) - uVar2);
                *puVar6 = *puVar6 & -1 << (uVar2 + 1) * 8 |
                          (*(int *)(uVar8 - uVar12) << (3 - uVar12) * 8 |
                          0xffffffffU >> (uVar12 + 1) * 8 & 0x1000000) >> (3 - uVar2) * 8;
                uVar8 = iVar10 + 2;
                uVar12 = uVar8 & 3;
                puVar6 = (uint *)(uVar8 - uVar12);
                *puVar6 = *puVar6 & -1 << (uVar12 + 1) * 8 |
                          (uint)((int)_DAT_1f800004 << 8) >> (3 - uVar12) * 8;
                puVar3 = puVar3 + 0xb;
                _DAT_1f800004 = puVar3;
              }
            }
          }
        }
      }
    }
  }
  return puVar3;
}



/* 8008b048 */
/* upstream candidate. loop / invokes gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_lights_draw_8008b048(uint *param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  
  uVar6 = *param_1;
  if (uVar6 != 0) {
    iVar2 = 0;
    iVar5 = 0x40;
    puVar4 = &DAT_800b7104;
    puVar3 = &DAT_1f80001c;
    do {
      uVar1 = *(undefined2 *)puVar4;
      *(undefined2 *)(puVar3 + 0x24) = uVar1;
      if (iVar2 < 9) {
        *(undefined2 *)(&DAT_1f800040 + iVar5) = uVar1;
      }
      iVar5 = iVar5 + 2;
      puVar4 = puVar4 + 0x80;
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 2;
    } while (iVar2 < 0x20);
    _DAT_1f800094 = 0xe6000000;
    if ((*(uint *)(iGp0000041c + 0x5c8) & 4) != 0) {
      _DAT_1f800094 = 0xe6000001;
    }
    _DAT_1f8000a4 = gte_stR11R12();
    _DAT_1f8000a8 = gte_stR13R21();
    _DAT_1f8000ac = gte_stR22R23();
    _DAT_1f8000b0 = gte_stR31R32();
    _DAT_1f8000b4 = gte_stR33();
    param_1 = param_1 + 1;
    for (; uVar6 != 0; uVar6 = uVar6 >> 1) {
      if (((uVar6 & 1) != 0) && ((uint)(int)*(short *)(param_1 + 5) < 3)) {
        (*(code *)(&PTR_FUN_800b4400)[*(short *)(param_1 + 5)])(param_1,&DAT_1f80001c);
      }
      param_1 = param_1 + 6;
    }
  }
  return;
}



/* 8008b178 */
/* upstream candidate. loop / invokes RotMatrixYXZ, gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_ldv0, gte_rtv0, gte_rtv0_b, gte_stsv */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sun_directions_8008b178(undefined4 *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  SVECTOR *r0;
  undefined4 uVar5;
  undefined4 uVar6;
  SVECTOR *r0_00;
  
  r0_00 = (SVECTOR *)&DAT_1f80001c;
  _DAT_1f80001c = *(undefined4 *)(*(int *)(iGp000002e0 + 0x244) + 0x3c);
  _DAT_1f800020 = 0;
  RotMatrixYXZ((SVECTOR *)&DAT_1f80001c,(MATRIX *)&DAT_1f800024);
  gte_SetRotMatrix((MATRIX *)&DAT_1f800024);
  gte_ldVXY0(0);
  uVar5 = 0x4000;
  gte_ldVZ0(0x4000);
  *param_1 = 0;
  gte_rtv0_b();
  gte_stsv(r0_00);
  r0 = (SVECTOR *)(param_1 + 4);
  iVar4 = 0;
  uVar6 = *(undefined4 *)&r0_00->vz;
  param_1[2] = *(undefined4 *)r0_00;
  param_1[3] = uVar6;
  do {
    r0_00->vx = (((ushort)iVar4 & 1) * 2 + -1) * 0x1ba;
    r0_00->vy = (((ushort)iVar4 & 2) - 1) * 0x1ba;
    r0_00->vz = (short)uVar5;
    gte_ldv0(r0_00);
    gte_rtv0();
    gte_stsv(r0);
    iVar4 = iVar4 + 1;
    r0 = r0 + 1;
  } while (iVar4 < 4);
  gte_ldVXY0(0);
  gte_ldVZ0(0x1000);
  gte_rtv0();
  gte_stsv(r0_00);
  sVar1 = r0_00->vy;
  sVar2 = r0_00->vz;
  sVar3 = r0_00->pad;
  r0->vx = r0_00->vx;
  r0->vy = sVar1;
  r0->vz = sVar2;
  r0->pad = sVar3;
  return;
}



/* 8008b310 */
/* upstream candidate. loop / invokes ScaleMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_dpcs_b, gte_ldIR0, gte_ldRGB, gte_ldfcdir, gte_ldv0, gte_rt, gte_rtps, gte_stFLAG, gte_stRGB2, gte_stsv, gte_stsxy */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sun_disc_8008b310(int param_1,undefined4 param_2)

{
  uint uVar1;
  short sVar2;
  short sVar3;
  uint *puVar4;
  undefined2 uVar5;
  MATRIX *pMVar6;
  int iVar7;
  undefined4 *puVar8;
  uint *puVar9;
  int iVar10;
  uint uVar11;
  SVECTOR *r0;
  uint *puVar12;
  int *piVar13;
  uint uVar14;
  int iVar15;
  
  piVar13 = (int *)&DAT_1f800000;
  if (-0x7800001 < _DAT_1f80000c) {
    r0 = (SVECTOR *)&DAT_1f80001c;
    _DAT_1f800020 = *(undefined4 *)(param_1 + 0xc);
    _DAT_1f80001e = (short)((uint)*(undefined4 *)(param_1 + 8) >> 0x10);
    iVar10 = -(int)_DAT_1f80001e - (_DAT_1f80000c >> 0xc);
    _DAT_1f80001c = (short)*(undefined4 *)(param_1 + 8);
    if (iVar10 < 0x8000) {
      _DAT_1f80001c = CONCAT22((short)iVar10,_DAT_1f80001c);
    }
    else {
      _DAT_1f80001c = CONCAT22((short)(iVar10 >> 1),_DAT_1f80001c >> 1);
      uVar1 = (uint)_DAT_1f800020 >> 0x10;
      _DAT_1f800020 = CONCAT22((short)uVar1,_DAT_1f800020 >> 1);
    }
    gte_ldv0((SVECTOR *)&DAT_1f80001c);
    gte_rtps();
    iVar7 = *(short *)((int)piVar13 + 0x1a) * 0x4b0;
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xfff;
    }
    iVar7 = iVar7 >> 0xc;
    r0[2].vx = (short)iVar7;
    r0[2].vy = (short)((uint)iVar7 >> 0x10);
    if (iVar10 < 0x2001) {
      iVar15 = (iVar7 - iVar7 / 3) * iVar10;
      if (iVar15 < 0) {
        iVar15 = iVar15 + 0x1fff;
      }
      *(int *)&r0[1].vz = (iVar15 >> 0xd) + iVar7 / 3;
    }
    else {
      r0[1].vz = (short)iVar7;
      r0[1].pad = (short)((uint)iVar7 >> 0x10);
      if (0x4000 < iVar10) {
        iVar10 = 0x4000;
      }
    }
    iVar7 = gte_stFLAG();
    if (-1 < iVar7) {
      gte_stsxy((long *)(r0 + 1));
      iVar7 = (int)r0[1].vx;
      if (iVar7 < 0) {
        iVar7 = -iVar7;
      }
      if (iVar7 <= *(int *)(r0 + 2) + 0xa0) {
        iVar7 = (int)r0[1].vy;
        if (iVar7 < 0) {
          iVar7 = -iVar7;
        }
        if (iVar7 <= *(int *)(r0 + 2) + 0x78) {
          gte_ldfcdir(0,0,0);
          gte_ldRGB(param_2);
          gte_ldIR0(iVar10 >> 3);
          puVar9 = (uint *)piVar13[1];
          puVar12 = puVar9 + 2;
          gte_dpcs_b();
          *puVar9 = (uint)puVar12 & 0xffffff | 0x1000000;
          puVar9[1] = 0xe6000002;
          uVar14 = gte_stRGB2();
          pMVar6 = (MATRIX *)&r0[3].vz;
          sVar3 = *(short *)(piVar13 + 6);
          r0->vx = 0;
          r0->vy = 0;
          r0->vz = -sVar3;
          resident_rot_matrix_yxz_80030778(r0,pMVar6);
          r0[2].vz = 0;
          r0[2].pad = 0;
          ScaleMatrix(pMVar6,(VECTOR *)&r0[1].vz);
          gte_SetRotMatrix(pMVar6);
          sVar3 = r0[1].vx;
          sVar2 = r0[1].vy;
          r0[7].vx = 0;
          r0[7].vy = 0;
          r0[6].vx = (short)(int)sVar3;
          r0[6].vy = (short)((uint)(int)sVar3 >> 0x10);
          r0[6].vz = (short)(int)sVar2;
          r0[6].pad = (short)((uint)(int)sVar2 >> 0x10);
          gte_SetTransMatrix(pMVar6);
          puVar8 = &DAT_800b7104;
          uVar1 = *(uint *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x24) & 0x1f;
          uVar11 = uVar1 << 7;
          r0[1].vx = r0[1].vx +
                     (*(short *)((int)&DAT_800b7104 +
                                (*(uint *)(*(int *)((int)register0x00000070 + 0x2ec) + 0x24) & 0x3f)
                                * 0x100 + 2) >> 9);
          sVar3 = *(short *)(&DAT_800b7104 + uVar1 * 0x80);
          r0->vy = 0x1000;
          r0->vz = 0;
          r0->vx = sVar3 >> 4;
          iVar10 = 0;
          do {
            gte_ldv0(r0);
            gte_rt();
            uVar11 = uVar11 + 0x555 & 0xfff;
            iVar7 = iVar10 + 1;
            uVar5 = *(undefined2 *)((int)(puVar8 + iVar7 * 0x100) + 2);
            sVar3 = *(short *)(puVar8 + uVar11);
            r0->vx = *(undefined2 *)(puVar8 + iVar7 * 0x100);
            r0->vy = uVar5;
            r0->vx = r0->vx + (sVar3 >> 3);
            gte_stsv((SVECTOR *)(&r0[7].vz + iVar10 * 2));
            iVar10 = iVar7;
          } while (iVar7 < 0x10);
          sVar3 = r0[7].pad;
          r0[0xf].vz = r0[7].vz;
          r0[0xf].pad = sVar3;
          iVar10 = 0;
          do {
            puVar9 = puVar12;
            puVar12 = puVar9 + 9;
            *puVar9 = (uint)puVar12 & 0xffffff | 0x8000000;
            puVar9[1] = 0x3a030303;
            puVar9[3] = uVar14;
            puVar9[5] = 0x30303;
            puVar9[7] = 0x30303;
            puVar9[2] = *(uint *)(&r0[7].vz + iVar10 * 2);
            puVar9[4] = *(uint *)(r0 + 1);
            iVar7 = iVar10 + 2;
            puVar9[6] = *(uint *)(&r0[8].vx + iVar10 * 2);
            puVar9[8] = *(uint *)(&r0[8].vz + iVar10 * 2);
            iVar10 = iVar7;
          } while (iVar7 < 0x10);
          *puVar12 = 0x1000000;
          puVar9[10] = 0xe6000000;
          iVar7 = *piVar13;
          iVar10 = piVar13[1];
          uVar1 = iVar7 + 0x7a;
          uVar11 = uVar1 & 3;
          uVar14 = (int)puVar9 + 0x26U & 3;
          puVar4 = (uint *)(((int)puVar9 + 0x26U) - uVar14);
          *puVar4 = *puVar4 & -1 << (uVar14 + 1) * 8 |
                    (*(int *)(uVar1 - uVar11) << (3 - uVar11) * 8 |
                    (uint)puVar12 & 0xffffffffU >> (uVar11 + 1) * 8) >> (3 - uVar14) * 8;
          uVar1 = iVar7 + 0x7a;
          uVar11 = uVar1 & 3;
          puVar12 = (uint *)(uVar1 - uVar11);
          *puVar12 = *puVar12 & -1 << (uVar11 + 1) * 8 | (uint)(iVar10 << 8) >> (3 - uVar11) * 8;
          iVar10 = *(int *)((int)register0x00000070 + 0x2e0);
          piVar13[1] = (int)(puVar9 + 0xb);
          pMVar6 = (MATRIX *)(iVar10 + 0x4c);
          gte_SetRotMatrix(pMVar6);
          gte_SetTransMatrix(pMVar6);
        }
      }
    }
  }
  return;
}



/* 8008b7ac */
/* upstream candidate. loop */


void resident_flare_sprites_8008b7ac(int param_1,int *param_2)

{
  short sVar1;
  ushort uVar2;
  uint *puVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined2 *puVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  short *psVar12;
  byte *pbVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  
  pbVar13 = &DAT_800b440c;
  iVar14 = 0;
  psVar12 = &DAT_800b4410;
  puVar10 = (uint *)param_2[1];
  do {
    uVar7 = *(int *)(param_1 + 0x10) - (uint)*(byte *)((int)psVar12 + -3);
    uVar6 = uVar7 * 0x100;
    if (0 < (int)uVar7) {
      iVar15 = (int)*(short *)(param_1 + 8) * (int)psVar12[1];
      uVar7 = uVar7 | uVar7 * 0x10000 | uVar6;
      if (iVar15 < 0) {
        iVar15 = iVar15 + 0xfff;
      }
      iVar16 = (int)*(short *)(param_1 + 10) * (int)psVar12[1];
      *(short *)(param_1 + 0x1c) = (short)(iVar15 >> 0xc);
      if (iVar16 < 0) {
        iVar16 = iVar16 + 0xfff;
      }
      *(short *)(param_1 + 0x1e) = (short)(iVar16 >> 0xc);
      uVar6 = (uint)*pbVar13;
      if (uVar6 < 2) {
        uVar9 = uVar6 * 0x20 + 0xc0;
        uVar11 = 0;
        puVar8 = (undefined2 *)((int)puVar10 + 0x1a);
        uVar5 = (int)puVar10 * 0x100;
        uVar6 = uVar6 * 0x20 + 0xdf;
        uVar2 = psVar12[-1];
        *(ushort *)(param_1 + 0x2c) = (ushort)uVar9 | 0x3f00;
        *(uint *)(param_1 + 0x28) = uVar6 | 0x382000;
        *(ushort *)(param_1 + 0x2e) = (ushort)uVar6 | 0x3f00;
        *(uint *)(param_1 + 0x24) = (uint)uVar2 << 0x10 | uVar9 | 0x2000;
        sVar1 = *psVar12;
        do {
          uVar5 = uVar5 + 0x2800;
          *puVar10 = uVar5 >> 8 | 0x9000000;
          *(uint *)(puVar8 + -0xb) = uVar7 | 0x2e000000;
          *(undefined4 *)(puVar8 + -7) = *(undefined4 *)(param_1 + 0x24);
          *(undefined4 *)(puVar8 + -3) = *(undefined4 *)(param_1 + 0x28);
          puVar8[1] = *(undefined2 *)(param_1 + 0x2c);
          puVar8[5] = *(undefined2 *)(param_1 + 0x2e);
          *(undefined4 *)(puVar8 + 3) = *(undefined4 *)(param_1 + 0x1c);
          sVar4 = sVar1;
          if ((uVar11 & 1) == 0) {
            sVar4 = -sVar1;
          }
          puVar8[-1] = *(short *)(param_1 + 0x1c) + sVar4;
          puVar8[-9] = puVar8[-1];
          puVar8[-5] = *(undefined2 *)(param_1 + 0x1c);
          uVar6 = (uint)*(short *)(param_1 + 0x1e);
          sVar4 = sVar1;
          if ((int)uVar11 >> 1 == 0) {
            sVar4 = -sVar1;
          }
          puVar8[-4] = *(short *)(param_1 + 0x1e) + sVar4;
          puVar10 = puVar10 + 10;
          puVar8[-8] = puVar8[-4];
          uVar11 = uVar11 + 1;
          *puVar8 = *(undefined2 *)(param_1 + 0x1e);
          puVar8 = puVar8 + 0x14;
        } while ((int)uVar11 < 4);
      }
      else {
        iVar15 = (uVar6 & 1) * 0x10;
        uVar5 = iVar15 + 0xe0;
        *puVar10 = (uint)(puVar10 + 10) & 0xffffff | 0x9000000;
        uVar6 = iVar15 + 0xef;
        puVar10[1] = uVar7 | 0x2e000000;
        uVar2 = psVar12[-1];
        puVar10[5] = uVar6 | 0x380000;
        uVar6 = uVar6 | 0xf00;
        *(ushort *)(puVar10 + 7) = (ushort)uVar5 | 0xf00;
        *(short *)(puVar10 + 9) = (short)uVar6;
        puVar10[3] = (uint)uVar2 << 0x10 | uVar5;
        sVar1 = *psVar12;
        *(short *)(puVar10 + 2) = *(short *)(param_1 + 0x1c) - sVar1;
        *(short *)((int)puVar10 + 10) = *(short *)(param_1 + 0x1e) - sVar1;
        *(short *)(puVar10 + 4) = *(short *)(param_1 + 0x1c) + sVar1;
        *(short *)((int)puVar10 + 0x12) = *(short *)(param_1 + 0x1e) - sVar1;
        *(short *)(puVar10 + 6) = *(short *)(param_1 + 0x1c) - sVar1;
        *(short *)((int)puVar10 + 0x1a) = *(short *)(param_1 + 0x1e) + sVar1;
        *(short *)(puVar10 + 8) = *(short *)(param_1 + 0x1c) + sVar1;
        *(short *)((int)puVar10 + 0x22) = *(short *)(param_1 + 0x1e) + sVar1;
        puVar10 = puVar10 + 10;
      }
    }
    iVar14 = iVar14 + 1;
    psVar12 = psVar12 + 4;
    pbVar13 = pbVar13 + 8;
  } while (iVar14 < 10);
  iVar15 = *param_2;
  iVar14 = param_2[1];
  uVar7 = iVar15 + 2;
  uVar5 = uVar7 & 3;
  uVar9 = (int)puVar10 - 0x26U & 3;
  puVar3 = (uint *)(((int)puVar10 - 0x26U) - uVar9);
  *puVar3 = *puVar3 & -1 << (uVar9 + 1) * 8 |
            (*(int *)(uVar7 - uVar5) << (3 - uVar5) * 8 | uVar6 & 0xffffffffU >> (uVar5 + 1) * 8) >>
            (3 - uVar9) * 8;
  uVar6 = iVar15 + 2;
  uVar7 = uVar6 & 3;
  puVar3 = (uint *)(uVar6 - uVar7);
  *puVar3 = *puVar3 & -1 << (uVar7 + 1) * 8 | (uint)(iVar14 << 8) >> (3 - uVar7) * 8;
  param_2[1] = (int)puVar10;
  return;
}



/* 8008ba8c */
/* upstream candidate. loop / invokes RotMatrix, gte_SetRotMatrix, gte_SetTransMatrix, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldv0, gte_ldv1, gte_ldv2, gte_rtps, gte_rtpt, gte_rtpt_b, gte_stFLAG, gte_stSXY0, gte_stSXY1, gte_stSXY2, gte_stsxy, gte_stsxy3, rand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_sun_flare_original_8008ba8c(uint *param_1,uint param_2,int param_3)

{
  uint uVar1;
  short sVar2;
  int iVar3;
  MATRIX *r0;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  uint uVar9;
  uint *puVar10;
  undefined *puVar11;
  uint uVar12;
  uint **ppuVar13;
  
  puVar11 = &DAT_1f80001c;
  ppuVar13 = (uint **)&DAT_1f800000;
  _DAT_1f80001c = param_1[2];
  _DAT_1f800020 = param_1[3];
  gte_ldv0((SVECTOR *)&DAT_1f80001c);
  gte_rtps();
  puVar10 = ppuVar13[1];
  puVar10[5] = 0x39209f;
  *(undefined2 *)(puVar10 + 7) = 0x3f80;
  puVar10[1] = 0x2e808080;
  puVar10[3] = 0x4f162080;
  *(undefined2 *)(puVar10 + 9) = 0x3f9f;
  iVar8 = gte_stFLAG();
  if (-1 < iVar8) {
    gte_stsxy((long *)&DAT_1f800024);
    iVar8 = (int)*(short *)(puVar11 + 8);
    if (iVar8 < 0) {
      iVar8 = -iVar8;
    }
    if (iVar8 < 0xb1) {
      iVar3 = (int)*(short *)(puVar11 + 10);
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      if (iVar3 < 0x89) {
        if ((param_2 & 0xff00) == 0) {
          if ((param_2 & 0xff) == 0) {
            return;
          }
          *(int *)(puVar11 + 0xc) = ((0x138 - (iVar8 + iVar3)) * 0x1000) / 0x138;
        }
        else {
          gte_ldv0((SVECTOR *)(param_1 + 4));
          gte_ldv1((SVECTOR *)(param_1 + 6));
          gte_ldv2((SVECTOR *)(param_1 + 8));
          gte_rtpt();
          *(int *)(puVar11 + 0xc) = ((0x138 - (iVar8 + iVar3)) * 0x1000) / 0x138;
          gte_stsxy3((long *)(puVar10 + 2),(long *)(puVar10 + 4),(long *)(puVar10 + 6));
          gte_ldv0((SVECTOR *)(param_1 + 10));
          gte_rtps();
          puVar7 = puVar10 + 10;
          uVar12 = (int)puVar7 * 0x100;
          iVar8 = (int)*(short *)(puVar11 + 8);
          iVar3 = (int)*(short *)(puVar11 + 10);
          *puVar10 = (uint)puVar7 & 0xffffff | 0x9000000;
          if (iVar8 < 0) {
            iVar8 = -iVar8;
          }
          if (iVar3 < 0) {
            iVar3 = -iVar3;
          }
          uVar6 = iVar8 + iVar3;
          iVar8 = 0xd0 - uVar6;
          gte_stsxy((long *)(puVar10 + 8));
          if (0 < iVar8) {
            *(undefined4 *)(puVar11 + 0x30) = 0;
            *(short *)(puVar11 + 0x34) = *(short *)(puVar11 + 8) * 4 + *(short *)(puVar11 + 10) * 8;
            RotMatrix((SVECTOR *)((uint)ppuVar13 | 0x4c),(MATRIX *)((uint)ppuVar13 | 100));
            gte_SetRotMatrix((MATRIX *)&DAT_1f800064);
            uVar6 = (iVar8 >> 2) + 0x17;
            *(uint *)(puVar11 + 0x10) = uVar6 * 0x10000 | uVar6 * 0x100 | uVar6 | 0x2e000000;
            *(undefined2 *)(puVar11 + 0x34) = 0x400;
            RotMatrix((SVECTOR *)((uint)ppuVar13 | 0x4c),(MATRIX *)((uint)ppuVar13 | 0x84));
            gte_ldTRX((int)*(short *)(puVar11 + 8));
            gte_ldTRY((int)*(short *)(puVar11 + 10));
            gte_ldTRZ((uint)*(ushort *)((int)ppuVar13 + 0x1a));
            sVar2 = -((short)(iVar8 >> 2) + 0xe);
            *(short *)(puVar11 + 0x30) = sVar2;
            *(short *)(puVar11 + 0x32) = sVar2;
            *(undefined2 *)(puVar11 + 0x34) = 0;
            *(undefined2 *)(puVar11 + 0x38) = 0;
            *(short *)(puVar11 + 0x3a) = sVar2;
            *(undefined2 *)(puVar11 + 0x3c) = 0;
            *(short *)(puVar11 + 0x40) = sVar2;
            *(undefined2 *)(puVar11 + 0x42) = 0;
            *(undefined2 *)(puVar11 + 0x44) = 0;
            gte_ldv0((SVECTOR *)&DAT_1f80004c);
            gte_ldv1((SVECTOR *)&DAT_1f800054);
            gte_ldv2((SVECTOR *)&DAT_1f80005c);
            uVar9 = 0;
            puVar10 = puVar7 + 1;
            do {
              uVar12 = uVar12 + 0x2800;
              if (uVar9 != 0) {
                resident_particle_compose_rotation_80086948(puVar11 + 0x68);
              }
              puVar10[7] = *(uint *)(puVar11 + 8);
              gte_rtpt_b();
              uVar6 = 0x3920bf;
              *puVar7 = uVar12 >> 8 | 0x9000000;
              *(undefined2 *)(puVar10 + 6) = 0x3fa0;
              puVar10[2] = 0x4f5620a0;
              puVar10[4] = 0x3920bf;
              *(undefined2 *)(puVar10 + 8) = 0x3fbf;
              *puVar10 = *(uint *)(puVar11 + 0x10);
              gte_stSXY0();
              if ((uVar9 & 1) == 0) {
                gte_stSXY1();
                gte_stSXY2();
              }
              else {
                gte_stSXY2();
                gte_stSXY1();
              }
              puVar10 = puVar10 + 10;
              uVar9 = uVar9 + 1;
              puVar7 = puVar7 + 10;
            } while ((int)uVar9 < 4);
            r0 = (MATRIX *)(*(int *)((int)register0x00000070 + 0x2e0) + 0x4c);
            gte_SetRotMatrix(r0);
            gte_SetTransMatrix(r0);
          }
          puVar5 = *ppuVar13;
          puVar4 = ppuVar13[1];
          uVar12 = (int)puVar5 + 0x3ffa;
          uVar9 = uVar12 & 3;
          uVar1 = (int)puVar7 - 0x26U & 3;
          puVar10 = (uint *)(((int)puVar7 - 0x26U) - uVar1);
          *puVar10 = *puVar10 & -1 << (uVar1 + 1) * 8 |
                     (*(int *)(uVar12 - uVar9) << (3 - uVar9) * 8 |
                     uVar6 & 0xffffffffU >> (uVar9 + 1) * 8) >> (3 - uVar1) * 8;
          uVar12 = (int)puVar5 + 0x3ffa;
          uVar6 = uVar12 & 3;
          puVar10 = (uint *)(uVar12 - uVar6);
          *puVar10 = *puVar10 & -1 << (uVar6 + 1) * 8 | (uint)((int)puVar4 << 8) >> (3 - uVar6) * 8;
          ppuVar13[1] = puVar7;
        }
        if ((param_2 & 0xff) != 0) {
          if (0x800 < *(int *)(puVar11 + 0xc)) {
            if ((param_2 & 0xff) == 1) {
              *param_1 = *param_1 | 1;
              iVar8 = (*(int *)(puVar11 + 0xc) + -0x800) * 0x50;
              if (iVar8 < 0) {
                iVar8 = iVar8 + 0x7ff;
              }
              uVar12 = iVar8 >> 0xb;
              puVar10 = ppuVar13[1];
              *puVar10 = **ppuVar13 | 0x3000000;
              **ppuVar13 = (uint)puVar10 & 0xffffff;
              *(undefined2 *)(puVar10 + 2) = 0xff60;
              puVar10[1] = uVar12 | uVar12 << 0x10 | uVar12 << 8 | 0x62000000;
              *(undefined2 *)((int)puVar10 + 10) = 0xff88;
              puVar10[3] = 0xf00140;
              ppuVar13[1] = puVar10 + 4;
            }
            else {
              *param_1 = *param_1 | 2;
              param_1[1] = (*(int *)(puVar11 + 0xc) + -0x800) * 2;
            }
            if (0xc00 < *(int *)(puVar11 + 0xc)) {
              *(int *)(puVar11 + 0xc) = *(int *)(puVar11 + 0xc) * -3 + 0x3000;
            }
          }
          iVar8 = (*(int *)(puVar11 + 0xc) + -0x200 >> 5) + 0x18;
          if (iVar8 < 0xf1) {
            uVar12 = rand();
            iVar8 = iVar8 + (uVar12 & 7);
          }
          else {
            iVar8 = 0xf0;
          }
          if (param_3 + -0x380000 < (int)ppuVar13[3]) {
            iVar8 = iVar8 - ((int)ppuVar13[3] - (param_3 + -0x380000) >> 0xe);
          }
          if (0 < iVar8) {
            *(int *)(puVar11 + 0x10) = iVar8;
            resident_flare_sprites_8008b7ac(puVar11,ppuVar13);
          }
        }
      }
    }
  }
  return;
}


