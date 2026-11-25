/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80068334 */
/* upstream candidate. invokes SetRotMatrix */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
resident_draw_model_pass_80068334(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  undefined auStack_1ab0 [1536];
  undefined auStack_14b0 [3640];
  undefined auStack_678 [480];
  undefined auStack_498 [480];
  undefined auStack_2b8 [664];
  
  *param_4 = 0;
  uVar1 = resident_display_aircraft_list_80067144(auStack_1ab0);
  resident_display_ground_list_80067380(uVar1);
  resident_prepare_model_entries_80067494(param_1,auStack_1ab0,auStack_14b0,auStack_678,auStack_498,auStack_2b8,param_4);
  _DAT_1f800000 = param_2;
  _DAT_1f800004 = param_3;
  resident_animate_models_80066c80(auStack_2b8);
  resident_animate_submeshes_80066dcc(auStack_14b0,0x1f800000);
  resident_animate_aircraft_80067088(auStack_678,0x1f800000);
  SetRotMatrix((MATRIX *)(iGp000002e0 + 0x4c));
  resident_terrain_models_800626e0(auStack_2b8,0x1f800000);
  resident_draw_submeshes_80062bd4(auStack_14b0,0x1f800000);
  _DAT_1f8003f4 = *(undefined2 *)(iGp000002e0 + 0xc);
  resident_draw_aircraft_models_800637b0(auStack_678,0x1f800000);
  resident_draw_aircraft_models_800637b0(auStack_498,0x1f800000);
  return _DAT_1f800004;
}



/* 80068454 */
/* upstream candidate. loop */


undefined2 *
resident_damage_queue_add_80068454(undefined4 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4)

{
  uint uVar1;
  undefined2 *puVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = *(uint *)(iGp0000050c + 0x33e0);
  if (uVar4 != 0xffffffff) {
    uVar3 = 0;
    if ((uVar4 & 1) != 0) {
      uVar1 = 1;
      do {
        uVar3 = uVar1;
        uVar1 = uVar3 + 1;
      } while ((uVar4 & 1 << (uVar3 & 0x1f)) != 0);
    }
    puVar2 = (undefined2 *)(iGp0000050c + uVar3 * 0xc + 0x33e4);
    *(uint *)(iGp0000050c + 0x33e0) = uVar4 | 1 << (uVar3 & 0x1f);
    *puVar2 = param_4;
    puVar2[1] = param_3;
    *(undefined4 *)(puVar2 + 2) = param_2;
    *(undefined4 *)(puVar2 + 4) = param_1;
    return puVar2;
  }
  return (undefined2 *)0x0;
}



/* 800684d4 */
/* upstream candidate. loop */


void resident_damage_queue_update_800684d4(void)

{
  ushort uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  ushort *puVar6;
  uint uVar7;
  
  uVar7 = *(uint *)(iGp0000050c + 0x33e0);
  puVar6 = (ushort *)(iGp0000050c + 0x33e4);
  if (uVar7 != 0) {
    uVar5 = 0;
    puVar4 = (uint *)(iGp0000050c + 0x33ec);
    do {
      uVar2 = 1 << (uVar5 & 0x1f);
      if (((~uVar7 & uVar2) == 0) &&
         (uVar1 = *puVar6, *puVar6 = uVar1 - 1, (int)((uint)(ushort)(uVar1 - 1) << 0x10) < 0)) {
        puVar3 = *(uint **)((puVar4[-1] & 0x3f) * 4 + iGp000002e8);
        uVar7 = uVar7 & ~uVar2;
        if (((*puVar3 & 0x4200) == 0x4200) && ((*puVar3 & *puVar4 & 0x1c0) == 0)) {
          puVar3[0x15] = puVar3[0x15] | (uint)*(ushort *)((int)puVar4 + -6);
          puVar3[0x14] = *puVar4;
        }
      }
      uVar5 = uVar5 + 1;
      puVar4 = puVar4 + 3;
      puVar6 = puVar6 + 6;
    } while ((int)uVar5 < 0x20);
    *(uint *)(iGp0000050c + 0x33e0) = uVar7;
  }
  return;
}



/* 800685c0 */
/* upstream candidate. loop */


uint * resident_weapon_alloc_800685c0(uint param_1,uint *param_2,uint *param_3,uint param_4)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  
  uVar5 = puGp0000050c[0x552];
  if (uVar5 == 0xffffffff) {
    puVar1 = (uint *)0x0;
  }
  else {
    uVar7 = 0;
    if ((uVar5 & 1) != 0) {
      uVar3 = 1;
      do {
        uVar7 = uVar3;
        uVar3 = uVar7 + 1;
      } while ((uVar5 & 1 << (uVar7 & 0x1f)) != 0);
    }
    puGp0000050c[0x552] = uVar5 | 1 << (uVar7 & 0x1f);
    *(char *)((int)puGp0000050c + (param_1 & 0x3f) + 0x48) =
         *(char *)((int)puGp0000050c + (param_1 & 0x3f) + 0x48) + '\x01';
    puVar1 = puGp0000050c + uVar7 * 0x29 + 0x32;
    *(undefined *)(puVar1 + 1) = 0;
    *(undefined2 *)(puVar1 + 2) = 0;
    *(undefined2 *)((int)puVar1 + 10) = 0;
    *puVar1 = 0;
    *(undefined *)(puVar1 + 0xd) = 1;
    *(undefined *)((int)puVar1 + 0x35) = 0;
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x40;
    puVar1[0x1b] = param_1;
    puVar1[7] = *param_2;
    puVar1[8] = param_2[1];
    puVar1[9] = param_2[2];
    *(undefined2 *)(puVar1 + 0xb) = *(undefined2 *)(param_2 + 4);
    *(undefined2 *)((int)puVar1 + 0x2e) = *(undefined2 *)((int)param_2 + 0x12);
    *(undefined2 *)(puVar1 + 0xc) = *(undefined2 *)(param_2 + 5);
    puVar1[0xe] = *param_3;
    uVar5 = param_3[1];
    puVar1[0xf] = uVar5;
    uVar3 = param_3[2];
    puVar1[0x10] = uVar3;
    iVar2 = resident_length3_80083f40((int)puVar1[0xe] >> 0xc,(int)uVar5 >> 0xc,(int)uVar3 >> 0xc);
    puVar1[0x19] = iVar2 << 0xc;
    puVar1[0x14] = iVar2 << 0xc;
    puVar1[0x18] = 0;
    puVar1[0x12] = 0;
    puVar1[0x13] = 0;
    *(undefined2 *)(puVar1 + 0x16) = 0;
    *(undefined2 *)((int)puVar1 + 0x5a) = 0;
    *(undefined2 *)(puVar1 + 0x17) = 0;
    puVar1[0x1a] = 120000;
    puVar1[0x1c] = param_4;
    if (param_4 == 0xffffffff) {
      puVar4 = puVar1 + 7;
      *puVar1 = *puVar1 | 1;
      puVar6 = puVar4;
    }
    else {
      uVar5 = param_4 & 0x3f;
      iVar2 = *(int *)(uVar5 * 4 + iGp000002e8);
      puVar6 = (uint *)(iVar2 + 8);
      *(char *)((int)puGp0000050c + uVar5 + 0x88) =
           *(char *)((int)puGp0000050c + uVar5 + 0x88) + '\x01';
      *(char *)((int)puGp0000050c + uVar5 + 8) = (char)uVar7;
      puVar4 = (uint *)(iVar2 + 0x38);
      if ((param_4 & 0x20) == 0) {
        *puGp0000050c = *puGp0000050c | 1 << (param_4 & 0x1f);
      }
      else {
        puGp0000050c[1] = puGp0000050c[1] | 1 << (param_4 & 0x1f);
      }
    }
    puVar1[0x1d] = (uint)puVar6;
    puVar1[0x1e] = (uint)puVar4;
  }
  return puVar1;
}



/* 800685c4 */
/* unresolved. loop */


uint * resident_entry_800685c4(uint param_1,uint *param_2,uint *param_3,uint param_4)

{
  int in_v0;
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar7;
  
  uVar5 = *(uint *)(in_v0 + 0x1548);
  if (uVar5 == 0xffffffff) {
    puVar1 = (uint *)0x0;
  }
  else {
    uVar7 = 0;
    if ((uVar5 & 1) != 0) {
      uVar3 = 1;
      do {
        uVar7 = uVar3;
        uVar3 = uVar7 + 1;
      } while ((uVar5 & 1 << (uVar7 & 0x1f)) != 0);
    }
    puGp0000050c[0x552] = uVar5 | 1 << (uVar7 & 0x1f);
    *(char *)((int)puGp0000050c + (param_1 & 0x3f) + 0x48) =
         *(char *)((int)puGp0000050c + (param_1 & 0x3f) + 0x48) + '\x01';
    puVar1 = puGp0000050c + uVar7 * 0x29 + 0x32;
    *(undefined *)(puVar1 + 1) = 0;
    *(undefined2 *)(puVar1 + 2) = 0;
    *(undefined2 *)((int)puVar1 + 10) = 0;
    *puVar1 = 0;
    *(undefined *)(puVar1 + 0xd) = 1;
    *(undefined *)((int)puVar1 + 0x35) = 0;
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x40;
    puVar1[0x1b] = param_1;
    puVar1[7] = *param_2;
    puVar1[8] = param_2[1];
    puVar1[9] = param_2[2];
    *(undefined2 *)(puVar1 + 0xb) = *(undefined2 *)(param_2 + 4);
    *(undefined2 *)((int)puVar1 + 0x2e) = *(undefined2 *)((int)param_2 + 0x12);
    *(undefined2 *)(puVar1 + 0xc) = *(undefined2 *)(param_2 + 5);
    puVar1[0xe] = *param_3;
    uVar5 = param_3[1];
    puVar1[0xf] = uVar5;
    uVar3 = param_3[2];
    puVar1[0x10] = uVar3;
    iVar2 = resident_length3_80083f40((int)puVar1[0xe] >> 0xc,(int)uVar5 >> 0xc,(int)uVar3 >> 0xc);
    puVar1[0x19] = iVar2 << 0xc;
    puVar1[0x14] = iVar2 << 0xc;
    puVar1[0x18] = 0;
    puVar1[0x12] = 0;
    puVar1[0x13] = 0;
    *(undefined2 *)(puVar1 + 0x16) = 0;
    *(undefined2 *)((int)puVar1 + 0x5a) = 0;
    *(undefined2 *)(puVar1 + 0x17) = 0;
    puVar1[0x1a] = 120000;
    puVar1[0x1c] = param_4;
    if (param_4 == 0xffffffff) {
      puVar4 = puVar1 + 7;
      *puVar1 = *puVar1 | 1;
      puVar6 = puVar4;
    }
    else {
      uVar5 = param_4 & 0x3f;
      iVar2 = *(int *)(uVar5 * 4 + iGp000002e8);
      puVar6 = (uint *)(iVar2 + 8);
      *(char *)((int)puGp0000050c + uVar5 + 0x88) =
           *(char *)((int)puGp0000050c + uVar5 + 0x88) + '\x01';
      *(char *)((int)puGp0000050c + uVar5 + 8) = (char)uVar7;
      puVar4 = (uint *)(iVar2 + 0x38);
      if ((param_4 & 0x20) == 0) {
        *puGp0000050c = *puGp0000050c | 1 << (param_4 & 0x1f);
      }
      else {
        puGp0000050c[1] = puGp0000050c[1] | 1 << (param_4 & 0x1f);
      }
    }
    puVar1[0x1d] = (uint)puVar6;
    puVar1[0x1e] = (uint)puVar4;
  }
  return puVar1;
}



/* 80068800 */
/* upstream candidate. Purpose unresolved */


uint * resident_spawn_weapon_80068800(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                   uint param_5)

{
  byte bVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  undefined2 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  puVar2 = (uint *)resident_weapon_alloc_800685c0();
  puVar4 = (uint *)0x0;
  if (puVar2 != (uint *)0x0) {
    if ((~param_5 & 0x1000000) != 0) {
      *(byte *)((int)puVar2 + 0x35) = *(byte *)((int)puVar2 + 0x35) | 8;
    }
    if ((param_5 & 0x2000000) == 0) {
      bVar1 = *(byte *)((int)puVar2 + 0x35) | 0x10;
    }
    else {
      bVar1 = *(byte *)((int)puVar2 + 0x35) | 0x20;
    }
    *(byte *)((int)puVar2 + 0x35) = bVar1;
    if ((param_5 & 0x4000000) != 0) {
      *puVar2 = *puVar2 | 0x80;
    }
    if ((param_5 & 0x8000000) != 0) {
      *puVar2 = *puVar2 | 0x100;
    }
    uVar6 = param_5 & 0xff;
    *(undefined *)((int)puVar2 + 6) = 0;
    *(undefined *)((int)puVar2 + 7) = 0;
    *puVar2 = *puVar2 | 8;
    uVar8 = (int)param_5 >> 8 & 0xff;
    uVar7 = (int)param_5 >> 0x10 & 0xff;
    if (uVar6 == 2) {
      iVar3 = resident_distance_80083dfc(param_2,puVar2[0x1d]);
      uVar6 = iVar3 < 5000 ^ 1;
    }
    if (uVar6 == 0) {
      *(undefined *)((int)puVar2 + 5) = 0;
      iVar3 = uVar7 * 2;
      *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(&gp0x00000278 + uVar8 * 2);
      *(undefined2 *)(puVar2 + 0x1f) = *(undefined2 *)(&gp0x00000268 + iVar3);
      uVar5 = *(undefined2 *)(&gp0x00000270 + iVar3);
      puVar2[0x20] = 0x50000;
      puVar2[0x21] = 0x1e00;
      uVar6 = 0xe00;
    }
    else {
      if (uVar6 != 1) {
        return puVar2;
      }
      *(undefined *)((int)puVar2 + 5) = 1;
      iVar3 = uVar7 * 2;
      *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(&gp0x00000290 + uVar8 * 2);
      *(undefined2 *)(puVar2 + 0x1f) = *(undefined2 *)(&gp0x00000280 + iVar3);
      uVar5 = *(undefined2 *)(&gp0x00000288 + iVar3);
      uVar6 = 0x1400;
      puVar2[0x20] = 0x78000;
      puVar2[0x21] = 0x1400;
    }
    puVar2[0x22] = uVar6;
    *(undefined2 *)((int)puVar2 + 0x7e) = uVar5;
    puVar4 = puVar2;
  }
  return puVar4;
}



