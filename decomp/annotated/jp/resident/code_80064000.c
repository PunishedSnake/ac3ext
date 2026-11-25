/* Ghidra decompiler listing. Guest addresses belong to this image. */

/* 80064000 */
/* unresolved. loop */


void resident_entry_80064000(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *unaff_s0;
  
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0xc)) {
    iVar4 = 0x188;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x1c;
      iVar3 = iVar3 + 1;
      puVar2[0x62] = puVar2[0x62] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 7;
    } while (iVar3 < *(int *)(iGp00000500 + 0xc));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x10)) {
    iVar4 = 0x1f8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
      puVar2[0x7e] = puVar2[0x7e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x10));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x14)) {
    iVar4 = 0x3d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x10;
      iVar3 = iVar3 + 1;
      puVar2[0xf6] = puVar2[0xf6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 4;
    } while (iVar3 < *(int *)(iGp00000500 + 0x14));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x18)) {
    iVar4 = 0x7d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      puVar2[0x1f6] = puVar2[0x1f6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x18));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x1c)) {
    iVar4 = 0x878;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
      puVar2[0x21e] = puVar2[0x21e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x1c));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x20)) {
    iVar4 = 0x8a0;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      puVar2[0x228] = puVar2[0x228] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x20));
  }
  if (*(int *)(iGp00000500 + 0x24) == 1) {
    puGp00000504[0x250] = puGp00000504[0x250] & 0xff000000 | *unaff_s0 & 0xffffff;
    *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)(puGp00000504 + 0x250) & 0xffffff;
  }
  *puGp00000504 = *puGp00000504 & 0xff000000 | *unaff_s0 & 0xffffff;
  *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)puGp00000504 & 0xffffff;
  return;
}



/* 80064008 */
/* unresolved. loop */


void resident_entry_80064008(int param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *unaff_s0;
  
  iVar3 = 0;
  if (0 < param_2) {
    iVar4 = 8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x18;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[2] = puVar2[2] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 6;
    } while (iVar3 < *(int *)(param_1 + 8));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0xc)) {
    iVar4 = 0x188;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x1c;
      iVar3 = iVar3 + 1;
      puVar2[0x62] = puVar2[0x62] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 7;
    } while (iVar3 < *(int *)(iGp00000500 + 0xc));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x10)) {
    iVar4 = 0x1f8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
      puVar2[0x7e] = puVar2[0x7e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x10));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x14)) {
    iVar4 = 0x3d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x10;
      iVar3 = iVar3 + 1;
      puVar2[0xf6] = puVar2[0xf6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 4;
    } while (iVar3 < *(int *)(iGp00000500 + 0x14));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x18)) {
    iVar4 = 0x7d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      puVar2[0x1f6] = puVar2[0x1f6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x18));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x1c)) {
    iVar4 = 0x878;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
      puVar2[0x21e] = puVar2[0x21e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x1c));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x20)) {
    iVar4 = 0x8a0;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
      puVar2[0x228] = puVar2[0x228] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x20));
  }
  if (*(int *)(iGp00000500 + 0x24) == 1) {
    puGp00000504[0x250] = puGp00000504[0x250] & 0xff000000 | *unaff_s0 & 0xffffff;
    *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)(puGp00000504 + 0x250) & 0xffffff;
  }
  *puGp00000504 = *puGp00000504 & 0xff000000 | *unaff_s0 & 0xffffff;
  *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)puGp00000504 & 0xffffff;
  return;
}



/* 80064078 */
/* unresolved. loop */


void resident_entry_80064078(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint *unaff_s0;
  
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0xc)) {
    iVar4 = 0x188;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x1c;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x62] = puVar2[0x62] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 7;
    } while (iVar3 < *(int *)(iGp00000500 + 0xc));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x10)) {
    iVar4 = 0x1f8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x7e] = puVar2[0x7e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x10));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x14)) {
    iVar4 = 0x3d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x10;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0xf6] = puVar2[0xf6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 4;
    } while (iVar3 < *(int *)(iGp00000500 + 0x14));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x18)) {
    iVar4 = 0x7d8;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x1f6] = puVar2[0x1f6] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x18));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x1c)) {
    iVar4 = 0x878;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x28;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x21e] = puVar2[0x21e] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 10;
    } while (iVar3 < *(int *)(iGp00000500 + 0x1c));
  }
  iVar3 = 0;
  if (0 < *(int *)(iGp00000500 + 0x20)) {
    iVar4 = 0x8a0;
    puVar2 = puGp00000504;
    do {
      uVar1 = (int)puGp00000504 + iVar4;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 1;
                    /* Probable PsyQ macro: addPrim(). */
      puVar2[0x228] = puVar2[0x228] & 0xff000000 | *unaff_s0 & 0xffffff;
      *unaff_s0 = *unaff_s0 & 0xff000000 | uVar1 & 0xffffff;
      puVar2 = puVar2 + 5;
    } while (iVar3 < *(int *)(iGp00000500 + 0x20));
  }
  if (*(int *)(iGp00000500 + 0x24) == 1) {
    puGp00000504[0x250] = puGp00000504[0x250] & 0xff000000 | *unaff_s0 & 0xffffff;
    *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)(puGp00000504 + 0x250) & 0xffffff;
  }
  *puGp00000504 = *puGp00000504 & 0xff000000 | *unaff_s0 & 0xffffff;
  *unaff_s0 = *unaff_s0 & 0xff000000 | (uint)puGp00000504 & 0xffffff;
  return;
}



/* 80064400 */
/* upstream candidate. Purpose unresolved */


void resident_hud_attitude_if_tilted_80064400(int param_1)

{
  short *psVar1;
  
  psVar1 = *(short **)(param_1 + 0x10);
  if (((4 < (ushort)(*psVar1 + 2U)) || (4 < (ushort)(psVar1[1] + 2U))) ||
     (4 < (ushort)(psVar1[2] + 2U))) {
    resident_hud_attitude_matrix_8006466c(param_1,0);
  }
  return;
}



/* 8006447c */
/* upstream candidate. visible returns 0 / invokes MulMatrix2, RotTransPers, SetRotMatrix, SetTransMatrix */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_hud_view_marker_8006447c(int param_1)

{
  long lVar1;
  int iVar2;
  MATRIX MStack_68;
  MATRIX MStack_48;
  short local_28;
  short local_26;
  undefined2 local_24;
  SVECTOR local_20;
  undefined4 local_18;
  long lStack_10;
  long lStack_c;
  
  MStack_68.t[2] = 0;
  MStack_68.t[1] = 0;
  MStack_68.t[0] = 0;
  SetTransMatrix(&MStack_68);
  local_20.vx = 0;
  local_20.vy = 0;
  local_20.vz = 0x100;
  resident_rot_matrix_yxz_t_800308f0(*(undefined4 *)(param_1 + 0x10),&MStack_68);
  SetRotMatrix(&MStack_68);
  _DAT_800c6d78 = RotTransPers(&local_20,&local_18,&lStack_10,&lStack_c);
  _DAT_800c6d74 = local_18;
  local_28 = -**(short **)(param_1 + 0xc);
  local_24 = 0;
  local_26 = -*(short *)(*(int *)(param_1 + 0xc) + 2);
  if ((local_28 != 0) || (local_26 != 0)) {
    resident_rot_matrix_yxz_t_800308f0(&local_28,&MStack_48);
    MulMatrix2(&MStack_48,&MStack_68);
    SetRotMatrix(&MStack_68);
    lVar1 = RotTransPers(&local_20,&local_18,&lStack_10,&lStack_c);
    if (0 < lVar1) {
      iVar2 = iGp00000504 + *(int *)(iGp00000500 + 0x14) * 0x10 + 0x3d8;
      *(undefined *)(iVar2 + 4) = DAT_800c6d68;
      *(undefined *)(iVar2 + 5) = DAT_800c6d69;
      *(undefined *)(iVar2 + 6) = DAT_800c6d6a;
      *(short *)(iVar2 + 8) = (short)local_18 + -2;
      *(short *)(iVar2 + 0xc) = (short)local_18 + 2;
      *(short *)(iVar2 + 0xe) = local_18._2_2_;
      *(short *)(iVar2 + 10) = local_18._2_2_;
      *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
      *(undefined *)(iVar2 + 0x14) = DAT_800c6d68;
      *(undefined *)(iVar2 + 0x15) = DAT_800c6d69;
      *(undefined *)(iVar2 + 0x16) = DAT_800c6d6a;
      *(short *)(iVar2 + 0x1c) = (short)local_18;
      *(short *)(iVar2 + 0x18) = (short)local_18;
      *(short *)(iVar2 + 0x1a) = local_18._2_2_ + -3;
      *(short *)(iVar2 + 0x1e) = local_18._2_2_;
      *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
    }
  }
  return 0;
}



/* 8006466c */
/* upstream candidate. invokes SetMulMatrix, SetTransMatrix */


void resident_hud_attitude_matrix_8006466c(void)

{
  undefined auStack_78 [20];
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  MATRIX MStack_58;
  MATRIX MStack_38;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  
  uStack_18 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x14);
  uStack_16 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x16);
  uStack_14 = *(undefined2 *)(*(int *)(iGp000002e0 + 0x28) + 0x18);
  resident_rot_matrix_yxz_t_800308f0(&uStack_18,&MStack_38);
  uStack_18 = *(undefined2 *)(*piGp000002e8 + 0x18);
  uStack_16 = *(undefined2 *)(*piGp000002e8 + 0x1a);
  uStack_14 = *(undefined2 *)(*piGp000002e8 + 0x1c);
  resident_rot_matrix_yxz_80030778(&uStack_18,&MStack_58);
  uStack_16 = 0;
  resident_rot_matrix_yxz_80030778(&uStack_18,auStack_78);
  MStack_38.t[0] = 0;
  uStack_64 = 0;
  MStack_58.t[0] = 0;
  MStack_38.t[1] = 0;
  uStack_60 = 0;
  MStack_58.t[1] = 0;
  MStack_38.t[2] = 0x400;
  uStack_5c = 0x400;
  MStack_58.t[2] = 0x400;
  SetMulMatrix(&MStack_38,&MStack_58);
  SetTransMatrix(&MStack_58);
  resident_hud_attitude_shape_8006477c(0xa0,200);
  return;
}



/* 80064670 */
/* unresolved. invokes SetMulMatrix, SetTransMatrix */


void resident_entry_80064670(void)

{
  int in_v1;
  undefined auStack_78 [20];
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  MATRIX MStack_58;
  MATRIX MStack_38;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  
  local_18 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x14);
  local_16 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x16);
  local_14 = *(undefined2 *)(*(int *)(in_v1 + 0x28) + 0x18);
  resident_rot_matrix_yxz_t_800308f0(&local_18,&MStack_38);
  local_18 = *(undefined2 *)(*piGp000002e8 + 0x18);
  local_16 = *(undefined2 *)(*piGp000002e8 + 0x1a);
  local_14 = *(undefined2 *)(*piGp000002e8 + 0x1c);
  resident_rot_matrix_yxz_80030778(&local_18,&MStack_58);
  local_16 = 0;
  resident_rot_matrix_yxz_80030778(&local_18,auStack_78);
  MStack_38.t[0] = 0;
  local_64 = 0;
  MStack_58.t[0] = 0;
  MStack_38.t[1] = 0;
  local_60 = 0;
  MStack_58.t[1] = 0;
  MStack_38.t[2] = 0x400;
  local_5c = 0x400;
  MStack_58.t[2] = 0x400;
  SetMulMatrix(&MStack_38,&MStack_58);
  SetTransMatrix(&MStack_58);
  resident_hud_attitude_shape_8006477c(0xa0,200);
  return;
}



/* 8006477c */
/* upstream candidate. loop / invokes RotTransPers */


void resident_hud_attitude_shape_8006477c(void)

