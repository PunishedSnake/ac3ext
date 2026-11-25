/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 800800e0 */
/* upstream candidate. Purpose unresolved */


void resident_hit_sparks_recorded_800800e0(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = resident_record_effect_8007ece8(0,param_1);
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xfffff00f | (param_2 & 0xff) << 4;
  resident_hit_sparks_8007fe28(param_1);
  return;
}



/* 80080140 */
/* upstream candidate. switch dispatch / loop / invokes rand */


void resident_ground_hit_80080140(int *param_1,int param_2,uint param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 *puVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  if (5 < param_3) {
    return;
  }
  iVar11 = *param_1;
  iVar12 = param_1[1];
  iVar13 = param_1[2];
  if (param_3 < 3) {
    puVar3 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    puVar3[1] = iVar11;
    puVar3[2] = iVar12;
    puVar3[3] = iVar13;
    if (param_3 == 2) {
      if (param_2 != 1) {
        *puVar3 = 0xbffff;
        *(undefined2 *)((int)puVar3 + 0x16) = 0;
        *(undefined2 *)(puVar3 + 6) = 0x100;
        iVar5 = rand();
        iVar10 = 0;
        *(ushort *)((int)puVar3 + 0x1a) = ((ushort)iVar5 & 0x7f) + 0x78;
        do {
          puVar6 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
          uVar1 = (ushort)iVar10;
          if (puVar6 == (undefined2 *)0x0) {
            return;
          }
          *puVar6 = 0;
          puVar6[1] = uVar1 + 0x10;
          uVar7 = rand();
          uVar9 = (int)uVar7 >> 8 | uVar7 << 7;
          iVar10 = iVar10 + 1;
          puVar6[8] = (((ushort)uVar9 & 0xff) - 0x80) * 4;
          puVar6[9] = ((ushort)((int)uVar9 >> 1) & 0x3fc) - 0x280;
          puVar6[10] = (((ushort)((int)uVar9 >> 6) & 0xff) - 0x80) * 4;
          puVar6[0xb] = 0x18a;
          *(uint *)(puVar6 + 2) = iVar11 + ((uVar7 & 0xff) - 0x80) * 0x100;
          *(uint *)(puVar6 + 4) = iVar12 + (((int)uVar7 >> 3 & 0xffU) - 0x80) * 0x100 + -0x28000;
          *(uint *)(puVar6 + 6) = iVar13 + (((int)uVar7 >> 6 & 0xffU) - 0x80) * 0x100;
          puVar6[0xc] = 0;
          puVar6[0xd] = (uVar1 & 3) + 0xe;
        } while (iVar10 < 4);
        return;
      }
      uVar4 = 0xeffff;
      uVar8 = 0x640120;
    }
    else {
      switch(param_2) {
      default:
        *puVar3 = 0xaffff;
        *(undefined2 *)((int)puVar3 + 0x16) = 0;
        puVar3[6] = 0x500000;
        return;
      case 1:
        uVar4 = 0xcffff;
        uVar8 = 0x500120;
        break;
      case 2:
        uVar4 = 0xaffff;
        uVar8 = 0x500121;
        break;
      case 3:
        uVar4 = 0xaffff;
        uVar8 = 0x500122;
        break;
      case 4:
        *puVar3 = 0xcffff;
        iVar11 = rand();
        *(ushort *)(puVar3 + 4) = ((ushort)iVar11 & 0x3f) - 0x20;
        *(ushort *)(puVar3 + 5) = ((ushort)(iVar11 >> 6) & 0x3f) - 0x20;
        *(ushort *)((int)puVar3 + 0x12) = ((ushort)(iVar11 >> 3) & 0x3f) - 0x20;
        *(undefined2 *)((int)puVar3 + 0x16) = 0x88;
        puVar3[6] = 0x640123;
        return;
      case 5:
        uVar4 = 0xaffff;
        uVar8 = 0x500124;
      }
    }
    *puVar3 = uVar4;
    *(undefined2 *)((int)puVar3 + 0x16) = 0;
    puVar3[6] = uVar8;
    return;
  }
  puVar3 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar3 == (undefined4 *)0x0) {
    return;
  }
  *(undefined2 *)((int)puVar3 + 0x16) = 0x90;
  puVar3[1] = iVar11;
  puVar3[2] = iVar12;
  puVar3[3] = iVar13;
  *(undefined2 *)(puVar3 + 5) = 0;
  if (param_3 == 4) {
    *puVar3 = 0x140000;
    puVar3[4] = 0xff600000;
    uVar2 = 0x800;
  }
  else {
    if ((param_3 < 5) && (param_3 == 3)) {
      *puVar3 = 0x100000;
      puVar3[4] = 0xff800000;
      *(undefined2 *)(puVar3 + 6) = 0x601;
      iVar11 = rand();
      *(ushort *)((int)puVar3 + 0x1a) = ((ushort)iVar11 & 0x3f) + 0xd0;
      return;
    }
    *puVar3 = 0x140000;
    puVar3[4] = 0xff600000;
    uVar2 = 0x803;
  }
  *(undefined2 *)(puVar3 + 6) = uVar2;
  iVar11 = rand();
  *(ushort *)((int)puVar3 + 0x1a) = ((ushort)iVar11 & 0x3f) + 0x10c;
  return;
}



/* 800804b8 */
/* upstream candidate. Purpose unresolved */


void resident_ground_hit_recorded_800804b8(undefined4 param_1,uint param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = resident_record_effect_8007ece8(1,param_1);
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xfffff000 | (param_3 & 0xff) << 4 | param_2 & 0xf;
  resident_ground_hit_80080140(param_1,param_2 & 0xf,param_3);
  return;
}



/* 80080534 */
/* upstream candidate. loop / invokes rand */


void resident_air_burst_80080534(int *param_1,int *param_2)

{
  short sVar1;
  undefined4 *puVar2;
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
  
  iVar12 = *param_1;
  iVar11 = param_1[1];
  iVar10 = param_1[2];
  puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar2 != (undefined4 *)0x0) {
    *puVar2 = 0xeffff;
    puVar2[1] = iVar12;
    puVar2[2] = iVar11;
    puVar2[3] = iVar10;
    *(undefined2 *)((int)puVar2 + 0x16) = 0;
    puVar2[6] = 0x1000100;
  }
  puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  iVar9 = 0;
  if (puVar3 != (undefined2 *)0x0) {
    iVar4 = rand();
    *puVar3 = 0;
    puVar3[1] = ((ushort)iVar4 & 3) + 9;
    *(int *)(puVar3 + 2) = iVar12;
    *(int *)(puVar3 + 4) = iVar11;
    *(int *)(puVar3 + 6) = iVar10;
    puVar3[10] = 0;
    puVar3[0xb] = ((ushort)iVar4 & 0x3f) + 400;
  }
  iVar4 = *param_2;
  iVar7 = param_2[1];
  iVar5 = param_2[2];
  do {
    puVar3 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar3 == (undefined2 *)0x0) {
      return;
    }
    *puVar3 = 0;
    puVar3[1] = (short)iVar9 + 0x20;
    uVar6 = rand();
    uVar8 = (int)uVar6 >> 8 | uVar6 << 7;
    *(uint *)(puVar3 + 2) = iVar12 + ((uVar6 & 0xff) - 0x80) * 0x100;
    puVar3[8] = (short)(iVar4 >> 9) + -0x80 + ((ushort)uVar8 & 0xff);
    puVar3[9] = (short)(iVar7 >> 9) + (((ushort)((int)uVar8 >> 3) & 0xff) - 0x100);
    puVar3[10] = (short)(iVar5 >> 9) + -0x80 + ((ushort)((int)uVar8 >> 6) & 0xff);
    *(uint *)(puVar3 + 4) = iVar11 + (((int)uVar6 >> 3 & 0xffU) - 0x80) * 0x100;
    *(uint *)(puVar3 + 6) = iVar10 + (((int)uVar6 >> 6 & 0xffU) - 0x80) * 0x100;
    if (iVar9 < 2) {
      puVar3[0xb] = 0x93;
      puVar3[0xc] = 0x1504;
      sVar1 = ((ushort)(uVar6 >> 8) & 0x1f) + 0xf0;
    }
    else {
      puVar3[0xb] = 0x188;
      sVar1 = (short)iVar9 + 0x14;
      puVar3[0xc] = 0;
    }
    puVar3[0xd] = sVar1;
    iVar9 = iVar9 + 1;
  } while (iVar9 < 8);
  return;
}



/* 8008074c */
/* upstream candidate. Purpose unresolved */


void resident_explosion_air_8008074c(undefined4 param_1,undefined4 param_2,undefined param_3)

{
  int iVar1;
  
  iVar1 = resident_entry_8007ed9c(0,param_1,param_2);
  *(undefined *)(iVar1 + 2) = param_3;
  resident_air_burst_80080534(param_1,param_2);
  return;
}



/* 800807a4 */
/* upstream candidate. loop / invokes rand */


void resident_fireball_800807a4(int *param_1,int *param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar11 = *param_1;
  iVar10 = param_1[1];
  iVar9 = param_1[2];
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0xeffff;
    puVar1[1] = iVar11;
    puVar1[2] = iVar10;
    puVar1[3] = iVar9;
    *(undefined2 *)((int)puVar1 + 0x16) = 0;
    puVar1[6] = 0x1000100;
  }
  puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar2 != (undefined2 *)0x0) {
    iVar3 = rand();
    puVar2[1] = ((ushort)iVar3 & 3) + 9;
    *puVar2 = 0;
    *(int *)(puVar2 + 2) = iVar11;
    *(int *)(puVar2 + 4) = iVar10;
    *(int *)(puVar2 + 6) = iVar9;
    *(undefined4 *)(puVar2 + 8) = param_3;
    puVar2[10] = 1;
    puVar2[0xb] = ((ushort)iVar3 & 0x3f) + 400;
  }
  iVar8 = 0;
  iVar3 = *param_2;
  iVar6 = param_2[1];
  iVar4 = param_2[2];
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) {
      return;
    }
    *puVar2 = 0;
    puVar2[1] = (short)iVar8 + 0x18;
    uVar5 = rand();
    uVar7 = (int)uVar5 >> 8 | uVar5 << 7;
    puVar2[8] = (short)(-iVar3 >> 0xb) + (((ushort)uVar7 & 0xff) - 0x80) * 2;
    puVar2[9] = (short)(-iVar6 >> 0xb) + (((ushort)((int)uVar7 >> 2) & 0x1fe) - 0x130);
    puVar2[10] = (short)(-iVar4 >> 0xb) + (((ushort)((int)uVar7 >> 6) & 0xff) - 0x80) * 2;
    *(uint *)(puVar2 + 2) = iVar11 + ((uVar5 & 0xff) - 0x80) * 0x200;
    *(uint *)(puVar2 + 4) = iVar10 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x200;
    *(uint *)(puVar2 + 6) = iVar9 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x200;
    if (iVar8 < 2) {
      puVar2[0xb] = 0x8b;
      puVar2[0xc] = 0x1504;
      puVar2[0xd] = ((ushort)(uVar5 >> 8) & 0x1f) + 0xf0;
      puVar2[9] = puVar2[9] + -0x80;
    }
    else {
      puVar2[0xb] = 0x188;
      puVar2[0xc] = 0;
      puVar2[0xd] = (short)iVar8 + 0x14;
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 8);
  return;
}



/* 800809f0 */
/* upstream candidate. Purpose unresolved */


void resident_explosion_big_800809f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined param_4)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = resident_surface_angles_80089e48(param_3);
  iVar2 = resident_entry_8007eeac(0,param_1,param_2);
  *(undefined *)(iVar2 + 2) = param_4;
  *(uint *)(iVar2 + 0x10) =
       *(uint *)(iVar2 + 0x10) & 0xff000000 | uVar1 & 0xfff | ((int)uVar1 >> 0x10 & 0xfffU) << 0xc;
  resident_fireball_800807a4(param_1,param_2);
  return;
}