/* 800689e8 */
/* upstream candidate. Purpose unresolved */


uint * resident_launch_rocket_19_800689e8(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x2000;
    *(undefined *)(puVar1 + 0xd) = 4;
    *(undefined *)((int)puVar1 + 5) = 2;
    *(undefined2 *)(puVar1 + 6) = 300;
    puVar1[0x27] = 400;
    *(undefined *)((int)puVar1 + 6) = 0;
    *(undefined *)((int)puVar1 + 7) = 0;
    puVar1[0x28] = 0xc0;
    *puVar1 = *puVar1 | 0x10;
  }
  return puVar1;
}



/* 80068a58 */
/* upstream candidate. Purpose unresolved */


uint * resident_spawn_fast_bomb_80068a58(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x200;
    *(undefined *)(puVar1 + 0xd) = 4;
    *(undefined *)((int)puVar1 + 5) = 2;
    *(undefined *)((int)puVar1 + 7) = 3;
    *(undefined2 *)(puVar1 + 6) = 0xf0;
    puVar1[0x27] = 0x400;
    puVar1[0x28] = 0xc0;
    *(undefined *)((int)puVar1 + 6) = 0;
    puVar1[0xe] = puVar1[0xe] + ((int)puVar1[0xe] >> 1);
    puVar1[0xf] = puVar1[0xf] + ((int)puVar1[0xf] >> 1);
    puVar1[0x10] = puVar1[0x10] + ((int)puVar1[0x10] >> 1);
    *puVar1 = *puVar1 | 0x10;
  }
  return puVar1;
}



/* 80068afc */
/* upstream candidate. Purpose unresolved */


uint * resident_spawn_large_bomb_80068afc(void)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x400;
    *(undefined *)(puVar1 + 0xd) = 4;
    *(undefined *)((int)puVar1 + 5) = 2;
    *(undefined *)((int)puVar1 + 7) = 1;
    *(undefined2 *)(puVar1 + 6) = 0xf0;
    puVar1[0x27] = 0x4ec;
    puVar1[0x28] = 0xc0;
    *(undefined *)((int)puVar1 + 6) = 0;
    puVar1[0xe] = puVar1[0xe] + ((int)puVar1[0xe] >> 1);
    puVar1[0xf] = puVar1[0xf] + ((int)puVar1[0xf] >> 1);
    uVar2 = *puVar1;
    *puVar1 = uVar2 | 0x10;
    puVar1[0x10] = puVar1[0x10] + ((int)puVar1[0x10] >> 1);
    *puVar1 = uVar2 | 0x50;
  }
  return puVar1;
}



/* 80068ba8 */
/* upstream candidate. Purpose unresolved */


int resident_launch_rocket_18_80068ba8(void)

{
  int iVar1;
  
  iVar1 = resident_weapon_alloc_800685c0();
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    *(undefined2 *)(iVar1 + 0x1a) = 0x1000;
    *(undefined *)(iVar1 + 5) = 3;
    *(undefined4 *)(iVar1 + 0x84) = 0x1400;
    *(undefined4 *)(iVar1 + 0x88) = 0x1400;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 7) = 0;
    *(undefined4 *)(iVar1 + 0x80) = 0x12c000;
    *(undefined2 *)(iVar1 + 0x18) = 0x5a;
  }
  return iVar1;
}



/* 80068c0c */
/* upstream candidate. Purpose unresolved */


int resident_launch_sam_12_80068c0c(void)

{
  int iVar1;
  
  iVar1 = resident_weapon_alloc_800685c0();
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    *(undefined2 *)(iVar1 + 0x18) = 0x53;
    *(undefined2 *)(iVar1 + 0x7c) = 0x14;
    *(undefined2 *)(iVar1 + 0x7e) = 1;
    *(undefined4 *)(iVar1 + 0x80) = 0xa0000;
    *(undefined2 *)(iVar1 + 0x30) = 0;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 7) = 0;
    *(undefined *)(iVar1 + 5) = 0;
    *(undefined4 *)(iVar1 + 0x84) = 0x5a00;
    *(undefined4 *)(iVar1 + 0x88) = 0x5a00;
    *(byte *)(iVar1 + 0x35) = *(byte *)(iVar1 + 0x35) | 0x18;
  }
  return iVar1;
}



/* 80068c80 */
/* upstream candidate. Purpose unresolved */


int resident_launch_sam_13_80068c80(void)

{
  int iVar1;
  
  iVar1 = resident_weapon_alloc_800685c0();
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    *(undefined2 *)(iVar1 + 0x1a) = 0x80;
    *(undefined *)(iVar1 + 0x34) = 3;
    *(undefined *)(iVar1 + 6) = 2;
    *(undefined *)(iVar1 + 5) = 1;
    *(undefined2 *)(iVar1 + 0x18) = 0x96;
    *(undefined2 *)(iVar1 + 0x7c) = 0x12;
    *(undefined2 *)(iVar1 + 0x7e) = 7;
    *(undefined4 *)(iVar1 + 0x80) = 0x3e000;
    *(undefined *)(iVar1 + 7) = 0;
    *(undefined4 *)(iVar1 + 0x84) = 0x5a00;
    *(undefined4 *)(iVar1 + 0x88) = 0x5a00;
    *(byte *)(iVar1 + 0x35) = *(byte *)(iVar1 + 0x35) | 0x18;
  }
  return iVar1;
}



/* 80068d0c */
/* upstream candidate. Purpose unresolved */


int resident_launch_dispenser_80068d0c(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = resident_weapon_alloc_800685c0();
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    *(undefined2 *)(iVar1 + 0x1a) = 0x100;
    *(undefined *)(iVar1 + 0x34) = 2;
    *(undefined *)(iVar1 + 6) = 3;
    *(undefined *)(iVar1 + 5) = 1;
    *(undefined2 *)(iVar1 + 0x18) = 0x96;
    *(undefined2 *)(iVar1 + 0x7c) = 0x1e;
    *(undefined2 *)(iVar1 + 0x7e) = 7;
    *(undefined4 *)(iVar1 + 0x84) = 0x1200;
    *(undefined4 *)(iVar1 + 0x80) = 0x48000;
    *(undefined *)(iVar1 + 7) = 0;
    *(undefined4 *)(iVar1 + 0x88) = 0xa00;
    *(byte *)(iVar1 + 0x35) = *(byte *)(iVar1 + 0x35) | 0x18;
    if (param_4 != 0xffffffff) {
      iVar2 = resident_distance_80083dfc(param_2,*(int *)((param_4 & 0x3f) * 4 + iGp000002e8) + 8);
      if ((param_4 & 0x20) == 0) {
        iVar3 = iVar2 * 0x3cc >> 10;
      }
      else {
        iVar3 = (iVar2 >> 2) + (iVar2 >> 1);
      }
      *(int *)(iVar1 + 0x98) = iVar3;
      *(int *)(iVar1 + 0x68) = iVar2;
    }
  }
  return iVar1;
}



/* 80068e28 */
/* upstream candidate. invokes rand */


uint * resident_submunition_spawn_80068e28(void)

{
  uint *puVar1;
  int iVar2;
  uint in_a3;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x100;
    *(undefined *)(puVar1 + 0xd) = 2;
    *(undefined *)((int)puVar1 + 6) = 4;
    *(undefined *)((int)puVar1 + 7) = 0;
    *(undefined *)((int)puVar1 + 5) = 0;
    *(byte *)((int)puVar1 + 0x35) = *(byte *)((int)puVar1 + 0x35) | 0x18;
    iVar2 = rand();
    *(ushort *)((int)puVar1 + 0x7e) = (ushort)iVar2 & 3;
    iVar2 = rand();
    *(ushort *)(puVar1 + 0xc) = *(short *)(puVar1 + 0xc) + -0x200 + ((ushort)iVar2 & 0x3ff);
    if ((in_a3 & 0x20) == 0) {
      *(undefined2 *)(puVar1 + 6) = 0xf0;
      *(undefined2 *)(puVar1 + 0x1f) = 0x30;
      puVar1[0x21] = 0x200;
      puVar1[0x20] = 0x6e000;
      puVar1[0x22] = 0xc00;
    }
    else {
      *(undefined2 *)(puVar1 + 6) = 0x96;
      *(undefined2 *)(puVar1 + 0x1f) = 0x18;
      puVar1[0x21] = 0x1000;
      puVar1[0x22] = 0x1000;
      puVar1[0x27] = 0x280;
      puVar1[0x20] = 0x3c000;
      puVar1[0x28] = 0xc0;
      *puVar1 = *puVar1 | 0x10;
    }
  }
  return puVar1;
}



/* 80068f34 */
/* upstream candidate. Purpose unresolved */


uint * resident_launch_68F34_80068f34(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x800;
    *(undefined *)((int)puVar1 + 5) = 4;
    *(undefined *)((int)puVar1 + 7) = 2;
    puVar1[0x27] = 0x10;
    *(undefined *)(puVar1 + 0xd) = 0;
    *(undefined2 *)(puVar1 + 6) = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    puVar1[0x28] = 1;
    *puVar1 = *puVar1 | 0x20;
  }
  return puVar1;
}



/* 80068fa8 */
/* upstream candidate. Purpose unresolved */


uint * resident_launch_68FA8_80068fa8(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)resident_weapon_alloc_800685c0();
  if (puVar1 == (uint *)0x0) {
    puVar1 = (uint *)0x0;
  }
  else {
    *(undefined2 *)((int)puVar1 + 0x1a) = 0x4000;
    *(undefined *)((int)puVar1 + 5) = 4;
    *(undefined *)((int)puVar1 + 7) = 3;
    *(undefined *)(puVar1 + 0xd) = 0;
    *(undefined2 *)(puVar1 + 6) = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    puVar1[0x27] = 1;
    puVar1[0x28] = 1;
    *puVar1 = *puVar1 | 0x20;
  }
  return puVar1;
}



/* 80069018 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_set_position_80069018(int param_1,undefined4 *param_2)

{
  *(undefined4 *)(param_1 + 0x48) = *param_2;
  *(undefined4 *)(param_1 + 0x4c) = param_2[1];
  *(undefined4 *)(param_1 + 0x50) = param_2[2];
  return;
}



/* 8006903c */
/* upstream candidate. Purpose unresolved */


void resident_wpn_dropped_then_thrust_8006903c(uint *param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  sVar1 = *(short *)(param_1 + 2);
  if (sVar1 != 1) {
    if ((1 < sVar1) || (sVar1 != 0)) goto LAB_800690dc;
    *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  }
  if (*(short *)((int)param_1 + 0x7e) < *(short *)((int)param_1 + 10)) {
    if ((*param_1 & 1) == 0) {
      *(undefined *)(param_1 + 1) = 1;
      *(undefined2 *)(param_1 + 2) = 0;
      *(undefined2 *)((int)param_1 + 10) = 0xffff;
    }
    else {
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
    }
  }
  uVar2 = param_1[0x18];
  param_1[0x18] = uVar2 + param_1[0x21];
  param_1[0x14] = uVar2 + param_1[0x21] + param_1[0x19];
  *param_1 = *param_1 | 0x4000;
LAB_800690dc:
  if ((*param_1 & 8) != 0) {
    iVar5 = (int)*(short *)(param_1 + 0xc);
    iVar4 = *(short *)(param_1 + 0x1f) * 4;
    iVar3 = iVar5;
    if (iVar5 < 0) {
      iVar3 = -iVar5;
    }
    if (iVar4 < iVar3) {
      *(short *)(param_1 + 0x17) = (short)iVar4;
      if (-1 < iVar5) {
        *(short *)(param_1 + 0x17) = *(short *)(param_1 + 0x1f) * -4;
      }
    }
    else {
      *(short *)(param_1 + 0x17) = -*(short *)(param_1 + 0xc);
      *param_1 = *param_1 & 0xfffffff7;
    }
    *param_1 = *param_1 | 0x2000;
  }
  return;
}



/* 80069158 */
/* upstream candidate. Purpose unresolved */


void resident_wpn_dropped_falling_80069158(uint *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  sVar1 = *(short *)(param_1 + 2);
  if (sVar1 != 1) {
    if ((1 < sVar1) || (sVar1 != 0)) goto LAB_80069248;
    *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  }
  if (*(short *)((int)param_1 + 0x7e) < *(short *)((int)param_1 + 10)) {
    if ((*param_1 & 1) == 0) {
      *(undefined *)(param_1 + 1) = 1;
      *(undefined2 *)(param_1 + 2) = 0;
      *(undefined2 *)((int)param_1 + 10) = 0xffff;
    }
    else {
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
    }
    param_1[0x13] = 0;
  }
  if (*(short *)((int)param_1 + 10) < 7) {
    param_1[0x13] = param_1[0x13] + 0x29d;
  }
  else {
    if ((int)param_1[0x14] < (int)param_1[0x20]) {
      param_1[0x18] = param_1[0x18] + param_1[0x21];
    }
    param_1[0x14] = param_1[0x18] + param_1[0x19];
  }
  *param_1 = *param_1 | 0x4000;
LAB_80069248:
  if ((*param_1 & 8) != 0) {
    iVar4 = (int)*(short *)(param_1 + 0xc);
    iVar3 = *(short *)(param_1 + 0x1f) * 4;
    iVar2 = iVar4;
    if (iVar4 < 0) {
      iVar2 = -iVar4;
    }
    if (iVar3 < iVar2) {
      *(short *)(param_1 + 0x17) = (short)iVar3;
      if (-1 < iVar4) {
        *(short *)(param_1 + 0x17) = *(short *)(param_1 + 0x1f) * -4;
      }
    }
    else {
      *(short *)(param_1 + 0x17) = -*(short *)(param_1 + 0xc);
      *param_1 = *param_1 & 0xfffffff7;
    }
    *param_1 = *param_1 | 0x2000;
  }
  return;
}



/* 800692c4 */
/* upstream candidate. invokes trap */