{
  int iVar1;
  SVECTOR *_2;
  long *sxy;
  int iVar2;
  long local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_28;
  int local_24;
  int local_20;
  long lStack_18;
  long lStack_14;
  
  resident_set_geom_offset_800a7118();
  iVar2 = 0;
  sxy = &local_40;
  _2 = (SVECTOR *)&DAT_800b2c18;
  do {
    RotTransPers(_2,sxy,&lStack_18,&lStack_14);
    sxy = sxy + 1;
    iVar2 = iVar2 + 1;
    _2 = _2 + 1;
  } while (iVar2 < 4);
  resident_set_geom_offset_800a7118(0xa0,0x78);
  local_28 = resident_normal_clip_800a7418(local_40,local_38,local_3c);
  local_24 = resident_normal_clip_800a7418(local_40,local_3c,local_34);
  local_20 = resident_normal_clip_800a7418(local_40,local_34,local_38);
  iVar2 = resident_normal_clip_800a7418(local_3c,local_38,local_34);
  iVar1 = iGp00000504 + *(int *)(iGp00000500 + 0xc) * 0x1c + 0x188;
  if (0 < local_28) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x10;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x10;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined *)(iVar1 + 0x14) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 0x15) = 0x40;
    *(undefined *)(iVar1 + 0x16) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_38;
    *(undefined4 *)(iVar1 + 0x18) = local_3c;
    iVar1 = iVar1 + 0x1c;
    *(int *)(iGp00000500 + 0xc) = *(int *)(iGp00000500 + 0xc) + 1;
  }
  if (0 < local_24) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x10;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 0xd) = 0x40;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined *)(iVar1 + 0x14) = 0;
    *(undefined *)(iVar1 + 0x15) = 0x10;
    *(undefined *)(iVar1 + 0x16) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_3c;
    *(undefined4 *)(iVar1 + 0x18) = local_34;
    iVar1 = iVar1 + 0x1c;
    *(int *)(iGp00000500 + 0xc) = *(int *)(iGp00000500 + 0xc) + 1;
  }
  if (0 < local_20) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x10;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x10;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined *)(iVar1 + 0x14) = 0;
    *(undefined *)(iVar1 + 0x15) = 0x10;
    *(undefined *)(iVar1 + 0x16) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_34;
    *(undefined4 *)(iVar1 + 0x18) = local_38;
    iVar1 = iVar1 + 0x1c;
    *(int *)(iGp00000500 + 0xc) = *(int *)(iGp00000500 + 0xc) + 1;
  }
  if (0 < iVar2) {
    *(undefined *)(iVar1 + 4) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 5) = 0x40;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x10;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined *)(iVar1 + 0x14) = 0;
    *(undefined *)(iVar1 + 0x15) = 0x10;
    *(undefined *)(iVar1 + 0x16) = 0;
    *(undefined4 *)(iVar1 + 8) = local_3c;
    *(undefined4 *)(iVar1 + 0x10) = local_38;
    *(undefined4 *)(iVar1 + 0x18) = local_34;
    *(int *)(iGp00000500 + 0xc) = *(int *)(iGp00000500 + 0xc) + 1;
  }
  iVar1 = iGp00000504 + *(int *)(iGp00000500 + 0x18) * 0x14 + 0x7d8;
  if ((-1 < local_28) || (-1 < local_24)) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x18;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 0xd) = 0x40;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_3c;
    iVar1 = iVar1 + 0x14;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  if ((-1 < local_28) || (-1 < local_20)) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x18;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x18;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_38;
    iVar1 = iVar1 + 0x14;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  if ((-1 < local_24) || (-1 < local_20)) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x18;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x18;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(long *)(iVar1 + 8) = local_40;
    *(undefined4 *)(iVar1 + 0x10) = local_34;
    iVar1 = iVar1 + 0x14;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  if ((-1 < local_28) || (-1 < iVar2)) {
    *(undefined *)(iVar1 + 4) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 5) = 0x40;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x18;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined4 *)(iVar1 + 8) = local_3c;
    *(undefined4 *)(iVar1 + 0x10) = local_38;
    iVar1 = iVar1 + 0x14;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  if ((-1 < local_24) || (-1 < iVar2)) {
    *(undefined *)(iVar1 + 4) = 0;
                    /* Possible PsyQ macro: setLineF2() */
    *(undefined *)(iVar1 + 5) = 0x40;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x18;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined4 *)(iVar1 + 8) = local_3c;
    *(undefined4 *)(iVar1 + 0x10) = local_34;
    iVar1 = iVar1 + 0x14;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  if ((-1 < local_20) || (-1 < iVar2)) {
    *(undefined *)(iVar1 + 4) = 0;
    *(undefined *)(iVar1 + 5) = 0x18;
    *(undefined *)(iVar1 + 6) = 0;
    *(undefined *)(iVar1 + 0xc) = 0;
    *(undefined *)(iVar1 + 0xd) = 0x18;
    *(undefined *)(iVar1 + 0xe) = 0;
    *(undefined4 *)(iVar1 + 8) = local_38;
    *(undefined4 *)(iVar1 + 0x10) = local_34;
    *(int *)(iGp00000500 + 0x18) = *(int *)(iGp00000500 + 0x18) + 1;
  }
  return;
}



/* 80064cb4 */
/* upstream candidate. Purpose unresolved */


void resident_hud_horizontal_marks_80064cb4(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  
  iVar4 = iGp00000504 + *(int *)(iGp00000500 + 0x14) * 0x10 + 0x3d8;
  bVar1 = DAT_800c6d68 >> 1;
  bVar2 = DAT_800c6d69 >> 1;
  bVar3 = DAT_800c6d6a >> 1;
  *(byte *)(iVar4 + 4) = bVar1;
  *(byte *)(iVar4 + 5) = bVar2;
  *(byte *)(iVar4 + 6) = bVar3;
  *(undefined2 *)(iVar4 + 8) = 0;
  *(undefined2 *)(iVar4 + 0xc) = 0x3c;
  *(undefined2 *)(iVar4 + 0xe) = 0x78;
  *(undefined2 *)(iVar4 + 10) = 0x78;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(byte *)(iVar4 + 0x14) = bVar1;
  *(byte *)(iVar4 + 0x15) = bVar2;
  *(byte *)(iVar4 + 0x16) = bVar3;
  *(undefined2 *)(iVar4 + 0x18) = 0x104;
  *(undefined2 *)(iVar4 + 0x1c) = 0x122;
  *(undefined2 *)(iVar4 + 0x1e) = 0x78;
  *(undefined2 *)(iVar4 + 0x1a) = 0x78;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(byte *)(iVar4 + 0x24) = bVar1;
  *(byte *)(iVar4 + 0x25) = bVar2;
  *(byte *)(iVar4 + 0x26) = bVar3;
  *(undefined2 *)(iVar4 + 0x28) = 0x13a;
  *(undefined2 *)(iVar4 + 0x2c) = 0x140;
  *(undefined2 *)(iVar4 + 0x2e) = 0x78;
  *(undefined2 *)(iVar4 + 0x2a) = 0x78;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  return;
}



/* 80064d98 */
/* upstream candidate. loop / visible returns 0 / invokes MulMatrix2, RotTransPers3, SetRotMatrix, SetTransMatrix */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_hud_pitch_ladder_80064d98(int param_1)

{
  long *sxy2;
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  undefined *puVar9;
  undefined uVar10;
  int iVar11;
  int iVar12;
  undefined uVar13;
  undefined uVar14;
  MATRIX MStack_98;
  undefined local_78 [8];
  undefined local_70 [8];
  MATRIX MStack_68;
  long lStack_48;
  uint local_44;
  uint local_40;
  long *local_3c;
  SVECTOR *local_38;
  long *local_34;
  uint *local_30;
  
  local_3c = (long *)&DAT_1f800020;
  local_38 = (SVECTOR *)&DAT_1f800008;
  sVar1 = **(short **)(param_1 + 8);
  local_34 = &lStack_48;
  _DAT_1f80001a = 0;
  local_40 = (uint)sVar1;
  local_30 = &local_44;
  _DAT_1f80001c = *(undefined2 *)(*(int *)(param_1 + 8) + 4);
  iVar12 = -4;
  _DAT_1f800018 = sVar1;
  resident_rot_matrix_yxz_t_800308f0(&DAT_1f800018,&MStack_98);
  resident_rot_matrix_yxz_t_800308f0(*(undefined4 *)(param_1 + 0x10),&MStack_68);
  MulMatrix2(&MStack_68,&MStack_98);
  SetRotMatrix(&MStack_98);
  MStack_98.t[2] = 0;
  MStack_98.t[1] = 0;
  MStack_98.t[0] = 0;
  SetTransMatrix(&MStack_98);
  iVar11 = iGp00000504 + *(int *)(iGp00000500 + 0x14) * 0x10 + 0x3d8;
  puVar9 = (undefined *)(iVar11 + 6);
  _DAT_1f800018 =
       ((((short)((int)local_40 / 0xe3) + (short)((int)local_40 >> 0x1f)) - (sVar1 >> 0xf)) + -4) *
       0xe3;
  do {
    iVar7 = iVar12;
    if (-1 < iVar12) {
      iVar7 = -iVar12;
    }
    iVar7 = (iVar7 + 5) * 2;
    iVar7 = iVar7 * iVar7 * 4;
    if (0xff < iVar7) {
      iVar7 = 0xff;
    }
    uVar2 = (uint)DAT_800c6d68;
    uVar3 = (uint)DAT_800c6d69;
    uVar4 = (uint)DAT_800c6d6a;
    _DAT_1f800004 = (&DAT_800104ac)[(_DAT_1f800018 & 0x3fff) + 0x1000];
    _DAT_1f800002 = (short)(-(int)(short)(&DAT_800104ac)[_DAT_1f800018 & 0x3fff] >> 4);
    _DAT_1f800012 = _DAT_1f800002;
    local_38->vy = _DAT_1f800002;
    _DAT_1f800004 = _DAT_1f800004 >> 4;
    _DAT_1f800014 = _DAT_1f800004;
    local_38->vz = _DAT_1f800004;
    if ((short)_DAT_1f800018 == 0) {
      uVar5 = -local_40;
      if (0 < (int)local_40) {
        uVar5 = local_40;
      }
      if ((int)uVar5 < 0x1bd) {
        uVar5 = 0x1bd;
      }
      _DAT_1f800008 = -100;
      _DAT_1f800000 = -100 - (short)((int)uVar5 >> 2);
      sVar1 = (short)((int)uVar5 >> 1);
    }
    else {
      iVar6 = (int)(short)_DAT_1f800018 - local_40;
      if (iVar6 < 0) {
        iVar6 = -iVar6;
      }
      _DAT_1f800008 = -200;
      _DAT_1f800000 = -200 - (short)(iVar6 >> 4);
      sVar1 = (short)(iVar6 >> 3);
    }
    _DAT_1f800008 = _DAT_1f800008 - sVar1;
    _DAT_1f800010 = _DAT_1f800008 + 0x14;
    RotTransPers3((SVECTOR *)&DAT_1f800000,local_38,(SVECTOR *)&DAT_1f800010,(long *)(iVar11 + 8),
                  (long *)(iVar11 + 0xc),local_3c,local_34,(long *)local_30);
    uVar13 = (undefined)(uVar2 * iVar7 >> 8);
    uVar14 = (undefined)(uVar3 * iVar7 >> 8);
    uVar10 = (undefined)(uVar4 * iVar7 >> 8);
    if ((local_44 & 0x80000000) == 0) {
      puVar9[-2] = uVar13;
      puVar9[-1] = uVar14;
      *puVar9 = uVar10;
      puVar9 = puVar9 + 0x10;
      iVar11 = iVar11 + 0x10;
      *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
    }
    _DAT_1f800000 = -_DAT_1f800000;
    _DAT_1f800008 = -_DAT_1f800008;
    _DAT_1f800010 = _DAT_1f800008 + -0x14;
    puVar8 = local_30;
    RotTransPers3((SVECTOR *)&DAT_1f800000,local_38,(SVECTOR *)&DAT_1f800010,(long *)(iVar11 + 8),
                  (long *)(iVar11 + 0xc),local_3c,local_34,(long *)local_30);
    if ((local_44 & 0x80000000) == 0) {
      puVar9[-2] = uVar13;
      puVar9[-1] = uVar14;
      *puVar9 = uVar10;
      puVar9 = puVar9 + 0x10;
      iVar11 = iVar11 + 0x10;
      *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
    }
    iVar12 = iVar12 + 1;
    _DAT_1f800018 = _DAT_1f800018 + 0xe3;
  } while (iVar12 < 5);
  _DAT_1f800018 = (undefined2)local_40;
  _DAT_1f800000 = -0xd0;
  _DAT_1f800008 = -0xc0;
  _DAT_1f800010 = -0x98;
  _DAT_1f800002 = (short)(-(int)(short)(&DAT_800104ac)[local_40 & 0x3fff] >> 4);
  _DAT_1f800004 = (short)(&DAT_800104ac)[(local_40 & 0x3fff) + 0x1000] >> 4;
  _DAT_1f80000a = _DAT_1f800002;
  _DAT_1f80000c = _DAT_1f800004;
  _DAT_1f800012 = _DAT_1f800002;
  _DAT_1f800014 = _DAT_1f800004;
  RotTransPers3((SVECTOR *)&DAT_1f800000,(SVECTOR *)&DAT_1f800008,(SVECTOR *)&DAT_1f800010,
                (long *)(iVar11 + 8),(long *)(iVar11 + 0xc),local_3c,&lStack_48,(long *)&local_44);
  sxy2 = local_3c;
  uVar2 = local_44;
  if (-1 < (int)local_44) {
    *(byte *)(iVar11 + 4) = DAT_800c6d68;
    *(byte *)(iVar11 + 5) = DAT_800c6d69;
    *(byte *)(iVar11 + 6) = DAT_800c6d6a;
    iVar11 = iVar11 + 0x10;
    *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  }
  uVar3 = (int)local_3c + 3U & 3;
  uVar4 = (uint)local_3c & 3;
  uVar4 = (*(int *)(((int)local_3c + 3U) - uVar3) << (3 - uVar3) * 8 |
          (uint)puVar8 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar4) * 8 |
          *(uint *)((int)local_3c - uVar4) >> uVar4 * 8;
  puVar9 = local_78 + 3;
  uVar3 = (uint)puVar9 & 3;
  *(uint *)(puVar9 + -uVar3) =
       *(uint *)(puVar9 + -uVar3) & -1 << (uVar3 + 1) * 8 | uVar4 >> (3 - uVar3) * 8;
  _DAT_1f800000 = -_DAT_1f800000;
  _DAT_1f800008 = -_DAT_1f800008;
  _DAT_1f800010 = -_DAT_1f800010;
  local_78._0_4_ = uVar4;
  RotTransPers3((SVECTOR *)&DAT_1f800000,(SVECTOR *)&DAT_1f800008,(SVECTOR *)&DAT_1f800010,
                (long *)(iVar11 + 8),(long *)(iVar11 + 0xc),sxy2,&lStack_48,(long *)&local_44);
  if ((local_44 & 0x80000000) == 0) {
    *(byte *)(iVar11 + 4) = DAT_800c6d68;
    *(byte *)(iVar11 + 5) = DAT_800c6d69;
    *(byte *)(iVar11 + 6) = DAT_800c6d6a;
    *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  }
  uVar3 = (int)local_3c + 3U & 3;
  uVar5 = (uint)local_3c & 3;
  local_70._0_4_ =
       (*(int *)(((int)local_3c + 3U) - uVar3) << (3 - uVar3) * 8 |
       uVar4 & 0xffffffffU >> (uVar3 + 1) * 8) & -1 << (4 - uVar5) * 8 |
       *(uint *)((int)local_3c - uVar5) >> uVar5 * 8;
  puVar9 = local_70 + 3;
  uVar3 = (uint)puVar9 & 3;
  *(uint *)(puVar9 + -uVar3) =
       *(uint *)(puVar9 + -uVar3) & -1 << (uVar3 + 1) * 8 | (uint)local_70._0_4_ >> (3 - uVar3) * 8;
  if (((uVar2 | local_44) & 0x80000000) == 0) {
    iVar11 = local_40 * 0x168;
    iVar12 = iGp00000504 + *(int *)(iGp00000500 + 0x20) * 0x14 + 0x8a0;
    if (iVar11 < 0) {
      iVar11 = iVar11 + 0x3fff;
    }
    iVar11 = iVar11 >> 0xe;
    if (iVar11 < 0) {
      resident_hud_digit_8003b7b0(0xffffffff,(short)local_78._0_2_ + -9,(short)local_78._2_2_ + -3,3,iVar12,
                   DAT_800c6d71);
      *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
      resident_hud_digit_8003b7b0(0xffffffff,(short)local_70._0_2_ + -9,(short)local_70._2_2_ + -3,3,iVar12 + 0x14,
                   DAT_800c6d71);
      iVar11 = -iVar11;
      iVar12 = iVar12 + 0x28;
      *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
    }
    iVar7 = (iVar11 / 10) % 10;
    resident_hud_digit_8003b7b0(iVar7,(short)local_78._0_2_ + -4,(short)local_78._2_2_ + -3,3,iVar12,DAT_800c6d71);
    *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
    resident_hud_digit_8003b7b0(iVar7,(short)local_70._0_2_ + -4,(short)local_70._2_2_ + -3,3,iVar12 + 0x14,
                 DAT_800c6d71);
    *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
    resident_hud_digit_8003b7b0(iVar11 % 10,(short)local_78._0_2_ + 1,(short)local_78._2_2_ + -3,3,iVar12 + 0x28,
                 DAT_800c6d71);
    *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
    resident_hud_digit_8003b7b0(iVar11 % 10,(short)local_70._0_2_ + 1,(short)local_70._2_2_ + -3,3,iVar12 + 0x3c,
                 DAT_800c6d71);
    *(int *)(iGp00000500 + 0x20) = *(int *)(iGp00000500 + 0x20) + 1;
  }
  return 0;
}