/* 80080a94 */
/* upstream candidate. loop / invokes rand */


void resident_blast_small_80080a94(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  short sVar6;
  
  puVar1 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x29000a;
    puVar1[1] = param_1;
    puVar1[2] = param_2;
    puVar1[3] = param_3;
    puVar1[5] = 0x3200002;
  }
  iVar5 = 0;
  sVar6 = 800;
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) {
      return;
    }
    *puVar2 = 0;
    puVar2[1] = ((ushort)iVar5 & 3) + 0x3c;
    uVar3 = rand();
    uVar4 = (int)uVar3 >> 8 | uVar3 << 7;
    puVar2[0xd] = sVar6;
    sVar6 = sVar6 + 2;
    iVar5 = iVar5 + 1;
    puVar2[8] = (((ushort)uVar4 & 0xff) - 0x80) * 2;
    puVar2[9] = ((ushort)((int)uVar4 >> 2) & 0x1fe) - 0x180;
    puVar2[10] = (((ushort)((int)uVar4 >> 6) & 0xff) - 0x80) * 2;
    puVar2[0xb] = 0x18e;
    puVar2[0xc] = 0x1a02;
    *(uint *)(puVar2 + 2) = param_1 + ((uVar3 & 0xff) - 0x80) * 0x100;
    *(uint *)(puVar2 + 4) = param_2 + (((int)uVar3 >> 3 & 0xffU) - 0x80) * 0x100;
    *(uint *)(puVar2 + 6) = param_3 + (((int)uVar3 >> 6 & 0xffU) - 0x80) * 0x100;
  } while (iVar5 < 0x14);
  return;
}



/* 80080c08 */
/* upstream candidate. loop / invokes rand */


void resident_blast_large_80080c08(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  undefined2 *puVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  int iVar6;
  short sVar7;
  
  puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar2 != (undefined2 *)0x0) {
    iVar6 = 0;
    iVar3 = rand();
    sVar7 = -1;
    *puVar2 = 0xffff;
    uVar1 = (ushort)iVar3;
    puVar2[1] = (uVar1 & 7) + 0x28;
    puVar2[0xb] = 0x95;
    puVar2[9] = -0x200 - (uVar1 & 0x3f);
    puVar2[0xc] = 0x210;
    *(int *)(puVar2 + 2) = param_1;
    *(int *)(puVar2 + 4) = param_2;
    *(int *)(puVar2 + 6) = param_3;
    puVar2[8] = 0;
    puVar2[10] = 0;
    puVar2[0xd] = (uVar1 & 0x7f) + 0x2d0;
    do {
      psVar4 = (short *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
      if (psVar4 == (short *)0x0) break;
      iVar6 = iVar6 + 1;
      uVar5 = rand();
      *psVar4 = sVar7;
      sVar7 = sVar7 + -2;
      psVar4[1] = ((ushort)uVar5 & 3) + 0xc;
      *(uint *)(psVar4 + 2) = param_1 + ((uVar5 & 0xff) - 0x80) * 0x4000;
      *(uint *)(psVar4 + 6) = param_3 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x4000;
      psVar4[0xc] = 0x100;
      psVar4[0xd] = ((ushort)((int)uVar5 >> 7) & 0x7f) + 500;
      *(int *)(psVar4 + 4) = param_2;
      psVar4[0xb] = 0;
    } while (iVar6 < 7);
  }
  puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
  if (puVar2 != (undefined2 *)0x0) {
    iVar3 = rand();
    puVar2[1] = ((ushort)iVar3 & 3) + 0x18;
    puVar2[10] = 1;
    puVar2[0xb] = ((ushort)iVar3 & 0x7f) + 0x4b0;
    *puVar2 = 0;
    *(int *)(puVar2 + 2) = param_1;
    *(int *)(puVar2 + 4) = param_2;
    *(int *)(puVar2 + 6) = param_3;
    *(undefined4 *)(puVar2 + 8) = 0x400;
  }
  iVar3 = 0;
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) {
      return;
    }
    iVar3 = iVar3 + 1;
    uVar5 = rand();
    puVar2[1] = ((ushort)uVar5 & 0xf) + 0x1e;
    *(uint *)(puVar2 + 2) = param_1 + ((uVar5 & 0xff) - 0x80) * 0x2000;
    *puVar2 = 0;
    *(int *)(puVar2 + 4) = param_2 + -0x50000;
    *(uint *)(puVar2 + 6) = param_3 + (((int)uVar5 >> 4 & 0xffU) - 0x80) * 0x2000;
    iVar6 = rand();
    puVar2[8] = (((ushort)iVar6 & 0xff) - 0x80) * 2;
    puVar2[9] = ((ushort)(iVar6 >> 2) & 0x1fe) - 0x240;
    puVar2[10] = (((ushort)(iVar6 >> 6) & 0xff) - 0x80) * 2;
    puVar2[0xb] = 0x8d;
    puVar2[0xc] = 0x1c04;
    puVar2[0xd] = ((ushort)((uint)iVar6 >> 8) & 0x7f) + 800;
  } while (iVar3 < 10);
  return;
}



/* 80080eb4 */
/* upstream candidate. indirect call expression */


void resident_blast_effect_fx_80080eb4(undefined4 *param_1,uint param_2)

{
  code *local_10 [2];
  
  local_10[0] = resident_blast_small_80080a94;
  local_10[1] = resident_blast_large_80080c08;
  (*local_10[param_2 & 1])(*param_1,param_1[1],param_1[2]);
  return;
}



/* 80080f10 */
/* upstream candidate. Purpose unresolved */


void resident_blast_effect_80080f10(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = resident_record_effect_8007ece8(5,param_1);
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xfffff00f | (param_2 & 0xff) << 4;
  resident_blast_effect_fx_80080eb4(param_1);
  return;
}



/* 80080f70 */
/* upstream candidate. loop / invokes rand */


void resident_explosion_fall_fx_80080f70(int *param_1,int *param_2,int param_3)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  undefined2 *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar11 = *param_1;
  iVar12 = param_1[1];
  iVar13 = param_1[2];
  if (param_3 == 1) {
    resident_fx_80089504_80089504(iVar11,iVar12,iVar13);
  }
  else {
    puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    iVar10 = 0;
    if (puVar2 != (undefined4 *)0x0) {
      iVar3 = rand();
      *puVar2 = 0x1cffff;
      puVar2[1] = iVar11;
      puVar2[2] = iVar12;
      puVar2[3] = iVar13;
      *(undefined2 *)((int)puVar2 + 0x16) = 0;
      *(undefined2 *)(puVar2 + 6) = 0x210;
      *(ushort *)((int)puVar2 + 0x1a) = ((ushort)iVar3 & 0x3f) + 0x24c;
    }
    do {
      psVar4 = (short *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
      if (psVar4 == (short *)0x0) break;
      uVar5 = rand();
      iVar3 = iVar10 + 1;
      *psVar4 = (short)iVar10 * -2 - ((ushort)uVar5 & 1);
      psVar4[1] = ((ushort)((int)uVar5 >> 1) & 3) + 0xf;
      *(uint *)(psVar4 + 2) = iVar11 + ((uVar5 & 0xff) - 0x80) * 0x1000;
      *(uint *)(psVar4 + 4) = iVar12 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x1000;
      *(uint *)(psVar4 + 6) = iVar13 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x1000;
      psVar4[0xc] = 0x100;
      psVar4[0xd] = ((ushort)((int)uVar5 >> 7) & 0x7f) + 300 + (short)iVar10 * -0x20;
      psVar4[0xb] = 0;
      iVar10 = iVar3;
    } while (iVar3 < 4);
    puVar6 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
    iVar10 = 0;
    if (puVar6 != (undefined2 *)0x0) {
      iVar3 = rand();
      *puVar6 = 0;
      puVar6[1] = ((ushort)iVar3 & 3) + 0x10;
      *(int *)(puVar6 + 2) = iVar11;
      *(int *)(puVar6 + 4) = iVar12;
      *(int *)(puVar6 + 6) = iVar13;
      puVar6[10] = 0;
      puVar6[0xb] = ((ushort)iVar3 & 0xff) + 0x640;
    }
    iVar3 = *param_2;
    iVar8 = param_2[1];
    iVar7 = param_2[2];
    do {
      puVar6 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
      sVar1 = (short)iVar10;
      if (puVar6 == (undefined2 *)0x0) {
        return;
      }
      *puVar6 = 0;
      puVar6[1] = sVar1 + 0x1c;
      uVar5 = rand();
      uVar9 = (int)uVar5 >> 8 | uVar5 << 7;
      *(uint *)(puVar6 + 2) = iVar11 + ((uVar5 & 0xff) - 0x80) * 0x200;
      puVar6[8] = (short)(iVar3 >> 9) + -0x80 + ((ushort)uVar9 & 0xff);
      puVar6[9] = (short)(iVar8 >> 9) + (((ushort)((int)uVar9 >> 3) & 0xff) - 0xc0);
      puVar6[10] = (short)(iVar7 >> 9) + -0x80 + ((ushort)((int)uVar9 >> 6) & 0xff);
      *(uint *)(puVar6 + 4) = iVar12 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x200 + -0x28000;
      *(uint *)(puVar6 + 6) = iVar13 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x200;
      if (iVar10 < 3) {
        puVar6[0xb] = 0x8c;
        puVar6[0xc] = 0x1504;
        puVar6[0xd] = sVar1 * 0x20 + 0x118;
        puVar6[9] = puVar6[9] + -0x80;
      }
      else {
        puVar6[0xb] = 0x188;
        puVar6[0xc] = 0;
        puVar6[0xd] = sVar1 + 0x18;
      }
      iVar10 = iVar10 + 1;
    } while (iVar10 < 0x10);
  }
  return;
}



/* 80081298 */
/* upstream candidate. Purpose unresolved */


void resident_explosion_fall_80081298(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if ((*puGp000002e0 & 0x100) != 0) {
    param_3 = 1;
  }
  iVar1 = resident_entry_8007ed9c(1,param_1,param_2);
  *(char *)(iVar1 + 2) = (char)param_3;
  resident_explosion_fall_fx_80080f70(param_1,param_2,param_3);
  return;
}



/* 8008129c */
/* unresolved. Purpose unresolved */


void resident_entry_8008129c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint *in_v0;
  int iVar1;
  
  if ((*in_v0 & 0x100) != 0) {
    param_3 = 1;
  }
  iVar1 = resident_entry_8007ed9c(1,param_1,param_2);
  *(char *)(iVar1 + 2) = (char)param_3;
  resident_explosion_fall_fx_80080f70(param_1,param_2,param_3);
  return;
}



/* 8008130c */
/* upstream candidate. Purpose unresolved */


void resident_destroy_effect_recorded_8008130c(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = resident_record_effect_8007ece8(4,param_1);
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) & 0xfffff00f | (param_2 & 0xff) << 4;
  resident_destroy_effect_80089bb4(param_1);
  return;
}



/* 8008136c */
/* upstream candidate. invokes rand */