void resident_missile_home_800692c4(uint *param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int local_18;
  int local_14;
  int local_10;
  
  uVar1 = param_1[0x14];
  iVar4 = 1;
  if (uVar1 != 0) {
    iVar4 = (int)(param_1[0x1a] << 0xc) / (int)uVar1;
    if (uVar1 == 0) {
      trap(0x1c00);
    }
    if ((uVar1 == 0xffffffff) && (param_1[0x1a] << 0xc == -0x80000000)) {
      trap(0x1800);
    }
  }
  if ((*param_1 & 0x100) != 0) {
    iVar4 = 0;
  }
  piVar2 = (int *)param_1[0x1e];
  local_18 = *(int *)param_1[0x1d] + *piVar2 * iVar4;
  local_14 = *(int *)(param_1[0x1d] + 4) + piVar2[1] * iVar4;
  local_10 = *(int *)(param_1[0x1d] + 8) + piVar2[2] * iVar4;
  uVar1 = resident_steer_to_800319c8(param_1 + 7,&local_18,param_1 + 0x16);
  uVar5 = (uint)*(short *)(param_1 + 0x1f);
  param_1[0x1a] = uVar1;
  *(undefined2 *)(param_1 + 0x17) = 0;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)(param_1 + 0x16)) &&
     (uVar1 = uVar5, (int)*(short *)(param_1 + 0x16) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)(param_1 + 0x16);
  }
  *(short *)(param_1 + 0x16) = (short)uVar1;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)((int)param_1 + 0x5a)) &&
     (uVar1 = uVar5, (int)*(short *)((int)param_1 + 0x5a) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)((int)param_1 + 0x5a);
  }
  *(short *)((int)param_1 + 0x5a) = (short)uVar1;
  if ((int)param_1[0x14] < (int)param_1[0x20]) {
    param_1[0x18] = param_1[0x18] + param_1[0x22];
  }
  uVar1 = *param_1;
  *param_1 = uVar1 | 0x5000;
  param_1[0x14] = param_1[0x18] + param_1[0x19];
  if ((uVar1 & 8) != 0) {
    iVar3 = (int)*(short *)(param_1 + 0xc);
    iVar6 = *(short *)(param_1 + 0x1f) * 4;
    iVar4 = iVar3;
    if (iVar3 < 0) {
      iVar4 = -iVar3;
    }
    if (iVar6 < iVar4) {
      *(short *)(param_1 + 0x17) = (short)iVar6;
      if (-1 < iVar3) {
        *(short *)(param_1 + 0x17) = *(short *)(param_1 + 0x1f) * -4;
      }
    }
    else {
      *(short *)(param_1 + 0x17) = -*(short *)(param_1 + 0xc);
      *param_1 = *param_1 & 0xfffffff7;
    }
    *param_1 = *param_1 | 0x2000;
  }
  return;
}



/* 800694cc */
/* upstream candidate. invokes trap */


void resident_missile_home_second_800694cc(uint *param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int local_18;
  int local_14;
  int local_10;
  
  uVar1 = param_1[0x14];
  iVar4 = 1;
  if (uVar1 != 0) {
    iVar4 = (int)(param_1[0x1a] << 0xc) / (int)uVar1;
    if (uVar1 == 0) {
      trap(0x1c00);
    }
    if ((uVar1 == 0xffffffff) && (param_1[0x1a] << 0xc == -0x80000000)) {
      trap(0x1800);
    }
  }
  if ((*param_1 & 0x100) != 0) {
    iVar4 = 0;
  }
  piVar2 = (int *)param_1[0x1e];
  local_18 = *(int *)param_1[0x1d] + *piVar2 * iVar4;
  local_14 = *(int *)(param_1[0x1d] + 4) + piVar2[1] * iVar4;
  local_10 = *(int *)(param_1[0x1d] + 8) + piVar2[2] * iVar4;
  uVar1 = resident_steer_to_800319c8(param_1 + 7,&local_18,param_1 + 0x16);
  uVar5 = (uint)*(short *)(param_1 + 0x1f);
  param_1[0x1a] = uVar1;
  *(undefined2 *)(param_1 + 0x17) = 0;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)(param_1 + 0x16)) &&
     (uVar1 = uVar5, (int)*(short *)(param_1 + 0x16) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)(param_1 + 0x16);
  }
  *(short *)(param_1 + 0x16) = (short)uVar1;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)((int)param_1 + 0x5a)) &&
     (uVar1 = uVar5, (int)*(short *)((int)param_1 + 0x5a) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)((int)param_1 + 0x5a);
  }
  *(short *)((int)param_1 + 0x5a) = (short)uVar1;
  if ((int)param_1[0x14] < (int)param_1[0x20]) {
    param_1[0x18] = param_1[0x18] + param_1[0x22];
  }
  uVar1 = *param_1;
  *param_1 = uVar1 | 0x5000;
  param_1[0x14] = param_1[0x18] + param_1[0x19];
  if ((uVar1 & 8) != 0) {
    iVar3 = (int)*(short *)(param_1 + 0xc);
    iVar6 = *(short *)(param_1 + 0x1f) * 4;
    iVar4 = iVar3;
    if (iVar3 < 0) {
      iVar4 = -iVar3;
    }
    if (iVar6 < iVar4) {
      *(short *)(param_1 + 0x17) = (short)iVar6;
      if (-1 < iVar3) {
        *(short *)(param_1 + 0x17) = *(short *)(param_1 + 0x1f) * -4;
      }
    }
    else {
      *(short *)(param_1 + 0x17) = -*(short *)(param_1 + 0xc);
      *param_1 = *param_1 & 0xfffffff7;
    }
    *param_1 = *param_1 | 0x2000;
  }
  return;
}



/* 800696d4 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_cruise_800696d4(int param_1)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  resident_missile_home_second_800694cc();
  if (0x1000 < *(int *)(param_1 + 0x68)) {
    iVar2 = (int)*(short *)(param_1 + 0x30);
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    if (iVar2 < 0xe3) {
      iVar5 = *(int *)(param_1 + 0x38) * 0x14 + *(int *)(param_1 + 0x1c);
      iVar6 = *(int *)(param_1 + 0x3c) * 0x14 + *(int *)(param_1 + 0x20);
      iVar7 = *(int *)(iGp000002e0 + 0x248);
      *(undefined2 *)(param_1 + 0x58) = 0;
      iVar2 = *(int *)(param_1 + 0x40) * 0x14 + *(int *)(param_1 + 0x24);
      if (iVar5 < *(int *)(iGp000002e0 + 0x2a0)) {
        iVar5 = *(int *)(iGp000002e0 + 0x2a0);
      }
      if (*(int *)(iGp000002e0 + 0x2a4) < iVar5) {
        iVar5 = *(int *)(iGp000002e0 + 0x2a4);
      }
      if (iVar6 < *(int *)(iGp000002e0 + 0x2a8)) {
        iVar6 = *(int *)(iGp000002e0 + 0x2a8);
      }
      if (*(int *)(iGp000002e0 + 0x2ac) < iVar6) {
        iVar6 = *(int *)(iGp000002e0 + 0x2ac);
      }
      if (iVar2 < *(int *)(iGp000002e0 + 0x2b0)) {
        iVar2 = *(int *)(iGp000002e0 + 0x2b0);
      }
      if (*(int *)(iGp000002e0 + 0x2b4) < iVar2) {
        iVar2 = *(int *)(iGp000002e0 + 0x2b4);
      }
      uVar4 = (iVar5 >> 0x17) + 0x80;
      uVar3 = (iVar2 >> 0x17) + 0x80;
      if ((int)uVar4 < 0) {
        uVar4 = uVar4 & 7;
      }
      if ((int)uVar3 < 0) {
        uVar3 = uVar3 & 7;
      }
      if (0xff < (int)uVar4) {
        uVar4 = (uVar4 & 7) + 0xf8;
      }
      iVar2 = uVar3 << 8;
      if (0xff < (int)uVar3) {
        iVar2 = ((uVar3 & 7) + 0xf8) * 0x100;
      }
      uVar1 = *(ushort *)((uVar4 + iVar2) * 2 + iVar7);
      if ((uVar1 & 0x1ff) != 0) {
        iVar5 = (int)*(short *)(param_1 + 0x7c);
        iVar2 = ((((iVar6 >> 0xc) + 400) -
                 (int)*(short *)(*(int *)((uVar1 & 0x1ff) * 4 + *(int *)(iGp000002e0 + 0x24c)) +
                                0x16)) * iVar5 * 4) / 200;
        *(short *)(param_1 + 0x58) = (short)iVar2;
        if (iVar2 * 0x10000 >> 0x10 < iVar5 * -0x10) {
          *(short *)(param_1 + 0x58) = (short)(iVar5 * -0x10);
        }
        if (iVar5 << 4 < (int)*(short *)(param_1 + 0x58)) {
          *(short *)(param_1 + 0x58) = (short)(iVar5 << 4);
        }
      }
    }
  }
  return;
}



/* 80069900 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_split_80069900(int param_1)

{
  int iVar1;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  short local_18;
  short local_16;
  undefined2 local_14;
  
  resident_missile_home_second_800694cc();
  if (*(int *)(param_1 + 0x68) < *(int *)(param_1 + 0x98)) {
    local_28 = *(undefined4 *)(param_1 + 0x1c);
    local_24 = *(undefined4 *)(param_1 + 0x20);
    local_20 = *(undefined4 *)(param_1 + 0x24);
    local_18 = *(short *)(param_1 + 0x2c);
    local_16 = *(short *)(param_1 + 0x2e);
    local_14 = *(undefined2 *)(param_1 + 0x30);
    if ((*(uint *)(param_1 + 0x70) & 0x20) == 0) {
      iVar1 = param_1 + 0x38;
      local_14 = 0;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_18 = local_18 + 0x471;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_18 = local_18 + -0x8e3;
      local_16 = local_16 + 0x800;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_16 = local_16 + -0x1000;
    }
    else {
      local_18 = local_18 + 0x2aa;
      local_16 = local_16 + 0x2aa;
      iVar1 = param_1 + 0x38;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_16 = local_16 + -0x555;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_18 = local_18 + -0x2aa;
      resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,iVar1,*(undefined4 *)(param_1 + 0x70));
      local_16 = local_16 + 0x555;
    }
    resident_submunition_spawn_80068e28(*(undefined4 *)(param_1 + 0x6c),&local_28,param_1 + 0x38,
                 *(undefined4 *)(param_1 + 0x70));
    *(undefined2 *)(param_1 + 0x18) = 0;
  }
  return;
}



/* 80069a9c */
/* upstream candidate. invokes trap */


void resident_missile_home_always_80069a9c(uint *param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int local_18;
  int local_14;
  int local_10;
  
  uVar1 = param_1[0x14];
  iVar4 = 1;
  if (uVar1 != 0) {
    iVar4 = (int)(param_1[0x1a] << 0xc) / (int)uVar1;
    if (uVar1 == 0) {
      trap(0x1c00);
    }
    if ((uVar1 == 0xffffffff) && (param_1[0x1a] << 0xc == -0x80000000)) {
      trap(0x1800);
    }
  }
  piVar2 = (int *)param_1[0x1e];
  local_18 = *(int *)param_1[0x1d] + *piVar2 * iVar4;
  local_14 = *(int *)(param_1[0x1d] + 4) + piVar2[1] * iVar4;
  local_10 = *(int *)(param_1[0x1d] + 8) + piVar2[2] * iVar4;
  uVar1 = resident_steer_to_800319c8(param_1 + 7,&local_18,param_1 + 0x16);
  uVar5 = (uint)*(short *)(param_1 + 0x1f);
  param_1[0x1a] = uVar1;
  *(undefined2 *)(param_1 + 0x17) = 0;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)(param_1 + 0x16)) &&
     (uVar1 = uVar5, (int)*(short *)(param_1 + 0x16) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)(param_1 + 0x16);
  }
  *(short *)(param_1 + 0x16) = (short)uVar1;
  uVar1 = -uVar5;
  if (((int)-uVar5 <= (int)*(short *)((int)param_1 + 0x5a)) &&
     (uVar1 = uVar5, (int)*(short *)((int)param_1 + 0x5a) <= (int)uVar5)) {
    uVar1 = (uint)*(ushort *)((int)param_1 + 0x5a);
  }
  *(short *)((int)param_1 + 0x5a) = (short)uVar1;
  if ((int)param_1[0x14] < (int)param_1[0x20]) {
    param_1[0x18] = param_1[0x18] + param_1[0x22];
  }
  uVar1 = *param_1;
  *param_1 = uVar1 | 0x5000;
  param_1[0x14] = param_1[0x18] + param_1[0x19];
  if ((uVar1 & 8) != 0) {
    iVar3 = (int)*(short *)(param_1 + 0xc);
    iVar6 = *(short *)(param_1 + 0x1f) * 4;
    iVar4 = iVar3;
    if (iVar3 < 0) {
      iVar4 = -iVar3;
    }
    if (iVar6 < iVar4) {
      *(short *)(param_1 + 0x17) = (short)iVar6;
      if (-1 < iVar3) {
        *(short *)(param_1 + 0x17) = *(short *)(param_1 + 0x1f) * -4;
      }
    }
    else {
      *(short *)(param_1 + 0x17) = -*(short *)(param_1 + 0xc);
      *param_1 = *param_1 & 0xfffffff7;
    }
    *param_1 = *param_1 | 0x2000;
  }
  return;
}



/* 80069c8c */
/* upstream candidate. Purpose unresolved */


void resident_weapon_explode_80069c8c(uint *param_1)

{
  undefined4 uVar1;
  uint *puVar2;
  
  puVar2 = param_1 + 7;
  if ((*param_1 & 4) == 0) {
    resident_explosion_air_8008074c(puVar2,param_1 + 0x23,0);
    uVar1 = 0x1c;
    if (1 < (param_1[0x1c] & 0x3f)) {
      return;
    }
  }
  else {
    resident_explosion_big_800809f0(puVar2,param_1 + 0x23,param_1 + 4,0);
    uVar1 = 0x1d;
  }
  resident_sound_at_8002f3c0(uVar1,puVar2,0);
  return;
}



/* 80069d18 */
/* upstream candidate. Purpose unresolved */


void resident_wpn_bomb_80069d18(int param_1)

{
  if (*(short *)(param_1 + 8) == 0) {
    *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 1;
  }
  else if (*(short *)(param_1 + 8) != 1) {
    return;
  }
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + 0x29d;
  if (*(short *)(param_1 + 0x2c) < -0x7ff) {
    return;
  }
  *(short *)(param_1 + 0x2c) = *(short *)(param_1 + 0x2c) + -0x20;
  return;
}



/* 80069d6c */
/* upstream candidate. Purpose unresolved */


void resident_wpn_inert_80069d6c(int param_1)