/* 80065598 */
/* upstream candidate. loop / visible returns 0 / invokes RotTransPers, SetRotMatrix, SetTransMatrix */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 resident_hud_compass_80065598(int param_1)

{
  int iVar1;
  uint uVar2;
  MATRIX MStack_48;
  long lStack_28;
  int local_24;
  
  resident_rot_matrix_yxz_t_800308f0(*(int *)(iGp000002e0 + 0x28) + 0x14,&MStack_48);
  SetRotMatrix(&MStack_48);
  MStack_48.t[2] = 0;
  MStack_48.t[1] = 0;
  MStack_48.t[0] = 0;
  SetTransMatrix(&MStack_48);
  iVar1 = ((int)((uint)(ushort)(&DAT_800104ac)[-(int)**(short **)(param_1 + 8) & 0x3fff] << 0x10) >>
          0x12) * 3;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 3;
  }
  _DAT_1f800002 = (undefined2)(iVar1 >> 2);
  _DAT_1f800000 = 0;
  _DAT_1f800004 = 0x800;
  RotTransPers((SVECTOR *)&DAT_1f800000,(long *)&DAT_1f800024,&lStack_28,&local_24);
  uVar2 = 0x200;
  do {
    _DAT_1f800000 = (short)(&DAT_800104ac)[uVar2 & 0x3fff] >> 3;
    _DAT_1f800004 = (short)(&DAT_800104ac)[(uVar2 & 0x3fff) + 0x1000] >> 3;
    RotTransPers((SVECTOR *)&DAT_1f800000,(long *)&DAT_1f800018,&lStack_28,&local_24);
    if (local_24 < 0) {
      _DAT_1f800024 = _DAT_1f800018;
    }
    else {
      iVar1 = iGp00000504 + *(int *)(iGp00000500 + 0x14) * 0x10 + 0x3d8;
      *(undefined *)(iVar1 + 4) = DAT_800c6d68;
      *(undefined *)(iVar1 + 5) = DAT_800c6d69;
      *(undefined *)(iVar1 + 6) = DAT_800c6d6a;
      *(undefined4 *)(iVar1 + 8) = _DAT_1f800024;
      *(undefined4 *)(iVar1 + 0xc) = _DAT_1f800018;
      *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
      _DAT_1f800024 = _DAT_1f800018;
      resident_hud_compass_label_800657b0(param_1,uVar2);
    }
    uVar2 = uVar2 + 0x200;
  } while ((int)uVar2 < 0x4001);
  return 0;
}



/* 800657b0 */
/* upstream candidate. invokes RotTransPers, RotTransPers3 */


int resident_hud_compass_label_800657b0(int param_1,uint param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  SVECTOR local_60;
  SVECTOR local_58;
  SVECTOR local_50;
  SVECTOR local_48;
  SVECTOR local_40;
  SVECTOR local_38;
  long local_30;
  long local_2c;
  long local_28;
  long local_24;
  long local_20;
  long local_1c;
  long lStack_18;
  long lStack_14;
  
  uVar8 = param_2 & 0x3fff;
  if ((param_2 & 0x7ff) == 0) {
    if ((param_2 & 0x800) == 0) {
      uVar4 = uVar8 - 0x80 & 0x3fff;
      uVar7 = uVar8 + 0x80 & 0x3fff;
      local_60.vx = (short)(&DAT_800104ac)[uVar4] >> 3;
      local_60.vz = (short)(&DAT_800104ac)[uVar4 + 0x1000] >> 3;
      local_58.vx = (short)(&DAT_800104ac)[uVar7] >> 3;
      local_58.vz = (short)(&DAT_800104ac)[uVar7 + 0x1000] >> 3;
      local_50.vy = (short)(((int)((uint)(ushort)(&DAT_800104ac)
                                                 [-(int)**(short **)(param_1 + 8) & 0x3fff] << 0x10)
                            >> 0x12) * 3 >> 2);
      local_60.vy = local_50.vy + -0xc4;
      local_58.vy = local_60.vy;
      local_50.vx = local_60.vx;
      local_50.vz = local_60.vz;
      local_48.vx = local_58.vx;
      local_48.vy = local_50.vy;
      local_48.vz = local_58.vz;
      RotTransPers3(&local_60,&local_58,&local_50,&local_30,&local_2c,&local_28,&lStack_18,
                    &lStack_14);
      RotTransPers(&local_48,&local_24,&lStack_18,&lStack_14);
      iVar6 = iGp00000504 + *(int *)(iGp00000500 + 0x10) * 0x28 + 0x1f8;
      *(undefined2 *)(iVar6 + 0x16) = 0x36;
      *(undefined2 *)(iVar6 + 0xe) = 0x7f98;
      *(byte *)(iVar6 + 4) = DAT_800c6d6b >> 2;
      *(byte *)(iVar6 + 5) = DAT_800c6d6c >> 2;
      *(byte *)(iVar6 + 6) = DAT_800c6d6d >> 2;
      *(long *)(iVar6 + 8) = local_30;
      *(long *)(iVar6 + 0x10) = local_2c;
      *(long *)(iVar6 + 0x18) = local_28;
      *(long *)(iVar6 + 0x20) = local_24;
      iVar3 = (uint)(byte)(&DAT_800b2c38)[((int)uVar8 >> 0xb) * 2] * 2;
      pcVar5 = &gp0x00000260 + iVar3;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar6 + 0xd) = 0x28;
      *(char *)(iVar6 + 0xc) = cVar1;
      cVar1 = *pcVar5;
      cVar2 = (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar6 + 0x15) = 0x28;
      *(char *)(iVar6 + 0x14) = cVar1 + cVar2;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar6 + 0x1d) = 0x32;
      *(char *)(iVar6 + 0x1c) = cVar1;
      *(char *)(iVar6 + 0x24) = *pcVar5 + (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar6 + 0x25) = 0x32;
    }
    else {
      uVar4 = uVar8 - 0xc0 & 0x3fff;
      uVar7 = uVar8 + 0xc0 & 0x3fff;
      local_60.vx = (short)(&DAT_800104ac)[uVar4] >> 3;
      local_60.vz = (short)(&DAT_800104ac)[uVar4 + 0x1000] >> 3;
      local_58.vx = (short)(&DAT_800104ac)[uVar8] >> 3;
      local_58.vz = (short)(&DAT_800104ac)[uVar8 + 0x1000] >> 3;
      local_50.vx = (short)(&DAT_800104ac)[uVar7] >> 3;
      local_50.vz = (short)(&DAT_800104ac)[uVar7 + 0x1000] >> 3;
      local_48.vy = (short)(((int)((uint)(ushort)(&DAT_800104ac)
                                                 [-(int)**(short **)(param_1 + 8) & 0x3fff] << 0x10)
                            >> 0x12) * 3 >> 2);
      local_60.vy = local_48.vy + -0x90;
      local_58.vy = local_60.vy;
      local_50.vy = local_60.vy;
      local_48.vx = local_60.vx;
      local_48.vz = local_60.vz;
      local_40.vx = local_58.vx;
      local_40.vy = local_48.vy;
      local_40.vz = local_58.vz;
      local_38.vx = local_50.vx;
      local_38.vy = local_48.vy;
      local_38.vz = local_50.vz;
      RotTransPers3(&local_60,&local_58,&local_50,&local_30,&local_2c,&local_28,&lStack_18,
                    &lStack_14);
      RotTransPers3(&local_48,&local_40,&local_38,&local_24,&local_20,&local_1c,&lStack_18,
                    &lStack_14);
      iVar9 = iGp00000504 + *(int *)(iGp00000500 + 0x10) * 0x28 + 0x1f8;
      *(undefined2 *)(iVar9 + 0x16) = 0x36;
      *(undefined2 *)(iVar9 + 0xe) = 0x7f98;
      *(byte *)(iVar9 + 4) = DAT_800c6d6b >> 2;
      *(byte *)(iVar9 + 5) = DAT_800c6d6c >> 2;
      *(byte *)(iVar9 + 6) = DAT_800c6d6d >> 2;
      *(long *)(iVar9 + 8) = local_30;
      *(long *)(iVar9 + 0x10) = local_2c;
      *(long *)(iVar9 + 0x18) = local_24;
      iVar6 = ((int)uVar8 >> 0xb) * 2;
      *(long *)(iVar9 + 0x20) = local_20;
      iVar3 = (uint)(byte)(&DAT_800b2c38)[iVar6] * 2;
      pcVar5 = &gp0x00000260 + iVar3;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar9 + 0xd) = 0x28;
      *(char *)(iVar9 + 0xc) = cVar1;
      cVar1 = *pcVar5;
      cVar2 = (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar9 + 0x15) = 0x28;
      *(char *)(iVar9 + 0x14) = cVar1 + cVar2;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar9 + 0x1d) = 0x32;
      *(char *)(iVar9 + 0x1c) = cVar1;
      *(char *)(iVar9 + 0x24) = *pcVar5 + (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar9 + 0x25) = 0x32;
      *(int *)(iGp00000500 + 0x10) = *(int *)(iGp00000500 + 0x10) + 1;
      *(undefined2 *)(iVar9 + 0x3e) = 0x36;
      *(undefined2 *)(iVar9 + 0x36) = 0x7f98;
      *(byte *)(iVar9 + 0x2c) = DAT_800c6d6b >> 2;
      *(byte *)(iVar9 + 0x2d) = DAT_800c6d6c >> 2;
      *(byte *)(iVar9 + 0x2e) = DAT_800c6d6d >> 2;
      *(long *)(iVar9 + 0x30) = local_2c;
      *(long *)(iVar9 + 0x38) = local_28;
      *(long *)(iVar9 + 0x40) = local_20;
      *(long *)(iVar9 + 0x48) = local_1c;
      iVar3 = (uint)(byte)(&DAT_800b2c39)[iVar6] * 2;
      pcVar5 = &gp0x00000260 + iVar3;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar9 + 0x35) = 0x28;
      *(char *)(iVar9 + 0x34) = cVar1;
      cVar1 = *pcVar5;
      cVar2 = (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyF4() */
      *(undefined *)(iVar9 + 0x3d) = 0x28;
      *(char *)(iVar9 + 0x3c) = cVar1 + cVar2;
      cVar1 = *pcVar5;
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar9 + 0x45) = 0x32;
      *(char *)(iVar9 + 0x44) = cVar1;
      *(char *)(iVar9 + 0x4c) = *pcVar5 + (&gp0x00000261)[iVar3];
                    /* Possible PsyQ macro: setPolyG3() + setSemiTrans(polyG3, 1) */
      *(undefined *)(iVar9 + 0x4d) = 0x32;
    }
    iVar3 = *(int *)(iGp00000500 + 0x10) + 1;
    *(int *)(iGp00000500 + 0x10) = iVar3;
  }
  else {
    iVar3 = -1;
  }
  return iVar3;
}