void resident_smoke_fire_8008136c(int *param_1,int *param_2)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar8 = *param_2;
  iVar9 = param_2[1];
  iVar10 = param_2[2];
  uVar3 = rand();
  iVar7 = *param_1 + (uVar3 & 0x7f) * 0x800;
  uVar3 = rand();
  iVar6 = param_1[1] + (uVar3 & 0x7f) * 0x800;
  uVar3 = rand();
  iVar5 = param_1[2] + (uVar3 & 0x7f) * 0x800;
  uVar3 = rand();
  puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar4 != (undefined4 *)0x0) {
    *puVar4 = 0x280000;
    *(undefined2 *)(puVar4 + 6) = 0x210;
    puVar4[1] = iVar7;
    puVar4[2] = iVar6;
    puVar4[3] = iVar5;
    *(undefined2 *)((int)puVar4 + 0x16) = 0;
    *(ushort *)((int)puVar4 + 0x1a) = ((ushort)uVar3 & 0x3f) + 0x80;
  }
  if (((uVar3 & 1) != 0) &&
     (puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar4 != (undefined4 *)0x0)) {
    *puVar4 = 0xcffff;
    puVar4[1] = iVar7 - iVar8;
    puVar4[2] = iVar6 - iVar9;
    puVar4[3] = iVar5 - iVar10;
    *(undefined2 *)(puVar4 + 6) = 0x100;
    *(undefined2 *)((int)puVar4 + 0x16) = 0;
    *(ushort *)((int)puVar4 + 0x1a) = ((ushort)((int)uVar3 >> 3) & 0x3f) + 0x58;
  }
  if (((uVar3 & 3) != 0) &&
     (puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar4 != (undefined4 *)0x0))
  {
    puVar4[1] = iVar7;
    puVar4[2] = iVar6;
    puVar4[3] = iVar5;
    uVar3 = rand();
    uVar1 = (ushort)uVar3;
    *(ushort *)(puVar4 + 4) = (short)((uint)iVar8 >> 8) + -0x80 + (uVar1 & 0xff);
    *(ushort *)((int)puVar4 + 0x12) =
         (short)((uint)iVar9 >> 8) + -0x80 + ((ushort)((int)uVar3 >> 3) & 0xff);
    *(ushort *)(puVar4 + 5) =
         (short)((uint)iVar10 >> 8) + -0x80 + ((ushort)((int)uVar3 >> 6) & 0xff);
    if ((uVar3 & 1) == 0) {
      *puVar4 = 0x1e0000;
      *(undefined2 *)((int)puVar4 + 0x16) = 0x18c;
      sVar2 = (uVar1 & 7) + 0x14;
      *(undefined2 *)(puVar4 + 6) = 0;
    }
    else {
      *puVar4 = 0x120000;
      *(undefined2 *)((int)puVar4 + 0x16) = 0x8b;
      *(undefined2 *)(puVar4 + 6) = 0x1504;
      sVar2 = (uVar1 & 0x1f) + 100;
    }
    *(short *)((int)puVar4 + 0x1a) = sVar2;
  }
  return;
}



/* 8008158c */
/* upstream candidate. invokes rand */


void resident_smoke_flash_8008158c(int *param_1,int *param_2)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar8 = *param_2;
  iVar9 = param_2[1];
  iVar10 = param_2[2];
  iVar7 = *param_1 + iVar8;
  iVar6 = param_1[2] + iVar10;
  iVar5 = param_1[1] + iVar9;
  uVar3 = rand();
  puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  uVar1 = (ushort)uVar3;
  if (puVar4 != (undefined2 *)0x0) {
    *puVar4 = 0xffff;
    puVar4[1] = (uVar1 & 7) + 9;
    *(uint *)(puVar4 + 2) = iVar7 + ((uVar3 & 0xff) - 0x80) * 0x200;
    *(uint *)(puVar4 + 4) = iVar5 + (((int)uVar3 >> 3 & 0xffU) - 0x80) * 0x200;
    *(uint *)(puVar4 + 6) = iVar6 + (((int)uVar3 >> 6 & 0xffU) - 0x80) * 0x200;
    puVar4[0xc] = 0x100;
    puVar4[0xb] = 0;
    puVar4[0xd] = (uVar1 & 0x3f) + 0x5a;
  }
  if ((uVar3 & 1) != 0) {
    puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar4 != (undefined2 *)0x0) {
      *puVar4 = 0;
      puVar4[1] = (uVar1 & 7) + 0x10;
      *(int *)(puVar4 + 2) = iVar7;
      *(int *)(puVar4 + 4) = iVar5;
      *(int *)(puVar4 + 6) = iVar6;
      uVar3 = rand();
      uVar1 = (ushort)uVar3;
      puVar4[8] = (short)((uint)iVar8 >> 8) + -0x40 + (uVar1 & 0x7f);
      puVar4[9] = (short)((uint)iVar9 >> 8) + -0x40 + ((ushort)((int)uVar3 >> 3) & 0x7f);
      puVar4[10] = (short)((uint)iVar10 >> 8) + -0x40 + ((ushort)((int)uVar3 >> 6) & 0x7f);
      if ((uVar3 & 1) == 0) {
        puVar4[0xb] = 0x18c;
        sVar2 = (uVar1 & 7) + 0x14;
        puVar4[0xc] = 0;
      }
      else {
        puVar4[0xb] = 0x8d;
        puVar4[0xc] = 0x1504;
        sVar2 = (uVar1 & 0x3f) + 0x96;
      }
      puVar4[0xd] = sVar2;
    }
  }
  return;
}



/* 80081760 */
/* upstream candidate. invokes rand */


void resident_smoke_black_80081760(int *param_1,int *param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  undefined2 *puVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar8 = *param_2;
  iVar9 = param_2[1];
  iVar10 = param_2[2];
  iVar11 = *param_1 + iVar8;
  iVar12 = param_1[1] + iVar9;
  iVar13 = param_1[2] + iVar10;
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  sVar1 = (short)(-iVar8 >> 0xb);
  sVar2 = (short)(-iVar9 >> 0xb);
  sVar3 = (short)(-iVar10 >> 0xb);
  if (puVar5 != (undefined2 *)0x0) {
    uVar6 = rand();
    uVar7 = (int)uVar6 >> 8 | uVar6 << 7;
    *(uint *)(puVar5 + 2) = iVar11 + ((uVar6 & 0xff) - 0x80) * 0x200;
    puVar5[8] = sVar1 + -0x80 + ((ushort)uVar7 & 0xff);
    puVar5[9] = sVar2 + -0x100;
    puVar5[0xb] = 0x84;
    puVar5[0xc] = 0x210;
    *puVar5 = 0;
    puVar5[1] = ((ushort)uVar6 & 0x1f) + 0x1e;
    *(uint *)(puVar5 + 4) = iVar12 + (((int)uVar6 >> 3 & 0xffU) - 0x80) * 0x200;
    *(uint *)(puVar5 + 6) = iVar13 + (((int)uVar6 >> 6 & 0xffU) - 0x80) * 0x200;
    puVar5[10] = sVar3 + -0x80 + ((ushort)((int)uVar7 >> 7) & 0xff);
    puVar5[0xd] = ((ushort)(uVar6 >> 8) & 0x7f) + 0x78;
  }
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar5 != (undefined2 *)0x0) {
    uVar6 = rand();
    *(uint *)(puVar5 + 2) = iVar11 + ((uVar6 & 0xff) - 0x80) * 0x200;
    uVar4 = (ushort)(uVar6 >> 8);
    puVar5[8] = sVar1 + -0x40 + (uVar4 & 0x7f);
    puVar5[9] = sVar2 + -0x100;
    puVar5[0xb] = 0x83;
    puVar5[0xc] = 0x1604;
    *puVar5 = 0;
    puVar5[1] = ((ushort)uVar6 & 0xf) + 0x12;
    *(uint *)(puVar5 + 4) = iVar12 + (((int)uVar6 >> 3 & 0xffU) - 0x80) * 0x200;
    *(uint *)(puVar5 + 6) = iVar13 + (((int)uVar6 >> 6 & 0xffU) - 0x80) * 0x200;
    puVar5[10] = sVar3 + -0x40 + ((ushort)((int)((int)uVar6 >> 8 | uVar6 << 7) >> 7) & 0x7f);
    puVar5[0xd] = (uVar4 & 0x3f) + 100;
  }
  return;
}



/* 80081994 */
/* upstream candidate. invokes rand */


void resident_smoke_trail_light_80081994(int *param_1,int *param_2)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  uint uVar6;
  undefined2 *puVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  
  iVar11 = *param_2;
  iVar12 = param_2[1];
  iVar13 = param_2[2];
  iVar14 = *param_1 - iVar11;
  iVar15 = param_1[1] - iVar12;
  iVar16 = param_1[2] - iVar13;
  uVar6 = rand();
  puVar7 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  uVar5 = (ushort)uVar6;
  sVar2 = (short)(-iVar11 >> 7);
  sVar3 = (short)(-iVar12 >> 7);
  sVar4 = (short)(-iVar13 >> 7);
  if (puVar7 != (undefined2 *)0x0) {
    uVar8 = uVar6 & 0xff;
    uVar9 = (int)uVar6 >> 3;
    uVar10 = (int)uVar6 >> 6;
    uVar6 = (int)uVar6 >> 8 | uVar6 << 7;
    *(uint *)(puVar7 + 2) = iVar14 + (uVar8 - 0x80) * 0x100;
    *(uint *)(puVar7 + 4) = iVar15 + ((uVar9 & 0xff) - 0x80) * 0x100;
    uVar1 = (ushort)uVar6 & 0xff;
    puVar7[8] = sVar2 + -0x80 + uVar1;
    puVar7[9] = sVar3 + -0xc0;
    puVar7[0xb] = 0x86;
    *puVar7 = 0;
    puVar7[1] = (uVar5 & 0xf) + 0x1e;
    *(uint *)(puVar7 + 6) = iVar16 + ((uVar10 & 0xff) - 0x80) * 0x100;
    puVar7[10] = sVar4 + -0x80 + ((ushort)((int)uVar6 >> 7) & 0xff);
    puVar7[0xc] = 0x1804;
    puVar7[0xd] = uVar1 + 200;
  }
  if (((uVar6 & 1) != 0) &&
     (puVar7 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar7 != (undefined2 *)0x0)) {
    uVar6 = rand();
    *puVar7 = 0xffff;
    *(uint *)(puVar7 + 4) = iVar15 + (((int)uVar6 >> 3 & 0xffU) - 0x80) * 0x100;
    uVar5 = (ushort)(uVar6 >> 8) & 0x7f;
    puVar7[8] = sVar2 + -0x40 + uVar5;
    *(uint *)(puVar7 + 2) = iVar14 + ((uVar6 & 0xff) - 0x80) * 0x100;
    puVar7[9] = sVar3 + -0xc0;
    puVar7[0xb] = 0x87;
    puVar7[1] = ((ushort)uVar6 & 0x1f) + 0x32;
    *(uint *)(puVar7 + 6) = iVar16 + (((int)uVar6 >> 6 & 0xffU) - 0x80) * 0x100;
    puVar7[10] = sVar4 + -0x40 + ((ushort)((int)((int)uVar6 >> 8 | uVar6 << 7) >> 7) & 0x7f);
    puVar7[0xc] = 0x210;
    puVar7[0xd] = uVar5 + 200;
  }
  return;
}



/* 80081bc8 */
/* upstream candidate. indirect call expression */


void resident_smoke_fx_80081bc8(undefined4 param_1,undefined4 param_2,uint param_3)

{
  code *local_18 [4];
  
  local_18[0] = (code *)PTR_FUN_8002479c;
  local_18[1] = (code *)PTR_FUN_800247a0;
  local_18[2] = (code *)PTR_FUN_800247a4;
  local_18[3] = (code *)PTR_FUN_800247a8;
  if (param_3 < 4) {
    (*local_18[param_3])();
  }
  return;
}



/* 80081c30 */
/* upstream candidate. invokes rand */