{
  if (*(short *)(param_1 + 8) == 0) {
    *(short *)(param_1 + 8) = *(short *)(param_1 + 8) + 1;
  }
  return;
}



/* 80069d88 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_blast_small_80069d88(uint *param_1)

{
  undefined4 uVar1;
  
  if ((*param_1 & 4) == 0) {
    resident_blast_effect_80080f10(param_1 + 7,0);
    uVar1 = 0x1c;
    if (1 < (param_1[0x1c] & 0x3f)) {
      return;
    }
  }
  else {
    resident_blast_effect_80080f10(param_1 + 7,0);
    uVar1 = 0x25;
  }
  resident_sound_at_8002f3c0(uVar1,param_1 + 7,0);
  return;
}



/* 80069e10 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_explode_target_80069e10(uint *param_1)

{
  int iVar1;
  
  if ((*param_1 & 1) == 0) {
    iVar1 = *(int *)((param_1[0x1c] & 0x3f) * 4 + iGp000002e8);
    param_1[7] = *(uint *)(iVar1 + 8);
    param_1[8] = *(uint *)(iVar1 + 0xc);
    param_1[9] = *(uint *)(iVar1 + 0x10);
    *(undefined2 *)(param_1 + 0xb) = *(undefined2 *)(iVar1 + 0x18);
    *(undefined2 *)((int)param_1 + 0x2e) = *(undefined2 *)(iVar1 + 0x1a);
    *(undefined2 *)(param_1 + 0xc) = *(undefined2 *)(iVar1 + 0x1c);
    resident_explosion_big_800809f0(param_1 + 7,param_1 + 0x23,param_1 + 4,0);
    resident_sound_at_8002f3c0(0x1d,param_1 + 7,0);
  }
  return;
}



/* 80069ec0 */
/* upstream candidate. Purpose unresolved */


void resident_weapon_blast_large_80069ec0(uint *param_1)

{
  undefined4 uVar1;
  
  if ((*param_1 & 4) == 0) {
    resident_blast_effect_80080f10(param_1 + 7,1);
    uVar1 = 0x1c;
    if (1 < (param_1[0x1c] & 0x3f)) {
      return;
    }
  }
  else {
    resident_blast_effect_80080f10(param_1 + 7,1);
    uVar1 = 0x1d;
  }
  resident_sound_at_8002f3c0(uVar1,param_1 + 7,0);
  return;
}



/* 80069f48 */
/* upstream candidate. Purpose unresolved */


void resident_wpn_rocket_80069f48(uint *param_1)

{
  if (*(short *)(param_1 + 2) == 0) {
    *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  }
  else if (*(short *)(param_1 + 2) != 1) {
    return;
  }
  if ((int)param_1[0x14] < (int)param_1[0x20]) {
    param_1[0x18] = param_1[0x18] + param_1[0x21];
  }
  param_1[0x14] = param_1[0x18] + param_1[0x19];
  *param_1 = *param_1 | 0x4000;
  return;
}



/* 80069fc0 */
/* upstream candidate. body: return; */


void resident_weapon_unused_callback_80069fc0(void)

{
  return;
}



/* 80069fc8 */
/* upstream candidate. loop / indirect call expression */


void resident_weapons_behave_80069fc8(void)

{
  byte bVar1;
  uint uVar2;
  code *pcVar3;
  short *psVar4;
  uint uVar5;
  int iVar6;
  
  uVar2 = *(uint *)(iGp0000050c + 0x1548);
  uVar5 = 0;
  if (uVar2 != 0) {
    iVar6 = iGp0000050c + 200;
    psVar4 = (short *)(iGp0000050c + 0xd2);
    do {
      if ((~uVar2 & 1 << (uVar5 & 0x1f)) == 0) {
        bVar1 = *(byte *)(psVar4 + -3);
        if (bVar1 == 1) {
          pcVar3 = (code *)(&PTR_FUN_800b2c94)[*(byte *)(psVar4 + -2)];
        }
        else if (bVar1 < 2) {
          if (bVar1 == 0) {
            pcVar3 = (code *)(&PTR_FUN_800b2c80)[*(byte *)((int)psVar4 + -5)];
          }
          else {
            pcVar3 = resident_weapon_unused_callback_80069fc0;
          }
        }
        else if (bVar1 == 2) {
          pcVar3 = (code *)(&PTR_FUN_800b2ca8)[*(byte *)((int)psVar4 + -3)];
        }
        else {
          pcVar3 = resident_weapon_unused_callback_80069fc0;
        }
        (*pcVar3)(iVar6);
        *psVar4 = *psVar4 + 1;
      }
      uVar5 = uVar5 + 1;
      psVar4 = psVar4 + 0x52;
      iVar6 = iVar6 + 0xa4;
    } while ((int)uVar5 < 0x20);
  }
  return;
}



/* 80069fcc */
/* unresolved. loop / indirect call expression */


void resident_entry_80069fcc(void)

{
  byte bVar1;
  uint uVar2;
  code *pcVar3;
  int in_v1;
  short *psVar4;
  uint uVar5;
  int iVar6;
  
  uVar2 = *(uint *)(in_v1 + 0x1548);
  uVar5 = 0;
  if (uVar2 != 0) {
    iVar6 = in_v1 + 200;
    psVar4 = (short *)(in_v1 + 0xd2);
    do {
      if ((~uVar2 & 1 << (uVar5 & 0x1f)) == 0) {
        bVar1 = *(byte *)(psVar4 + -3);
        if (bVar1 == 1) {
          pcVar3 = (code *)(&PTR_FUN_800b2c94)[*(byte *)(psVar4 + -2)];
        }
        else if (bVar1 < 2) {
          if (bVar1 == 0) {
            pcVar3 = (code *)(&PTR_FUN_800b2c80)[*(byte *)((int)psVar4 + -5)];
          }
          else {
            pcVar3 = resident_weapon_unused_callback_80069fc0;
          }
        }
        else if (bVar1 == 2) {
          pcVar3 = (code *)(&PTR_FUN_800b2ca8)[*(byte *)((int)psVar4 + -3)];
        }
        else {
          pcVar3 = resident_weapon_unused_callback_80069fc0;
        }
        (*pcVar3)(iVar6);
        *psVar4 = *psVar4 + 1;
      }
      uVar5 = uVar5 + 1;
      psVar4 = psVar4 + 0x52;
      iVar6 = iVar6 + 0xa4;
    } while ((int)uVar5 < 0x20);
  }
  return;
}



/* 8006a11c */
/* upstream candidate. loop */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_weapons_collide_8006a11c(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 *puVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  uint *puVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  int iVar19;
  int iVar20;
  uint **ppuVar21;
  undefined2 *puVar22;
  uint uVar23;
  int *piVar24;
  int iVar25;
  int *piVar26;
  int *piVar27;
  int iVar28;
  int iVar29;
  int iVar30;
  int iVar31;
  int local_290 [128];
  uint *local_90 [16];
  uint local_50;
  uint local_4c;
  uint local_48;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  uint local_30;
  int local_2c;
  
  piVar27 = (int *)&DAT_1f800000;
  piVar26 = local_290;
  iVar30 = 0;
  local_30 = *(uint *)(iGp0000050c + 0x1548);
  if (*(uint *)(iGp0000050c + 0x1548) != 0) {
    iVar31 = 0;
    iVar29 = 0;
    puVar14 = (uint *)&DAT_1f80000c;
    ppuVar21 = ppuGp000002e8;
    do {
      puVar10 = *ppuVar21;
      uVar18 = *puVar10;
      if ((uVar18 & 0x4200) == 0x4200) {
        iVar31 = iVar31 + 1;
        uVar5 = puVar10[3];
        uVar7 = puVar10[4];
        iVar11 = (int)*(short *)((int)puVar10 + 0x4a);
        *piVar27 = (int)puVar10[2] >> 0xc;
        puVar14[-2] = (int)uVar5 >> 0xc;
        puVar14[-1] = (int)uVar7 >> 0xc;
        *puVar14 = uVar18;
        puVar14 = puVar14 + 4;
        piVar27 = piVar27 + 4;
        *piVar26 = iVar11 * 3;
        piVar26[1] = iVar11 * iVar11;
        piVar26 = piVar26 + 2;
      }
      iVar29 = iVar29 + 1;
      ppuVar21 = ppuVar21 + 1;
    } while (iVar29 < 0x40);
    uVar18 = 0;
    uVar5 = ~local_30;
    puVar14 = (uint *)(iGp0000050c + 200);
    puVar22 = (undefined2 *)(iGp0000050c + 0xd2);
    do {
      if ((uVar5 & 1 << (uVar18 & 0x1f)) == 0) {
        iVar11 = *(int *)(puVar22 + 0x17);
        iVar15 = *(int *)(puVar22 + 0x19);
        iVar19 = *(int *)(puVar22 + 0x1b);
        iVar29 = iVar11;
        if (iVar11 < 0) {
          iVar29 = -iVar11;
        }
        iVar25 = iVar15;
        if (iVar15 < 0) {
          iVar25 = -iVar15;
        }
        iVar28 = iVar19;
        if (iVar19 < 0) {
          iVar28 = -iVar19;
        }
        iVar29 = iVar29 + iVar25 + iVar28 >> 0xd;
        piVar27 = (int *)&DAT_1f800000;
        piVar26 = local_290;
        iVar25 = 0;
        iVar15 = *(int *)(puVar22 + 0xb) + iVar15 >> 0xc;
        uVar7 = *(uint *)(puVar22 + 0x31);
        iVar28 = *(int *)(puVar22 + 9) + iVar11 >> 0xc;
        iVar11 = *(int *)(puVar22 + 0xd) + iVar19 >> 0xc;
        if (0 < iVar31) {
          piVar24 = (int *)&DAT_1f800008;
          do {
            uVar23 = piVar24[1];
            if ((uVar23 & ~(uVar7 & 0x1c0) & 0x1c0) != 0) {
              iVar20 = *piVar27 - iVar28;
              iVar16 = *piVar24 - iVar11;
              iVar19 = iVar20;
              if (iVar20 < 0) {
                iVar19 = -iVar20;
              }
              iVar8 = iVar16;
              if (iVar16 < 0) {
                iVar8 = -iVar16;
              }
              iVar12 = piVar24[-1] - iVar15;
              iVar4 = iVar12;
              if (iVar12 < 0) {
                iVar4 = -iVar12;
              }
              if (iVar19 + iVar4 + iVar8 <= *piVar26 + iVar29) {
                local_2c = iVar12 * iVar12;
                if (iVar20 * iVar20 + iVar12 * iVar12 + iVar16 * iVar16 <=
                    piVar26[1] + (iVar29 * iVar29) / 9) {
                  puVar10 = ppuGp000002e8[uVar23 & 0x3f];
                  if ((uVar23 & 0x1800) == 0) {
                    puVar10[0x15] = puVar10[0x15] | (uint)(ushort)puVar22[8];
                    puVar10[0x14] = *(uint *)(puVar22 + 0x31);
                    uVar6 = *(undefined4 *)(puVar22 + 0x17);
                    uVar9 = *(undefined4 *)(puVar22 + 0x19);
                    uVar13 = *(undefined4 *)(puVar22 + 0x1b);
                    *(int *)(puVar22 + 9) = iVar28 << 0xc;
                    *(int *)(puVar22 + 0xb) = iVar15 << 0xc;
                    *(int *)(puVar22 + 0xd) = iVar11 << 0xc;
                    *(undefined4 *)(puVar22 + 0x17) = 0;
                    *(undefined4 *)(puVar22 + 0x19) = 0;
                    *(undefined4 *)(puVar22 + 0x1b) = 0;
                    *(undefined4 *)(puVar22 + 0x41) = uVar6;
                    *(undefined4 *)(puVar22 + 0x43) = uVar9;
                    *(undefined4 *)(puVar22 + 0x45) = uVar13;
                    *puVar14 = *puVar14 | 2;
                    puVar22[7] = 0;
                    *(undefined *)(puVar22 + -3) = 2;
                    puVar22[-1] = 0;
                    *puVar22 = 0;
                  }
                  else {
                    local_90[iVar30 * 2] = puVar14;
                    local_90[iVar30 * 2 + 1] = puVar10;
                    if (iVar30 < 8) {
                      iVar30 = iVar30 + 1;
                    }
                  }
                }
              }
            }
            iVar25 = iVar25 + 1;
            piVar24 = piVar24 + 4;
            piVar27 = piVar27 + 4;
            piVar26 = piVar26 + 2;
          } while (iVar25 < iVar31);
        }
      }
      uVar18 = uVar18 + 1;
      puVar22 = puVar22 + 0x52;
      puVar14 = puVar14 + 0x29;
    } while ((int)uVar18 < 0x20);
    iVar29 = 0;
    if (0 < iVar30) {
      iVar31 = 0;
      do {
        puVar10 = *(uint **)((int)local_90 + iVar31 + 4);
        puVar14 = *(uint **)((int)local_90 + iVar31);
        if (((*puVar10 & 0x1020) == 0x1020) && ((~*(byte *)((int)puVar10 + 5) & 2) != 0)) {
          iVar31 = resident_model_raycast_8009b4ec(puVar14 + 7,puVar14 + 0xe,puVar10,&local_50,0x1f800000);
        }
        else {
          local_50 = puVar14[7];
          local_4c = puVar14[8];
          iVar31 = 0;
          local_48 = puVar14[9];
        }
        if (iVar31 < 0x7fffffff) {
          puVar10[0x15] = puVar10[0x15] | (uint)*(ushort *)((int)puVar14 + 0x1a);
          puVar10[0x14] = puVar14[0x1b];
          puVar14[7] = local_50;
          puVar14[8] = local_4c;
          puVar14[0x23] = puVar14[0xe];
          puVar14[0x24] = puVar14[0xf];
          puVar14[0x25] = puVar14[0x10];
          puVar14[0xe] = 0;
          puVar14[0xf] = 0;
          puVar14[0x10] = 0;
          *(undefined2 *)(puVar14 + 6) = 0;
          *(undefined2 *)(puVar14 + 2) = 0;
          *(undefined2 *)((int)puVar14 + 10) = 0;
          *puVar14 = *puVar14 | 2;
          *(undefined *)(puVar14 + 1) = 2;
          puVar14[9] = local_48;
        }
        iVar29 = iVar29 + 1;
        iVar31 = iVar29 * 8;
      } while (iVar29 < iVar30);
    }
    iVar30 = iGp000002e0;
    uVar18 = 0;
    puVar10 = (uint *)(iGp000002e0 + 0x2a0);
    puVar14 = (uint *)(iGp0000050c + 200);
    puVar22 = (undefined2 *)(iGp0000050c + 0xd2);
    iVar29 = iGp0000050c + 0xe4;
    iVar31 = *(int *)(iGp000002e0 + 0x248);
    do {
      if ((~local_30 & 1 << (uVar18 & 0x1f)) == 0) {
        uVar7 = *(int *)(puVar22 + 0x17) + *(int *)(puVar22 + 9);
        local_4c = *(int *)(puVar22 + 0x19) + *(int *)(puVar22 + 0xb);
        uVar5 = *puVar10;
        local_48 = *(int *)(puVar22 + 0x1b) + *(int *)(puVar22 + 0xd);
        uVar6 = 0;
        local_50 = uVar7;
        if ((int)uVar7 < (int)uVar5) {
          uVar6 = 4;
          local_50 = uVar5;
        }
        uVar5 = (uint)((int)uVar7 < (int)uVar5);
        if ((int)*(uint *)(iVar30 + 0x2a4) < (int)local_50) {
          uVar5 = 2;
          uVar6 = 4;
          local_50 = *(uint *)(iVar30 + 0x2a4);
        }
        if ((int)local_4c < *(int *)(iVar30 + 0x2a8)) {
          uVar5 = 3;
          uVar6 = 3;
          local_4c = *(int *)(iVar30 + 0x2a8);
        }
        if (*(int *)(iVar30 + 0x2ac) < (int)local_4c) {
          uVar5 = 4;
          uVar6 = 1;
          local_4c = *(int *)(iVar30 + 0x2ac);
        }
        if ((int)local_48 < *(int *)(iVar30 + 0x2b0)) {
          uVar5 = 5;
          uVar6 = 4;
          local_48 = *(int *)(iVar30 + 0x2b0);
        }
        if (*(int *)(iVar30 + 0x2b4) < (int)local_48) {
          uVar5 = 6;
          uVar6 = 4;
          local_48 = *(int *)(iVar30 + 0x2b4);
        }
        iVar11 = uVar5 * 8;
        if (uVar5 == 0) {
          uVar17 = (*(int *)(puVar22 + 9) >> 0x17) + 0x80;
          uVar5 = (*(int *)(puVar22 + 0xd) >> 0x17) + 0x80;
          uVar23 = ((int)local_50 >> 0x17) + 0x80;
          uVar7 = ((int)local_48 >> 0x17) + 0x80;
          if ((int)uVar17 < 0) {
            uVar17 = uVar17 & 7;
          }
          if ((int)uVar5 < 0) {
            uVar5 = uVar5 & 7;
          }
          if ((int)uVar23 < 0) {
            uVar23 = uVar23 & 7;
          }
          if ((int)uVar7 < 0) {
            uVar7 = uVar7 & 7;
          }
          if (0xff < (int)uVar17) {
            uVar17 = (uVar17 & 7) + 0xf8;
          }
          if (0xff < (int)uVar5) {
            uVar5 = (uVar5 & 7) + 0xf8;
          }
          if (0xff < (int)uVar23) {
            uVar23 = (uVar23 & 7) + 0xf8;
          }
          if (0xff < (int)uVar7) {
            uVar7 = (uVar7 & 7) + 0xf8;
          }
          iVar11 = uVar17 + uVar5 * 0x100;
          if (iVar11 == uVar23 + uVar7 * 0x100) {
            uVar2 = *(ushort *)(iVar11 * 2 + iVar31);
            if ((uVar2 & 0x1ff) != 0) {
              iVar11 = (int)*(short *)(*(int *)((uVar2 & 0x1ff) * 4 + *(int *)(iVar30 + 0x24c)) +
                                      0x16);
              if ((iVar11 <= *(int *)(puVar22 + 0xb) >> 0xc) || (iVar11 <= (int)local_4c >> 0xc)) {
                iVar11 = resident_ray_cell_8009a5d0(iVar29,&local_50,&local_40,0x1f800000);
                goto LAB_8006a88c;
              }
            }
          }
          else {
            iVar11 = resident_terrain_raycast_8009a800(iVar29,&local_50,&local_40,0x1f800000);
LAB_8006a88c:
            puVar3 = _DAT_800bd0c0;
            if (iVar11 < 0x7fffffff) {
              *puVar14 = *puVar14 | 4;
              puVar22[7] = 0;
              *(undefined4 *)(puVar22 + 9) = local_40;
              *(undefined4 *)(puVar22 + 0xb) = local_3c;
              uVar6 = *(undefined4 *)(puVar22 + 0x19);
              *(undefined4 *)(puVar22 + 0x41) = *(undefined4 *)(puVar22 + 0x17);
              *(undefined4 *)(puVar22 + 0x45) = *(undefined4 *)(puVar22 + 0x1b);
              *(undefined4 *)(puVar22 + 0x17) = 0;
              *(undefined4 *)(puVar22 + 0x19) = 0;
              *(undefined4 *)(puVar22 + 0x1b) = 0;
              *(undefined4 *)(puVar22 + 0x43) = uVar6;
              *(undefined4 *)(puVar22 + 0xd) = local_38;
              puVar22[3] = *puVar3;
              puVar22[4] = puVar3[1];
              uVar6 = _DAT_800bd0c4;
              uVar1 = puVar3[2];
              puVar22[-1] = 0;
              *puVar22 = 0;
              *(undefined4 *)(puVar22 + 1) = uVar6;
              *(undefined *)(puVar22 + -3) = 2;
              puVar22[5] = uVar1;
            }
          }
        }
        else {
          *puVar14 = *puVar14 | 4;
          puVar22[7] = 0;
          *(uint *)(puVar22 + 9) = local_50;
          *(uint *)(puVar22 + 0xb) = local_4c;
          *(uint *)(puVar22 + 0xd) = local_48;
          puVar22[3] = *(undefined2 *)(iVar11 + -0x7ffdba38);
          puVar22[4] = *(undefined2 *)(iVar11 + -0x7ffdba36);
          uVar1 = *(undefined2 *)(iVar11 + -0x7ffdba34);
          uVar9 = *(undefined4 *)(puVar22 + 0x17);
          uVar13 = *(undefined4 *)(puVar22 + 0x19);
          _DAT_800bd0c4 = uVar6;
          *(undefined4 *)(puVar22 + 1) = uVar6;
          *(undefined4 *)(puVar22 + 0x45) = *(undefined4 *)(puVar22 + 0x1b);
          *(undefined4 *)(puVar22 + 0x17) = 0;
          *(undefined4 *)(puVar22 + 0x19) = 0;
          *(undefined4 *)(puVar22 + 0x1b) = 0;
          puVar22[-1] = 0;
          *puVar22 = 0;
          *(undefined4 *)(puVar22 + 0x41) = uVar9;
          *(undefined4 *)(puVar22 + 0x43) = uVar13;
          *(undefined *)(puVar22 + -3) = 2;
          puVar22[5] = uVar1;
        }
      }
      uVar18 = uVar18 + 1;
      puVar22 = puVar22 + 0x52;
      iVar29 = iVar29 + 0xa4;
      puVar14 = puVar14 + 0x29;
    } while ((int)uVar18 < 0x20);
  }
  return;
}