/* 80065d8c */
/* upstream candidate. loop / visible returns 0 / invokes SquareRoot0 */


undefined4 resident_hud_target_arrow_80065d8c(void)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  long lVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint *puVar11;
  int iVar12;
  undefined4 *puVar13;
  int iVar14;
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  undefined4 local_10;
  
  if (((((DAT_800c6d6e != 0xff) &&
        (puVar11 = *(uint **)(&DAT_800c6ed0 + (uint)DAT_800c6d6e * 4), puVar11 != (uint *)0x0)) &&
       ((*puVar11 & 1) != 0)) &&
      ((0x3ff < *(short *)(puVar11 + 6) || ((~puVar11[8] & 0x20000) == 0)))) &&
     (((puVar11[8] & 0x20000) == 0 ||
      ((iVar10 = *(int *)(&DAT_800c67a0 + (uint)DAT_800c6d6e * 4), iVar10 != 0 &&
       (iVar12 = *(short *)(iVar10 + 8) + -0xa0, iVar10 = *(short *)(iVar10 + 10) + -0x78,
       lVar7 = SquareRoot0(iVar12 * iVar12 + iVar10 * iVar10), 0x3f < lVar7)))))) {
    resident_to_local_80044f94(*(int *)(iGp000002e0 + 0x28) + 4,*(int *)((uint)DAT_800c6d6e * 4 + iGp000002e8) + 8
                 ,&local_18);
    uVar8 = resident_ratan2_80030d54(local_18,local_14);
    lVar7 = SquareRoot0(local_18 * local_18 + local_14 * local_14);
    uVar9 = resident_ratan2_80030d54(lVar7,local_10);
    uVar2 = *(ushort *)((int)&DAT_800104ac + (uVar9 & 0x7ffe));
    iVar10 = ((int)((uint)uVar2 << 0x10) >> 0x19) << 0x10;
    uVar9 = (uint)(ushort)((short)uVar2 >> 9);
    if (iVar10 >> 0x10 < 6) {
      uVar9 = 6;
    }
    local_20 = uVar9 << 0x10;
    uVar9 = 0xb - (iVar10 >> 0x11);
    iVar10 = 0;
    if ((int)uVar9 < 3) {
      uVar9 = 3;
    }
    iVar14 = (int)(short)(&DAT_800104ac)[uVar8 & 0x3fff];
    iVar12 = (int)(short)(&DAT_800104ac)[(uVar8 & 0x3fff) + 0x1000];
    puVar13 = &local_20;
    local_1c = uVar9 & 0xffff;
    local_18 = (uint)(ushort)-(short)uVar9;
    do {
      sVar1 = *(short *)puVar13;
      iVar10 = iVar10 + 1;
      *(short *)puVar13 =
           (short)(iVar12 * sVar1 + iVar14 * *(short *)((int)puVar13 + 2) >> 0xe) +
           (short)(iVar14 * 3 >> 10) + 0xa0;
      *(short *)((int)puVar13 + 2) =
           (short)(-iVar14 * (int)sVar1 + iVar12 * *(short *)((int)puVar13 + 2) >> 0xe) +
           (short)(iVar12 * 3 >> 10) + 0x78;
      puVar13 = puVar13 + 1;
    } while (iVar10 < 3);
    bVar3 = DAT_800c6d68 >> 2;
    bVar4 = DAT_800c6d69 >> 2;
    bVar5 = DAT_800c6d6a >> 2;
    iVar10 = iGp00000504 + *(int *)(iGp00000500 + 0x1c) * 0x28 + 0x878;
    *(byte *)(iVar10 + 4) = bVar3;
    *(byte *)(iVar10 + 5) = bVar4;
    *(byte *)(iVar10 + 6) = bVar5;
    *(byte *)(iVar10 + 0xc) = DAT_800c6d68;
    *(byte *)(iVar10 + 0xd) = DAT_800c6d69;
    bVar6 = DAT_800c6d6a;
    *(byte *)(iVar10 + 0x14) = bVar3;
    *(byte *)(iVar10 + 0x15) = bVar4;
    *(byte *)(iVar10 + 0x16) = bVar5;
    *(byte *)(iVar10 + 0x1c) = bVar3;
    *(byte *)(iVar10 + 0x1d) = bVar4;
    *(byte *)(iVar10 + 0x1e) = bVar5;
    *(byte *)(iVar10 + 0xe) = bVar6;
    *(uint *)(iVar10 + 8) = local_1c;
    *(int *)(iVar10 + 0x10) = local_20;
    *(uint *)(iVar10 + 0x20) = local_1c;
    *(uint *)(iVar10 + 0x18) = local_18;
    *(int *)(iGp00000500 + 0x1c) = *(int *)(iGp00000500 + 0x1c) + 1;
  }
  return 0;
}



/* 800660f8 */
/* upstream candidate. invokes trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_hud_view_brackets_800660f8(int param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  short sVar6;
  
  if (0 < _DAT_800c6d78) {
    iVar3 = resident_read_geom_screen_800a70e8();
    sVar1 = _DAT_800c6d74;
    uVar5 = *(uint *)(param_1 + 0x20) & 0x3fff;
    iVar4 = (int)(short)(&DAT_800104ac)[uVar5 + 0x1000];
    if (iVar4 == 0) {
      trap(0x1c00);
    }
    if ((iVar4 == -1) && (iVar3 * (short)(&DAT_800104ac)[uVar5] == -0x80000000)) {
      trap(0x1800);
    }
    sVar2 = (short)(((iVar3 * (short)(&DAT_800104ac)[uVar5]) / iVar4) * 3 >> 2);
    sVar6 = _DAT_800c6d76 - sVar2;
    *(short *)(iGp00000504 + 0x95e) = sVar6;
    *(short *)(iGp00000504 + 0x966) = sVar6;
    sVar1 = sVar1 - sVar2;
    *(short *)(iGp00000504 + 0x95c) = sVar1 + 0x13;
    *(short *)(iGp00000504 + 0x964) = sVar1;
    *(short *)(iGp00000504 + 0x96c) = sVar1;
    *(short *)(iGp00000504 + 0x96e) = sVar6 + 0x14;
    sVar1 = _DAT_800c6d74;
    *(short *)(iGp00000504 + 0x97e) = sVar6;
    *(short *)(iGp00000504 + 0x986) = sVar6;
    *(short *)(iGp00000504 + 0x98e) = sVar6 + 0x14;
    sVar1 = sVar1 + sVar2;
    *(short *)(iGp00000504 + 0x97c) = sVar1 + -0x13;
    *(short *)(iGp00000504 + 0x984) = sVar1;
    *(short *)(iGp00000504 + 0x98c) = sVar1;
    sVar1 = _DAT_800c6d74 - sVar2;
    sVar6 = _DAT_800c6d76 + sVar2;
    *(short *)(iGp00000504 + 0x99c) = sVar1 + 0x13;
    *(short *)(iGp00000504 + 0x99e) = sVar6;
    *(short *)(iGp00000504 + 0x9a4) = sVar1;
    *(short *)(iGp00000504 + 0x9a6) = sVar6;
    *(short *)(iGp00000504 + 0x9ac) = sVar1;
    *(short *)(iGp00000504 + 0x9ae) = sVar6 + -0x14;
    sVar1 = _DAT_800c6d74;
    *(short *)(iGp00000504 + 0x9be) = sVar6;
    *(short *)(iGp00000504 + 0x9c6) = sVar6;
    sVar1 = sVar1 + sVar2;
    *(short *)(iGp00000504 + 0x9bc) = sVar1 + -0x13;
    *(short *)(iGp00000504 + 0x9c4) = sVar1;
    *(short *)(iGp00000504 + 0x9cc) = sVar1;
    *(short *)(iGp00000504 + 0x9ce) = sVar6 + -0x14;
                    /* Probable PsyQ macro: addPrim(). */
    *(uint *)(iGp00000504 + 0x9b4) =
         *(uint *)(iGp00000504 + 0x9b4) & 0xff000000 | **(uint **)(iGp000002e0 + 0x10) & 0xffffff;
    **(uint **)(iGp000002e0 + 0x10) =
         **(uint **)(iGp000002e0 + 0x10) & 0xff000000 | iGp00000504 + 0x954U & 0xffffff;
  }
  return;
}