void resident_smoke_80081c30(undefined4 param_1,undefined4 param_2,uint param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  
  if ((param_4 < 2) && ((*puGp000002e0 & 0x100) != 0)) {
    param_4 = 1;
    param_3 = 0;
  }
  uVar1 = param_3 & 1;
  if (param_4 != 1) {
    if (param_4 == 0) {
      uVar1 = param_3 & 3;
    }
    else {
      if (param_4 != 2) {
        if (param_4 == 3) {
          if ((param_3 & 1) != 0) {
            return;
          }
          uVar1 = rand();
          if ((uVar1 & 3) == 0) {
            return;
          }
        }
        goto LAB_80081d18;
      }
      if ((param_3 & 3) != 0) {
        return;
      }
      uVar1 = rand();
      uVar1 = uVar1 & 1;
    }
  }
  if (uVar1 != 0) {
    return;
  }
LAB_80081d18:
  iVar2 = resident_entry_8007ed9c(2,param_1,param_2);
  *(char *)(iVar2 + 2) = (char)param_4;
  resident_smoke_fx_80081bc8(param_1,param_2,param_4);
  return;
}



/* 80081d4c */
/* upstream candidate. loop / invokes rand */


void resident_player_explosion_fx_80081d4c(int *param_1,int *param_2)

{
  ushort uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar9 = *param_1;
  iVar10 = param_1[1];
  iVar11 = param_1[2];
  if ((*puGp000002e0 & 0x100) == 0) {
    puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xfffff;
      puVar2[1] = iVar9;
      puVar2[2] = iVar10;
      puVar2[3] = iVar11;
      *(undefined2 *)((int)puVar2 + 0x16) = 0;
      puVar2[6] = 0x1900100;
    }
    puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xc0000;
      puVar2[1] = iVar9;
      puVar2[2] = iVar10;
      puVar2[3] = iVar11;
      puVar2[5] = 0x2bc0000;
    }
    iVar8 = 0;
    iVar3 = param_2[1];
    iVar6 = param_2[2];
    uVar1 = (ushort)(-*param_2 >> 0xc);
    do {
      puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
      if (puVar4 == (undefined2 *)0x0) {
        return;
      }
      *puVar4 = 0;
      puVar4[1] = (short)iVar8 + 0x14;
      uVar5 = rand();
      uVar7 = (int)uVar5 >> 8 | uVar5 << 7;
      puVar4[8] = uVar1 + (((ushort)uVar7 & 0xff) - 0x80) * 2;
      puVar4[9] = (short)(-iVar3 >> 0xc) + (((ushort)((int)uVar7 >> 2) & 0x1fe) - 0x120);
      puVar4[10] = (short)(-iVar6 >> 0xc) + (((ushort)((int)uVar7 >> 6) & 0xff) - 0x80) * 2;
      *(uint *)(puVar4 + 2) = iVar9 + ((uVar5 & 0xff) - 0x80) * 0x100;
      *(uint *)(puVar4 + 4) = iVar10 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x100;
      *(uint *)(puVar4 + 6) = iVar11 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x100;
      if (iVar8 < 6) {
        puVar4[0xb] = 0x8a;
        puVar4[0xc] = 0x1804;
        puVar4[0xd] = (uVar1 & 0x3f) + 600;
      }
      else {
        puVar4[0xb] = 0x188;
        puVar4[0xc] = 0;
        puVar4[0xd] = (short)(iVar8 >> 1) + 0x12;
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < 0x14);
  }
  else {
    resident_fx_80089504_80089504(iVar9,iVar10,iVar11);
  }
  return;
}



/* 80081d50 */
/* unresolved. loop / invokes rand */


void resident_entry_80081d50(int *param_1,int *param_2)

{
  ushort uVar1;
  uint *in_v0;
  undefined4 *puVar2;
  int iVar3;
  undefined2 *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar9 = *param_1;
  iVar10 = param_1[1];
  iVar11 = param_1[2];
  if ((*in_v0 & 0x100) == 0) {
    puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xfffff;
      puVar2[1] = iVar9;
      puVar2[2] = iVar10;
      puVar2[3] = iVar11;
      *(undefined2 *)((int)puVar2 + 0x16) = 0;
      puVar2[6] = 0x1900100;
    }
    puVar2 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x33c0,1,6);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xc0000;
      puVar2[1] = iVar9;
      puVar2[2] = iVar10;
      puVar2[3] = iVar11;
      puVar2[5] = 0x2bc0000;
    }
    iVar8 = 0;
    iVar3 = param_2[1];
    iVar6 = param_2[2];
    uVar1 = (ushort)(-*param_2 >> 0xc);
    do {
      puVar4 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
      if (puVar4 == (undefined2 *)0x0) {
        return;
      }
      *puVar4 = 0;
      puVar4[1] = (short)iVar8 + 0x14;
      uVar5 = rand();
      uVar7 = (int)uVar5 >> 8 | uVar5 << 7;
      puVar4[8] = uVar1 + (((ushort)uVar7 & 0xff) - 0x80) * 2;
      puVar4[9] = (short)(-iVar3 >> 0xc) + (((ushort)((int)uVar7 >> 2) & 0x1fe) - 0x120);
      puVar4[10] = (short)(-iVar6 >> 0xc) + (((ushort)((int)uVar7 >> 6) & 0xff) - 0x80) * 2;
      *(uint *)(puVar4 + 2) = iVar9 + ((uVar5 & 0xff) - 0x80) * 0x100;
      *(uint *)(puVar4 + 4) = iVar10 + (((int)uVar5 >> 3 & 0xffU) - 0x80) * 0x100;
      *(uint *)(puVar4 + 6) = iVar11 + (((int)uVar5 >> 6 & 0xffU) - 0x80) * 0x100;
      if (iVar8 < 6) {
        puVar4[0xb] = 0x8a;
        puVar4[0xc] = 0x1804;
        puVar4[0xd] = (uVar1 & 0x3f) + 600;
      }
      else {
        puVar4[0xb] = 0x188;
        puVar4[0xc] = 0;
        puVar4[0xd] = (short)(iVar8 >> 1) + 0x12;
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < 0x14);
  }
  else {
    resident_fx_80089504_80089504(iVar9,iVar10,iVar11);
  }
  return;
}



/* 80081f94 */
/* upstream candidate. body: FUN_8007ed9c(3,param_1,param_2); FUN_80081d4c(param_1,param_2); return; */


void resident_player_explosion_80081f94(undefined4 param_1,undefined4 param_2)

{
  resident_entry_8007ed9c(3,param_1,param_2);
  resident_player_explosion_fx_80081d4c(param_1,param_2);
  return;
}



/* 80081fdc */
/* upstream candidate. invokes rand */


void resident_wreck_flames_80081fdc(int *param_1,int *param_2,uint param_3)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar9 = *param_2;
  iVar10 = param_2[1];
  iVar11 = param_2[2];
  uVar2 = rand();
  iVar8 = *param_1 + iVar9 + (uVar2 & 0x3f) * 0x800;
  uVar2 = rand();
  iVar7 = param_1[1] + iVar10 + (uVar2 & 0x3f) * 0x800;
  uVar2 = rand();
  iVar6 = param_1[2] + iVar11 + (uVar2 & 0x3f) * 0x800;
  uVar2 = rand();
  iVar3 = rand();
  uVar5 = uVar2 | iVar3 << 0xf;
  uVar1 = (ushort)uVar2;
  if (((param_3 & 7) == 0) &&
     (puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar4 != (undefined4 *)0x0)) {
    *puVar4 = 0xe0000;
    *(undefined2 *)(puVar4 + 6) = 0x100;
    puVar4[1] = iVar8;
    puVar4[2] = iVar7;
    puVar4[3] = iVar6;
    *(undefined2 *)((int)puVar4 + 0x16) = 0;
    *(ushort *)((int)puVar4 + 0x1a) = (uVar1 & 0x3f) + 0x3a;
  }
  puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (puVar4 != (undefined4 *)0x0) {
    *puVar4 = 0x100000;
    *(undefined2 *)(puVar4 + 6) = 0x210;
    puVar4[1] = iVar8;
    puVar4[2] = iVar7;
    puVar4[3] = iVar6;
    *(undefined2 *)((int)puVar4 + 0x16) = 0;
    *(ushort *)((int)puVar4 + 0x1a) = (uVar1 & 0x3f) + 0x44;
  }
  if (((uVar2 & 3) != 0) &&
     (puVar4 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar4 != (undefined4 *)0x0))
  {
    *puVar4 = 0x180000;
    *(ushort *)(puVar4 + 4) = (short)(iVar9 >> 9) + -0x40 + (uVar1 & 0x7f);
    *(ushort *)((int)puVar4 + 0x12) =
         (short)(iVar10 >> 9) + (((ushort)((int)uVar5 >> 3) & 0x7f) - 0x60);
    puVar4[1] = iVar8;
    puVar4[2] = iVar7;
    puVar4[3] = iVar6;
    *(ushort *)(puVar4 + 5) = (short)(iVar11 >> 9) + -0x40 + ((ushort)((int)uVar5 >> 6) & 0x7f);
    if ((uVar2 & 1) == 0) {
      *(undefined2 *)((int)puVar4 + 0x16) = 0x8b;
      *(undefined2 *)(puVar4 + 6) = 0x1704;
      *(ushort *)((int)puVar4 + 0x1a) = (uVar1 & 0x1f) + 0x3c;
    }
    else {
      *(undefined2 *)((int)puVar4 + 0x16) = 0x188;
      puVar4[6] = 0xe0000;
    }
  }
  return;
}



/* 800821ec */
/* upstream candidate. Purpose unresolved */


void resident_wreck_burn_800821ec(undefined4 param_1,undefined4 param_2,uint param_3)

{
  uint *puVar1;
  
  if ((*puGp000002e0 & 0x100) == 0) {
    if ((param_3 & 1) == 0) {
      puVar1 = (uint *)resident_entry_8007ed9c(4,param_1,param_2);
      *puVar1 = *puVar1 & 0xffff01ff | (param_3 & 0x7f) << 9;
      resident_wreck_flames_80081fdc(param_1,param_2);
    }
  }
  else {
    resident_puff_spawn_recorded_800829bc(param_1,param_2,9);
    resident_smoke_80081c30(param_1,param_2,0,1);
  }
  return;
}



/* 800821f0 */
/* unresolved. Purpose unresolved */


void resident_entry_800821f0(undefined4 param_1,undefined4 param_2,uint param_3)

{
  uint *in_v0;
  uint *puVar1;
  
  if ((*in_v0 & 0x100) == 0) {
    if ((param_3 & 1) == 0) {
      puVar1 = (uint *)resident_entry_8007ed9c(4,param_1,param_2);
      *puVar1 = *puVar1 & 0xffff01ff | (param_3 & 0x7f) << 9;
      resident_wreck_flames_80081fdc(param_1,param_2);
    }
  }
  else {
    resident_puff_spawn_recorded_800829bc(param_1,param_2,9);
    resident_smoke_80081c30(param_1,param_2,0,1);
  }
  return;
}



/* 800822a4 */
/* upstream candidate. invokes rand */