/* 8006a978 */
/* upstream candidate. loop / invokes trap */


void resident_blast_damage_8006a978(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar7 = 0;
  iVar10 = *(int *)(param_1 + 0x1c);
  iVar9 = *(int *)(param_1 + 0x20);
  uVar1 = *(uint *)(param_1 + 0x6c);
  iVar8 = *(int *)(param_1 + 0x24);
  do {
    puVar5 = *(uint **)(iVar7 * 4 + iGp000002e8);
    uVar6 = *puVar5;
    if (((uVar6 & 0x4200) == 0x4200) && ((uVar6 & uVar1 & 0x1c0) == 0)) {
      iVar2 = (int)(puVar5[2] - iVar10) >> 0xc;
      iVar3 = (int)(puVar5[3] - iVar9) >> 0xc;
      iVar4 = (int)(puVar5[4] - iVar8) >> 0xc;
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if ((iVar2 + iVar3 + iVar4 + (int)*(short *)((int)puVar5 + 0x4a) <= param_2 * 3) &&
         (iVar2 = resident_distance_80083dfc(puVar5 + 2,param_1 + 0x1c), iVar2 <= param_2)) {
        iVar3 = *(int *)(param_1 + 0xa0);
        if (iVar3 == 0) {
          trap(0x1c00);
        }
        if ((iVar3 == -1) && (iVar2 == -0x80000000)) {
          trap(0x1800);
        }
        resident_damage_queue_add_80068454(*(undefined4 *)(param_1 + 0x6c),uVar6,*(undefined2 *)(param_1 + 0x1a),
                     iVar2 / iVar3);
      }
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x40);
  return;
}



/* 8006aafc */
/* upstream candidate. invokes trap */


void resident_direct_damage_8006aafc(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  
  if ((((*param_1 & 1) == 0) &&
      (uVar2 = **(uint **)((param_1[0x1c] & 0x3f) * 4 + iGp000002e8), (uVar2 & 0x4200) == 0x4200))
     && ((uVar2 & param_1[0x1b] & 0x1c0) == 0)) {
    uVar1 = param_1[0x28];
    if (uVar1 == 0) {
      trap(0x1c00);
    }
    if ((uVar1 == 0xffffffff) && (param_1[0x27] == 0x80000000)) {
      trap(0x1800);
    }
    resident_damage_queue_add_80068454(param_1[0x1b],uVar2,*(undefined2 *)((int)param_1 + 0x1a),
                 (int)param_1[0x27] / (int)uVar1);
  }
  return;
}



/* 8006abb8 */
/* upstream candidate. loop */


void resident_weapons_move_8006abb8(void)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  
  uVar1 = *(uint *)(iGp0000050c + 0x1548);
  uVar3 = 0;
  if (uVar1 != 0) {
    piVar2 = (int *)(iGp0000050c + 0xec);
    do {
      if ((~uVar1 & 1 << (uVar3 & 0x1f)) == 0) {
        piVar2[-2] = piVar2[-2] + piVar2[5];
        piVar2[-1] = piVar2[-1] + piVar2[6];
        *piVar2 = *piVar2 + piVar2[7];
      }
      uVar3 = uVar3 + 1;
      piVar2 = piVar2 + 0x29;
    } while ((int)uVar3 < 0x20);
  }
  return;
}



/* 8006ac34 */
/* upstream candidate. loop */


void resident_weapons_expire_8006ac34(void)

{
  short sVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint *puVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  uint uVar11;
  uint uVar12;
  
  uVar12 = puGp0000050c[0x552];
  uVar7 = 0;
  if (uVar12 != 0) {
    puVar6 = puGp0000050c + 0x32;
    puVar5 = puGp0000050c + 0x4d;
    puVar9 = puGp0000050c + 0x39;
    puVar8 = puGp0000050c + 0x40;
    puVar10 = puGp0000050c + 0x3d;
    do {
      uVar11 = 1 << (uVar7 & 0x1f);
      if ((~uVar12 & uVar11) == 0) {
        uVar4 = *puVar6;
        if ((uVar4 & 0x2000) != 0) {
          uVar4 = uVar4 & 0xffffdfff;
          *(short *)(puVar5 + -0xf) = *(short *)(puVar5 + -0xf) + *(short *)(puVar5 + -4);
        }
        if ((uVar4 & 0x1000) != 0) {
          resident_attitude_integrate_80030f64(puVar10,puVar6 + 0x16);
          uVar4 = uVar4 & 0xffffefff;
        }
        if ((uVar4 & 0x4000) != 0) {
          resident_rotate_by_angles_80030ef8(puVar6 + 0x12,puVar10,puVar8);
          uVar4 = uVar4 & 0xffffbfff;
        }
        if ((uVar4 & 0x40) != 0) {
          resident_puff_spawn_recorded_800829bc(puVar9,puVar8,0);
        }
        if ((uVar4 & 0x80) != 0) {
          resident_puff_spawn_recorded_800829bc(puVar9,puVar8,1);
        }
        *puVar6 = uVar4;
        sVar1 = *(short *)(puVar5 + -0x15);
        *(ushort *)(puVar5 + -0x15) = sVar1 - 1U;
        if ((int)((uint)(ushort)(sVar1 - 1U) << 0x10) < 0) {
          if ((*puVar6 & 0x10) != 0) {
            resident_blast_damage_8006a978(puVar6,puVar5[0xc]);
          }
          if ((*puVar6 & 0x20) != 0) {
            resident_direct_damage_8006aafc(puVar6);
          }
          if ((*puVar5 & 0x2000) != 0) {
            resident_entry_8007e968(uVar7);
          }
          *(char *)((int)puGp0000050c + (*puVar5 & 0x3f) + 0x48) =
               *(char *)((int)puGp0000050c + (*puVar5 & 0x3f) + 0x48) + -1;
          uVar4 = puVar5[1];
          uVar12 = uVar12 & ~uVar11;
          if (uVar4 != 0xffffffff) {
            cVar2 = *(char *)((int)puGp0000050c + (uVar4 & 0x3f) + 0x88) + -1;
            *(char *)((int)puGp0000050c + (uVar4 & 0x3f) + 0x88) = cVar2;
            if (cVar2 == '\0') {
              if ((uVar4 & 0x20) == 0) {
                *puGp0000050c = *puGp0000050c & ~(1 << (uVar4 & 0x1f));
              }
              else {
                puGp0000050c[1] = puGp0000050c[1] & ~(1 << (uVar4 & 0x1f));
              }
              if ((~*puVar6 & 2) != 0) {
                iVar3 = *(int *)((uVar4 & 0x3f) * 4 + iGp000002e8);
                if ((*(uint *)(iVar3 + 0x54) & 0x7fc0) == 0) {
                  *(uint *)(iVar3 + 0x54) = *(uint *)(iVar3 + 0x54) | 0x8000;
                  *(uint *)(iVar3 + 0x50) = *puVar5;
                }
              }
            }
          }
        }
        else if ((*puVar5 & 0x2000) != 0) {
          resident_entry_8007e930(uVar7,(int)*(short *)(puVar5 + -0xe),puVar9);
        }
      }
      uVar7 = uVar7 + 1;
      puVar5 = puVar5 + 0x29;
      puVar9 = puVar9 + 0x29;
      puVar8 = puVar8 + 0x29;
      puVar10 = puVar10 + 0x29;
      puVar6 = puVar6 + 0x29;
    } while ((int)uVar7 < 0x20);
    puGp0000050c[0x552] = uVar12;
  }
  return;
}