/* 800662b4 */
/* upstream candidate. invokes ApplyRotMatrixLV, RotTransPers, SetRotMatrix, SetTransMatrix, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_gun_ring_update_800662b4(void)

{
  undefined uVar1;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  int iVar5;
  uint *puVar6;
  MATRIX MStack_70;
  VECTOR VStack_50;
  VECTOR VStack_40;
  SVECTOR SStack_30;
  short sStack_28;
  short sStack_26;
  long lStack_20;
  int iStack_1c;
  
  iVar5 = *piGp000002e8;
  resident_rot_matrix_yxz_80030778(iVar5 + 0x18,&MStack_70);
  SetRotMatrix(&MStack_70);
  VStack_50.vx = 0;
  VStack_50.vy = 0;
  VStack_50.vz = 0x1580000;
  ApplyRotMatrixLV(&VStack_50,&VStack_40);
  if ((~*puGp000002ec & 0x20000000) != 0) {
    bGp000004fc = bGp000004fc + 1;
  }
  if (0x1f < bGp000004fc) {
    bGp000004fc = 0;
  }
  iVar3 = (uint)bGp000004fc * 0x10;
  *(int *)(iVar3 + -0x7ff38638) = *(int *)(iVar5 + 8) + VStack_40.vx + *(int *)(iVar5 + 0x38) * 0x20
  ;
  *(int *)(iVar3 + -0x7ff38634) =
       *(int *)(iVar5 + 0xc) + VStack_40.vy + *(int *)(iVar5 + 0x3c) * 0x20;
  *(int *)(iVar3 + -0x7ff38630) =
       *(int *)(iVar5 + 0x10) + VStack_40.vz + *(int *)(iVar5 + 0x40) * 0x20;
  puVar6 = *(uint **)(&DAT_800c6ed0 + (uint)DAT_800c6d6e * 4);
  if (puVar6 == (uint *)0x0) {
    uVar2 = 1;
  }
  else {
    iVar5 = (int)(puVar6[1] << 5) / _DAT_800c6ec8;
    if (_DAT_800c6ec8 == 0) {
      trap(0x1c00);
    }
    if ((_DAT_800c6ec8 == -1) && (puVar6[1] << 5 == -0x80000000)) {
      trap(0x1800);
    }
    uVar4 = (ushort)(iVar5 >> 1);
    if (0x1f < iVar5) {
      iVar5 = 0x1f;
      uVar4 = 0xf;
    }
    bGp000004fd = bGp000004fc - (char)iVar5 & 0x1f;
    resident_rot_matrix_yxz_t_800308f0(*(int *)(iGp000002e0 + 0x28) + 0x14,&MStack_70);
    MStack_70.t[2] = 0;
    MStack_70.t[1] = 0;
    MStack_70.t[0] = 0;
    iVar5 = (uint)bGp000004fd * 0x10;
    SStack_30.vx = (short)(*(int *)(iVar5 + -0x7ff38638) -
                           *(int *)(*(int *)(iGp000002e0 + 0x28) + 4) >> 0xc);
    SStack_30.vy = (short)(*(int *)(iVar5 + -0x7ff38634) -
                           *(int *)(*(int *)(iGp000002e0 + 0x28) + 8) >> 0xc);
    SStack_30.vz = (short)(*(int *)(iVar5 + -0x7ff38630) -
                           *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc) >> 0xc);
    SetRotMatrix(&MStack_70);
    SetTransMatrix(&MStack_70);
    RotTransPers(&SStack_30,(long *)&sStack_28,&lStack_20,&iStack_1c);
    uVar2 = 0;
    if ((-1 < iStack_1c) && (uVar2 = *puVar6 & 0x20, uVar2 != 0)) {
      *(undefined *)(iGp00000504 + 0x944) = DAT_800c6d6b;
      *(undefined *)(iGp00000504 + 0x945) = DAT_800c6d6c;
      uVar1 = DAT_800c6d6d;
      *(ushort *)(iGp00000504 + 0x94e) = (uVar4 & 3) + (uVar4 & 0xc) * 0x10 + 0x7e18;
      *(undefined *)(iGp00000504 + 0x946) = uVar1;
      *(short *)(iGp00000504 + 0x948) = sStack_28 + -10;
      *(short *)(iGp00000504 + 0x94a) = sStack_26 + -10;
      uVar2 = *(int *)(iGp00000500 + 0x24) + 1;
      *(uint *)(iGp00000500 + 0x24) = uVar2;
    }
  }
  return uVar2;
}



/* 800662b8 */
/* unresolved. invokes ApplyRotMatrixLV, RotTransPers, SetRotMatrix, SetTransMatrix, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint resident_entry_800662b8(void)

{
  undefined uVar1;
  int *in_v0;
  uint uVar2;
  int iVar3;
  ushort uVar4;
  int iVar5;
  uint *puVar6;
  MATRIX MStack_70;
  VECTOR local_50;
  VECTOR local_40;
  SVECTOR local_30;
  short local_28;
  short local_26;
  long lStack_20;
  int local_1c;
  
  iVar5 = *in_v0;
  resident_rot_matrix_yxz_80030778(iVar5 + 0x18,&MStack_70);
  SetRotMatrix(&MStack_70);
  local_50.vx = 0;
  local_50.vy = 0;
  local_50.vz = 0x1580000;
  ApplyRotMatrixLV(&local_50,&local_40);
  if ((~*puGp000002ec & 0x20000000) != 0) {
    bGp000004fc = bGp000004fc + 1;
  }
  if (0x1f < bGp000004fc) {
    bGp000004fc = 0;
  }
  iVar3 = (uint)bGp000004fc * 0x10;
  *(int *)(iVar3 + -0x7ff38638) = *(int *)(iVar5 + 8) + local_40.vx + *(int *)(iVar5 + 0x38) * 0x20;
  *(int *)(iVar3 + -0x7ff38634) =
       *(int *)(iVar5 + 0xc) + local_40.vy + *(int *)(iVar5 + 0x3c) * 0x20;
  *(int *)(iVar3 + -0x7ff38630) =
       *(int *)(iVar5 + 0x10) + local_40.vz + *(int *)(iVar5 + 0x40) * 0x20;
  puVar6 = *(uint **)(&DAT_800c6ed0 + (uint)DAT_800c6d6e * 4);
  if (puVar6 == (uint *)0x0) {
    uVar2 = 1;
  }
  else {
    iVar5 = (int)(puVar6[1] << 5) / _DAT_800c6ec8;
    if (_DAT_800c6ec8 == 0) {
      trap(0x1c00);
    }
    if ((_DAT_800c6ec8 == -1) && (puVar6[1] << 5 == -0x80000000)) {
      trap(0x1800);
    }
    uVar4 = (ushort)(iVar5 >> 1);
    if (0x1f < iVar5) {
      iVar5 = 0x1f;
      uVar4 = 0xf;
    }
    bGp000004fd = bGp000004fc - (char)iVar5 & 0x1f;
    resident_rot_matrix_yxz_t_800308f0(*(int *)(iGp000002e0 + 0x28) + 0x14,&MStack_70);
    MStack_70.t[2] = 0;
    MStack_70.t[1] = 0;
    MStack_70.t[0] = 0;
    iVar5 = (uint)bGp000004fd * 0x10;
    local_30.vx = (short)(*(int *)(iVar5 + -0x7ff38638) - *(int *)(*(int *)(iGp000002e0 + 0x28) + 4)
                         >> 0xc);
    local_30.vy = (short)(*(int *)(iVar5 + -0x7ff38634) - *(int *)(*(int *)(iGp000002e0 + 0x28) + 8)
                         >> 0xc);
    local_30.vz = (short)(*(int *)(iVar5 + -0x7ff38630) -
                          *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc) >> 0xc);
    SetRotMatrix(&MStack_70);
    SetTransMatrix(&MStack_70);
    RotTransPers(&local_30,(long *)&local_28,&lStack_20,&local_1c);
    uVar2 = 0;
    if ((-1 < local_1c) && (uVar2 = *puVar6 & 0x20, uVar2 != 0)) {
      *(undefined *)(iGp00000504 + 0x944) = DAT_800c6d6b;
      *(undefined *)(iGp00000504 + 0x945) = DAT_800c6d6c;
      uVar1 = DAT_800c6d6d;
      *(ushort *)(iGp00000504 + 0x94e) = (uVar4 & 3) + (uVar4 & 0xc) * 0x10 + 0x7e18;
      *(undefined *)(iGp00000504 + 0x946) = uVar1;
      *(short *)(iGp00000504 + 0x948) = local_28 + -10;
      *(short *)(iGp00000504 + 0x94a) = local_26 + -10;
      uVar2 = *(int *)(iGp00000500 + 0x24) + 1;
      *(uint *)(iGp00000500 + 0x24) = uVar2;
    }
  }
  return uVar2;
}



/* 80066590 */
/* upstream candidate. invokes RotTransPers, SetRotMatrix, SetTransMatrix */


void resident_hud_impact_cue_80066590(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  SVECTOR local_60;
  short local_58;
  short local_56;
  MATRIX MStack_50;
  int local_30;
  int local_28;
  long lStack_20;
  long lStack_1c;
  
  uVar3 = (uint)DAT_800c6d6e;
  iVar4 = *piGp000002e8;
  if ((uVar3 == 0xff) ||
     (((*(short *)(iGp000002ec + 0x38c) != 0xd &&
       ((~*(uint *)(&DAT_800c6fd0 + uVar3 * 4) & 0x400) == 0)) ||
      (iVar5 = *(int *)(piGp000002e8[uVar3] + 0xc), iVar5 < *(int *)(iVar4 + 0xc))))) {
    iVar5 = *(int *)(param_1 + 0x2c);
  }
  iVar2 = 0;
  if (*(int *)(iVar4 + 0xc) < iVar5) {
    iVar2 = iVar5 - *(int *)(iVar4 + 0xc);
  }
  iVar2 = resident_hud_ballistic_ticks_80066a74(iVar2,*(int *)(iVar4 + 0x3c) + (*(int *)(iVar4 + 0x3c) >> 1));
  if ((*(char *)(iGp000002ec + 0x3aa) == '\t') ||
     ((iVar1 = resident_target_is_lockable_8003a5c0(), iVar1 == 1 && (*(char *)(iGp000002ec + 0x3ab) == '\t')))) {
    local_30 = *(int *)(iVar4 + 0x38);
    local_28 = *(int *)(iVar4 + 0x40);
  }
  else {
    local_30 = *(int *)(iVar4 + 0x38) + (*(int *)(iVar4 + 0x38) >> 1);
    local_28 = *(int *)(iVar4 + 0x40) + (*(int *)(iVar4 + 0x40) >> 1);
  }
  local_30 = local_30 * iVar2;
  local_28 = local_28 * iVar2;
  iVar2 = *(int *)(iGp000002e0 + 0x28);
  local_60.vx = (short)((*(int *)(iVar4 + 8) + local_30) - *(int *)(iVar2 + 4) >> 0xc);
  local_60.vy = (short)(iVar5 - *(int *)(iVar2 + 8) >> 0xc);
  local_60.vz = (short)((*(int *)(iVar4 + 0x10) + local_28) - *(int *)(iVar2 + 0xc) >> 0xc);
  resident_rot_matrix_yxz_t_800308f0(*(int *)(iGp000002e0 + 0x28) + 0x14,&MStack_50);
  MStack_50.t[2] = 0;
  MStack_50.t[1] = 0;
  MStack_50.t[0] = 0;
  SetRotMatrix(&MStack_50);
  SetTransMatrix(&MStack_50);
  RotTransPers(&local_60,(long *)&local_58,&lStack_20,&lStack_1c);
  iVar4 = iGp00000504 + *(int *)(iGp00000500 + 0x14) * 0x10 + 0x3d8;
  *(undefined *)(iVar4 + 4) = DAT_800c6d68;
  *(undefined *)(iVar4 + 5) = DAT_800c6d69;
  *(undefined *)(iVar4 + 6) = DAT_800c6d6a;
  *(short *)(iVar4 + 8) = local_58 + -10;
  *(short *)(iVar4 + 10) = local_56 + -10;
  *(short *)(iVar4 + 0xc) = local_58 + 10;
  *(short *)(iVar4 + 0xe) = local_56 + 10;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(undefined *)(iVar4 + 0x14) = DAT_800c6d68;
  *(undefined *)(iVar4 + 0x15) = DAT_800c6d69;
  *(undefined *)(iVar4 + 0x16) = DAT_800c6d6a;
  *(short *)(iVar4 + 0x18) = local_58 + -10;
  *(short *)(iVar4 + 0x1a) = local_56 + 10;
  *(short *)(iVar4 + 0x1c) = local_58 + 10;
  *(short *)(iVar4 + 0x1e) = local_56 + -10;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(undefined *)(iVar4 + 0x24) = DAT_800c6d68;
  *(undefined *)(iVar4 + 0x25) = DAT_800c6d69;
  *(undefined *)(iVar4 + 0x26) = DAT_800c6d6a;
  *(short *)(iVar4 + 0x28) = local_58;
  *(short *)(iVar4 + 0x2a) = local_56 + -6;
  *(short *)(iVar4 + 0x2c) = local_58 + 6;
  *(short *)(iVar4 + 0x2e) = local_56;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(undefined *)(iVar4 + 0x34) = DAT_800c6d68;
  *(undefined *)(iVar4 + 0x35) = DAT_800c6d69;
  *(undefined *)(iVar4 + 0x36) = DAT_800c6d6a;
  *(short *)(iVar4 + 0x38) = local_58 + 6;
  *(short *)(iVar4 + 0x3a) = local_56;
  *(short *)(iVar4 + 0x3c) = local_58;
  *(short *)(iVar4 + 0x3e) = local_56 + 6;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(undefined *)(iVar4 + 0x44) = DAT_800c6d68;
  *(undefined *)(iVar4 + 0x45) = DAT_800c6d69;
  *(undefined *)(iVar4 + 0x46) = DAT_800c6d6a;
  *(short *)(iVar4 + 0x48) = local_58;
  *(short *)(iVar4 + 0x4a) = local_56 + 6;
  *(short *)(iVar4 + 0x4c) = local_58 + -6;
  *(short *)(iVar4 + 0x4e) = local_56;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  *(undefined *)(iVar4 + 0x54) = DAT_800c6d68;
  *(undefined *)(iVar4 + 0x55) = DAT_800c6d69;
  *(undefined *)(iVar4 + 0x56) = DAT_800c6d6a;
  *(short *)(iVar4 + 0x58) = local_58 + -6;
  *(short *)(iVar4 + 0x5a) = local_56;
  *(short *)(iVar4 + 0x5c) = local_58;
  *(short *)(iVar4 + 0x5e) = local_56 + -6;
  *(int *)(iGp00000500 + 0x14) = *(int *)(iGp00000500 + 0x14) + 1;
  return;
}