void resident_debris_burst_fx_800822a4(int *param_1,int *param_2,int param_3)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  iVar6 = *param_2;
  iVar10 = param_2[1];
  iVar8 = param_2[2];
  uVar4 = rand();
  iVar11 = *param_1 + iVar6 + ((uVar4 & 0x3f) - 0x20) * 0x1000;
  uVar4 = rand();
  iVar9 = param_1[1] + iVar10 + ((uVar4 & 0x3f) - 0x20) * 0x1000;
  uVar4 = rand();
  iVar7 = param_1[2] + iVar8 + ((uVar4 & 0x3f) - 0x20) * 0x1000;
  uVar4 = rand();
  sVar2 = (short)(iVar6 >> 9);
  sVar3 = (short)(iVar8 >> 9);
  if (param_3 == 1) {
    resident_spray_spawn_80082d80(param_1,0x200);
  }
  else {
    puVar5 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    uVar1 = (ushort)uVar4;
    if (puVar5 != (undefined4 *)0x0) {
      *puVar5 = 0x100000;
      *(undefined2 *)(puVar5 + 6) = 0x100;
      puVar5[1] = iVar11;
      puVar5[2] = iVar9;
      puVar5[3] = iVar7;
      *(undefined2 *)((int)puVar5 + 0x16) = 0;
      *(ushort *)((int)puVar5 + 0x1a) = (uVar1 & 0xf) + 0x5a;
    }
    puVar5 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar5 != (undefined4 *)0x0) {
      *puVar5 = 0x640000;
      *(ushort *)(puVar5 + 4) = (-0x40 - sVar2) + (uVar1 & 0x7f);
      *(ushort *)((int)puVar5 + 0x12) = ((ushort)((int)uVar4 >> 3) & 0x7f) - 0xb0;
      *(undefined2 *)((int)puVar5 + 0x16) = 0x80;
      *(undefined2 *)(puVar5 + 6) = 0x210;
      puVar5[1] = iVar11;
      puVar5[2] = iVar9;
      puVar5[3] = iVar7;
      *(ushort *)(puVar5 + 5) = (-0x40 - sVar3) + ((ushort)((int)uVar4 >> 6) & 0x7f);
      *(ushort *)((int)puVar5 + 0x1a) = (uVar1 & 0x3f) + 0x44;
    }
  }
  if (((uVar4 & 1) != 0) &&
     (puVar5 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar5 != (undefined4 *)0x0))
  {
    *puVar5 = 0x180000;
    puVar5[1] = iVar11;
    puVar5[2] = iVar9;
    puVar5[3] = iVar7;
    iVar6 = rand();
    *(ushort *)(puVar5 + 4) = (-0x80 - sVar2) + ((ushort)iVar6 & 0xff);
    *(ushort *)((int)puVar5 + 0x12) = (-0x80 - (short)(iVar10 >> 9)) + ((ushort)(iVar6 >> 3) & 0xff)
    ;
    *(undefined2 *)((int)puVar5 + 0x16) = 0x188;
    *(ushort *)(puVar5 + 5) = (-0x80 - sVar3) + ((ushort)(iVar6 >> 6) & 0xff);
    *(undefined2 *)(puVar5 + 6) = 0;
    *(ushort *)((int)puVar5 + 0x1a) = ((ushort)iVar6 & 7) + 0x10;
  }
  return;
}



/* 80082504 */
/* upstream candidate. Purpose unresolved */


void resident_debris_burst_80082504(undefined4 param_1,undefined4 param_2,byte param_3,uint param_4)

{
  uint *puVar1;
  
  if ((param_3 & 1) == 0) {
    puVar1 = (uint *)resident_entry_8007ed9c(5,param_1,param_2);
    *(byte *)((int)puVar1 + 2) = param_3;
    *puVar1 = *puVar1 & 0xffff01ff | (param_4 & 0x7f) << 9;
    resident_debris_burst_fx_800822a4(param_1,param_2);
  }
  return;
}



/* 80082594 */
/* upstream candidate. invokes rand */


void resident_wreck_scatter_fx_80082594(int *param_1,uint param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined2 *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  uVar5 = rand();
  iVar10 = *param_1 + ((uVar5 & 0x3f) - 0x20) * 0x1000;
  uVar5 = rand();
  iVar9 = param_1[1] + ((uVar5 & 0x3f) - 0x20) * 0x1000;
  uVar5 = rand();
  iVar8 = param_1[2] + ((uVar5 & 0x3f) - 0x20) * 0x1000;
  uVar5 = rand();
  uVar1 = (ushort)uVar5;
  uVar2 = (ushort)((int)uVar5 >> 6);
  uVar3 = (ushort)((int)uVar5 >> 3);
  if ((param_2 & 1) == 0) {
    puVar6 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar6 == (undefined4 *)0x0) goto LAB_800826c4;
    *puVar6 = 0xafffc;
    *(undefined2 *)(puVar6 + 6) = 0x100;
    sVar4 = (uVar1 & 0x3f) + 0x30;
    puVar6[1] = iVar10;
    puVar6[2] = iVar9;
    puVar6[3] = iVar8;
    *(undefined2 *)((int)puVar6 + 0x16) = 0;
  }
  else {
    puVar6 = (undefined4 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
    if (puVar6 == (undefined4 *)0x0) goto LAB_800826c4;
    *puVar6 = 0x820000;
    *(ushort *)(puVar6 + 4) = uVar1 & 0x3f;
    *(undefined2 *)((int)puVar6 + 0x12) = 0xff90;
    *(ushort *)(puVar6 + 5) = uVar2 & 0x3f;
    *(undefined2 *)((int)puVar6 + 0x16) = 0x80;
    *(undefined2 *)(puVar6 + 6) = 0x210;
    sVar4 = (uVar3 & 0x3f) + 0x4e;
    puVar6[1] = iVar10;
    puVar6[2] = iVar9;
    puVar6[3] = iVar8;
  }
  *(short *)((int)puVar6 + 0x1a) = sVar4;
LAB_800826c4:
  if ((((param_2 & 1) != 0) && ((uVar5 & 1) != 0)) &&
     (puVar7 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), puVar7 != (undefined2 *)0x0))
  {
    *puVar7 = 10;
    puVar7[1] = (uVar1 & 0x1f) + 0x28;
    puVar7[8] = uVar1 & 0x3f;
    puVar7[9] = 0xff90;
    puVar7[10] = uVar2 & 0x3f;
    puVar7[0xb] = 0x80;
    puVar7[0xc] = 0x1604;
    *(int *)(puVar7 + 2) = iVar10;
    *(int *)(puVar7 + 4) = iVar9;
    *(int *)(puVar7 + 6) = iVar8;
    puVar7[0xd] = (uVar3 & 0x3f) + 100;
  }
  return;
}



/* 8008276c */
/* upstream candidate. Purpose unresolved */


void resident_wreck_scatter_8008276c(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  if ((*puGp000002e0 & 0x100) == 0) {
    iVar1 = resident_record_effect_8007ece8(2,param_1);
    *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xfffff0ff | (param_2 & 0xf) << 8;
    resident_wreck_scatter_fx_80082594(param_1);
  }
  return;
}



/* 80082770 */
/* unresolved. Purpose unresolved */


void resident_entry_80082770(undefined4 param_1,uint param_2)

{
  uint *in_v0;
  int iVar1;
  
  if ((*in_v0 & 0x100) == 0) {
    iVar1 = resident_record_effect_8007ece8(2,param_1);
    *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xfffff0ff | (param_2 & 0xf) << 8;
    resident_wreck_scatter_fx_80082594(param_1);
  }
  return;
}



/* 800827e0 */
/* upstream candidate. loop / invokes rand */


/* WARNING: Removing unreachable block (ram,0x80082820) */
/* WARNING: Removing unreachable block (ram,0x80082824) */
/* WARNING: Removing unreachable block (ram,0x80082870) */

void resident_puff_spawn_800827e0(int *param_1,int *param_2,uint param_3)

{
  uint *puVar1;
  uint *puVar2;
  int *piVar3;
  uint *puVar4;
  int iVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint local_78 [22];
  
  puVar1 = &DAT_800247ac;
  puVar2 = local_78;
  do {
    puVar6 = puVar2;
    puVar4 = puVar1;
    uVar10 = puVar4[1];
    uVar12 = puVar4[2];
    uVar8 = puVar4[3];
    *puVar6 = *puVar4;
    puVar6[1] = uVar10;
    puVar6[2] = uVar12;
    puVar6[3] = uVar8;
    puVar1 = puVar4 + 4;
    puVar2 = puVar6 + 4;
  } while (puVar4 + 4 != (uint *)0x800247fc);
  uVar10 = puVar4[5];
  uVar12 = (int)puVar6 + 0x13U & 3;
  puVar1 = (uint *)(((int)puVar6 + 0x13U) - uVar12);
  *puVar1 = *puVar1 & -1 << (uVar12 + 1) * 8 | uRam800247fc >> (3 - uVar12) * 8;
  puVar6[4] = uRam800247fc;
  uVar12 = (int)puVar6 + 0x17U & 3;
  puVar1 = (uint *)(((int)puVar6 + 0x17U) - uVar12);
  *puVar1 = *puVar1 & -1 << (uVar12 + 1) * 8 | uVar10 >> (3 - uVar12) * 8;
  puVar6[5] = uVar10;
  if ((param_3 < 0xb) &&
     (piVar3 = (int *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7), piVar3 != (int *)0x0)) {
    iVar9 = *param_2;
    iVar11 = param_2[1];
    iVar7 = param_2[2];
    piVar3[1] = (*param_1 - iVar9) - (iVar9 >> 2);
    piVar3[2] = (param_1[1] - iVar11) - (iVar11 >> 2);
    iVar5 = param_1[2];
    *(short *)(piVar3 + 4) = (short)((uint)iVar9 >> 8);
    *(short *)((int)piVar3 + 0x12) = (short)((uint)iVar11 >> 8);
    *(short *)(piVar3 + 5) = (short)((uint)iVar7 >> 8);
    piVar3[3] = (iVar5 - iVar7) - (iVar7 >> 2);
    uVar10 = local_78[param_3 * 2];
    uVar12 = local_78[param_3 * 2 + 1];
    iVar5 = rand();
    *piVar3 = ((int)uVar10 >> 0x18) << 0x10;
    *(short *)((int)piVar3 + 0x16) = (short)(uVar12 >> 0x10);
    *(short *)(piVar3 + 6) = (short)uVar12;
    *(ushort *)((int)piVar3 + 0x1a) =
         (short)uVar10 + ((ushort)iVar5 & (ushort)(byte)(uVar10 >> 0x10));
  }
  return;
}



/* 800829bc */
/* upstream candidate. Purpose unresolved */


void resident_puff_spawn_recorded_800829bc(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  
  if ((param_3 == 1) && (*(short *)(iGp000002ec + 0x38c) != 0x2a)) {
    param_3 = 10;
  }
  iVar1 = resident_entry_8007ed9c(6,param_1,param_2);
  *(char *)(iVar1 + 2) = (char)param_3;
  resident_puff_spawn_800827e0(param_1,param_2,param_3);
  return;
}



/* 80082a3c */
/* upstream candidate. invokes rand */