/* 8006ac38 */
/* unresolved. loop */


void resident_entry_8006ac38(int param_1)

{
  short sVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  
  uVar11 = *(uint *)(param_1 + 0x1548);
  uVar7 = 0;
  if (uVar11 != 0) {
    puVar6 = (uint *)(param_1 + 200);
    puVar5 = (uint *)(param_1 + 0x134);
    iVar9 = param_1 + 0xe4;
    iVar8 = param_1 + 0x100;
    param_1 = param_1 + 0xf4;
    do {
      uVar10 = 1 << (uVar7 & 0x1f);
      if ((~uVar11 & uVar10) == 0) {
        uVar4 = *puVar6;
        if ((uVar4 & 0x2000) != 0) {
          uVar4 = uVar4 & 0xffffdfff;
          *(short *)(puVar5 + -0xf) = *(short *)(puVar5 + -0xf) + *(short *)(puVar5 + -4);
        }
        if ((uVar4 & 0x1000) != 0) {
          resident_attitude_integrate_80030f64(param_1,puVar6 + 0x16);
          uVar4 = uVar4 & 0xffffefff;
        }
        if ((uVar4 & 0x4000) != 0) {
          resident_rotate_by_angles_80030ef8(puVar6 + 0x12,param_1,iVar8);
          uVar4 = uVar4 & 0xffffbfff;
        }
        if ((uVar4 & 0x40) != 0) {
          resident_puff_spawn_recorded_800829bc(iVar9,iVar8,0);
        }
        if ((uVar4 & 0x80) != 0) {
          resident_puff_spawn_recorded_800829bc(iVar9,iVar8,1);
        }
        *puVar6 = uVar4;
        sVar1 = *(short *)(puVar5 + -0x15);
        *(ushort *)(puVar5 + -0x15) = sVar1 - 1U;
        if ((int)((uint)(ushort)(sVar1 - 1U) << 0x10) < 0) {
          if ((*puVar6 & 0x10) != 0) {
            resident_blast_damage_8006a978(puVar6,puVar5[0xc]);
          }
          if ((*puVar6 & 0x20) != 0) {
            resident_direct_damage_8006aafc(puVar6);
          }
          if ((*puVar5 & 0x2000) != 0) {
            resident_entry_8007e968(uVar7);
          }
          *(char *)((int)puGp0000050c + (*puVar5 & 0x3f) + 0x48) =
               *(char *)((int)puGp0000050c + (*puVar5 & 0x3f) + 0x48) + -1;
          uVar4 = puVar5[1];
          uVar11 = uVar11 & ~uVar10;
          if (uVar4 != 0xffffffff) {
            cVar2 = *(char *)((int)puGp0000050c + (uVar4 & 0x3f) + 0x88) + -1;
            *(char *)((int)puGp0000050c + (uVar4 & 0x3f) + 0x88) = cVar2;
            if (cVar2 == '\0') {
              if ((uVar4 & 0x20) == 0) {
                *puGp0000050c = *puGp0000050c & ~(1 << (uVar4 & 0x1f));
              }
              else {
                puGp0000050c[1] = puGp0000050c[1] & ~(1 << (uVar4 & 0x1f));
              }
              if ((~*puVar6 & 2) != 0) {
                iVar3 = *(int *)((uVar4 & 0x3f) * 4 + iGp000002e8);
                if ((*(uint *)(iVar3 + 0x54) & 0x7fc0) == 0) {
                  *(uint *)(iVar3 + 0x54) = *(uint *)(iVar3 + 0x54) | 0x8000;
                  *(uint *)(iVar3 + 0x50) = *puVar5;
                }
              }
            }
          }
        }
        else if ((*puVar5 & 0x2000) != 0) {
          resident_entry_8007e930(uVar7,(int)*(short *)(puVar5 + -0xe),iVar9);
        }
      }
      uVar7 = uVar7 + 1;
      puVar5 = puVar5 + 0x29;
      iVar9 = iVar9 + 0xa4;
      iVar8 = iVar8 + 0xa4;
      param_1 = param_1 + 0xa4;
      puVar6 = puVar6 + 0x29;
    } while ((int)uVar7 < 0x20);
    puGp0000050c[0x552] = uVar11;
  }
  return;
}



/* 8006af20 */
/* upstream candidate. Purpose unresolved */


void resident_weapons_update_8006af20(void)

{
  resident_weapons_collide_8006a11c();
  resident_weapons_move_8006abb8();
  resident_weapons_behave_80069fc8();
  resident_weapons_expire_8006ac34();
  return;
}



/* 8006af58 */
/* upstream candidate. loop / visible returns 0, 1 */


undefined4 resident_weapon_queue_request_8006af58(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  short *psVar5;
  uint uVar6;
  int iVar7;
  
  puVar4 = (uint *)(iGp0000050c + 0x33d0);
  if (7 < *(int *)(iGp0000050c + 0x154c)) {
    return 0;
  }
  uVar2 = *(uint *)(iGp0000050c + 0x33d0);
  iVar7 = 0;
  if (uVar2 == 0xffffffff) {
    iVar3 = 0x20;
    do {
      iVar7 = iVar3;
      puVar4 = puVar4 + 1;
      if (0x7f < iVar7) {
        return 0;
      }
      uVar2 = *puVar4;
      iVar3 = iVar7 + 0x20;
    } while (uVar2 == 0xffffffff);
  }
  uVar6 = 0;
  if ((uVar2 & 1) != 0) {
    uVar1 = 1;
    do {
      uVar6 = uVar1;
      uVar1 = uVar6 + 1;
    } while ((uVar2 & 1 << (uVar6 & 0x1f)) != 0);
  }
  *puVar4 = *puVar4 | 1 << (uVar6 & 0x1f);
  iVar3 = *(int *)(iGp0000050c + 0x154c);
  *(int *)(iGp0000050c + 0x154c) = iVar3 + 1;
  psVar5 = (short *)(iGp0000050c + iVar3 * 0x10 + 0x1550);
  *psVar5 = (short)uVar6 + (short)iVar7;
  psVar5[1] = 0;
  *(undefined4 *)(psVar5 + 2) = param_1;
  *(undefined4 *)(psVar5 + 4) = param_2;
  *(undefined4 *)(psVar5 + 6) = param_3;
  return 1;
}



/* 8006af80 */
/* unresolved. loop / visible returns 0, 1 */


undefined4 resident_entry_8006af80(uint *param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  int in_v1;
  uint uVar2;
  int iVar3;
  short *psVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_t1;
  undefined4 in_t2;
  
  uVar2 = *(uint *)(in_v1 + 0x33d0);
  iVar6 = 0;
  if (uVar2 == 0xffffffff) {
    iVar3 = 0x20;
    do {
      iVar6 = iVar3;
      param_1 = param_1 + 1;
      if (0x7f < iVar6) {
        return 0;
      }
      uVar2 = *param_1;
      iVar3 = iVar6 + 0x20;
    } while (uVar2 == 0xffffffff);
  }
  uVar5 = 0;
  if ((uVar2 & 1) != 0) {
    uVar1 = 1;
    do {
      uVar5 = uVar1;
      uVar1 = uVar5 + 1;
    } while ((uVar2 & 1 << (uVar5 & 0x1f)) != 0);
  }
  *param_1 = *param_1 | 1 << (uVar5 & 0x1f);
  iVar3 = *(int *)(iGp0000050c + 0x154c);
  *(int *)(iGp0000050c + 0x154c) = iVar3 + 1;
  psVar4 = (short *)(iGp0000050c + iVar3 * 0x10 + 0x1550);
  *psVar4 = (short)uVar5 + (short)iVar6;
  psVar4[1] = 0;
  *(undefined4 *)(psVar4 + 2) = in_t1;
  *(undefined4 *)(psVar4 + 4) = in_t2;
  *(undefined4 *)(psVar4 + 6) = param_3;
  return 1;
}



/* 8006b034 */
/* upstream candidate. loop / visible returns 0, 1 */


undefined4 resident_bullet_request_8006b034(undefined4 param_1,undefined4 param_2,undefined4 param_3,short param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  short *psVar5;
  uint uVar6;
  int iVar7;
  
  puVar4 = (uint *)(iGp0000050c + 0x33d0);
  if (7 < *(int *)(iGp0000050c + 0x154c)) {
    return 0;
  }
  uVar2 = *(uint *)(iGp0000050c + 0x33d0);
  iVar7 = 0;
  if (uVar2 == 0xffffffff) {
    iVar3 = 0x20;
    do {
      iVar7 = iVar3;
      puVar4 = puVar4 + 1;
      if (0x7f < iVar7) {
        return 0;
      }
      uVar2 = *puVar4;
      iVar3 = iVar7 + 0x20;
    } while (uVar2 == 0xffffffff);
  }
  uVar6 = 0;
  if ((uVar2 & 1) != 0) {
    uVar1 = 1;
    do {
      uVar6 = uVar1;
      uVar1 = uVar6 + 1;
    } while ((uVar2 & 1 << (uVar6 & 0x1f)) != 0);
  }
  *puVar4 = *puVar4 | 1 << (uVar6 & 0x1f);
  iVar3 = *(int *)(iGp0000050c + 0x154c);
  *(int *)(iGp0000050c + 0x154c) = iVar3 + 1;
  psVar5 = (short *)(iGp0000050c + iVar3 * 0x10 + 0x1550);
  *psVar5 = (short)uVar6 + (short)iVar7;
  psVar5[1] = param_4;
  *(undefined4 *)(psVar5 + 2) = param_1;
  *(undefined4 *)(psVar5 + 4) = param_2;
  *(undefined4 *)(psVar5 + 6) = param_3;
  return 1;
}



/* 8006b110 */
/* upstream candidate. switch dispatch / loop / invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, rand */


void resident_bullets_spawn_8006b110(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int *piVar9;
  short *psVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  undefined *puVar14;
  undefined auStack_a0 [120];
  
  puVar14 = auStack_a0;
  iVar12 = 0;
  psVar11 = (short *)(iGp0000050c + 0x1550);
  if (0 < *(int *)(iGp0000050c + 0x154c)) {
    iVar13 = 0x4000;
    psVar10 = (short *)(iGp0000050c + 0x1552);
    iVar4 = iGp0000050c;
    do {
      piVar9 = *(int **)(psVar10 + 3);
      puVar7 = (uint *)(iVar4 + *psVar11 * 0x3c + 0x15d0);
      puVar7[0xe] = *(uint *)(psVar10 + 1);
      uVar2 = *(undefined2 *)((int)piVar9 + 0x12);
      uVar1 = *(undefined2 *)(piVar9 + 5);
      *(undefined2 *)(puVar14 + 0x50) = *(undefined2 *)(piVar9 + 4);
      *(undefined2 *)(puVar14 + 0x52) = uVar2;
      *(undefined2 *)(puVar14 + 0x54) = uVar1;
      resident_rot_matrix_yxz_80030778(puVar14 + 0x50,(MATRIX *)(puVar14 + 0x30));
      gte_SetRotMatrix((MATRIX *)(puVar14 + 0x30));
      switch(*psVar10) {
      case 0:
        *puVar7 = 0x20410;
        puVar7[1] = 0x25;
        uVar2 = 0x1580;
        goto LAB_8006b2c8;
      case 1:
        *puVar7 = 0x20820;
        puVar7[1] = 0x18;
        *(undefined2 *)(puVar14 + 0x54) = 0x19c0;
        uVar2 = 0x990;
        break;
      case 2:
        *puVar7 = 0x41040;
        puVar7[1] = 0x3e;
        *(undefined2 *)(puVar14 + 0x54) = 0x1020;
        uVar2 = 0x4c0;
        break;
      case 3:
        *puVar7 = 0x82080;
        puVar7[1] = 0x23;
        uVar2 = 0x1120;
        goto LAB_8006b294;
      case 4:
        *puVar7 = 0x94103;
        puVar7[1] = 0x10;
        uVar2 = 0x35c0;
LAB_8006b294:
        *(undefined2 *)(puVar14 + 0x50) = 0;
        *(undefined2 *)(puVar14 + 0x52) = 0;
        *(undefined2 *)(puVar14 + 0x54) = uVar2;
        *(undefined2 *)(puVar14 + 0x58) = 0;
        *(undefined2 *)(puVar14 + 0x5a) = 0;
        *(undefined2 *)(puVar14 + 0x5c) = 0;
        goto switchD_8006b1f4_caseD_6;
      case 5:
        *puVar7 = 0x98202;
        puVar7[1] = 0x10;
        uVar2 = 0x2b00;
LAB_8006b2c8:
        *(undefined2 *)(puVar14 + 0x54) = uVar2;
        uVar2 = 0x800;
        break;
      default:
        goto switchD_8006b1f4_caseD_6;
      }
      *(undefined2 *)(puVar14 + 0x50) = 0;
      *(undefined2 *)(puVar14 + 0x52) = 0;
      *(undefined2 *)(puVar14 + 0x58) = 0;
      *(undefined2 *)(puVar14 + 0x5a) = 0;
      *(undefined2 *)(puVar14 + 0x5c) = uVar2;
switchD_8006b1f4_caseD_6:
      gte_ldv0((SVECTOR *)(puVar14 + 0x50));
      gte_rtv0();
      gte_stlvnl((VECTOR *)(puVar14 + 0x10));
      gte_ldv0((SVECTOR *)(puVar14 + 0x58));
      gte_rtv0();
      gte_stlvnl((VECTOR *)(puVar14 + 0x20));
      iVar4 = 0;
      iVar6 = 0;
      iVar8 = 0;
      if ((~*puVar7 & 0x10000) != 0) {
        iVar4 = rand();
        iVar8 = iVar13 - iVar4 >> 1;
        iVar4 = rand();
        iVar6 = iVar13 - iVar4 >> 1;
        iVar4 = rand();
        iVar4 = iVar13 - iVar4 >> 1;
      }
      if ((~*puVar7 & 2) != 0) {
        iVar6 = iVar6 + -0x3332;
      }
      puVar7[10] = *(int *)(puVar14 + 0x10) * 0x80 + **(int **)(psVar10 + 5) + iVar8;
      puVar7[0xb] = *(int *)(puVar14 + 0x14) * 0x80 + *(int *)(*(int *)(psVar10 + 5) + 4) + iVar6;
      uVar3 = *(int *)(puVar14 + 0x18) * 0x80 + *(int *)(*(int *)(psVar10 + 5) + 8) + iVar4;
      puVar7[0xc] = uVar3;
      iVar6 = piVar9[1];
      uVar5 = *piVar9 - puVar7[10];
      iVar4 = piVar9[2];
      puVar7[2] = uVar5;
      uVar3 = iVar4 - uVar3;
      puVar7[3] = iVar6 - puVar7[0xb];
      puVar7[4] = uVar3;
      puVar7[6] = uVar5 + *(int *)(puVar14 + 0x20) * 0x100;
      puVar7[7] = (iVar6 - puVar7[0xb]) + *(int *)(puVar14 + 0x24) * 0x100;
      puVar7[8] = uVar3 + *(int *)(puVar14 + 0x28) * 0x100;
      if ((puVar7[0xe] & 0x2000) != 0) {
        *(uint *)(puVar14 + 0x60) = uVar5;
        *(uint *)(puVar14 + 100) = puVar7[3];
        *(uint *)(puVar14 + 0x68) = puVar7[4];
        *(undefined2 *)(puVar14 + 0x70) = *(undefined2 *)(piVar9 + 4);
        *(undefined2 *)(puVar14 + 0x72) = *(undefined2 *)((int)piVar9 + 0x12);
        *(undefined2 *)(puVar14 + 0x74) = *(undefined2 *)(piVar9 + 5);
        resident_entry_8007e8c4((int)*psVar11,puVar14 + 0x60,puVar7 + 10,(int)*psVar10);
      }
      iVar12 = iVar12 + 1;
      iVar4 = *(int *)((int)register0x00000070 + 0x50c);
      psVar10 = psVar10 + 8;
      psVar11 = psVar11 + 8;
    } while (iVar12 < *(int *)(iVar4 + 0x154c));
  }
  *(undefined4 *)(*(int *)((int)register0x00000070 + 0x50c) + 0x154c) = 0;
  return;
}