/* 80066a74 */
/* upstream candidate. loop */


int resident_hud_ballistic_ticks_80066a74(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if (0 < param_1) {
    do {
      param_2 = param_2 + 0x29d;
      iVar1 = iVar1 + param_2;
      iVar2 = iVar2 + 1;
    } while (iVar1 < param_1);
  }
  return iVar2;
}



/* 80066a9c */
/* upstream candidate. loop / invokes gte_intpl, gte_ldIR0, gte_ldfcdir, gte_ldsv_, gte_stIR1, gte_stIR2, gte_stIR3 */


int * resident_morph_vertices_80066a9c(undefined4 param_1,int *param_2,int param_3,int *param_4)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  short *psVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  
  gte_ldIR0(param_1);
  piVar13 = param_2 + 1;
  piVar12 = (int *)(param_3 + 4);
  psVar7 = (short *)(param_3 + 0x14);
  iVar11 = *param_2;
  param_2 = param_2 + 5;
  *param_4 = iVar11;
  piVar10 = param_4 + -4;
  do {
    piVar9 = piVar10;
    iVar6 = param_2[-1];
    gte_ldsv_((int)(short)*piVar13,*piVar13 >> 0x10,(int)*(short *)(param_2 + -1));
    iVar2 = *(int *)(psVar7 + -2);
    gte_ldfcdir((int)(short)*piVar12,*piVar12 >> 0x10,(int)psVar7[-2]);
    gte_intpl();
    piVar10 = piVar9 + 5;
    iVar8 = *(int *)(psVar7 + -6);
    uVar3 = gte_stIR1();
    uVar4 = gte_stIR2();
    uVar5 = gte_stIR3();
    *(short *)piVar10 = (short)uVar3;
    *(short *)((int)param_4 + 6) = (short)uVar4;
    *(short *)(param_4 + 4) = (short)uVar5;
    gte_ldsv_((int)(short)param_2[-3],param_2[-3] >> 0x10,iVar6 >> 0x10);
    gte_ldfcdir((int)(short)iVar8,iVar8 >> 0x10,iVar2 >> 0x10);
    gte_intpl();
    iVar2 = *(int *)(psVar7 + -4);
    sVar1 = *psVar7;
    uVar3 = gte_stIR1();
    uVar4 = gte_stIR2();
    uVar5 = gte_stIR3();
    *(short *)(param_4 + 2) = (short)uVar3;
    *(short *)((int)param_4 + 10) = (short)uVar4;
    *(short *)((int)param_4 + 0x12) = (short)uVar5;
    gte_ldsv_((int)(short)param_2[-2],param_2[-2] >> 0x10,(int)*(short *)param_2);
    gte_ldfcdir((int)(short)iVar2,iVar2 >> 0x10,(int)sVar1);
    gte_intpl();
    param_2 = param_2 + 5;
    piVar13 = piVar13 + 5;
    psVar7 = psVar7 + 10;
    piVar12 = piVar12 + 5;
    iVar11 = iVar11 + -3;
    uVar3 = gte_stIR1();
    uVar4 = gte_stIR2();
    uVar5 = gte_stIR3();
    *(short *)(param_4 + 3) = (short)uVar3;
    *(short *)((int)param_4 + 0xe) = (short)uVar4;
    *(short *)(param_4 + 5) = (short)uVar5;
    param_4 = param_4 + 5;
  } while (0 < iVar11);
  return piVar9 + 10;
}



/* 80066c18 */
/* upstream candidate. body: FUN_80066a9c(param_1,param_4,param_5,param_7); FUN_80066a9c(param_2,param_3,param_7,param_6); return; */


void resident_morph_vertices_twice_80066c18(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  resident_morph_vertices_80066a9c(param_1,param_4,param_5,param_7);
  resident_morph_vertices_80066a9c(param_2,param_3,param_7,param_6);
  return;
}



/* 80066c80 */
/* upstream candidate. loop */


void resident_animate_models_80066c80(byte *param_1,int param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  
  if (*(int *)(param_1 + 0x10) != 0) {
    piVar6 = (int *)(param_1 + 0x10);
    do {
      if ((~*param_1 & 4) == 0) {
        uVar1 = *(ushort *)((int)piVar6 + -0xe);
        iVar3 = (int)((uint)uVar1 << 0x10) >> 0x1c;
        if (iVar3 < 0) {
          iVar3 = 0;
        }
        if (4 < iVar3) {
          iVar3 = 4;
        }
        iVar4 = 4;
        if ((uVar1 & 0xfff) == 0) {
          *piVar6 = *(int *)(iVar3 * 4 + piVar6[-3]);
        }
        else {
          if (iVar3 < 4) {
            iVar4 = iVar3 + 1;
          }
          iVar5 = *(int *)(param_2 + 4);
          iVar3 = *(int *)(iVar3 * 4 + piVar6[-3]);
          iVar4 = *(int *)(iVar4 * 4 + piVar6[-3]);
          *(int *)(param_2 + 4) = iVar5 + 0x24;
          resident_word_copy_8002759c(iVar5,iVar3,9);
          *(undefined4 *)(iVar5 + 4) = *(undefined4 *)(param_2 + 4);
          uVar2 = resident_morph_vertices_80066a9c(uVar1 & 0xfff,*(undefined4 *)(iVar3 + 4),*(undefined4 *)(iVar4 + 4),
                               *(undefined4 *)(param_2 + 4));
          *(undefined4 *)(param_2 + 4) = uVar2;
          *piVar6 = iVar5;
        }
      }
      piVar6 = piVar6 + 5;
      param_1 = param_1 + 0x14;
    } while (*piVar6 != 0);
  }
  return;
}



/* 80066dcc */
/* upstream candidate. loop */


/* WARNING: Removing unreachable block (ram,0x80066e24) */

void resident_animate_submeshes_80066dcc(byte *param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  
  if (-1 < *(int *)(param_1 + 8)) {
    piVar7 = (int *)(param_1 + 8);
    do {
      if ((~*param_1 & 4) == 0) {
        uVar1 = *(ushort *)((int)piVar7 + -6);
        uVar4 = (uint)(uVar1 >> 0xc);
        if (4 < uVar4) {
          uVar4 = 4;
        }
        iVar2 = *(int *)(uVar4 * 0x10 + piVar7[-1]);
        piVar7[2] = iVar2;
        if ((uVar1 & 0xfff) != 0) {
          iVar6 = 4;
          if (uVar4 < 4) {
            iVar6 = uVar4 + 1;
          }
          iVar6 = *(int *)(iVar6 * 0x10 + piVar7[-1]);
          if (*piVar7 == 0) {
            uVar3 = *(undefined4 *)(iVar2 + 4);
            uVar5 = *(undefined4 *)(iVar6 + 4);
          }
          else if (*piVar7 == 1) {
            uVar3 = *(undefined4 *)(iVar2 + 8);
            uVar5 = *(undefined4 *)(iVar6 + 8);
          }
          else {
            uVar3 = *(undefined4 *)(iVar2 + 0xc);
            uVar5 = *(undefined4 *)(iVar6 + 0xc);
          }
          piVar7[1] = *(int *)(param_2 + 4);
          uVar3 = resident_morph_vertices_80066a9c(uVar1 & 0xfff,uVar3,uVar5,*(undefined4 *)(param_2 + 4));
          *(undefined4 *)(param_2 + 4) = uVar3;
        }
      }
      piVar7 = piVar7 + 0xe;
      param_1 = param_1 + 0x38;
    } while (-1 < *piVar7);
  }
  return;
}



/* 80066ef8 */
/* upstream candidate. invokes trap */


void resident_morph_pose_controls_80066ef8(int param_1,int param_2,undefined4 *param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  if (param_1 < 0) {
    uVar4 = param_3[2];
    param_1 = -param_1;
  }
  else {
    uVar4 = param_3[1];
  }
  if (param_2 < 0) {
    uVar3 = param_3[4];
    param_2 = -param_2;
  }
  else {
    uVar3 = param_3[3];
  }
  if (param_1 == param_2) {
    iVar1 = 0x800;
  }
  else if (param_2 < param_1) {
    iVar1 = (param_2 << 0xb) / param_1;
    if (param_1 == 0) {
      trap(0x1c00);
    }
    if ((param_1 == -1) && (param_2 << 0xb == -0x80000000)) {
      trap(0x1800);
    }
  }
  else {
    if (param_2 == 0) {
      trap(0x1c00);
    }
    if ((param_2 == -1) && (param_1 << 0xb == -0x80000000)) {
      trap(0x1800);
    }
    iVar1 = 0x1000 - (param_1 << 0xb) / param_2;
  }
  iVar2 = iVar1;
  if (iVar1 < 0x800) {
    iVar2 = 0x1000 - iVar1;
  }
  iVar2 = (param_1 + param_2) * iVar2 >> 0xc;
  if (0x1000 < iVar2) {
    iVar2 = 0x1000;
  }
  resident_morph_vertices_twice_80066c18(iVar1,iVar2,*param_3,uVar4,uVar3,param_4,param_5);
  return;
}



/* 8006701c */
/* upstream candidate. body: FUN_80066a9c(param_1,*param_2,param_2[1],param_3); return; */


void resident_morph_pose_pair_8006701c(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  resident_morph_vertices_80066a9c(param_1,*param_2,param_2[1],param_3);
  return;
}



/* 8006704c */
/* upstream candidate. Purpose unresolved */


void resident_morph_pose_signed_8006704c(int param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (param_1 < 0) {
    uVar1 = param_2[2];
    param_1 = -param_1;
  }
  else {
    uVar1 = param_2[1];
  }
  resident_morph_vertices_80066a9c(param_1,*param_2,uVar1,param_3);
  return;
}



/* 80067088 */
/* upstream candidate. loop */


void resident_animate_aircraft_80067088(int *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  short *psVar3;
  int *piVar4;
  
  if (-1 < *param_1) {
    piVar4 = param_1 + 0x12;
    do {
      psVar3 = (short *)piVar4[0x14];
      piVar4[-0xf] = *(int *)(param_2 + 4);
      iVar1 = resident_morph_pose_controls_80066ef8((int)*psVar3,(int)psVar3[1],param_1 + 0xb,*(undefined4 *)(param_2 + 4),
                           param_2 + 0x10);
      *(int *)(param_2 + 4) = iVar1;
      piVar4[-0xe] = iVar1;
      iVar1 = resident_morph_pose_pair_8006701c((int)psVar3[4],param_1 + 0x10,*(undefined4 *)(param_2 + 4));
      *(int *)(param_2 + 4) = iVar1;
      piVar4[-0xd] = iVar1;
      uVar2 = resident_morph_pose_signed_8006704c((int)psVar3[2],piVar4,*(undefined4 *)(param_2 + 4));
      param_1 = param_1 + 0x28;
      *(undefined4 *)(param_2 + 4) = uVar2;
      piVar4 = piVar4 + 0x28;
    } while (-1 < *param_1);
  }
  return;
}