void resident_smoke_puff_80082a3c(int *param_1,int *param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  piVar1 = (int *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (piVar1 != (int *)0x0) {
    uVar2 = rand();
    *piVar1 = ((uVar2 & 3) + 9) * 0x10000;
    *(undefined2 *)(piVar1 + 6) = 0x1c04;
    *(ushort *)((int)piVar1 + 0x1a) = ((ushort)uVar2 & 0x3f) + 0x32;
    uVar2 = rand();
    iVar5 = *param_2;
    iVar4 = param_2[1];
    iVar6 = param_2[2];
    piVar1[1] = *param_1 + iVar5 + ((uVar2 & 0xff) - 0x80) * 0x100;
    piVar1[2] = param_1[1] + iVar4 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x100;
    iVar3 = param_1[2];
    *(short *)(piVar1 + 5) = (short)(iVar6 >> 10);
    *(undefined2 *)((int)piVar1 + 0x16) = 0x8a;
    *(short *)(piVar1 + 4) = (short)(iVar5 >> 10);
    *(short *)((int)piVar1 + 0x12) = (short)(iVar4 >> 10) + -0x90;
    piVar1[3] = iVar3 + iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x100;
  }
  return;
}



/* 80082b54 */
/* upstream candidate. Purpose unresolved */


void resident_smoke_trail_puff_80082b54(undefined4 param_1,undefined4 param_2,undefined param_3)

{
  int iVar1;
  
  iVar1 = resident_entry_8007ed9c(7,param_1,param_2);
  *(undefined *)(iVar1 + 2) = param_3;
  resident_smoke_puff_80082a3c(param_1,param_2);
  return;
}



/* 80082bac */
/* upstream candidate. Purpose unresolved */


void resident_smoke_trail_80082bac(int *param_1,undefined4 param_2,int *param_3,undefined4 param_4)

{
  int local_18;
  int local_14;
  int local_10;
  
  local_18 = *param_1 + (*param_3 - *param_1 >> 2);
  local_14 = param_1[1] + (param_3[1] - param_1[1] >> 2);
  local_10 = param_1[2] + (param_3[2] - param_1[2] >> 2);
  resident_smoke_trail_puff_80082b54(&local_18,param_2,param_4);
  return;
}



/* 80082c1c */
/* upstream candidate. invokes rand */


void resident_spark_shower_fx_80082c1c(int *param_1,int *param_2)

{
  ushort uVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  psVar2 = (short *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
  if (psVar2 != (short *)0x0) {
    iVar4 = *param_2;
    iVar5 = param_2[1];
    iVar6 = param_2[2];
    *(int *)(psVar2 + 2) = *param_1 - iVar4;
    *(int *)(psVar2 + 4) = param_1[1] - iVar5;
    iVar3 = param_1[2];
    psVar2[0xb] = 0x87;
    *(int *)(psVar2 + 6) = iVar3 - iVar6;
    iVar3 = rand();
    uVar1 = (ushort)iVar3;
    *psVar2 = (uVar1 & 1) + 4;
    psVar2[1] = (uVar1 & 3) + 0x28;
    psVar2[8] = (short)(-iVar4 >> 6) + -0x40 + (uVar1 & 0x7f);
    psVar2[9] = (short)(-iVar5 >> 6) + -0x40 + ((ushort)(iVar3 >> 3) & 0x7f);
    psVar2[10] = (short)(-iVar6 >> 6) + -0x40 + ((ushort)(iVar3 >> 6) & 0x7f);
    psVar2[0xc] = 0x111;
    psVar2[0xd] = (uVar1 & 0x3f) + 0xf0;
  }
  return;
}



/* 80082d38 */
/* upstream candidate. body: FUN_8007ed9c(8,param_1,param_2); FUN_80082c1c(param_1,param_2); return; */


void resident_spark_shower_80082d38(undefined4 param_1,undefined4 param_2)

{
  resident_entry_8007ed9c(8,param_1,param_2);
  resident_spark_shower_fx_80082c1c(param_1,param_2);
  return;
}



/* 80082d80 */
/* upstream candidate. invokes gte_ldLZCS, gte_stLZCR, rand */


void resident_spray_spawn_80082d80(int *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = rand();
  iVar3 = param_2 + (uVar1 & 0x3f) + -0x20;
  if ((0 < iVar3) && (puVar2 = (uint *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar2 != (uint *)0x0)
     ) {
    gte_ldLZCS(iVar3);
    *puVar2 = ((iVar3 >> 4) + 4) * 0x10000 | 1;
    puVar2[6] = iVar3 * 0x10000 | 0x130;
    *(undefined2 *)((int)puVar2 + 0x16) = 0;
    iVar3 = gte_stLZCR();
    uVar4 = (1 << (0x1fU - iVar3 & 0x1f)) - 1;
    iVar3 = 1 << (0x1eU - iVar3 & 0x1f);
    uVar1 = rand();
    puVar2[1] = *param_1 + ((uVar1 & uVar4) - iVar3) * 0x400;
    uVar1 = rand();
    puVar2[3] = param_1[2] + ((uVar1 & uVar4) - iVar3) * 0x400;
    puVar2[2] = param_1[1];
  }
  return;
}



/* 80082e80 */
/* upstream candidate. invokes rcos */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_water_wake_80082e80(int *param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint a;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  
  if ((((*puGp000002e0 & 0x100) == 0) && (iVar2 = (param_1[1] - param_3 >> 0xc) + 0x400, -1 < iVar2)
      ) && ((*(uint *)(_DAT_800bd098 + 0x38) & 0xf) == 1)) {
    iVar1 = resident_length3_80083f40(*param_2 >> 4,param_2[1] >> 4,param_2[2] >> 4);
    if (0x88bf < iVar1 * 0x10) {
      a = (iVar2 - (iVar2 >> 2)) + (iVar1 * 0x10 + -0x2abc2 >> 9);
      if (-1 < (int)a) {
        if ((int)a < 0x400) {
          iVar2 = rcos(a);
          a = 0x1000 - iVar2 >> 4;
        }
        if (0x4f < (int)a) {
          if (0xff < (int)a) {
            a = 0xff;
          }
          iStack_28 = *param_1 + *param_2 * -2;
          iStack_20 = param_1[2] + param_2[2] * -2;
          iStack_24 = param_3;
          iVar2 = resident_record_effect_8007ece8(3,&iStack_28);
          *(uint *)(iVar2 + 8) = *(uint *)(iVar2 + 8) & 0xfffff00f | (a & 0xff) << 4;
          resident_spray_spawn_80082d80(&iStack_28);
        }
      }
    }
  }
  return;
}



/* 80082e84 */
/* unresolved. invokes rcos */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_entry_80082e84(int *param_1,int *param_2,int param_3)

{
  uint *in_v0;
  int iVar1;
  int iVar2;
  uint a;
  int local_28;
  int local_24;
  int local_20;
  
  if ((((*in_v0 & 0x100) == 0) && (iVar2 = (param_1[1] - param_3 >> 0xc) + 0x400, -1 < iVar2)) &&
     ((*(uint *)(_DAT_800bd098 + 0x38) & 0xf) == 1)) {
    iVar1 = resident_length3_80083f40(*param_2 >> 4,param_2[1] >> 4,param_2[2] >> 4);
    if (0x88bf < iVar1 * 0x10) {
      a = (iVar2 - (iVar2 >> 2)) + (iVar1 * 0x10 + -0x2abc2 >> 9);
      if (-1 < (int)a) {
        if ((int)a < 0x400) {
          iVar2 = rcos(a);
          a = 0x1000 - iVar2 >> 4;
        }
        if (0x4f < (int)a) {
          if (0xff < (int)a) {
            a = 0xff;
          }
          local_28 = *param_1 + *param_2 * -2;
          local_20 = param_1[2] + param_2[2] * -2;
          local_24 = param_3;
          iVar2 = resident_record_effect_8007ece8(3,&local_28);
          *(uint *)(iVar2 + 8) = *(uint *)(iVar2 + 8) & 0xfffff00f | (a & 0xff) << 4;
          resident_spray_spawn_80082d80(&local_28);
        }
      }
    }
  }
  return;
}



/* 80082ff0 */
/* upstream candidate. loop / visible returns 0 */


int resident_spark_take_80082ff0(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = iGp0000041c + 0x3968;
  uVar4 = *(uint *)(iGp0000041c + 0x3964);
  if ((int)uVar4 < 0) {
    return 0;
  }
  uVar2 = 1;
  uVar3 = uVar4 & uVar4 >> 0x10;
  uVar1 = uVar4 | 1;
  if ((uVar3 & 1) != 0) {
    do {
      uVar2 = uVar2 << 1;
      iVar5 = iVar5 + 0x1c;
    } while ((uVar3 & uVar2) != 0);
    uVar1 = uVar4 | uVar2;
  }
  *(uint *)(iGp0000041c + 0x3964) = uVar1 | uVar2 << 0x10;
  return iVar5;
}



/* 80083054 */
/* upstream candidate. Purpose unresolved */


void resident_spark_add_80083054(undefined4 *param_1,undefined4 *param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined2 *)resident_spark_take_80082ff0();
  if (puVar1 != (undefined2 *)0x0) {
    *puVar1 = param_3;
    puVar1[1] = param_4;
    uVar3 = param_1[1];
    uVar2 = param_1[2];
    *(undefined4 *)(puVar1 + 2) = *param_1;
    *(undefined4 *)(puVar1 + 4) = uVar3;
    *(undefined4 *)(puVar1 + 6) = uVar2;
    uVar3 = param_2[1];
    uVar2 = param_2[2];
    *(undefined4 *)(puVar1 + 8) = *param_2;
    *(undefined4 *)(puVar1 + 10) = uVar3;
    *(undefined4 *)(puVar1 + 0xc) = uVar2;
  }
  return;
}



/* 800830dc */
/* upstream candidate. Purpose unresolved */


void resident_record_ray_800830dc(int *param_1,int *param_2,uint param_3,undefined param_4)

{
  int iVar1;
  uint uVar2;
  int local_20;
  int local_1c;
  int local_18;
  
  local_20 = *param_2 - *param_1;
  local_1c = param_2[1] - param_1[1];
  local_18 = param_2[2] - param_1[2];
  if ((((0x1000000 < local_20 + 0x800000U) || (0x800000 < local_1c)) || (local_1c < -0x800000)) ||
     ((0x800000 < local_18 || (uVar2 = 0, local_18 < -0x800000)))) {
    local_20 = local_20 >> 4;
    local_1c = local_1c >> 4;
    local_18 = local_18 >> 4;
    uVar2 = 4;
  }
  iVar1 = resident_entry_8007eeac(1,param_1,&local_20);
  *(undefined *)(iVar1 + 2) = param_4;
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xff000000 | uVar2 | (param_3 & 0xfff) << 0xc;
  return;
}



/* 800831d0 */
/* upstream candidate. invokes gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_rtv0, gte_rtv0_b, read_mt */


void resident_gun_ray_800831d0(int *param_1,int param_2,undefined4 param_3,int param_4)

{
  int extraout_v1;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  undefined auStack_60 [64];
  
  puVar8 = auStack_60;
  iVar2 = 0x1f800000;
  resident_rot_matrix_yxz_80030778();
  iVar1 = extraout_v1;
  gte_SetRotMatrix((MATRIX *)&DAT_1f800000);
  gte_ldVXY0(0xfff80000);
  gte_ldVZ0(0x37);
  gte_rtv0();
  iVar5 = *param_1;
  iVar6 = param_1[1];
  iVar7 = param_1[2];
  read_mt(iVar2,iVar1,param_2);
  gte_ldVXY0(0);
  gte_ldVZ0(0x1ae0);
  iVar3 = iVar2 * 0x1000 + iVar5;
  gte_rtv0_b();
  iVar1 = iVar1 * 0x1000 + iVar6;
  iVar2 = param_2 * 0x1000 + iVar7;
  *(int *)(puVar8 + 0x10) = iVar3;
  *(int *)(puVar8 + 0x14) = iVar1;
  *(int *)(puVar8 + 0x18) = iVar2;
  read_mt(iVar3,iVar1,iVar2);
  iVar2 = iVar2 * 0x1000 + iVar7;
  *(int *)(puVar8 + 0x20) = iVar3 * 0x1000 + iVar5;
  *(int *)(puVar8 + 0x24) = iVar1 * 0x1000 + iVar6;
  *(int *)(puVar8 + 0x28) = iVar2;
  if (param_4 == 1) {
    gte_ldVXY0(0x300000);
    gte_ldVZ0(0x82);
    gte_rtv0();
    read_mt(iVar3,1,iVar2);
    iVar5 = iVar5 + iVar3 * 0x1000;
    iVar6 = iVar6 + 0x1000;
    iVar7 = iVar7 + iVar2 * 0x1000;
  }
  iVar1 = resident_terrain_raycast_8009a800(puVar8 + 0x10,puVar8 + 0x20,puVar8 + 0x30,0x1f800000);
  puVar4 = puVar8 + 0x30;
  if (0x7ffffffe < iVar1) {
    puVar4 = puVar8 + 0x20;
  }
  if ((**(uint **)((int)register0x00000070 + 0x2e0) & 2) != 0) {
    resident_record_ray_800830dc(puVar8 + 0x10,puVar4,param_3,param_4);
  }
  if (param_4 == 1) {
    *(int *)(puVar8 + 0x10) = iVar5;
    *(int *)(puVar8 + 0x14) = iVar6;
    *(int *)(puVar8 + 0x18) = iVar7;
  }
  resident_spark_add_80083054(puVar8 + 0x10,puVar4,param_3,param_4);
  return;
}



/* 800833c8 */
/* upstream candidate. Purpose unresolved */


void resident_laser_beam_fx_800833c8(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  iVar1 = iGp0000041c;
  *(undefined4 *)(iGp0000041c + 0x3b28) = 1;
  *(undefined2 *)(iGp0000041c + 0x3b2e) = 0;
  iVar4 = param_2[2];
  iVar3 = *param_1 + *param_2 * 8;
  iVar6 = iVar3 >> 8;
  iVar5 = param_1[1] + param_2[1] * 8;
  iVar2 = param_1[2];
  *(int *)(iGp0000041c + 0x3b30) = iVar3;
  *(int *)(iGp0000041c + 0x3b34) = iVar5;
  iVar2 = iVar2 + iVar4 * 8;
  *(int *)(iGp0000041c + 0x3b3c) = iVar3 - iVar6;
  iVar7 = iVar2 >> 8;
  *(int *)(iGp0000041c + 0x3b40) = iVar5 + -0x2710000;
  *(int *)(iGp0000041c + 0x3b44) = iVar2 - iVar7;
  *(int *)(iGp0000041c + 0x3b48) = iVar3 + iVar6;
  *(int *)(iGp0000041c + 0x3b4c) = iVar5 + 0x2710000;
  *(int *)(iGp0000041c + 0x3b38) = iVar2;
  *(int *)(iGp0000041c + 0x3b50) = iVar2 + iVar7;
  iVar4 = resident_terrain_raycast_8009a800(iGp0000041c + 0x3b3c,iGp0000041c + 0x3b48,&local_30,0x1f800000);
  if (iVar4 < 0x7fffffff) {
    *(undefined4 *)(iVar1 + 0x3b48) = local_30;
    *(undefined4 *)(iVar1 + 0x3b4c) = local_2c;
    *(undefined4 *)(iVar1 + 0x3b50) = local_28;
  }
  *(int *)(iVar1 + 0x3b3c) = iVar3 + iVar6 * -8;
  *(int *)(iVar1 + 0x3b40) = iVar5 + -0x13880000;
  *(int *)(iVar1 + 0x3b44) = iVar2 + iVar7 * -8;
  return;
}



/* 8008350c */
/* upstream candidate. body: FUN_8007ed9c(9,param_1,param_2); FUN_800833c8(param_1,param_2); return; */


void resident_laser_beam_8008350c(undefined4 param_1,undefined4 param_2)

{
  resident_entry_8007ed9c(9,param_1,param_2);
  resident_laser_beam_fx_800833c8(param_1,param_2);
  return;
}



/* 80083554 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80083554_80083554(int *param_1,int param_2)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined2 *puVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  iVar15 = *param_1;
  iVar14 = param_1[2];
  iVar11 = param_1[1] + -0x41a000;
  puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar5 != (undefined2 *)0x0) {
    iVar6 = rand();
    *puVar5 = 10;
    uVar1 = (ushort)iVar6;
    puVar5[1] = (uVar1 & 0xf) + 0x28;
    puVar5[8] = uVar1 & 0x3f;
    puVar5[9] = 0xfea0;
    puVar5[10] = (ushort)(iVar6 >> 6) & 0x3f;
    puVar5[0xb] = 0x85;
    *(int *)(puVar5 + 2) = iVar15;
    *(int *)(puVar5 + 4) = iVar11;
    *(int *)(puVar5 + 6) = iVar14;
    puVar5[0xc] = 0x1804;
    puVar5[0xd] = (uVar1 & 0x7f) + 200;
  }
  if (param_2 != 0) {
    iVar13 = -0x140;
    iVar12 = 200;
    iVar6 = 0;
    do {
      puVar5 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7);
      if (puVar5 == (undefined2 *)0x0) {
        return;
      }
      uVar7 = rand();
      uVar8 = (int)uVar7 >> 8;
      uVar10 = uVar8 | uVar7 << 7;
      iVar9 = iVar11 + (((int)uVar7 >> 3 & 0xffU) - 0x80) * 0x100;
      iVar11 = iVar11 + -0x50000;
      sVar3 = (short)iVar13;
      iVar13 = (iVar13 + -0x60) - (uVar8 & 0xf);
      sVar4 = (short)iVar12;
      iVar12 = iVar12 + 0x46 + (uVar8 & 7);
      sVar2 = (short)iVar6;
      iVar6 = iVar6 + 1;
      *puVar5 = 0xffff;
      puVar5[8] = ((ushort)uVar10 & 0xff) - 0x80;
      puVar5[10] = ((ushort)((int)uVar10 >> 6) & 0xff) - 0x80;
      puVar5[0xb] = 0x85;
      puVar5[0xc] = 0x100;
      puVar5[1] = sVar2 * 4 + ((ushort)uVar7 & 3) + 0x10;
      *(uint *)(puVar5 + 2) = iVar15 + ((uVar7 & 0xff) - 0x80) * 0x100;
      *(int *)(puVar5 + 4) = iVar9;
      *(uint *)(puVar5 + 6) = iVar14 + (((int)uVar7 >> 6 & 0xffU) - 0x80) * 0x100;
      puVar5[9] = sVar3 + -0x80 + ((ushort)((int)uVar10 >> 3) & 0xff);
      puVar5[0xd] = sVar4 + ((ushort)(uVar7 >> 8) & 0x3f);
    } while (iVar6 < 5);
  }
  return;
}



/* 80083764 */
/* upstream candidate. loop / invokes rand */


void resident_fx_80083764_80083764(undefined4 *param_1)

{
  short sVar1;
  undefined2 *puVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  sVar7 = 0xdc;
  iVar6 = 0;
  uVar9 = *param_1;
  iVar5 = param_1[1];
  uVar8 = param_1[2];
  do {
    puVar2 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
    if (puVar2 == (undefined2 *)0x0) {
      return;
    }
    iVar3 = rand();
    sVar4 = sVar7 + ((ushort)iVar3 & 0x7f);
    sVar7 = sVar7 + 0x50;
    sVar1 = (short)iVar6;
    iVar6 = iVar6 + 1;
    puVar2[1] = sVar1 + ((ushort)iVar3 & 3) + 0x1e;
    puVar2[0xb] = 0x18d;
    puVar2[0xc] = 0x1e00;
    *puVar2 = 0;
    *(undefined4 *)(puVar2 + 2) = uVar9;
    *(int *)(puVar2 + 4) = iVar5 + -0xf0000;
    *(undefined4 *)(puVar2 + 6) = uVar8;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[10] = 0;
    puVar2[0xd] = sVar4;
  } while (iVar6 < 2);
  return;
}



/* 80083844 */
/* unresolved. invokes rand */


void resident_entry_80083844(int *param_1,int param_2)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = *param_1;
  iVar5 = param_1[1];
  iVar6 = param_1[2];
  puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar1 != (undefined2 *)0x0) {
    uVar2 = rand();
    uVar3 = (int)uVar2 >> 8 | uVar2 << 7;
    *puVar1 = 10;
    puVar1[8] = (short)uVar3 + 0x14U & 0x7f;
    puVar1[10] = (short)((int)uVar3 >> 6) + 0x32U & 0x7f;
    puVar1[9] = 0xfe70;
    puVar1[0xb] = 0x87;
    puVar1[0xc] = 0x1a04;
    puVar1[1] = ((ushort)uVar2 & 0xf) + 0x28;
    *(uint *)(puVar1 + 2) = iVar4 + ((uVar2 & 0xff) - 0x80) * 0x400;
    *(uint *)(puVar1 + 4) = iVar5 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x400;
    *(uint *)(puVar1 + 6) = iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x400;
    puVar1[0xd] = ((ushort)(uVar2 >> 8) & 0x7f) + 500;
  }
  if ((param_2 != 0) &&
     (puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar1 != (undefined2 *)0x0)) {
    uVar2 = rand();
    *puVar1 = 10;
    puVar1[1] = ((ushort)uVar2 & 0xf) + 100;
    *(uint *)(puVar1 + 2) = iVar4 + ((uVar2 & 0xff) - 0x80) * 0x800;
    *(uint *)(puVar1 + 4) = iVar5 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x800;
    *(uint *)(puVar1 + 6) = iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x800;
    iVar4 = rand();
    puVar1[8] = ((ushort)iVar4 & 0x7f) + 0x14;
    puVar1[10] = ((ushort)(iVar4 >> 7) & 0x7f) + 0x32;
    puVar1[9] = -400 - ((ushort)iVar4 & 0xf);
    puVar1[0xb] = 0x80;
    puVar1[0xc] = 0x210;
    puVar1[0xd] = ((ushort)(iVar4 >> 4) & 0x7f) + 500;
  }
  return;
}