/* 8006b114 */
/* unresolved. switch dispatch / loop / invokes gte_SetRotMatrix, gte_ldv0, gte_rtv0, gte_stlvnl, rand */


void resident_entry_8006b114(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int *piVar9;
  short *psVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  undefined *puVar14;
  undefined auStack_a0 [120];
  
  puVar14 = auStack_a0;
  iVar12 = 0;
  psVar11 = (short *)(param_3 + 0x1550);
  if (0 < *(int *)(param_3 + 0x154c)) {
    iVar13 = 0x4000;
    psVar10 = (short *)(param_3 + 0x1552);
    do {
      piVar9 = *(int **)(psVar10 + 3);
      puVar7 = (uint *)(param_3 + *psVar11 * 0x3c + 0x15d0);
      puVar7[0xe] = *(uint *)(psVar10 + 1);
      uVar2 = *(undefined2 *)((int)piVar9 + 0x12);
      uVar1 = *(undefined2 *)(piVar9 + 5);
      *(undefined2 *)(puVar14 + 0x50) = *(undefined2 *)(piVar9 + 4);
      *(undefined2 *)(puVar14 + 0x52) = uVar2;
      *(undefined2 *)(puVar14 + 0x54) = uVar1;
      resident_rot_matrix_yxz_80030778(puVar14 + 0x50,(MATRIX *)(puVar14 + 0x30));
      gte_SetRotMatrix((MATRIX *)(puVar14 + 0x30));
      switch(*psVar10) {
      case 0:
        *puVar7 = 0x20410;
        puVar7[1] = 0x25;
        uVar2 = 0x1580;
        goto LAB_8006b2c8;
      case 1:
        *puVar7 = 0x20820;
        puVar7[1] = 0x18;
        *(undefined2 *)(puVar14 + 0x54) = 0x19c0;
        uVar2 = 0x990;
        break;
      case 2:
        *puVar7 = 0x41040;
        puVar7[1] = 0x3e;
        *(undefined2 *)(puVar14 + 0x54) = 0x1020;
        uVar2 = 0x4c0;
        break;
      case 3:
        *puVar7 = 0x82080;
        puVar7[1] = 0x23;
        uVar2 = 0x1120;
        goto LAB_8006b294;
      case 4:
        *puVar7 = 0x94103;
        puVar7[1] = 0x10;
        uVar2 = 0x35c0;
LAB_8006b294:
        *(undefined2 *)(puVar14 + 0x50) = 0;
        *(undefined2 *)(puVar14 + 0x52) = 0;
        *(undefined2 *)(puVar14 + 0x54) = uVar2;
        *(undefined2 *)(puVar14 + 0x58) = 0;
        *(undefined2 *)(puVar14 + 0x5a) = 0;
        *(undefined2 *)(puVar14 + 0x5c) = 0;
        goto switchD_8006b1f4_caseD_6;
      case 5:
        *puVar7 = 0x98202;
        puVar7[1] = 0x10;
        uVar2 = 0x2b00;
LAB_8006b2c8:
        *(undefined2 *)(puVar14 + 0x54) = uVar2;
        uVar2 = 0x800;
        break;
      default:
        goto switchD_8006b1f4_caseD_6;
      }
      *(undefined2 *)(puVar14 + 0x50) = 0;
      *(undefined2 *)(puVar14 + 0x52) = 0;
      *(undefined2 *)(puVar14 + 0x58) = 0;
      *(undefined2 *)(puVar14 + 0x5a) = 0;
      *(undefined2 *)(puVar14 + 0x5c) = uVar2;
switchD_8006b1f4_caseD_6:
      gte_ldv0((SVECTOR *)(puVar14 + 0x50));
      gte_rtv0();
      gte_stlvnl((VECTOR *)(puVar14 + 0x10));
      gte_ldv0((SVECTOR *)(puVar14 + 0x58));
      gte_rtv0();
      gte_stlvnl((VECTOR *)(puVar14 + 0x20));
      iVar4 = 0;
      iVar6 = 0;
      iVar8 = 0;
      if ((~*puVar7 & 0x10000) != 0) {
        iVar4 = rand();
        iVar8 = iVar13 - iVar4 >> 1;
        iVar4 = rand();
        iVar6 = iVar13 - iVar4 >> 1;
        iVar4 = rand();
        iVar4 = iVar13 - iVar4 >> 1;
      }
      if ((~*puVar7 & 2) != 0) {
        iVar6 = iVar6 + -0x3332;
      }
      puVar7[10] = *(int *)(puVar14 + 0x10) * 0x80 + **(int **)(psVar10 + 5) + iVar8;
      puVar7[0xb] = *(int *)(puVar14 + 0x14) * 0x80 + *(int *)(*(int *)(psVar10 + 5) + 4) + iVar6;
      uVar3 = *(int *)(puVar14 + 0x18) * 0x80 + *(int *)(*(int *)(psVar10 + 5) + 8) + iVar4;
      puVar7[0xc] = uVar3;
      iVar6 = piVar9[1];
      uVar5 = *piVar9 - puVar7[10];
      iVar4 = piVar9[2];
      puVar7[2] = uVar5;
      uVar3 = iVar4 - uVar3;
      puVar7[3] = iVar6 - puVar7[0xb];
      puVar7[4] = uVar3;
      puVar7[6] = uVar5 + *(int *)(puVar14 + 0x20) * 0x100;
      puVar7[7] = (iVar6 - puVar7[0xb]) + *(int *)(puVar14 + 0x24) * 0x100;
      puVar7[8] = uVar3 + *(int *)(puVar14 + 0x28) * 0x100;
      if ((puVar7[0xe] & 0x2000) != 0) {
        *(uint *)(puVar14 + 0x60) = uVar5;
        *(uint *)(puVar14 + 100) = puVar7[3];
        *(uint *)(puVar14 + 0x68) = puVar7[4];
        *(undefined2 *)(puVar14 + 0x70) = *(undefined2 *)(piVar9 + 4);
        *(undefined2 *)(puVar14 + 0x72) = *(undefined2 *)((int)piVar9 + 0x12);
        *(undefined2 *)(puVar14 + 0x74) = *(undefined2 *)(piVar9 + 5);
        resident_entry_8007e8c4((int)*psVar11,puVar14 + 0x60,puVar7 + 10,(int)*psVar10);
      }
      iVar12 = iVar12 + 1;
      param_3 = *(int *)((int)register0x00000070 + 0x50c);
      psVar10 = psVar10 + 8;
      psVar11 = psVar11 + 8;
    } while (iVar12 < *(int *)(param_3 + 0x154c));
  }
  *(undefined4 *)(*(int *)((int)register0x00000070 + 0x50c) + 0x154c) = 0;
  return;
}



/* 8006b504 */
/* upstream candidate. loop / invokes gte_gpf12, gte_ldIR0, gte_ldsv_, read_mt */


/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_bullets_update_8006b504(void)