/* 80067144 */
/* upstream candidate. loop / visible returns param_1 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * resident_display_aircraft_list_80067144(char *param_1)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  uint uVar4;
  char *pcVar5;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  
  iVar7 = 0;
  pcVar5 = param_1 + 5;
  iVar10 = *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc4);
  iVar9 = *(int *)(*(int *)(iGp000002e0 + 0x28) + 200);
  do {
    puVar6 = *(uint **)(iVar7 * 4 + iGp000002e8);
    if (((*puVar6 & 0x14000) == 0x14000) && (iVar10 != iVar7)) {
      if ((*(byte *)((int)puVar6 + 5) & 1) == 0) {
        pcVar5[-1] = '\x01';
      }
      else if ((iVar9 == iVar7) && ((*(uint *)(*(int *)(iGp000002e0 + 0x28) + 0x50) & 6) != 0)) {
        pcVar5[-1] = '\x02';
      }
      else {
        pcVar5[-1] = '\x04';
      }
      *param_1 = *(char *)(puVar6 + 1);
      pcVar5[-4] = *(char *)((int)puVar6 + 5);
      uVar2 = *(undefined2 *)((int)puVar6 + 6);
      *(uint **)(pcVar5 + 3) = puVar6 + 2;
      *(undefined2 *)(pcVar5 + -3) = uVar2;
      uVar4 = *puVar6;
      pcVar5[1] = '\0';
      pcVar5[2] = '\0';
      *(uint *)(pcVar5 + 7) = uVar4;
      sVar1 = *(short *)(puVar6 + 0x12);
      if (sVar1 == 0x2b) {
        cVar3 = '\x03';
LAB_80067260:
        pcVar5[1] = cVar3;
      }
      else if (sVar1 == 0x23) {
        pcVar5[1] = '\x04';
      }
      else if (sVar1 == 0x24) {
        cVar3 = '\x05';
        goto LAB_80067260;
      }
      if (sVar1 == 0x19) {
        pcVar5[2] = '\x02';
      }
      else {
        pcVar5[2] = '\x01';
      }
      if (iVar9 == iVar7) {
        *pcVar5 = '\x01';
      }
      else {
        *pcVar5 = '\0';
      }
      pcVar5 = pcVar5 + 0x10;
      param_1 = param_1 + 0x10;
    }
    iVar7 = iVar7 + 1;
    if (0x1f < iVar7) {
      uVar4 = *(uint *)(_DAT_800bd080 + 0x1548);
      uVar8 = 0;
      if (uVar4 != 0) {
        iVar7 = 200;
        pcVar5 = param_1 + 6;
        do {
          iVar9 = _DAT_800bd080;
          if ((~uVar4 & 1 << (uVar8 & 0x1f)) == 0) {
            pcVar5[-2] = '\x01';
            iVar9 = iVar9 + iVar7;
            if (*(char *)(iVar9 + 0x34) != '\0') {
              *param_1 = *(char *)(iVar9 + 0x34) + '\x17';
              pcVar5[-5] = '\0';
              *(int *)(pcVar5 + 2) = iVar9 + 0x1c;
              *(undefined4 *)(pcVar5 + 6) = 0;
              pcVar5[-1] = '\0';
              *pcVar5 = '\0';
              pcVar5[1] = '\0';
              if ((*(byte *)(iVar9 + 0x35) & 0x10) != 0) {
                *pcVar5 = '\x01';
              }
              if ((*(byte *)(iVar9 + 0x35) & 0x20) != 0) {
                *pcVar5 = '\x02';
              }
              pcVar5 = pcVar5 + 0x10;
              param_1 = param_1 + 0x10;
            }
          }
          uVar8 = uVar8 + 1;
          iVar7 = iVar7 + 0xa4;
        } while ((int)uVar8 < 0x20);
      }
      *param_1 = -1;
      return param_1;
    }
  } while( true );
}



/* 80067380 */
/* upstream candidate. loop / visible returns param_1 */


undefined * resident_display_ground_list_80067380(undefined *param_1)

{
  short sVar1;
  undefined2 uVar2;
  undefined uVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  
  iVar8 = 0;
  puVar7 = param_1 + 5;
  iVar5 = *(int *)(*(int *)(iGp000002e0 + 0x28) + 0xc4);
  iVar9 = *(int *)(*(int *)(iGp000002e0 + 0x28) + 200);
  do {
    puVar6 = *(uint **)(iVar8 * 4 + iGp000002d8);
    if (((*puVar6 & 0x14000) == 0x14000) && (iVar5 + -0x20 != iVar8)) {
      uVar3 = 8;
      if ((*(byte *)((int)puVar6 + 5) & 2) == 0) {
        uVar3 = 0x10;
      }
      puVar7[-1] = uVar3;
      *param_1 = *(undefined *)(puVar6 + 1);
      puVar7[-4] = *(undefined *)((int)puVar6 + 5);
      uVar2 = *(undefined2 *)((int)puVar6 + 6);
      *(uint **)(puVar7 + 3) = puVar6 + 2;
      *(undefined2 *)(puVar7 + -3) = uVar2;
      uVar4 = *puVar6;
      puVar7[1] = 0;
      puVar7[2] = 0;
      *(uint *)(puVar7 + 7) = uVar4;
      sVar1 = *(short *)(puVar6 + 0x12);
      if (sVar1 == 0x2b) {
        uVar3 = 3;
LAB_80067458:
        puVar7[1] = uVar3;
      }
      else {
        if (sVar1 == 0x23) {
          uVar3 = 4;
          goto LAB_80067458;
        }
        uVar3 = 5;
        if (sVar1 == 0x24) goto LAB_80067458;
      }
      if (iVar9 == iVar8) {
        *puVar7 = 1;
      }
      else {
        *puVar7 = 0;
      }
      puVar7 = puVar7 + 0x10;
      param_1 = param_1 + 0x10;
    }
    iVar8 = iVar8 + 1;
    if (0x1f < iVar8) {
      *param_1 = 0xff;
      return param_1;
    }
  } while( true );
}



/* 80067494 */
/* upstream candidate. loop / invokes gte_SetRotMatrix, gte_ldVXY0, gte_ldVZ0, gte_ldclmv, gte_rtir, gte_rtps, gte_stMAC3, gte_stSXY2, gte_stclmv, gte_stlvnl, read_mt, trap */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void resident_prepare_model_entries_80067494(undefined4 param_1,byte *param_2,byte *param_3,uint *param_4,uint *param_5,
                 int param_6)