/* 80083a40 */
/* unresolved. invokes rand */


void resident_entry_80083a40(int *param_1,int param_2)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = *param_1;
  iVar5 = param_1[1];
  iVar6 = param_1[2];
  puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x1098,10,7);
  if (puVar1 != (undefined2 *)0x0) {
    uVar2 = rand();
    uVar3 = (int)uVar2 >> 8 | uVar2 << 7;
    *puVar1 = 10;
    puVar1[8] = (short)uVar3 + 0x14U & 0x7f;
    puVar1[10] = (short)((int)uVar3 >> 6) + 0x32U & 0x7f;
    puVar1[9] = 0xfe70;
    puVar1[0xb] = 0x87;
    puVar1[0xc] = 0x1904;
    puVar1[1] = ((ushort)uVar2 & 7) + 0x1e;
    *(uint *)(puVar1 + 2) = iVar4 + ((uVar2 & 0xff) - 0x80) * 0x400;
    *(uint *)(puVar1 + 4) = iVar5 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x400;
    *(uint *)(puVar1 + 6) = iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x400;
    puVar1[0xd] = ((ushort)(uVar2 >> 8) & 0x7f) + 400;
  }
  if ((param_2 != 0) &&
     (puVar1 = (undefined2 *)resident_pool_take_8007fdb4(iGp0000041c + 0x600,3,7), puVar1 != (undefined2 *)0x0)) {
    uVar2 = rand();
    *puVar1 = 8;
    puVar1[1] = ((ushort)uVar2 & 7) + 0x44;
    *(uint *)(puVar1 + 2) = iVar4 + ((uVar2 & 0xff) - 0x80) * 0x400;
    *(uint *)(puVar1 + 4) = iVar5 + (((int)uVar2 >> 3 & 0xffU) - 0x80) * 0x400;
    *(uint *)(puVar1 + 6) = iVar6 + (((int)uVar2 >> 6 & 0xffU) - 0x80) * 0x400;
    iVar4 = rand();
    puVar1[8] = ((ushort)iVar4 & 0x7f) + 0x14;
    puVar1[10] = ((ushort)(iVar4 >> 7) & 0x7f) + 0x32;
    puVar1[9] = -400 - ((ushort)iVar4 & 0x1f);
    puVar1[0xb] = 0x80;
    puVar1[0xc] = 0x210;
    puVar1[0xd] = ((ushort)(iVar4 >> 4) & 0x7f) + 400;
  }
  return;
}



/* 80083c3c */
/* upstream candidate. indirect call expression */