{
  ushort uVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  uint *puVar15;
  uint uVar16;
  int iVar17;
  undefined4 uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  uint **ppuVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  int *piVar27;
  int *piVar28;
  int *piVar29;
  int iVar30;
  int iVar31;
  int iVar32;
  int local_2b8 [128];
  byte local_b8 [8];
  uint *local_b0 [16];
  uint local_70;
  uint local_6c;
  uint local_68;
  uint local_60;
  uint local_5c;
  uint local_58;
  uint *local_50;
  uint local_4c;
  int local_48;
  int local_44;
  uint local_40;
  int local_38;
  int local_34;
  int local_30;
  
  piVar29 = (int *)&DAT_1f800000;
  piVar28 = local_2b8;
  iVar31 = 0;
  iVar25 = 0;
  iVar30 = 0;
  puVar15 = (uint *)&DAT_1f80000c;
  ppuVar23 = ppuGp000002e8;
  do {
    puVar10 = *ppuVar23;
    uVar20 = *puVar10;
    if ((uVar20 & 0x4200) == 0x4200) {
      iVar25 = iVar25 + 1;
      uVar4 = puVar10[3];
      uVar7 = puVar10[4];
      iVar11 = (int)*(short *)((int)puVar10 + 0x4a);
      *piVar29 = (int)puVar10[2] >> 0xc;
      puVar15[-2] = (int)uVar4 >> 0xc;
      puVar15[-1] = (int)uVar7 >> 0xc;
      *puVar15 = uVar20;
      puVar15 = puVar15 + 4;
      piVar29 = piVar29 + 4;
      *piVar28 = iVar11 * 3;
      piVar28[1] = iVar11 * iVar11;
      piVar28 = piVar28 + 2;
    }
    iVar30 = iVar30 + 1;
    ppuVar23 = ppuVar23 + 1;
  } while (iVar30 < 0x40);
  iVar30 = 0;
  local_50 = (uint *)(iGp0000050c + 0x33d0);
  do {
    local_4c = *local_50;
    if (*local_50 != 0) {
      uVar20 = 0;
      do {
        if ((local_4c & 1 << (uVar20 & 0x1f)) != 0) {
          puVar15 = (uint *)(iGp0000050c + (iVar30 + uVar20) * 0x3c + 0x15d0);
          uVar7 = puVar15[10];
          uVar16 = puVar15[0xb];
          uVar21 = puVar15[0xc];
          uVar4 = uVar7;
          if ((int)uVar7 < 0) {
            uVar4 = -uVar7;
          }
          uVar13 = uVar16;
          if ((int)uVar16 < 0) {
            uVar13 = -uVar16;
          }
          uVar6 = uVar21;
          if ((int)uVar21 < 0) {
            uVar6 = -uVar21;
          }
          local_48 = (int)(uVar4 + uVar13 + uVar6) >> 0xd;
          piVar29 = (int *)&DAT_1f800000;
          piVar28 = local_2b8;
          iVar26 = 0;
          iVar11 = (int)(puVar15[3] + uVar16) >> 0xc;
          iVar24 = (int)(puVar15[2] + uVar7) >> 0xc;
          iVar32 = (int)(puVar15[4] + uVar21) >> 0xc;
          local_44 = (local_48 * local_48) / 9;
          if (0 < iVar25) {
            local_40 = ~(puVar15[0xe] & 0x1c0) & 0x1c0;
            piVar27 = (int *)&DAT_1f800008;
            do {
              uVar4 = piVar27[1];
              if ((uVar4 & local_40) != 0) {
                iVar22 = *piVar29 - iVar24;
                iVar17 = *piVar27 - iVar32;
                iVar5 = iVar22;
                if (iVar22 < 0) {
                  iVar5 = -iVar22;
                }
                iVar8 = iVar17;
                if (iVar17 < 0) {
                  iVar8 = -iVar17;
                }
                iVar12 = piVar27[-1] - iVar11;
                iVar2 = iVar12;
                if (iVar12 < 0) {
                  iVar2 = -iVar12;
                }
                if ((iVar5 + iVar2 + iVar8 <= *piVar28 + local_48) &&
                   (iVar22 * iVar22 + iVar12 * iVar12 + iVar17 * iVar17 <= piVar28[1] + local_44)) {
                  puVar10 = ppuGp000002e8[uVar4 & 0x3f];
                  if ((uVar4 & 0x1800) == 0) {
                    uVar4 = *puVar15;
                    if ((uVar4 & 0x400) == 0) {
                      if ((uVar4 & 0x800) != 0) {
                        uVar4 = puVar10[0x15] | 2;
                        goto LAB_8006b85c;
                      }
                      if ((uVar4 & 0x1000) != 0) {
                        uVar4 = puVar10[0x15] | 4;
                        goto LAB_8006b85c;
                      }
                      if ((uVar4 & 0x2000) != 0) {
                        uVar4 = puVar10[0x15] | 8;
                        goto LAB_8006b85c;
                      }
                      if ((uVar4 & 0x4000) != 0) {
                        uVar4 = puVar10[0x15] | 0x10;
                        goto LAB_8006b85c;
                      }
                      if ((uVar4 & 0x8000) != 0) {
                        uVar4 = puVar10[0x15] | 0x20;
                        goto LAB_8006b85c;
                      }
                    }
                    else {
                      uVar4 = puVar10[0x15] | 1;
LAB_8006b85c:
                      puVar10[0x15] = uVar4;
                    }
                    uVar9 = 0x1e;
                    uVar18 = 2;
                    puVar10[0x14] = puVar15[0xe];
                    puVar15[2] = iVar24 << 0xc;
                    puVar15[3] = iVar11 << 0xc;
                    puVar15[4] = iVar32 << 0xc;
                    puVar15[1] = 0;
                    if (iVar26 == 0) {
                      uVar9 = 0x1f;
                      if ((*puVar15 & 0xc0000) != 0) {
                        uVar9 = 0x2a;
                      }
                    }
                    else if ((*puVar15 & 0x40000) == 0) {
                      if ((*puVar15 & 0x80000) != 0) {
                        uVar9 = 0x29;
                        uVar18 = 1;
                      }
                    }
                    else {
                      uVar9 = 0x28;
                    }
                    local_38 = iVar11;
                    local_34 = iVar24;
                    local_30 = iVar25;
                    resident_sound_at_repeat_8002f460(uVar9,puVar15 + 2,uVar18);
                    uVar4 = *puVar15;
                    uVar9 = 0;
                    if ((uVar4 & 0x20) == 0) {
                      if ((uVar4 & 0x40) == 0) {
                        if ((uVar4 & 0x80) == 0) {
                          if ((uVar4 & 0x100) == 0) {
                            if ((uVar4 & 0x200) != 0) {
                              uVar9 = 5;
                            }
                          }
                          else {
                            uVar9 = 4;
                          }
                        }
                        else {
                          uVar9 = 3;
                        }
                      }
                      else {
                        uVar9 = 2;
                      }
                    }
                    else {
                      uVar9 = 1;
                    }
                    resident_hit_sparks_recorded_800800e0(puVar15 + 2,uVar9);
                    iVar11 = local_38;
                    iVar24 = local_34;
                    iVar25 = local_30;
                  }
                  else {
                    local_b0[iVar31 * 2] = puVar15;
                    local_b0[iVar31 * 2 + 1] = puVar10;
                    if (iVar31 < 8) {
                      iVar31 = iVar31 + 1;
                    }
                  }
                }
              }
              iVar26 = iVar26 + 1;
              piVar27 = piVar27 + 4;
              piVar29 = piVar29 + 4;
              piVar28 = piVar28 + 2;
            } while (iVar26 < iVar25);
          }
        }
        uVar20 = uVar20 + 1;
      } while ((int)uVar20 < 0x20);
    }
    iVar30 = iVar30 + 0x20;
    local_50 = local_50 + 1;
  } while (iVar30 < 0x80);
  iVar25 = 0;
  if (0 < iVar31) {
    iVar30 = 0;
    do {
      puVar15 = *(uint **)((int)local_b0 + iVar30 + 4);
      puVar10 = *(uint **)((int)local_b0 + iVar30);
      if (((*puVar15 & 0x1020) == 0x1020) && ((~*(byte *)((int)puVar15 + 5) & 2) != 0)) {
        iVar30 = resident_model_raycast_8009b4ec(puVar10 + 2,puVar10 + 10,puVar15,&local_70,0x1f800000);
      }
      else {
        local_70 = puVar10[2];
        local_6c = puVar10[3];
        iVar30 = 0;
        local_68 = puVar10[4];
      }
      if (iVar30 < 0x7fffffff) {
        uVar20 = *puVar10;
        if ((uVar20 & 0x400) == 0) {
          if ((uVar20 & 0x800) != 0) {
            uVar20 = puVar15[0x15] | 2;
            goto LAB_8006bac8;
          }
          if ((uVar20 & 0x1000) != 0) {
            uVar20 = puVar15[0x15] | 4;
            goto LAB_8006bac8;
          }
        }
        else {
          uVar20 = puVar15[0x15] | 1;
LAB_8006bac8:
          puVar15[0x15] = uVar20;
        }
        uVar9 = 0x1e;
        uVar18 = 2;
        puVar15[0x14] = puVar10[0xe];
        uVar20 = *puVar10;
        puVar10[1] = 0;
        if ((uVar20 & 0x20000) == 0) {
          uVar4 = 1;
          if ((uVar20 & 0x40000) != 0) {
            uVar9 = 0x28;
            uVar20 = _DAT_800bd0c4 & 0xf;
            goto LAB_8006bb24;
          }
          if ((uVar20 & 0x80000) != 0) {
            uVar9 = 0x29;
            uVar18 = 1;
          }
        }
        else {
          uVar20 = 1;
          uVar4 = _DAT_800bd0c4 & 0xf;
LAB_8006bb24:
          if (uVar20 == uVar4) {
            uVar9 = 0x23;
          }
        }
        resident_sound_at_repeat_8002f460(uVar9,&local_70,uVar18);
        uVar20 = *puVar10;
        uVar9 = 0;
        if ((uVar20 & 0x20) == 0) {
          if ((uVar20 & 0x40) == 0) {
            if ((uVar20 & 0x80) == 0) {
              if ((uVar20 & 0x100) == 0) {
                if ((uVar20 & 0x200) != 0) {
                  uVar9 = 5;
                }
              }
              else {
                uVar9 = 4;
              }
            }
            else {
              uVar9 = 3;
            }
          }
          else {
            uVar9 = 2;
          }
        }
        else {
          uVar9 = 1;
        }
        resident_ground_hit_recorded_800804b8(&local_70,_DAT_800bd0c4,uVar9);
      }
      iVar25 = iVar25 + 1;
      iVar30 = iVar25 * 8;
    } while (iVar25 < iVar31);
  }
  iVar25 = iGp000002e0;
  iVar30 = 0;
  puVar15 = (uint *)(iGp000002e0 + 0x2a0);
  local_50 = (uint *)(iGp0000050c + 0x33d0);
  iVar31 = *(int *)(iGp000002e0 + 0x248);
  do {
    uVar20 = *local_50;
    if (uVar20 != 0) {
      uVar7 = 0;
      uVar4 = 1;
      do {
        if ((uVar20 & uVar4) == 0) goto LAB_8006bfe4;
        puVar10 = (uint *)(iGp0000050c + (iVar30 + uVar7) * 0x3c + 0x15d0);
        uVar16 = puVar10[10] + puVar10[2];
        uVar21 = puVar10[0xb] + puVar10[3];
        uVar4 = puVar10[0xc] + puVar10[4];
        uVar13 = 0;
        if ((int)uVar16 < (int)*puVar15) {
          uVar13 = 4;
          uVar16 = *puVar15;
        }
        if ((int)*(uint *)(iVar25 + 0x2a4) < (int)uVar16) {
          uVar13 = 4;
          uVar16 = *(uint *)(iVar25 + 0x2a4);
        }
        if ((int)uVar21 < (int)*(uint *)(iVar25 + 0x2a8)) {
          uVar13 = 3;
          uVar21 = *(uint *)(iVar25 + 0x2a8);
        }
        if ((int)*(uint *)(iVar25 + 0x2ac) < (int)uVar21) {
          uVar13 = 1;
          uVar21 = *(uint *)(iVar25 + 0x2ac);
        }
        if ((int)uVar4 < (int)*(uint *)(iVar25 + 0x2b0)) {
          uVar13 = 4;
          uVar4 = *(uint *)(iVar25 + 0x2b0);
        }
        if ((int)*(uint *)(iVar25 + 0x2b4) < (int)uVar4) {
          uVar13 = 4;
          uVar4 = *(uint *)(iVar25 + 0x2b4);
        }
        if (uVar13 == 0) {
          uVar19 = ((int)puVar10[2] >> 0x17) + 0x80;
          uVar13 = ((int)puVar10[4] >> 0x17) + 0x80;
          uVar14 = ((int)uVar16 >> 0x17) + 0x80;
          uVar6 = ((int)uVar4 >> 0x17) + 0x80;
          if ((int)uVar19 < 0) {
            uVar19 = uVar19 & 7;
          }
          if ((int)uVar13 < 0) {
            uVar13 = uVar13 & 7;
          }
          if ((int)uVar14 < 0) {
            uVar14 = uVar14 & 7;
          }
          if ((int)uVar6 < 0) {
            uVar6 = uVar6 & 7;
          }
          if (0xff < (int)uVar19) {
            uVar19 = (uVar19 & 7) + 0xf8;
          }
          if (0xff < (int)uVar13) {
            uVar13 = (uVar13 & 7) + 0xf8;
          }
          if (0xff < (int)uVar14) {
            uVar14 = (uVar14 & 7) + 0xf8;
          }
          if (0xff < (int)uVar6) {
            uVar6 = (uVar6 & 7) + 0xf8;
          }
          iVar11 = uVar19 + uVar13 * 0x100;
          local_70 = uVar16;
          local_6c = uVar21;
          local_68 = uVar4;
          if (iVar11 == uVar14 + uVar6 * 0x100) {
            uVar1 = *(ushort *)(iVar11 * 2 + iVar31);
            if ((uVar1 & 0x1ff) != 0) {
              iVar11 = (int)*(short *)(*(int *)((uVar1 & 0x1ff) * 4 + *(int *)(iVar25 + 0x24c)) +
                                      0x16);
              if ((iVar11 <= (int)puVar10[3] >> 0xc) || (iVar11 <= (int)uVar21 >> 0xc)) {
                iVar11 = resident_ray_cell_8009a5d0(puVar10 + 2,&local_70,&local_60,0x1f800000);
                goto LAB_8006bef0;
              }
            }
          }
          else {
            iVar11 = resident_terrain_raycast_8009a800(puVar10 + 2,&local_70,&local_60,0x1f800000);
LAB_8006bef0:
            uVar9 = 2;
            if (iVar11 < 0x7fffffff) {
              uVar18 = 0x1e;
              uVar4 = *puVar10;
              puVar10[1] = 0;
              if ((uVar4 & 0x20000) == 0) {
                if ((uVar4 & 0x40000) != 0) {
                  uVar18 = 0x28;
                  goto LAB_8006bf4c;
                }
                if ((uVar4 & 0x80000) != 0) {
                  uVar18 = 0x29;
                  uVar9 = 1;
                }
              }
              else {
LAB_8006bf4c:
                if ((_DAT_800bd0c4 & 0xf) == 1) {
                  uVar18 = 0x23;
                }
              }
              resident_sound_at_repeat_8002f460(uVar18,&local_60,uVar9);
              uVar4 = *puVar10;
              goto joined_r0x8006bf84;
            }
          }
        }
        else {
          uVar9 = 0x1e;
          puVar10[1] = 0;
          uVar6 = *puVar10;
          uVar18 = 2;
          if ((uVar6 & 0x20000) == 0) {
            if ((uVar6 & 0x40000) == 0) {
              if ((uVar6 & 0x80000) != 0) {
                uVar9 = 0x29;
                uVar18 = 1;
              }
            }
            else {
              uVar9 = 0x28;
            }
          }
          else if (uVar13 == 1) {
            uVar9 = 0x23;
          }
          _DAT_800bd0c4 = uVar13;
          local_60 = uVar16;
          local_5c = uVar21;
          local_58 = uVar4;
          resident_sound_at_repeat_8002f460(uVar9,&local_60,uVar18);
          uVar4 = *puVar10;
joined_r0x8006bf84:
          if ((uVar4 & 0x20) == 0) {
            if ((uVar4 & 0x40) == 0) {
              if ((uVar4 & 0x80) == 0) {
                if ((uVar4 & 0x100) == 0) {
                  uVar9 = 0;
                  if ((uVar4 & 0x200) != 0) {
                    uVar9 = 5;
                  }
                }
                else {
                  uVar9 = 4;
                }
              }
              else {
                uVar9 = 3;
              }
            }
            else {
              uVar9 = 2;
            }
          }
          else {
            uVar9 = 1;
          }
          resident_ground_hit_recorded_800804b8(&local_60,_DAT_800bd0c4,uVar9);
        }
LAB_8006bfe4:
        uVar7 = uVar7 + 1;
        uVar4 = 1 << (uVar7 & 0x1f);
      } while ((int)uVar7 < 0x20);
    }
    iVar30 = iVar30 + 0x20;
    local_50 = local_50 + 1;
    if (0x7f < iVar30) {
      local_50 = (uint *)(iGp0000050c + 0x33d0);
      gte_ldIR0(4000);
      iVar25 = 0;
      iVar30 = 0;
      do {
        uVar20 = *local_50;
        if (uVar20 != 0) {
          uVar4 = 0;
          do {
            uVar7 = 1 << (uVar4 & 0x1f);
            if ((uVar20 & uVar7) != 0) {
              puVar15 = (uint *)(iGp0000050c + (iVar30 + uVar4) * 0x3c + 0x15d0);
              uVar16 = puVar15[1];
              puVar15[1] = uVar16 - 1;
              if ((int)(uVar16 - 1) < 0) {
                uVar20 = uVar20 & ~uVar7;
                local_b8[iVar25] = (byte)(iVar30 + uVar4);
                iVar25 = iVar25 + 1;
              }
              else {
                uVar16 = puVar15[10];
                uVar7 = puVar15[0xb];
                uVar21 = puVar15[0xc];
                puVar15[2] = puVar15[2] + uVar16;
                puVar15[4] = puVar15[4] + uVar21;
                puVar15[3] = puVar15[3] + uVar7;
                puVar15[7] = puVar15[7] + uVar7;
                puVar15[6] = puVar15[6] + uVar16;
                puVar15[8] = puVar15[8] + uVar21;
                if ((~*puVar15 & 2) != 0) {
                  uVar7 = uVar7 + 0x444;
                }
                iVar11 = (int)uVar16 >> 6;
                iVar31 = (int)uVar7 >> 6;
                iVar24 = (int)uVar21 >> 6;
                if ((~*puVar15 & 1) != 0) {
                  gte_ldsv_(iVar11,iVar31,iVar24);
                  gte_gpf12();
                  read_mt(iVar11,iVar31,iVar24);
                }
                puVar15[10] = iVar11 << 6;
                puVar15[0xb] = iVar31 << 6;
                puVar15[0xc] = iVar24 << 6;
              }
            }
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 < 0x20);
          *local_50 = uVar20;
        }
        iVar30 = iVar30 + 0x20;
        local_50 = local_50 + 1;
      } while (iVar30 < 0x80);
      iVar30 = 0;
      if (0 < iVar25) {
        pbVar3 = local_b8;
        do {
          if ((*(uint *)((uint)*pbVar3 * 0x3c + iGp0000050c + 0x1608) & 0x2000) != 0) {
            resident_entry_8007e900();
          }
          iVar30 = iVar30 + 1;
          pbVar3 = local_b8 + iVar30;
        } while (iVar30 < iVar25);
      }
      return;
    }
  } while( true );
}