{
  short sVar1;
  uint uVar2;
  MATRIX *r0;
  int *piVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  MATRIX *r0_00;
  int iVar7;
  uint *puVar8;
  MATRIX *r0_01;
  int iVar9;
  long lVar10;
  uint *puVar11;
  int iVar12;
  int iVar13;
  undefined2 *puVar14;
  int *piVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  int *piVar20;
  MATRIX *r0_02;
  MATRIX *r0_03;
  undefined *puVar21;
  MATRIX *r0_04;
  undefined auStack_98 [56];
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  
  puVar21 = auStack_98;
  iVar13 = *(int *)(iGp000002e0 + 0x28);
  local_50 = (int)*(short *)(iVar13 + 0x24);
  local_54 = *(short *)(iVar13 + 0x24) * 0xc;
  local_60 = iVar13 + 4;
  local_5c = iGp000002e0 + 0x4c;
  local_58 = iGp000002e0 + 0x6c;
  local_4c = (int)((uint)*(ushort *)(iVar13 + 0x20) << 0x10) >> 0x11;
  local_48 = (int)((uint)*(ushort *)(iVar13 + 0x22) << 0x10) >> 0x11;
  if (*param_2 != 0xff) {
    piVar20 = (int *)(param_2 + 0xc);
    r0_03 = (MATRIX *)(param_5 + 0x1f);
    r0_02 = (MATRIX *)(param_4 + 0x1f);
    r0_04 = (MATRIX *)(param_3 + 0x18);
    puVar14 = (undefined2 *)(param_6 + 0xc);
    puVar21 = auStack_98;
    do {
      piVar3 = (int *)piVar20[-1];
      piVar15 = *(int **)(puVar21 + 0x38);
      iVar17 = *piVar3 - *piVar15 >> 10;
      iVar16 = piVar3[1] - piVar15[1] >> 10;
      iVar4 = piVar3[2] - piVar15[2] >> 10;
      iVar7 = iVar17;
      if (iVar17 < 0) {
        iVar7 = -iVar17;
      }
      iVar12 = iVar16;
      if (iVar16 < 0) {
        iVar12 = -iVar16;
      }
      iVar9 = iVar4;
      if (iVar4 < 0) {
        iVar9 = -iVar4;
      }
      iVar9 = iVar7 + iVar12 + iVar9;
      if (iVar9 < 0x22019) {
        if ((*(byte *)(piVar20 + -2) & 0xf) == 0) {
          uVar19 = *piVar3 - *piVar15 >> 0xc;
          iVar16 = piVar3[1] - piVar15[1] >> 0xc;
          iVar4 = piVar3[2] - piVar15[2] >> 0xc;
          gte_SetRotMatrix(*(MATRIX **)(puVar21 + 0x3c));
          gte_ldVXY0(uVar19 & 0xffff | iVar16 << 0x10);
          gte_ldVZ0(iVar4);
          gte_rtps();
          **(byte **)(puVar21 + 0xac) = *(byte *)((int)piVar20 + -0xb);
          puVar14[-5] = *(undefined2 *)((int)piVar20 + -10);
          piVar3 = (int *)((uint)*param_2 * 4 + *(int *)(*(int *)(puVar21 + 0x98) + 0x14));
          iVar7 = *piVar3;
          *(int **)(puVar14 + -4) = piVar3;
          *(int *)(puVar14 + 2) = iVar7;
          read_mt(uVar19,iVar16,iVar4);
          puVar14[-2] = (short)uVar19;
          puVar14[-1] = (short)iVar16;
          *puVar14 = (short)iVar4;
          iVar4 = gte_stMAC3();
          iVar7 = (int)*(short *)(iVar7 + 2);
          if (-iVar7 <= iVar4) {
            iVar16 = gte_stSXY2();
            if (iVar4 < 1) {
              iVar4 = 1;
            }
            iVar17 = (iVar7 * *(int *)(puVar21 + 0x48)) / iVar4;
            if (iVar4 == 0) {
              trap(0x1c00);
            }
            if ((iVar4 == -1) && (iVar7 * *(int *)(puVar21 + 0x48) == -0x80000000)) {
              trap(0x1800);
            }
            iVar4 = (int)(short)iVar16;
            iVar12 = iVar16 >> 0x10;
            if (iVar7 << 4 < iVar17) {
              iVar17 = iVar7 << 2;
            }
            if (iVar4 < 0) {
              iVar4 = -iVar4;
            }
            if (iVar4 <= *(int *)(puVar21 + 0x4c) + iVar17) {
              if (iVar12 < 0) {
                iVar12 = -iVar12;
              }
              if (iVar12 <= *(int *)(puVar21 + 0x50) + iVar17) {
                puVar14 = puVar14 + 10;
                iVar7 = *piVar20;
                *(int *)(puVar21 + 0xac) = *(int *)(puVar21 + 0xac) + 0x14;
                if (iVar7 != 0) {
                  piVar3 = *(int **)(puVar21 + 0xb0);
                  iVar4 = *piVar3;
                  piVar3[iVar4 * 2 + 1] = iVar7;
                  *(short *)(piVar3 + iVar4 * 2 + 2) = (short)iVar16;
                  *(short *)((int)piVar3 + iVar4 * 8 + 10) = (short)((uint)iVar16 >> 0x10);
                  *piVar3 = iVar4 + 1;
                }
              }
            }
          }
        }
        else {
          iVar7 = (uint)*param_2 * 4;
          *(undefined4 *)(puVar21 + 0x6c) = _DAT_800bd090;
          if (*(int *)(puVar21 + 0x44) << 2 < iVar9) {
            iVar7 = iVar7 + 2;
          }
          else if (*(int *)(puVar21 + 0x44) << 1 < iVar9) {
            iVar7 = iVar7 + 1;
          }
          iVar12 = *(int *)(iVar7 * 4 + *(int *)(*(int *)(puVar21 + 0x98) + 0xc));
          uVar19 = 0;
          if (*(int *)(puVar21 + 0x44) < iVar9) {
            lVar10 = *(long *)(iVar12 + 4);
          }
          else {
            uVar19 = 1;
            if (*(int *)(puVar21 + 0x44) >> 1 < iVar9) {
              lVar10 = *(long *)(iVar12 + 8);
            }
            else {
              uVar19 = 2;
              lVar10 = *(long *)(iVar12 + 0xc);
            }
          }
          uVar2 = 2 - uVar19;
          uVar18 = iVar17 >> (uVar2 & 0x1f);
          iVar16 = iVar16 >> (uVar2 & 0x1f);
          iVar4 = iVar4 >> (uVar2 & 0x1f);
          gte_SetRotMatrix(*(MATRIX **)(puVar21 + 0x3c));
          gte_ldVXY0(uVar18 & 0xffff | iVar16 << 0x10);
          gte_ldVZ0(iVar4);
          gte_rtps();
          if ((*(byte *)(piVar20 + -2) & 9) != 0) {
            *param_3 = *(byte *)((int)piVar20 + -0xb);
            r0_04[-1].m[1][2] = *(short *)((int)piVar20 + -10);
            iVar4 = *(int *)(*(int *)(puVar21 + 0x98) + 0xc);
            *(uint *)(r0_04[-1].m[2] + 2) = uVar19;
            r0_04[-1].t[1] = iVar12;
            r0_04[-1].t[0] = lVar10;
            *(int *)r0_04[-1].m[2] = iVar4 + iVar7 * 4;
            r0_04->t[2] = *(long *)(&DAT_800b2c48 + (uint)*(byte *)((int)piVar20 + -6) * 4);
            gte_stlvnl((VECTOR *)(param_3 + 0x28));
          }
          if ((*(byte *)(piVar20 + -2) & 2) == 0) {
            r0_03->t[2] = 0;
            *(uint *)r0_03[1].m[0] = 0;
            puVar11 = *(uint **)(*(int *)(*(int *)(puVar21 + 0x98) + 0xc) + 0xc);
            puVar5 = param_5;
            puVar8 = puVar11;
            do {
              uVar2 = *puVar8;
              if (uVar19 == 0) {
                puVar5[1] = *(uint *)(uVar2 + 4);
              }
              else if (uVar19 == 1) {
                puVar5[1] = *(uint *)(uVar2 + 8);
              }
              else {
                puVar5[1] = *(uint *)(uVar2 + 0xc);
              }
              puVar5[6] = uVar2;
              puVar5 = puVar5 + 1;
              puVar8 = puVar8 + 1;
            } while ((int)puVar5 < (int)(param_5 + 2));
            *(uint *)(r0_03[-3].m[0] + 2) = puVar11[2];
            *(uint *)(r0_03[-3].m[1] + 1) = puVar11[7];
            *(uint *)r0_03[-3].m[2] = puVar11[9];
            uVar2 = puVar11[2];
            uVar18 = puVar11[7];
            uVar6 = puVar11[9];
            if (uVar19 == 0) {
              uVar2 = *(uint *)(uVar2 + 4);
              lVar10 = *(long *)(uVar18 + 4);
              r0_03[-4].t[1] = *(long *)(uVar6 + 4);
            }
            else if (uVar19 == 1) {
              uVar2 = *(uint *)(uVar2 + 8);
              lVar10 = *(long *)(uVar18 + 8);
              r0_03[-4].t[1] = *(long *)(uVar6 + 8);
            }
            else {
              uVar2 = *(uint *)(uVar2 + 0xc);
              lVar10 = *(long *)(uVar18 + 0xc);
              r0_03[-4].t[1] = *(long *)(uVar6 + 0xc);
            }
            *(uint *)(r0_03[-4].m[2] + 2) = uVar2;
            r0_03[-4].t[0] = lVar10;
            *param_5 = uVar19;
            gte_stlvnl((VECTOR *)(param_5 + 0x1b));
          }
          else {
            r0_02->t[2] = *(long *)(puVar21 + 0x6c);
            *(uint *)r0_02[1].m[0] =
                 *(uint *)(&DAT_800b2c60 + (uint)*(byte *)((int)piVar20 + -5) * 4);
            puVar11 = *(uint **)(*(int *)(*(int *)(puVar21 + 0x98) + 0xc) + 0xc);
            puVar5 = param_4;
            puVar8 = puVar11;
            do {
              uVar2 = *puVar8;
              if (uVar19 == 0) {
                puVar5[1] = *(uint *)(uVar2 + 4);
              }
              else if (uVar19 == 1) {
                puVar5[1] = *(uint *)(uVar2 + 8);
              }
              else {
                puVar5[1] = *(uint *)(uVar2 + 0xc);
              }
              puVar5[6] = uVar2;
              puVar5 = puVar5 + 1;
              puVar8 = puVar8 + 1;
            } while ((int)puVar5 < (int)(param_4 + 2));
            iVar7 = 0;
            *(uint *)(r0_02[-3].m[0] + 2) = puVar11[2];
            *(uint *)(r0_02[-3].m[1] + 1) = puVar11[7];
            *(uint *)r0_02[-3].m[2] = puVar11[9];
            puVar5 = param_4;
            do {
              uVar2 = puVar11[2];
              if (uVar19 == 0) {
                uVar2 = *(uint *)(uVar2 + 4);
                puVar5[0xb] = uVar2;
              }
              else if (uVar19 == 1) {
                uVar2 = *(uint *)(uVar2 + 8);
                puVar5[0xb] = uVar2;
              }
              else {
                uVar2 = *(uint *)(uVar2 + 0xc);
                puVar5[0xb] = uVar2;
              }
              if (iVar7 == 0) {
                *(uint *)(r0_02[-4].m[2] + 2) = uVar2;
              }
              if (iVar7 == 5) {
                r0_02[-4].t[0] = uVar2;
              }
              if (iVar7 == 7) {
                r0_02[-4].t[1] = uVar2;
              }
              puVar5 = puVar5 + 1;
              iVar7 = iVar7 + 1;
              puVar11 = puVar11 + 1;
            } while (iVar7 < 10);
            *param_4 = uVar19;
            gte_stlvnl((VECTOR *)(param_4 + 0x1b));
          }
          iVar7 = gte_stMAC3();
          iVar7 = iVar7 >> (uVar19 & 0x1f);
          iVar4 = (int)*(short *)(iVar12 + 2) >> (2 - uVar19 & 0x1f);
          if (-iVar4 <= iVar7) {
            iVar16 = gte_stSXY2();
            if ((*(byte *)(piVar20 + -2) & 2) == 0) {
              if ((*(byte *)(piVar20 + -2) & 4) != 0) {
                r0_03[-2].t[1] = iVar7;
              }
            }
            else {
              r0_02[-2].t[1] = iVar7;
            }
            if (iVar7 < 1) {
              iVar7 = 1;
            }
            iVar17 = (iVar4 * *(int *)(puVar21 + 0x48)) / iVar7;
            if (iVar7 == 0) {
              trap(0x1c00);
            }
            if ((iVar7 == -1) && (iVar4 * *(int *)(puVar21 + 0x48) == -0x80000000)) {
              trap(0x1800);
            }
            iVar7 = (int)(short)iVar16;
            iVar12 = iVar16 >> 0x10;
            if (iVar4 << 4 < iVar17) {
              iVar17 = iVar4 << 2;
            }
            if (iVar7 < 0) {
              iVar7 = -iVar7;
            }
            if (iVar7 <= *(int *)(puVar21 + 0x4c) + iVar17) {
              if (iVar12 < 0) {
                iVar12 = -iVar12;
              }
              if (iVar12 <= *(int *)(puVar21 + 0x50) + iVar17) {
                iVar7 = piVar20[-1];
                *(int *)(puVar21 + 0x58) = iVar13;
                *(undefined2 **)(puVar21 + 0x5c) = puVar14;
                *(byte **)(puVar21 + 100) = param_3;
                *(byte **)(puVar21 + 0x68) = param_2;
                resident_rot_matrix_yxz_80030778(iVar7 + 0x10,puVar21 + 0x10);
                iVar13 = *(int *)(puVar21 + 0x58);
                puVar14 = *(undefined2 **)(puVar21 + 0x5c);
                param_3 = *(byte **)(puVar21 + 100);
                param_2 = *(byte **)(puVar21 + 0x68);
                if (*piVar20 != 0) {
                  piVar3 = *(int **)(puVar21 + 0xb0);
                  iVar7 = *piVar3;
                  piVar3[iVar7 * 2 + 1] = *piVar20;
                  *(short *)(piVar3 + iVar7 * 2 + 2) = (short)iVar16;
                  *(short *)((int)piVar3 + iVar7 * 8 + 10) = (short)((uint)iVar16 >> 0x10);
                  *piVar3 = iVar7 + 1;
                }
                if ((*(byte *)(piVar20 + -2) & 9) == 0) {
                  r0_01 = (MATRIX *)(puVar21 + 0x10);
                  if ((*(byte *)(piVar20 + -2) & 2) == 0) {
                    gte_ldclmv(r0_01);
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_5 + 0x16));
                    r0_00 = (MATRIX *)(puVar21 + 0x12);
                    gte_ldclmv(r0_00);
                    gte_rtir();
                    gte_stclmv((MATRIX *)((int)param_5 + 0x5a));
                    r0 = (MATRIX *)(puVar21 + 0x14);
                    gte_ldclmv(r0);
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_5 + 0x17));
                    gte_SetRotMatrix(*(MATRIX **)(puVar21 + 0x40));
                    gte_ldclmv(r0_01);
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_5 + 0x1e));
                    gte_ldclmv(r0_00);
                    gte_rtir();
                    gte_stclmv((MATRIX *)((int)param_5 + 0x7a));
                    gte_ldclmv(r0);
                    gte_rtir();
                    gte_stclmv(r0_03);
                    r0_03 = r0_03 + 5;
                    param_5 = param_5 + 0x28;
                  }
                  else {
                    if (*(byte *)((int)piVar20 + -7) == 0) {
                      gte_ldclmv((MATRIX *)(puVar21 + 0x10));
                      gte_rtir();
                      gte_stclmv((MATRIX *)(param_4 + 0x16));
                      gte_ldclmv((MATRIX *)(puVar21 + 0x12));
                      gte_rtir();
                      gte_stclmv((MATRIX *)((int)param_4 + 0x5a));
                      gte_ldclmv((MATRIX *)(puVar21 + 0x14));
                      gte_rtir();
                      gte_stclmv((MATRIX *)(param_4 + 0x17));
                    }
                    else {
                      iVar7 = (int)*(short *)(iVar13 + 0xb4);
                      iVar4 = (int)*(short *)(iVar13 + 0xb6);
                      if (iVar7 < 0) {
                        iVar7 = -iVar7;
                      }
                      if (iVar4 < 0) {
                        iVar4 = -iVar4;
                      }
                      iVar7 = (iVar7 + iVar4) * 4;
                      if (0x1000 < iVar7) {
                        iVar7 = 0x1000;
                      }
                      iVar7 = 0x1000 - iVar7;
                      iVar4 = ((int)((uint)*(ushort *)(*(int *)(puVar21 + 0x6c) + 2) << 0x10) >>
                              0x14) * iVar7;
                      if (iVar4 < 0) {
                        iVar4 = iVar4 + 0xfff;
                      }
                      iVar16 = ((int)((uint)*(ushort *)(*(int *)(puVar21 + 0x6c) + 4) << 0x10) >>
                               0x16) * iVar7;
                      if (iVar16 < 0) {
                        iVar16 = iVar16 + 0xfff;
                      }
                      iVar7 = ((int)((uint)**(ushort **)(puVar21 + 0x6c) << 0x10) >> 0x13) * iVar7;
                      if (iVar7 < 0) {
                        iVar7 = iVar7 + 0xfff;
                      }
                      *(short *)(puVar21 + 0x30) = *(short *)(iVar13 + 0xb4) - (short)(iVar4 >> 0xc)
                      ;
                      *(short *)(puVar21 + 0x32) =
                           *(short *)(iVar13 + 0xb6) - (short)(iVar16 >> 0xc);
                      sVar1 = *(short *)(iVar13 + 0xb8);
                      *(int *)(puVar21 + 0x58) = iVar13;
                      *(undefined2 **)(puVar21 + 0x5c) = puVar14;
                      *(byte **)(puVar21 + 100) = param_3;
                      *(byte **)(puVar21 + 0x68) = param_2;
                      *(short *)(puVar21 + 0x34) = sVar1 - (short)(iVar7 >> 0xc);
                      resident_rot_matrix_yxz_t_800308f0(puVar21 + 0x30,param_4 + 0x16);
                      iVar13 = *(int *)(puVar21 + 0x58);
                      uVar19 = 6 - uVar19;
                      *(int *)(r0_02[-1].m[2] + 2) =
                           -(int)*(short *)(iVar13 + 0x2c) >> (uVar19 & 0x1f);
                      r0_02[-1].t[0] = -(int)*(short *)(iVar13 + 0x2e) >> (uVar19 & 0x1f);
                      r0_02[-1].t[1] = -(int)*(short *)(iVar13 + 0x30) >> (uVar19 & 0x1f);
                      puVar14 = *(undefined2 **)(puVar21 + 0x5c);
                      param_3 = *(byte **)(puVar21 + 100);
                      param_2 = *(byte **)(puVar21 + 0x68);
                    }
                    gte_SetRotMatrix(*(MATRIX **)(puVar21 + 0x40));
                    gte_ldclmv((MATRIX *)(puVar21 + 0x10));
                    gte_rtir();
                    gte_stclmv((MATRIX *)(param_4 + 0x1e));
                    gte_ldclmv((MATRIX *)(puVar21 + 0x12));
                    gte_rtir();
                    gte_stclmv((MATRIX *)((int)param_4 + 0x7a));
                    gte_ldclmv((MATRIX *)(puVar21 + 0x14));
                    gte_rtir();
                    gte_stclmv(r0_02);
                    r0_02 = r0_02 + 5;
                    param_4 = param_4 + 0x28;
                  }
                }
                else {
                  gte_ldclmv((MATRIX *)(puVar21 + 0x10));
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_3 + 0x14));
                  gte_ldclmv((MATRIX *)(puVar21 + 0x12));
                  gte_rtir();
                  gte_stclmv((MATRIX *)(param_3 + 0x16));
                  gte_ldclmv((MATRIX *)(puVar21 + 0x14));
                  gte_rtir();
                  gte_stclmv(r0_04);
                  r0_04 = (MATRIX *)(r0_04[1].t + 1);
                  param_3 = param_3 + 0x38;
                }
              }
            }
          }
        }
      }
      param_2 = param_2 + 0x10;
      piVar20 = piVar20 + 4;
    } while (*param_2 != 0xff);
  }
  *(undefined4 *)(param_3 + 8) = 0xffffffff;
  *param_4 = 0xffffffff;
  *param_5 = 0xffffffff;
  *(undefined4 *)(*(int *)(puVar21 + 0xac) + 0x10) = 0;
  return;
}