void resident_scenery_effect_80083c3c(undefined4 param_1,undefined4 param_2,uint param_3)

{
  code *local_18 [4];
  
  local_18[0] = (code *)PTR_FUN_80024804;
  local_18[1] = (code *)PTR_FUN_80024808;
  local_18[2] = (code *)PTR_FUN_8002480c;
  local_18[3] = (code *)PTR_FUN_80024810;
  if (param_3 < 4) {
    (*local_18[param_3])();
  }
  return;
}



/* 80083ca4 */
/* upstream candidate. invokes rand */


void resident_scenery_effect_timed_80083ca4(undefined4 param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if (param_3 == 0) {
    uVar1 = (int)param_2 >> 4;
    if ((param_2 & 0xf) != 0) {
      return;
    }
    param_2 = 0;
    if ((uVar1 & 7) == 0) {
      uVar1 = rand();
      param_2 = 1;
      if ((uVar1 & 7) == 0) {
        param_2 = 0;
      }
    }
  }
  else if ((param_3 == 1) && ((param_2 & 3) != 0)) {
    return;
  }
  iVar2 = resident_record_effect_8007ece8(6,param_1);
  *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffff0ff | (param_3 & 0xf) << 8;
  *(uint *)(iVar2 + 8) = *(uint *)(iVar2 + 8) & 0xfffff00f | (param_2 & 0xff) << 4;
  resident_scenery_effect_80083c3c(param_1,param_2,param_3);
  return;
}



/* 80083d88 */
/* upstream candidate. visible returns 0 / invokes gte_ldLZCS, gte_stLZCR */


int resident_isqrt_80083d88(int param_1)

{
  uint uVar1;
  
  gte_ldLZCS(param_1);
  if (0 < param_1) {
    uVar1 = gte_stLZCR();
    uVar1 = uVar1 & 0x1e;
    if (uVar1 < 0x18) {
      param_1 = param_1 >> (0x18 - uVar1 & 0x1f);
    }
    else {
      param_1 = param_1 << (uVar1 - 0x18 & 0x1f);
    }
    return ((int)*(short *)(&DAT_800b6dd4 + (param_1 + -0x40) * 2) <<
           ((int)(0x1f - uVar1) >> 1 & 0x1fU)) >> 0xc;
  }
  return 0;
}



/* 80083dfc */
/* upstream candidate. visible returns 0x100000, 0 / invokes gte_ldIR1, gte_ldIR2, gte_ldIR3, gte_ldLZCS, gte_ldsv_, gte_sqr0_b, gte_stLZCR, read_mt */


int resident_distance_80083dfc(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  
  iVar6 = *param_1 - *param_2 >> 0xc;
  iVar7 = param_1[1] - param_2[1] >> 0xc;
  iVar4 = param_1[2] - param_2[2] >> 0xc;
  gte_ldsv_(iVar6,iVar7,iVar4);
  iVar5 = 0;
  gte_sqr0_b(0);
  iVar1 = iVar6;
  if (iVar6 < 0) {
    iVar1 = -iVar6;
  }
  iVar2 = iVar7;
  if (iVar7 < 0) {
    iVar2 = -iVar7;
  }
  iVar3 = iVar4;
  if (iVar4 < 0) {
    iVar3 = -iVar4;
  }
  iVar3 = iVar1 + iVar2 + iVar3;
  if (0x58000 < iVar3) {
    return 0x100000;
  }
  if (0xb000 < iVar3) {
    gte_ldIR1(*param_1 - *param_2 >> 0xf);
    gte_ldIR2(param_1[1] - param_2[1] >> 0xf);
    gte_ldIR3(param_1[2] - param_2[2] >> 0xf);
    iVar5 = 3;
    gte_sqr0_b(0);
  }
  read_mt(iVar6,iVar7,iVar4);
  iVar4 = iVar6 + iVar7 + iVar4;
  gte_ldLZCS(iVar4);
  if (0 < iVar4) {
    uVar8 = gte_stLZCR();
    uVar8 = uVar8 & 0xfe;
    if (uVar8 < 0x18) {
      iVar4 = iVar4 >> (0x18 - uVar8 & 0x1f);
    }
    else {
      iVar4 = iVar4 << (uVar8 - 0x18 & 0x1f);
    }
    return (((int)*(short *)(&DAT_800b6dd4 + (iVar4 + -0x40) * 2) <<
            ((int)(0x1f - uVar8) >> 1 & 0x1fU)) >> 0xc) << iVar5;
  }
  return 0;
}



/* 80083f40 */
/* upstream candidate. visible returns 0 / invokes gte_ldLZCS, gte_ldsv_, gte_sqr0, gte_stLZCR, read_mt */


int resident_length3_80083f40(int param_1,int param_2,undefined4 param_3)

{
  int in_v1;
  int iVar1;
  uint uVar2;
  
  gte_ldsv_(param_1,param_2,param_3);
  gte_sqr0(0);
  read_mt(param_1,param_2,in_v1);
  iVar1 = param_1 + param_2 + in_v1;
  gte_ldLZCS(iVar1);
  if (0 < iVar1) {
    uVar2 = gte_stLZCR();
    uVar2 = uVar2 & 0xfe;
    if (uVar2 < 0x18) {
      iVar1 = iVar1 >> (0x18 - uVar2 & 0x1f);
    }
    else {
      iVar1 = iVar1 << (uVar2 - 0x18 & 0x1f);
    }
    return ((int)*(short *)(&DAT_800b6dd4 + (iVar1 + -0x40) * 2) <<
           ((int)(0x1f - uVar2) >> 1 & 0x1fU)) >> 0xc;
  }
  return 0;
}



/* 80083fe0 */
/* upstream candidate. loop / invokes TransposeMatrix, copFunction, gte_SetRotMatrix, gte_dpcs_b, gte_ldBFC, gte_ldGFC, gte_ldIR0, gte_ldRFC, gte_ldRGB, gte_ldTRX, gte_ldTRY, gte_ldTRZ, gte_ldVXY0, gte_ldVZ0, gte_ldv0, gte_rtps_b, gte_stR11R12, gte_stR13R21, gte_stR22R23, gte_stR31R32, gte_stR33, gte_stSXY2, gte_stSZ3, gte_strgb, rand, read_mt, srand */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * resident_starfield_80083fe0(int param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  CVECTOR *r0;
  undefined4 uVar7;
  uint *puVar8;
  int unaff_s1;
  undefined4 uVar9;
  CVECTOR CVar10;
  uint *puVar11;
  uint *puVar12;
  SVECTOR *r0_00;
  int iVar13;
  
  r0_00 = (SVECTOR *)&DAT_1f800000;
  _DAT_1f800008 = gte_stR11R12();
  _DAT_1f80000c = gte_stR13R21();
  _DAT_1f800010 = gte_stR22R23();
  _DAT_1f800014 = gte_stR31R32();
  _DAT_1f800018 = gte_stR33();
  gte_ldVXY0(0);
  gte_ldVZ0(0x1c00);
  puVar12 = param_2 + 5;
  copFunction(2,0x480012);
  puVar11 = param_2 + 7;
  *param_2 = (uint)puVar12 & 0xffffff | 0x4000000;
  iVar5 = 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_2[1] = 0xe1000240;
  param_2[2] = 0x620f1f1f;
  param_2[3] = 0;
  param_2[4] = 0xf00140;
  param_2[5] = (uint)puVar11 & 0xffffff | 0x1000000;
                    /* Probable PsyQ macro: setDrawTPage() if setlen(p, 1), setDrawMode() if
                       setlen(p, 2). */
  param_2[6] = 0xe1000220;
  _DAT_1f800028 = rand();
  srand(0x2fd);
  TransposeMatrix((MATRIX *)&DAT_1f800008,(MATRIX *)&DAT_1f800008);
  read_mt(unaff_s1,param_2,iVar5);
  _DAT_1f80001c = -unaff_s1;
  _DAT_1f800020 = -(int)param_2;
  _DAT_1f800024 = -iVar5;
  _DAT_1f800000 = ((ushort)_DAT_1f80001c & 0x1fff) - 0x1000;
  _DAT_1f800002 = ((ushort)_DAT_1f800020 & 0x1fff) - 0x1000;
  _DAT_1f800004 = ((ushort)_DAT_1f800024 & 0x1fff) - 0x1000;
  gte_SetRotMatrix((MATRIX *)&DAT_1f800008);
  gte_ldTRX(0);
  gte_ldTRY(0);
  gte_ldTRZ(0x1c00);
  gte_ldRFC(0x360);
  gte_ldGFC(0x370);
  gte_ldBFC(0x380);
  gte_ldRGB(0x6ac0b0a0);
  iVar5 = 0;
  iVar13 = 0;
  do {
    gte_ldv0(r0_00);
    uVar9._0_2_ = r0_00[3].vz;
    uVar9._2_2_ = r0_00[3].pad;
    uVar7._0_2_ = r0_00[4].vx;
    uVar7._2_2_ = r0_00[4].vy;
    gte_rtps_b();
    iVar3 = rand();
    r0_00->vx = ((short)uVar9 + (short)iVar3 & 0x1fffU) - 0x1000;
    iVar3 = rand();
    r0_00->vy = ((short)uVar7 + (short)iVar3 & 0x1fffU) - 0x1000;
    iVar3 = rand();
    r0_00->vz = (r0_00[4].vz + (short)iVar3 & 0x1fffU) - 0x1000;
    CVar10 = (CVECTOR)gte_stSXY2();
    iVar3 = gte_stSZ3();
    uVar6 = (int)CVar10 >> 0x10;
    if (uVar6 < 0xf1) {
      uVar6 = (uint)CVar10._0_2_;
      iVar4 = iVar3 + -0x1c00;
      if (uVar6 < 0x141) {
        if (iVar4 < 0) {
          iVar4 = 0x1c00 - iVar3;
        }
        if (iVar4 < 0x1000) {
          gte_ldIR0(iVar4);
          r0 = (CVECTOR *)(puVar11 + iVar5 * 2 + 1);
          gte_dpcs_b();
          iVar5 = iVar5 + 1;
          r0[1] = CVar10;
          if (6 < iVar5) {
            uVar6 = (uint)(puVar11 + 0xf) & 0xffffff | 0xe000000;
            *puVar11 = uVar6;
            iVar5 = 0;
            puVar11 = puVar11 + 0xf;
          }
          gte_strgb(r0);
        }
      }
    }
    iVar13 = iVar13 + 1;
  } while (iVar13 < 0x200);
  if (iVar5 == 0) {
    puVar8 = puVar11;
    if (puVar12 + 2 != puVar11) {
      puVar12 = puVar11 + -0xf;
    }
  }
  else {
    *puVar11 = iVar5 << 0x19;
    puVar8 = puVar11 + iVar5 * 2 + 1;
    puVar12 = puVar11;
  }
  uVar1 = param_1 + 2U & 3;
  uVar2 = (int)puVar12 + 2U & 3;
  puVar11 = (uint *)(((int)puVar12 + 2U) - uVar2);
  *puVar11 = *puVar11 & -1 << (uVar2 + 1) * 8 |
             (*(int *)((param_1 + 2U) - uVar1) << (3 - uVar1) * 8 |
             uVar6 & 0xffffffffU >> (uVar1 + 1) * 8) >> (3 - uVar2) * 8;
  uVar6 = param_1 + 2U & 3;
  puVar11 = (uint *)((param_1 + 2U) - uVar6);
  *puVar11 = *puVar11 & -1 << (uVar6 + 1) * 8 | (uint)((int)param_2 << 8) >> (3 - uVar6) * 8;
  uVar6._0_2_ = r0_00[5].vx;
  uVar6._2_2_ = r0_00[5].vy;
  srand(uVar6);
  return puVar8;
}


